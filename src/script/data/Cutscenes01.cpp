// Cutscene actors: the first cutscene.
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#include "script/data/Data.h"

namespace script::data {
using namespace script::build;

void addCutscenes01(GameScripts& scripts) {
    const StateAdder state{scripts};

    state(L"BOOK_SCENE_STATE_APPEAR_01", L"stand")
        .friction(80.0f).bounce(0.0f, -0.25f)
        .enter(jump(-240.0f), setVelX(70.0f), setGravity(960.0f))
        .once(isStateTimeLargerThan(3.5f), requestState(L"BookSceneStateGoToMalmark01"));

    state(L"BOOK_SCENE_STATE_GO_TO_MALMARK_01", L"stand")
        .passesThroughTiles()
        .enter(setGravity(0.0f), setVelX(200.0f), jump(-400.0f))
        .once(isStateTimeLargerThan(0.4f), throwAsEffect(L"Effect", L"powerUp", 0, 0, 1), die());

    state(L"PORTAL_SCENE_STATE_NORMAL_LEVEL_1", L"stand")
        .enter(turnFacing(1))
        .once(always(), traceCurrentStateName());

    state(L"VASCOLET_SCENE_STATE_FALL_BACKWARDS_01", L"damage")
        .friction(20.0f).bounce(0.0f, -0.25f)
        .enter(jump(-240.0f), setVelX(-110.0f))
        .once(isStateTimeLargerThan(0.6f), requestState(L"VascoletSceneStateStopFalling01"));

    state(L"VASCOLET_SCENE_STATE_INITIAL_STATE_01", L"skate")
        .enter(setGravity(0.0f))
        .once(always(), showQuickInfo(L"cs1-msg001", 2.6f, L"", true, L"cartelDialogos"))
        .once(
            isStateTimeLargerThan(3.0f),
            showQuickInfo(L"cs1-msg002", 2.6f, L"dialogBannerFriend03", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(6.0f),
            showQuickInfo(L"cs1-msg003", 2.6f, L"dialogBannerFriend02", false, L"dialogBanner"))
        .once(isStateTimeLargerThan(9.0f), throwCharacter(L"MicroForCutscenes", L"Micro", L"", 0, 150, 1, -1))
        .once(isStateTimeLargerThan(11.0f), requestState(L"VascoletSceneStateSkating"));

    state(L"VASCOLET_SCENE_STATE_RAISE_01", L"damageRaise")
        .enter(setVelX(0.0f), setVelY(0.0f))
        .once(
            isAnimEnd(), requestState(L"VascoletSceneStateStand01"),
            showQuickInfo(L"cs1-msg010", 2.6f, L"dialogBannerFriend01", false, L"dialogBanner"));

    state(L"VASCOLET_SCENE_STATE_STAND_01", L"stand")
        .once(
            isStateTimeLargerThan(2.0f),
            showQuickInfo(L"cs1-msg011", 2.6f, L"dialogBannerAle", false, L"dialogBanner"),
            requestState(L"VascoletSceneStateRunToPortal"));

    state(L"VASCOLET_SCENE_STATE_STOP_FALLING_01", L"damageFall")
        .enter(setVelX(0.0f), setVelY(0.0f))
        .once(isStateTimeLargerThan(7.0f), requestState(L"VascoletSceneStateRaise01"));
}

}  // namespace script::data
