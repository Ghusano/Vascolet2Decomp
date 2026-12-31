// Cutscene actors: the last cutscene.
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#include "script/data/Data.h"

namespace script::data {
using namespace script::build;

void addCutscenes06(GameScripts& scripts) {
    const StateAdder state{scripts};

    state(L"AMIGO01_SCENE_STATE_STAND_06", L"Amigo1_stand")
        .passesThroughTiles()
        .enter(turnFacing(0))
        .once(always(), traceCurrentStateName())
        .once(isStateTimeLargerThan(22.5f), requestState(L"Amigo01SceneStateWilly06"));

    state(L"AMIGO01_SCENE_STATE_WILLY_06", L"Amigo1_malmark")
        .passesThroughTiles()
        .enter(shake(0.15f, 1))
        .once(always(), traceCurrentStateName());

    state(L"AMIGO02_SCENE_STATE_STAND_06", L"Amigo2_stand")
        .passesThroughTiles()
        .enter(turnFacing(0))
        .once(always(), traceCurrentStateName())
        .once(isStateTimeLargerThan(22.5f), requestState(L"Amigo02SceneStateWilly06"));

    state(L"AMIGO02_SCENE_STATE_WILLY_06", L"Amigo2_malmark")
        .passesThroughTiles()
        .enter(shake(0.15f, 1))
        .once(always(), traceCurrentStateName());

    state(L"AMIGO03_SCENE_STATE_STAND_06", L"Amigo3_stand")
        .passesThroughTiles()
        .enter(turnFacing(0))
        .once(always(), traceCurrentStateName())
        .once(isStateTimeLargerThan(22.5f), requestState(L"Amigo03SceneStateWilly06"));

    state(L"AMIGO03_SCENE_STATE_WILLY_06", L"Amigo3_malmark")
        .passesThroughTiles()
        .enter(shake(0.15f, 1))
        .once(always(), traceCurrentStateName());

    state(L"PORTAL_SCENE_STATE_NORMAL_06", L"stand")
        .enter(turnFacing(-1))
        .once(isStateTimeLargerThan(43.5f), setVisible(false), die());

    state(L"VASCOLET_SCENE_STATE_FALL_06", L"damageFall")
        .enter(setVelX(0.0f), setVelY(0.0f), setGravity(0.0f))
        .once(
            isStateTimeLargerThan(0.5f),
            showQuickInfo(L"cs6-msg002", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(3.5f),
            showQuickInfo(L"cs6-msg003", 2.6f, L"dialogBannerFriend03", false, L"dialogBanner"))
        .once(isStateTimeLargerThan(5.0f), requestState(L"VascoletSceneStateRaise06"));

    state(L"VASCOLET_SCENE_STATE_JUMP_FROM_PORTAL_06", L"runJumpMid")
        .enter(setVisible(true), turnFacing(0), jump(-300.0f), setVelX(160.0f), setGravity(900.0f))
        .once(
            always(), throwCharacter(L"ExplosionForCutscenes2", L"Explosion", L"", 0, -20, 1, -1),
            throwCharacter(L"PortalForCutscenes06", L"Portal", L"", 10, -20, 1, -1))
        .once(isSnapToFloor(), requestState(L"VascoletSceneStateFall06"));

    state(L"VASCOLET_SCENE_STATE_RAISE_06", L"damageRaise")
        .enter(setVelX(0.0f), setVelY(0.0f))
        .once(isAnimEnd(), requestState(L"VascoletSceneStateStand06"));

    state(L"VASCOLET_SCENE_STATE_STALE_06", L"stand")
        .enter(setVelX(0.0f), setVelY(0.0f), setGravity(0.0f), setVisible(false))
        .once(
            always(), throwCharacter(L"PatinetaForCutscenes", L"Patineta", L"", -300, 200, 1, -1),
            showQuickInfo(L"cs6-msg001", 2.6f, L"", true, L"cartelDialogos"))
        .once(isStateTimeLargerThan(3.0f), requestState(L"VascoletSceneStateJumpFromPortal06"));

    state(L"VASCOLET_SCENE_STATE_STAND_06", L"stand")
        .once(
            isStateTimeLargerThan(1.0f),
            showQuickInfo(L"cs6-msg004", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(4.0f),
            showQuickInfo(L"cs6-msg005", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(7.0f),
            showQuickInfo(L"cs6-msg006", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(10.0f),
            showQuickInfo(L"cs6-msg007", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(13.0f), throwCharacter(L"WillyForCutscenes06", L"Willy", L"", 150, -150, 1, -1),
            throwCharacter(L"ExplosionForCutscenes2", L"Explosion", L"", 150, -150, 1, -1), changeMusic(L"cs_6B"))
        .once(
            isStateTimeLargerThan(13.1f),
            showQuickInfo(L"cs6-msg008", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(isStateTimeLargerThan(3.5f), turnFacing(1))
        .once(isStateTimeLargerThan(16.0f), turnFacing(0))
        .once(isStateTimeLargerThan(17.0f), turnFacing(1))
        .once(isStateTimeLargerThan(37.0f), turnFacing(0))
        .once(isStateTimeLargerThan(38.5f), setFlag(L"endScene", true));

    state(L"WILLY_SCENE_STATE_FLYING_06", L"flying")
        .friction(200.0f)
        .enter(setVelX(-150.0f), setGravity(0.0f))
        .once(always(), turnFacing(0), throwCharacter(L"BookForCutscenes06", L"Book", L"", 0, 50, 1, -1))
        .once(
            isStateTimeLargerThan(3.0f),
            showQuickInfo(L"cs6-msg009", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(6.0f),
            showQuickInfo(L"cs6-msg010", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(9.0f),
            showQuickInfo(L"cs6-msg011", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(12.0f),
            showQuickInfo(L"cs6-msg012", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(15.0f),
            showQuickInfo(L"cs6-msg013", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(18.0f),
            showQuickInfo(L"cs6-msg014", 2.6f, L"dialogBannerAle", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(21.0f),
            showQuickInfo(L"cs6-msg015", 2.6f, L"dialogBannerWilly", false, L"dialogBanner"))
        .once(isStateTimeLargerThan(24.0f), turnFacing(1), setVelX(200.0f))
        .once(
            isStateTimeLargerThan(24.3f), throwCharacter(L"ExplosionForCutscenes2", L"Explosion", L"", 0, 0, 1, -1),
            setVisible(false));
}

}  // namespace script::data
