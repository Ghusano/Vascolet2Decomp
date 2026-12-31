#include "game/TileMap.h"
#include <algorithm>
#include "engine/MathUtil.h"
#include "game/Physics.h"

// 0x49b790
GameTileMap::GameTileMap(int rowCount, int columnCount, int tileSize)
    : rows(rowCount), columns(columnCount), size(tileSize), tiles(static_cast<size_t>(rowCount * columnCount)) {
    for (int row = 0; row < rows; ++row)
        for (int column = 0; column < columns; ++column) {
            GameTile& t = tile(row, column);
            t.row = row;
            t.column = column;
            t.size = size;
        }
}

// 0x49b8b0
bool GameTileMap::isInside(int x, int y) const {
    return x >= 0 && y >= 0 && columnOf(x) < columns && rowOf(y) < rows;
}

// 0x49b900
GameTile& GameTileMap::tileAtPixel(int x, int y) {
    return tile(std::clamp(rowOf(y), 0, rows - 1), std::clamp(columnOf(x), 0, columns - 1));
}

const GameTile& GameTileMap::tileAtPixel(int x, int y) const { return const_cast<GameTileMap*>(this)->tileAtPixel(x, y); }

const TileProperties* TileSet::find(int tileNumber) const {
    if (tileNumber < 0 || static_cast<size_t>(tileNumber) >= tiles.size()) return nullptr;
    return &tiles[static_cast<size_t>(tileNumber)];
}

const std::wstring* MapObject::property(const std::wstring& wanted) const {
    for (const auto& [key, value] : properties)
        if (key == wanted) return &value;
    return nullptr;
}

namespace {
void scroll(float& position, float speed, float dt, float length) {
    position += dt * speed;
    if (position > 0.0f) position -= length;
}

void runClock(float& clock, float period, float dt) {
    if (period <= 0.0f) return;
    clock += dt;
    if (clock >= period) clock -= period;
}

int layerOffset(float scrolled, float waveSize, float wavePeriod, float clock) {
    int offset = floorToInt(scrolled);
    if (wavePeriod > 0.0f) {
        const float angle = bat::math::kTwoPi * clock / wavePeriod;
        offset += floorToInt(bat::math::sin(angle) * waveSize);
    }
    return offset;
}
}  // namespace

// 0x49c580
void BackgroundLayer::update(float dt) {
    // original quirk: it jumps back by (number of tiles) * columns pixels, not by the width of the layer
    const int count = static_cast<int>(tiles.size());
    scroll(scrollX, speedX, dt, static_cast<float>(count * columns));
    scroll(scrollY, speedY, dt, static_cast<float>(count * rows));
    runClock(waveClockX, waveTimeX, dt);
    runClock(waveClockY, waveTimeY, dt);
}

// 0x49c680
int BackgroundLayer::offsetX() const { return layerOffset(scrollX, waveSizeX, waveTimeX, waveClockX); }

// 0x49c790
int BackgroundLayer::offsetY() const { return layerOffset(scrollY, waveSizeY, waveTimeY, waveClockY); }
