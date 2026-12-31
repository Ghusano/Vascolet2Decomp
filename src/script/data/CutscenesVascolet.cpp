// Vascolet in the other cutscenes.
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#include "script/data/Data.h"

namespace script::data {
using namespace script::build;

void addCutscenesVascolet(GameScripts& scripts) {
    const StateAdder state{scripts};

    state(L"GENERIC_VASCOLET_SCENE_STATE_RUNNING_TO_OBJECT", L"run")
        .enter(setVelX(200.0f))
        .once(isFlagEnabled(L"mustStop"), requestState(L"VascoletSceneStateStopRunning"));

    state(L"SKIP_SCENE_HANDLER_STATE", L"")
        .on(any(isPressed(L"accept"), isPressed(L"cancel")), setFlag(L"endScene", true));

    state(L"VASCOLET_SCENE_STATE_DOUBLE_JUMP_FROM_WATER", L"runJumpMid")
        .enter(jump(-300.0f))
        .once(isSnapToFloor(), requestState(L"VascoletSceneStateLookingWilly"));

    state(L"VASCOLET_SCENE_STATE_DOUBLE_JUMP_TO_PORTAL", L"runJumpMid")
        .enter(jump(-300.0f))
        .once(
            isStateTimeLargerThan(0.3f),
            throwCharacter(L"ExplosionForCutscenes2", L"Explosion", L"", 0, -20, 1, -1), setVisible(false))
        .once(isStateTimeLargerThan(0.35f), setFlag(L"endScene", true));

    state(L"VASCOLET_SCENE_STATE_DOUBLE_JUMP_TO_WATER", L"runJumpMid")
        .enter(setVelX(100.0f), jump(-300.0f))
        .once(isStateTimeLargerThan(1.1f), requestState(L"VascoletSceneStateSwimming"));

    state(L"VASCOLET_SCENE_STATE_ENTERING_FLYING_WILLY", L"flyingWithWilly")
        .friction(100.0f).bounce(0.0f, -0.25f)
        .once(
            always(), setVisible(false), setGravity(0.0f),
            showQuickInfo(L"cs4-msg001", 2.6f, L"", true, L"cartelDialogos"))
        .once(isStateTimeLargerThan(3.0f), setVisible(true), setGravity(960.0f), setVelX(200.0f), setVelY(100.0f))
        .once(
            isStateTimeLargerThan(6.0f),
            showQuickInfo(L"cs4-msg002", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(9.0f),
            showQuickInfo(L"cs4-msg003", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(12.0f), requestState(L"VascoletSceneStateJumpingFromWilly"),
            throwAsEffect(L"Effect", L"powerUp", 0, 0, 1),
            throwCharacter(L"WillyForCutscenes04", L"Willy", L"", 0, 0, 1, -1));

    state(L"VASCOLET_SCENE_STATE_ENTERING_SWIMMING", L"swimming")
        .enter(setGravity(0.0f), setVelX(30.0f), setVelY(-50.0f))
        .once(always(), showQuickInfo(L"cs3-msg001", 2.6f, L"", true, L"cartelDialogos"))
        .once(no(isUnderWaterTiles()), requestState(L"VascoletSceneStateJumpFromWater"));

    state(L"VASCOLET_SCENE_STATE_GIVE_VASCOLET_TO_WILLY", L"standAttack")
        .once(
            isStateTimeLargerThan(0.15f),
            throwCharacter(L"ItemVascoletForCutscenes", L"ItemVascolet", L"", 0, -60, 1, -1))
        .once(isAnimEnd(), requestState(L"VascoletSceneStateLookingWilly3"));

    state(L"VASCOLET_SCENE_STATE_JUMPING_FROM_SKATE", L"runJumpMidBackpack")
        .enter(setVelX(150.0f), jump(-400.0f))
        .once(isSnapToFloor(), requestState(L"VascoletSceneStateStop"));

    state(L"VASCOLET_SCENE_STATE_JUMPING_FROM_WILLY", L"runJumpMid")
        .enter(setGravity(900.0f), setVelX(100.0f), jump(-500.0f))
        .once(isSnapToFloor(), requestState(L"VascoletSceneStateLookingWilly04"));

    state(L"VASCOLET_SCENE_STATE_JUMPING_TO_WILLY", L"runJumpMid")
        .enter(jump(-300.0f), setVelX(100.0f))
        .once(
            isStateTimeLargerThan(0.5f), throwAsEffect(L"Effect", L"powerUp", 0, -60, 1),
            requestState(L"VascoletSceneStateVascoletRidesWilly"));

    state(L"VASCOLET_SCENE_STATE_JUMP_FROM_WATER", L"runJump")
        .enter(setGravity(900.0f), setVelX(100.0f), jump(-500.0f))
        .once(isStateTimeLargerThan(0.25f), requestState(L"VascoletSceneStateDoubleJumpFromWater"));

    state(L"VASCOLET_SCENE_STATE_JUMP_TO_PORTAL", L"runJump")
        .enter(jump(-500.0f))
        .once(isStateTimeLargerThan(0.4f), requestState(L"VascoletSceneStateDoubleJumpToPortal"));

    state(L"VASCOLET_SCENE_STATE_JUMP_TO_WATER", L"runJump")
        .enter(jump(-500.0f))
        .once(isStateTimeLargerThan(0.4f), requestState(L"VascoletSceneStateDoubleJumpToWater"));

    state(L"VASCOLET_SCENE_STATE_LOOKING_WILLY", L"stand")
        .enter(setVelX(0.0f))
        .once(always(), showQuickInfo(L"cs3-msg002", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(3.0f),
            showQuickInfo(L"cs3-msg003", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(6.0f),
            showQuickInfo(L"cs3-msg004", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(isStateTimeLargerThan(9.0f), requestState(L"VascoletSceneStateWalkingWilly"));

    state(L"VASCOLET_SCENE_STATE_LOOKING_WILLY_04", L"stand")
        .enter(setVelX(0.0f), setVelY(0.0f))
        .once(
            isStateTimeLargerThan(0.5f),
            showQuickInfo(L"cs4-msg004", 2.6f, L"dialogBannerAle", false, L"dialogBanner"), turnFacing(0))
        .once(
            isStateTimeLargerThan(3.5f),
            showQuickInfo(L"cs4-msg005", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(6.5f),
            showQuickInfo(L"cs4-msg006", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(9.5f),
            showQuickInfo(L"cs4-msg007", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(12.5f),
            showQuickInfo(L"cs4-msg008", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(isStateTimeLargerThan(15.0f), turnFacing(1), requestState(L"VascoletSceneStateRunningToMountain"));

    state(L"VASCOLET_SCENE_STATE_LOOKING_WILLY_2", L"stand")
        .enter(setVelX(0.0f))
        .once(always(), showQuickInfo(L"cs3-msg005", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(3.0f),
            showQuickInfo(L"cs3-msg006", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(6.0f),
            showQuickInfo(L"cs3-msg007", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(9.0f),
            showQuickInfo(L"cs3-msg008", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(12.0f),
            showQuickInfo(L"cs3-msg009", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(15.0f),
            showQuickInfo(L"cs3-msg010", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(18.0f),
            showQuickInfo(L"cs3-msg011", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(isStateTimeLargerThan(20.0f), requestState(L"VascoletSceneStateGiveVascoletToWilly"));

    state(L"VASCOLET_SCENE_STATE_LOOKING_WILLY_3", L"stand")
        .once(
            isStateTimeLargerThan(0.3f),
            showQuickInfo(L"cs3-msg012", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(3.0f),
            showQuickInfo(L"cs3-msg013", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(6.0f),
            showQuickInfo(L"cs3-msg014", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(9.0f),
            showQuickInfo(L"cs3-msg015", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(isStateTimeLargerThan(12.0f), requestState(L"VascoletSceneStateWalkingWilly2"));

    state(L"VASCOLET_SCENE_STATE_RUNNING", L"run")
        .enter(setVelX(200.0f), setVelX(200.0f))
        .once(isFlagEnabled(L"mustStop"), requestState(L"VascoletSceneStateStopRunning"))
        .once(isNearToObject(100.0f, L"Snorkel", true, false), setFlag(L"mustStop", true));

    state(L"VASCOLET_SCENE_STATE_RUNNING2", L"run")
        .enter(setVelX(140.0f))
        .once(isStateTimeLargerThan(0.25f), requestState(L"VascoletSceneStateJumpToWater"));

    state(L"VASCOLET_SCENE_STATE_RUNNING_TO_MOUNTAIN", L"run")
        .enter(setVelX(200.0f))
        .once(isStateTimeLargerThan(3.0f), setFlag(L"endScene", true));

    state(L"VASCOLET_SCENE_STATE_RUN_TO_PORTAL", L"run")
        .enter(setVelX(140.0f))
        .once(isStateTimeLargerThan(1.0f), requestState(L"VascoletSceneStateJumpToPortal"));

    state(L"VASCOLET_SCENE_STATE_SKATING", L"skate")
        .friction(20.0f).bounce(0.0f, -0.25f)
        .enter(setGravity(960.0f), setVelX(230.0f))
        .once(always(), showQuickInfo(L"cs1-msg004", 2.6f, L"dialogBannerFriend01", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(0.8f), requestState(L"VascoletSceneStateJumpingFromSkate"),
            throwCharacter(L"PatinetaForCutscenes", L"Patineta", L"", 0, 0, 1, -1));

    state(L"VASCOLET_SCENE_STATE_STAND", L"stand")
        .once(always(), showQuickInfo(L"cs2-msg001", 2.6f, L"", true, L"cartelDialogos"))
        .once(isStateTimeLargerThan(3.0f), throwCharacter(L"WillyForCutscenes02", L"Willy", L"", 0, -170, 1, -1))
        .once(isStateTimeLargerThan(7.5f), requestState(L"VascoletSceneStateRunning"));

    state(L"VASCOLET_SCENE_STATE_STOP", L"touchGroundBackpack")
        .enter(setVelX(0.0f))
        .once(always(), showQuickInfo(L"cs1-msg005", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(3.0f),
            showQuickInfo(L"cs1-msg006", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(6.0f),
            showQuickInfo(L"cs1-msg007", 2.6f, L"dialogBannerFriend03", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(9.0f),
            showQuickInfo(L"cs1-msg008", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(isStateTimeLargerThan(12.0f), changeMusic(L"cs_1thunder"))
        .once(
            isStateTimeLargerThan(15.0f),
            showQuickInfo(L"cs1-msg009", 2.6f, L"dialogBannerFriend01", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(18.0f), throwCharacter(L"MalmarkForCutscenes", L"Malmark", L"", 180, -100, 1, -1),
            changeMusic(L"cs_1B"))
        .once(
            isStateTimeLargerThan(27.0f), requestState(L"VascoletSceneStateFallBackwards01"),
            throwCharacter(L"ExplosionForCutscenes1", L"Explosion", L"", 20, -20, 1, -1),
            throwCharacter(L"BookForCutscenes01", L"Book", L"", -10, -30, 1, -1));

    state(L"VASCOLET_SCENE_STATE_STOP_RUNNING", L"runBreak")
        .friction(300.0f)
        .once(always(), showQuickInfo(L"cs2-msg002", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(3.0f),
            showQuickInfo(L"cs2-msg004", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(isStateTimeLargerThan(6.0f), requestState(L"VascoletSceneStateRunning2"));

    state(L"VASCOLET_SCENE_STATE_SWIMMING", L"swimming")
        .enter(setVelX(10.0f), setVelY(20.0f), setGravity(0.0f))
        .once(always(), showQuickInfo(L"cs2-msg003", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(isStateTimeLargerThan(4.0f), setFlag(L"endScene", true));

    state(L"VASCOLET_SCENE_STATE_VASCOLET_RIDES_WILLY", L"flyingWithWilly")
        .enter(setGravity(500.0f))
        .once(isStateTimeLargerThan(0.4f), setVelX(200.0f), jump(-400.0f))
        .once(isStateTimeLargerThan(0.8f), jump(-400.0f))
        .once(isStateTimeLargerThan(1.2f), jump(-400.0f))
        .once(isStateTimeLargerThan(1.2f), jump(-400.0f), setVisible(false))
        .once(isStateTimeLargerThan(3.0f), setFlag(L"endScene", true));

    state(L"VASCOLET_SCENE_STATE_WALKING_WILLY", L"walk")
        .enter(setVelX(100.0f))
        .once(isStateTimeLargerThan(1.0f), requestState(L"VascoletSceneStateLookingWilly2"));

    state(L"VASCOLET_SCENE_STATE_WALKING_WILLY_2", L"walk")
        .enter(setVelX(150.0f))
        .once(isStateTimeLargerThan(0.3f), requestState(L"VascoletSceneStateJumpingToWilly"));
}

}  // namespace script::data
