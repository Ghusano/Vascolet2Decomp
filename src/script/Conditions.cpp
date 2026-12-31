#include "script/Conditions.h"
#include "assets/Controller.h"
#include "game/Stage.h"
#include "script/GameSubject.h"
#include "ui/Game.h"

namespace script::conditions {

// ---------------------------------------------------------------- Generic, General

bool IsStateNameEquals::evaluate(GameSubject& s) const { return s.states.currentName == state; }
bool IsStatePermitted::evaluate(GameSubject& s) const { return s.states.currentPermits(state); }
bool Always::evaluate(GameSubject&) const { return true; }
bool IsFlagEnabled::evaluate(GameSubject& s) const { return s.states.hasFlag(flag); }
bool IsFlagDisabled::evaluate(GameSubject& s) const { return !s.states.hasFlag(flag); }
bool InstanceCountLargerThan::evaluate(GameSubject& s) const { return s.stage && s.stage->hasMoreThan(alias, count); }
bool IsLifeLargerThan::evaluate(GameSubject& s) const { return s.life > life; }
bool HasStartingCommand::evaluate(GameSubject& s) const { return s.hasStartingCommand(command); }

// 0x484710
bool IsTimerEnd::evaluate(GameSubject& s) const {
    auto found = s.timers.find(timer);
    return found != s.timers.end() && found->second == 0.0f;
}

// 0x484860
bool IsTimerRunning::evaluate(GameSubject& s) const {
    auto found = s.timers.find(timer);
    return found != s.timers.end() && found->second > 0.0f;
}

// ---------------------------------------------------------------- Stage, State

bool IsInActiveArea::evaluate(GameSubject& s) const { return s.stage && s.stage->isInActiveArea(s); }
bool IsInsideCameraBounds::evaluate(GameSubject& s) const { return s.stage && s.stage->isInsideCamera(s); }
bool IsTotallyInsideCameraBounds::evaluate(GameSubject& s) const { return s.stage && s.stage->isTotallyInsideCamera(s); }
bool IsAutoCameraMode::evaluate(GameSubject& s) const { return s.stage && s.stage->followsPath(); }
bool IsStateTimeLargerThan::evaluate(GameSubject& s) const { return s.stateTime > seconds; }

// ---------------------------------------------------------------- Physic

bool IsSnapToFloor::evaluate(GameSubject& s) const {
    return s.physics.onFloor || s.physics.onPlatform || s.platformId != -1;
}
bool CanDescend::evaluate(GameSubject& s) const { return s.physics.canDescend() || s.platformId != -1; }
bool IsBounceAgainstWall::evaluate(GameSubject& s) const { return s.physics.hitWall; }
bool IsBounceAgainstFloor::evaluate(GameSubject& s) const { return s.physics.hitFloor; }

bool IsVelXLargerThan::evaluate(GameSubject& s) const {
    const float facing = static_cast<float>(s.facing);
    return facing * s.physics.x.velocity > facing * speed;
}

bool IsVelYLargerThan::evaluate(GameSubject& s) const { return s.physics.y.velocity > speed; }
bool IsUpToObject::evaluate(GameSubject& s) const { return s.stage && s.stage->isAbove(s, alias); }
bool IsDownToObject::evaluate(GameSubject& s) const { return s.stage && s.stage->isBelow(s, alias); }

bool IsNearToObject::evaluate(GameSubject& s) const {
    return s.stage && s.stage->isNear(s, alias, distance, useX, useX && useY);
}

bool IsIntersectsWithObject::evaluate(GameSubject& s) const {
    if (!s.stage) return false;
    const GameSubject* other = s.stage->findActive(alias);
    return other && Stage::boxesOverlap(s, *other);
}

bool IsInSolidTile::evaluate(GameSubject& s) const { return s.physics.isInSolidTile(); }

bool IsInFrontOfACliff::evaluate(GameSubject& s) const {
    return s.facing == -1 ? s.physics.isCliffLeft() : s.physics.isCliffRight();
}

// ---------------------------------------------------------------- Input

bool IsPressed::evaluate(GameSubject& s) const { return s.controller->isPressed(button); }
bool IsDown::evaluate(GameSubject& s) const { return s.controller->isDown(button); }

bool IsDownDir::evaluate(GameSubject& s) const {
    const bat::Vec2 stick = s.controller->direction;
    const float facing = static_cast<float>(s.facing);
    switch (direction) {
        case Direction::Up: return stick.y < 0.0f;
        case Direction::Down: return stick.y > 0.0f;
        case Direction::Backward: return facing * stick.x < 0.0f;
        case Direction::Forward: return facing * stick.x > 0.0f;
        case Direction::Any: return stick.x != 0.0f || stick.y != 0.0f;
    }
    return false;
}

bool IsPressedDir::evaluate(GameSubject& s) const {
    switch (direction) {
        case Direction::Up: return s.controller->isPressed(L"up");
        case Direction::Down: return s.controller->isPressed(L"down");
        case Direction::Backward: return s.controller->isPressed(s.facing < 1 ? L"right" : L"left");
        case Direction::Forward: return s.controller->isPressed(s.facing < 1 ? L"left" : L"right");
        case Direction::Any: return s.controller->isAnyDown();      // original quirk: held, and any button
    }
    return false;
}

// ---------------------------------------------------------------- Animation

bool IsAnimationFlagEnabled::evaluate(GameSubject& s) const {
    return !s.usesGlobalAnimation && s.player.isFlagEnabled(flag);
}
bool IsAnimationFlagFirstEnabled::evaluate(GameSubject& s) const {
    return !s.usesGlobalAnimation && s.player.isFlagFirstEnabled(flag);
}
bool IsAnimEnd::evaluate(GameSubject& s) const { return !s.usesGlobalAnimation && s.player.finished; }

// ---------------------------------------------------------------- Map

bool IsUnderWaterTiles::evaluate(GameSubject& s) const { return s.interacts && s.physics.isFullyInWater(); }
bool IsEnterToWaterTile::evaluate(GameSubject& s) const { return s.interacts && !s.wasInWater && s.inWater; }
bool IsGettingOutFromWaterTile::evaluate(GameSubject& s) const { return s.interacts && s.wasInWater && !s.inWater; }
bool IsTouchDamageTile::evaluate(GameSubject& s) const { return s.interacts && s.physics.touchesDamage(); }

// ---------------------------------------------------------------- Scenes (never true: the released game has no CutScene)

bool IsRequestedStep::evaluate(GameSubject& s) const {
    return s.stage && s.stage->cutScene &&
           s.stage->cutScene->isStepRequested(static_cast<CutSceneStepKind>(stepKind), s);
}
bool IsInRequestedPosH::evaluate(GameSubject& s) const { return s.stage && s.stage->isAtStepTarget(s); }
bool IsMyStep::evaluate(GameSubject& s) const {
    return s.stage && s.stage->cutScene && s.stage->cutScene->isStepOf(s);
}

// ---------------------------------------------------------------- Items

bool HasItem::evaluate(GameSubject& s) const {
    return Game::instance().conditions.itemCount(s.interaction->team, item) > 0;
}

}  // namespace script::conditions
