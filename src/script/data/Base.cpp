// General states, shared by many characters or left over from tests.
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#include "script/data/Data.h"

namespace script::data {
using namespace script::build;

void addBase(GameScripts& scripts) {
    const StateAdder state{scripts};

    state(L"ACTING", L"")
        .group(L"acting")
        .enter(setFlag(L"acting", true), traceCurrentStateName())
        .on(isRequestedStep(0), acceptStep(), setVelX(0.0f))
        .on(isMyStep(), moveToRequestedPos(100.0f, true, false))
        .on(isInRequestedPosH(), notifyEndStep())
        .on(isRequestedStep(1), acceptStep(), turnFacing(1), notifyEndStep());

    state(L"BASE_NULL_STATE", L"")
        .group(L"super").passesThroughTiles().ignoresInteractions()
        .enter(setVisible(false))
        .on(always(), setSpeedScale(0.0f), setGravity(0.0f), setVel(0.0f, 0.0f));

    state(L"BASE_SITUABLE_STATIC_STATE", L"")
        .group(L"base")
        .once(hasStartingCommand(L"left"), turnFacing(0))
        .once(hasStartingCommand(L"back"), faceToObject(L"player", false))
        .once(hasStartingCommand(L"forward"), faceToObject(L"player", true));

    state(L"BASE_SUPPORTED", L"")
        .group(L"base")
        .on(no(isSnapToFloor()), requestStateWithActions(L"fallOff", setFlag(L"canDoubleJump", true)));

    state(L"CONTROL_1", L"")
        .group(L"common")
        .on(all(no(isFlagEnabled(L"acting")), isDownDir(Direction::Backward)), turnFacing(0))
        .on(all(no(isFlagEnabled(L"acting")), isDownDir(Direction::Forward)), addForce(500.0f, 0.0f))
        .on(
            all(no(isFlagEnabled(L"acting")), isPressed(L"button:Z"), no(isDown(L"down"))), requestState(L"jump"),
            jump(-400.0f))
        .on(
            all(no(isFlagEnabled(L"acting")), isPressed(L"button:Z"), isDown(L"down"), canDescend()),
            requestState(L"jump"), descend(100.0f));

    state(L"ENEMY_DEAD", L"dead")
        .group(L"action").passesThroughTiles().ignoresInteractions()
        .enter(setVelX(-60.0f), jump(-120.0f), setGravity(560.0f))
        .once(no(isInActiveArea()), die());

    state(L"JUMP", L"standJump")
        .group(L"common")
        .enter(traceCurrentStateName())
        .on(isBounceAgainstFloor(), requestState(L"stand"))
        .once(isVelYLargerThan(-10.0f), setAnim(L"standJumpMid"));

    state(L"NOT_DEFINED", L"");

    state(L"STAND", L"walk")
        .group(L"common").friction(300.0f)
        .enter(setFlag(L"acting", false), traceCurrentStateName())
        .on(all(no(isSnapToFloor())), requestState(L"jump"));

    state(L"STATE_VOID", L"Walk")
        .group(L"base");

    state(L"STATIC_BASE_WATER_AFFECT", L"")
        .group(L"base")
        .on(isEnterToWaterTile(), setSpeedScale(0.5f))
        .on(isGettingOutFromWaterTile(), setSpeedScale(1.0f));

    state(L"WALK", L"Walk")
        .group(L"common");
}

}  // namespace script::data
