// Cutscene actors: cutscene 5.
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#include "script/data/Data.h"

namespace script::data {
using namespace script::build;

void addCutscenes05(GameScripts& scripts) {
    const StateAdder state{scripts};

    state(L"MALMARK_SCENE_STATE_APPEAR_05", L"normal")
        .enter(turnFacing(0), setVelX(-200.0f), setVelY(-60.0f), setGravity(0.0f))
        .once(
            always(), throwCharacter(L"ExplosionForCutscenes2", L"Explosion", L"", 0, -60, 1, -1),
            changeMusic(L"cs_5B"))
        .once(isStateTimeLargerThan(0.2f), requestState(L"MalmarkSceneStateStop05"));

    state(L"MALMARK_SCENE_STATE_DISAPPEAR_05", L"normal")
        .friction(400.0f)
        .once(always(), throwCharacter(L"ExplosionForCutscenes2", L"Explosion", L"", 0, -60, 1, -1), die());

    state(L"MALMARK_SCENE_STATE_STOP_05", L"normal")
        .friction(400.0f)
        .enter(setVelY(0.0f))
        .once(
            isStateTimeLargerThan(1.0f),
            showQuickInfo(L"cs5-msg005", 2.6f, L"dialogBannerMalmark", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(4.0f),
            showQuickInfo(L"cs5-msg006", 2.6f, L"dialogBannerMalmark", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(7.0f),
            showQuickInfo(L"cs5-msg007", 2.6f, L"dialogBannerMalmark", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(10.0f),
            showQuickInfo(L"cs5-msg008", 2.6f, L"dialogBannerMalmark", false, L"dialogBanner"))
        .once(isStateTimeLargerThan(13.0f), requestState(L"MalmarkSceneStateDisappear05"));

    state(L"VASCOLET_SCENE_STATE_ENTERING_CASTLE_05", L"run")
        .enter(setVelX(300.0f))
        .once(isStateTimeLargerThan(2.0f), setFlag(L"endScene", true));

    state(L"VASCOLET_SCENE_STATE_FALL_BACKWARDS_05", L"damage")
        .enter(jump(-240.0f), setVelX(-240.0f))
        .once(isStateTimeLargerThan(0.6f), requestState(L"VascoletSceneStateStopFalling05"));

    state(L"VASCOLET_SCENE_STATE_RAISE_05", L"damageRaise")
        .enter(setVelX(0.0f), setVelY(0.0f))
        .once(isAnimEnd(), requestState(L"VascoletSceneStateStand05"));

    state(L"VASCOLET_SCENE_STATE_RUNNING_05", L"run")
        .once(always(), showQuickInfo(L"cs5-msg001", 2.6f, L"", true, L"cartelDialogos"))
        .once(isStateTimeLargerThan(2.5f), setVelX(200.0f))
        .once(isStateTimeLargerThan(4.0f), requestState(L"VascoletSceneStateStopRunning05"));

    state(L"VASCOLET_SCENE_STATE_STAND_05", L"stand")
        .once(isStateTimeLargerThan(1.0f), requestState(L"VascoletSceneStateEnteringCastle05"));

    state(L"VASCOLET_SCENE_STATE_STOP_FALLING_05", L"damageFall")
        .enter(setVelX(0.0f), setVelY(0.0f))
        .once(isStateTimeLargerThan(13.0f), requestState(L"VascoletSceneStateRaise05"));

    state(L"VASCOLET_SCENE_STATE_STOP_RUNNING_05", L"runBreak")
        .friction(300.0f)
        .once(isAnimEnd(), requestState(L"VascoletSceneStateWait05"));

    state(L"VASCOLET_SCENE_STATE_WAIT_05", L"stand")
        .friction(300.0f)
        .once(always(), showQuickInfo(L"cs5-msg002", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(3.0f),
            showQuickInfo(L"cs5-msg003", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(6.0f),
            showQuickInfo(L"cs5-msg004", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(9.0f), throwCharacter(L"MalmarkForCutscenes05", L"Malmark", L"", 30, -30, 1, -1),
            requestState(L"VascoletSceneStateFallBackwards05"));
}

}  // namespace script::data
