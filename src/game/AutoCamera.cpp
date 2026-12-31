#include "game/AutoCamera.h"
#include <algorithm>
#include "engine/MathUtil.h"
#include "game/Physics.h"
#include "game/Stage.h"
#include "script/GameSubject.h"

// 0x498c80 (the caller then centres the screen: DrawableGameTileMap::centerCamera)
void AutoCamera::follow(GameSubject& newSubject) {
    subject = &newSubject;
    lastSubjectX = subject->physics.x.position;
    floorY = subject->physics.y.position;
    track(0.0f);
    view = {static_cast<float>(wantedX), static_cast<float>(wantedY)};
    subjectId = subject->id;
}

// 0x4a4bd0
void AutoCamera::update(float dt) {
    if (shakeTime > 0.0f) {
        shakeTime -= dt;
        if (shakeTime < 0.0f) shakeTime = 0.0f;
    }
    if (subject && subject->id != subjectId) subject = nullptr;
    if (subject) track(dt);
}

// 0x4a4c40
void AutoCamera::track(float dt) {
    const CharacterPhysicsEntity& body = subject->physics;
    float groundY = floorY;
    jumpShare = subject->cameraJumpShare;
    if (body.onFloor || body.onPlatform || subject->platformId != -1 || subject->cameraKeepsFloor) {
        view.y -= jumpOffset;
        groundY = floorY = body.y.position;
    } else if (floorY < body.y.position) {
        groundY = body.y.position;          // falling below the last floor: the screen goes along
    }

    // Sideways: the screen moves ahead in the direction of the walk.
    const float subjectX = bat::math::floor(body.x.position);
    const float moved = subjectX - lastSubjectX;
    lastSubjectX = subjectX;
    leadX = std::clamp(leadX + moved, -maxLeadX, maxLeadX);
    wantedX = floorToInt(leadX + body.x.position) - Stage::kViewWidth / 2;
    view.x = static_cast<float>(wantedX);

    // Up and down: down at once, up smoothly.
    wantedY = floorToInt(offsetY + groundY) - Stage::kViewHeight / 2 - body.height;
    const float targetY = static_cast<float>(wantedY);
    if (view.y < targetY) {
        view.y = targetY;
    } else if (view.y != targetY) {
        float speed = (view.y - targetY) * 3.0f;
        if (minSpeedY > speed) speed = minSpeedY;
        else if (maxSpeedY < speed) speed = maxSpeedY;
        view.y -= speed * dt;
        if (view.y < targetY) view.y = targetY;
    }

    jumpOffset = floorY > body.y.position ? bat::math::floor(jumpShare * (floorY - body.y.position)) : 0.0f;
}

int AutoCamera::viewX() const { return floorToInt(view.x); }

// 0x4a4f60
int AutoCamera::viewY() const {
    const int y = floorToInt(view.y - jumpOffset);
    if (shakeTime == 0.0f) return y;
    // 0x56a1e8: one pixel up, one down
    const int direction = floorToInt(shakeTime * 30.0f) % 12 % 2 == 0 ? -1 : 1;
    return y + direction * shakeSize;
}

// 0x4a5020
int AutoCamera::subjectX() const { return subject ? floorToInt(subject->position().x) : 0; }

// 0x4a5080
int AutoCamera::subjectY() const { return subject ? floorToInt(subject->position().y) : 0; }
