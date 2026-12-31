#include "game/Physics.h"
#include <algorithm>
#include <cstdlib>
#include "engine/MathUtil.h"
#include "game/TileMap.h"

namespace {
constexpr float kRestSpeed = 60.0f;     // 0x579d04: slower than this after a bounce means lying still

int signOf(int v) { return v > 0 ? 1 : (v < 0 ? -1 : 0); }

// One step of a sweep: at most `length` pixels, never past the end.
int advance(int current, int end, int direction, int length) {
    current += length * direction;
    return direction < 1 ? std::max(current, end) : std::min(current, end);
}
}  // namespace

// 0x4bafc0
int floorToInt(float value) { return static_cast<int>(bat::math::floor(value)); }

// 0x47ebd0
void PlatformPhysicsEntity::update(float dt) {
    previousPosition = {x.position, y.position};
    hitWall = hitFloor = false;
    x.step(dt);
    if (!onFloor && !onPlatform) y.step(dt);
    targetPosition = {x.position, y.position};
    if (tileMap && collisionEnabled) resolve();
    lastPosition = {x.position, y.position};
    onUpdate(dt);
}

// 0x47ec90
void PlatformPhysicsEntity::setPosition(int newX, int newY) {
    x.position = static_cast<float>(newX);
    y.position = static_cast<float>(newY);
    targetPosition = lastPosition = {x.position, y.position};
    if (tileMap && collisionEnabled) resolve();
}

// 0x487260
void PlatformPhysicsEntity::moveTo(int newX, int newY) {
    x.position = static_cast<float>(newX);
    y.position = static_cast<float>(newY);
    targetPosition = {x.position, y.position};
    if (tileMap && collisionEnabled) resolve();
    lastPosition = {x.position, y.position};
}

// 0x483260
void PlatformPhysicsEntity::placeX(int newX) {
    x.position = targetPosition.x = lastPosition.x = static_cast<float>(newX);
    if (tileMap && collisionEnabled) resolve();
}

// 0x483260
void PlatformPhysicsEntity::placeY(int newY) {
    y.position = targetPosition.y = lastPosition.y = static_cast<float>(newY);
    if (tileMap && collisionEnabled) resolve();
}

// 0x4871b0
void PlatformPhysicsEntity::descend() { setPosition(floorToInt(x.position), floorToInt(y.position) + 1); }

// 0x483a10
void PlatformPhysicsEntity::landOnPlatform() {
    y.velocity *= floorBounce;
    onPlatform = true;
    hitFloor = true;
    if (bat::math::abs(y.velocity) < kRestSpeed) {
        onFloor = true;
        y.velocity = 0.0f;
    }
}

void PlatformPhysicsEntity::leavePlatform() {
    onPlatform = false;
    y.velocity = fallStartSpeed;
}

// ---------------------------------------------------------------- Collision

// 0x4a2de0
bool PlatformPhysicsEntity::isCollision(int previous, int position, bool vertical, const GameTile& tile,
                                        bool ignoreOneWay) const {
    if (tile.isSolid()) return true;
    // A one-way tile only stops feet that come from above its top edge.
    return tile.oneWay && !vertical && previous < position && !ignoreOneWay && previous < tile.size * tile.row;
}

// 0x47ee60
bool PlatformPhysicsEntity::checkRow(int xStart, int xEnd, int previousY, int rowY, bool ignoreOneWay) const {
    for (int px = xStart; px < xEnd; px += tileMap->tileSize())
        if (isCollision(previousY, rowY, false, tileMap->tileAtPixel(px, rowY), ignoreOneWay)) return true;
    return isCollision(previousY, rowY, false, tileMap->tileAtPixel(xEnd, rowY), ignoreOneWay);
}

// 0x47f5e0
bool PlatformPhysicsEntity::checkColumn(int yStart, int yEnd, int previousX, int columnX, bool ignoreOneWay) const {
    for (int py = yStart; py < yEnd; py += tileMap->tileSize())
        if (isCollision(previousX, columnX, true, tileMap->tileAtPixel(columnX, py), ignoreOneWay)) return true;
    return isCollision(previousX, columnX, true, tileMap->tileAtPixel(columnX, yEnd), ignoreOneWay);
}

// 0x47ed40
void PlatformPhysicsEntity::resolve() {
    resolveX();
    resolveY();
    if (!onFloor) return;
    // Resting bodies float one pixel above the floor, so the floor is looked for two pixels below.
    const int feet = floorToInt(y.position);
    const int middle = floorToInt(x.position);
    if (!checkRow(middle - halfFeetWidth, middle + halfFeetWidth, feet + 1, feet + 2, false)) {
        onFloor = false;
        y.velocity = fallStartSpeed;
    }
}

// 0x47eee0
void PlatformPhysicsEntity::resolveX() {
    const int size = tileMap->tileSize();
    const int start = floorToInt(lastPosition.x);
    const int end = floorToInt(targetPosition.x);
    const int bottom = floorToInt(lastPosition.y);
    const int top = bottom - height;
    const int direction = signOf(end - start);
    int current = start;

    auto hitsLeft = [&] {
        if (!checkColumn(top, bottom, start - halfWidth, current - halfWidth, true)) return false;
        x.position = targetPosition.x =
            static_cast<float>((current - halfWidth) / size * size + size + halfWidth);
        if (x.velocity < 0.0f) {
            hitWall = true;
            x.velocity *= wallBounce;
        }
        return true;
    };
    auto hitsRight = [&] {
        if (!checkColumn(top, bottom, start + halfWidth, current + halfWidth, false)) return false;
        x.position = targetPosition.x = static_cast<float>((current + halfWidth) / size * size - halfWidth - 1);
        if (x.velocity > 0.0f) {
            hitWall = true;
            x.velocity *= wallBounce;
        }
        return true;
    };

    for (;;) {
        bool done = current == end;
        // original quirk: the side it moves away from is tested first and wins the position only if it is alone
        if (direction == 1) {
            if (hitsLeft()) done = true;
            if (hitsRight()) done = true;
        } else {
            if (hitsRight()) done = true;
            if (hitsLeft()) done = true;
        }
        if (done) return;
        current = advance(current, end, direction, std::min(height / 2, size));
    }
}

// 0x47f2a0
void PlatformPhysicsEntity::resolveY() {
    const int size = tileMap->tileSize();
    const int start = floorToInt(lastPosition.y);
    const int end = floorToInt(targetPosition.y);
    const int middle = floorToInt(targetPosition.x);
    const int left = middle - halfFeetWidth;
    const int right = middle + halfFeetWidth;
    const int direction = signOf(end - start);
    int current = start;

    for (;;) {
        bool done = current == end;
        const int head = current - height - 1;
        if (checkRow(left, right, start - height - 1, head, true)) {
            done = true;
            y.position = targetPosition.y = static_cast<float>(head / size * size + size + height + 1);
            y.velocity *= floorBounce;
            if (bat::math::abs(y.velocity) < kRestSpeed) y.velocity = 0.0f;
        }
        if (checkRow(left, right, start + 1, current + 1, false)) {
            done = true;
            y.position = targetPosition.y = static_cast<float>((current + 1) / size * size - 2);
            y.velocity *= floorBounce;
            if (bat::math::abs(y.velocity) < kRestSpeed) {
                onFloor = true;
                y.velocity = 0.0f;
            }
            hitFloor = true;
        }
        if (done) return;
        current = advance(current, end, direction, std::min(size, halfWidth));
    }
}

// ---------------------------------------------------------------- Questions about the tiles

template <class Test>
bool PlatformPhysicsEntity::anyCoveredTile(Test test) const {
    const int size = tileMap->tileSize();
    const int middle = floorToInt(targetPosition.x);
    const int bottom = floorToInt(targetPosition.y);
    const int left = middle - halfWidth;
    const int right = middle + halfWidth;
    for (int py = bottom - height; py <= bottom; py += size)
        for (int px = left; px <= right; px += size)
            if (test(tileMap->tileAtPixel(px, py))) return true;
    // The steps may jump over the last row, so it is looked at once more.
    // original quirk: the last column is only looked at in this row
    for (int px = left; px <= right; px += size)
        if (test(tileMap->tileAtPixel(px, bottom))) return true;
    return test(tileMap->tileAtPixel(right, bottom));
}

// 0x487580
bool PlatformPhysicsEntity::touchesWater() const {
    return anyCoveredTile([](const GameTile& tile) { return tile.water; });
}

// 0x487720
bool PlatformPhysicsEntity::isFullyInWater() const {
    return !anyCoveredTile([](const GameTile& tile) { return !tile.water; });
}

// 0x4878c0
bool PlatformPhysicsEntity::touchesDamage() const {
    return anyCoveredTile([](const GameTile& tile) { return tile.damage != 0; });
}

// 0x4872d0. Unlike the others these three cut the position off instead of rounding it down.
bool PlatformPhysicsEntity::canDescend() const {
    const int middle = static_cast<int>(targetPosition.x);
    const int below = static_cast<int>(targetPosition.y) + tileMap->tileSize() / 2;
    const int right = middle + halfFeetWidth;
    for (int px = middle - halfFeetWidth; px < right; px += tileMap->tileSize())
        if (tileMap->tileAtPixel(px, below).isSolid()) return false;
    return !tileMap->tileAtPixel(right, below).isSolid();
}

bool PlatformPhysicsEntity::isCliffAt(int xBesideFeet) const {
    const int below = static_cast<int>(targetPosition.y) + tileMap->tileSize() / 2;
    const GameTile& tile = tileMap->tileAtPixel(xBesideFeet, below);
    return !tile.isSolid() && !tile.oneWay;
}

// 0x487360
bool PlatformPhysicsEntity::isCliffRight() const {
    return isCliffAt(static_cast<int>(targetPosition.x) + 1 + halfFeetWidth);
}

// 0x4873c0
bool PlatformPhysicsEntity::isCliffLeft() const {
    return isCliffAt(static_cast<int>(targetPosition.x) - halfFeetWidth - 1);
}

// 0x487420
bool PlatformPhysicsEntity::isInSolidTile() const {
    const int size = tileMap->tileSize();
    const int middle = floorToInt(targetPosition.x);
    const int bottom = floorToInt(targetPosition.y);
    for (int py = bottom - height; py <= bottom; py += size)
        for (int px = middle - halfWidth; px <= middle + halfWidth; px += size)
            if (tileMap->tileAtPixel(px, py).isSolid()) return true;
    return false;
}

void PlatformPhysicsEntity::setBlockedTiles(bool blocked) {
    const int size = tileMap->tileSize();
    const int middle = floorToInt(targetPosition.x);
    const int bottom = floorToInt(targetPosition.y);
    for (int py = bottom - height + size / 2; py < bottom; py += size)
        for (int px = middle - halfWidth; px < middle + halfWidth; px += size)
            tileMap->tileAtPixel(px, py).blocked = blocked;
}

// 0x487a60
void PlatformPhysicsEntity::blockTiles() { setBlockedTiles(true); }

// 0x487bd0
void PlatformPhysicsEntity::unblockTiles() { setBlockedTiles(false); }
