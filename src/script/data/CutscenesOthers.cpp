// Everybody else in the other cutscenes.
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#include "script/data/Data.h"

namespace script::data {
using namespace script::build;

void addCutscenesOthers(GameScripts& scripts) {
    const StateAdder state{scripts};

    state(L"AMIGO01_SCENE_STATE_MALMARK", L"Amigo1_malmark")
        .passesThroughTiles()
        .enter(shake(0.15f, 1))
        .once(always(), traceCurrentStateName());

    state(L"AMIGO01_SCENE_STATE_STAND", L"Amigo1_stand")
        .passesThroughTiles()
        .enter(turnFacing(0))
        .once(isStateTimeLargerThan(32.0f), requestState(L"Amigo01SceneStateMalmark"))
        .once(isStateTimeLargerThan(8.0f), setAnim(L"Amigo1_llegaAle"))
        .once(isStateTimeLargerThan(12.0f), setAnim(L"Amigo1_frenaAle"));

    state(L"AMIGO02_SCENE_STATE_MALMARK", L"Amigo2_malmark")
        .passesThroughTiles()
        .enter(shake(0.15f, 1))
        .once(always(), traceCurrentStateName());

    state(L"AMIGO02_SCENE_STATE_STAND", L"Amigo2_stand")
        .passesThroughTiles()
        .enter(turnFacing(0))
        .once(isStateTimeLargerThan(32.0f), requestState(L"Amigo02SceneStateMalmark"))
        .once(isStateTimeLargerThan(8.0f), setAnim(L"Amigo2_llegaAle"))
        .once(isStateTimeLargerThan(12.0f), setAnim(L"Amigo2_frenaAle"));

    state(L"AMIGO03_SCENE_STATE_MALMARK", L"Amigo3_malmark")
        .passesThroughTiles()
        .enter(shake(0.15f, 1))
        .once(always(), traceCurrentStateName());

    state(L"AMIGO03_SCENE_STATE_STAND", L"Amigo3_stand")
        .passesThroughTiles()
        .enter(turnFacing(0))
        .once(isStateTimeLargerThan(32.0f), requestState(L"Amigo03SceneStateMalmark"))
        .once(isStateTimeLargerThan(8.0f), setAnim(L"Amigo3_llegaAle"))
        .once(isStateTimeLargerThan(12.0f), setAnim(L"Amigo3_frenaAle"));

    state(L"BOOK_SCENE_STATE_APPEAR", L"stand")
        .passesThroughTiles()
        .enter(setVelX(200.0f))
        .once(isStateTimeLargerThan(0.5f), requestState(L"BookSceneStateFalling"));

    state(L"BOOK_SCENE_STATE_FALLING", L"stand")
        .friction(230.0f).bounce(0.0f, -0.25f)
        .enter(setVelX(200.0f), setGravity(960.0f));

    state(L"EXPLOSION_SCENE_STATE_APPEAR1", L"explosion1")
        .passesThroughTiles()
        .once(isAnimEnd(), die());

    state(L"EXPLOSION_SCENE_STATE_APPEAR2", L"explosion2")
        .passesThroughTiles()
        .once(isAnimEnd(), die());

    state(L"ITEM_VASCOLET_SCENE_STATE_NORMAL", L"normal")
        .friction(80.0f).bounce(0.0f, -0.25f)
        .enter(jump(-240.0f), setVelX(90.0f), setGravity(960.0f))
        .once(isStateTimeLargerThan(1.0f), throwAsEffect(L"Effect", L"powerUp", 0, 0, 1), die());

    state(L"MALMARK_SCENE_STATE_APPEAR", L"normal")
        .enter(setVisible(false))
        .once(
            isStateTimeLargerThan(0.9f),
            throwCharacter(L"ExplosionForCutscenes2", L"Explosion", L"", 0, -40, 1, -1),
            throwCharacter(L"PortalForCutscenes", L"Portal", L"", 10, -40, 1, -1))
        .once(isStateTimeLargerThan(1.2f), requestState(L"MalmarkSceneStateVisible"));

    state(L"MALMARK_SCENE_STATE_ATTACK", L"attack")
        .once(isAnimEnd(), requestState(L"MalmarkSceneStateBeforeGetBook"));

    state(L"MALMARK_SCENE_STATE_BEFORE_GET_BOOK", L"normal")
        .once(
            isStateTimeLargerThan(1.0f),
            showQuickInfo(L"cs1-msg014", 2.6f, L"dialogBannerMalmark", false, L"dialogBanner"))
        .once(isStateTimeLargerThan(3.0f), requestState(L"MalmarkSceneStateGetBook"));

    state(L"MALMARK_SCENE_STATE_DISAPPEAR", L"normal")
        .once(always(), showQuickInfo(L"cs1-msg015", 2.6f, L"dialogBannerMalmark", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(3.0f),
            throwCharacter(L"ExplosionForCutscenes2", L"Explosion", L"", 0, -40, 1, -1), die());

    state(L"MALMARK_SCENE_STATE_GET_BOOK", L"attack")
        .once(isAnimEnd(), requestState(L"MalmarkSceneStateDisappear"));

    state(L"MALMARK_SCENE_STATE_VISIBLE", L"normal")
        .once(always(), turnFacing(0), setVisible(true))
        .once(
            isStateTimeLargerThan(1.0f),
            showQuickInfo(L"cs1-msg012", 2.6f, L"dialogBannerMalmark", false, L"dialogBanner"))
        .once(
            isStateTimeLargerThan(4.0f),
            showQuickInfo(L"cs1-msg013", 2.6f, L"dialogBannerMalmark", false, L"dialogBanner"))
        .once(isStateTimeLargerThan(7.0f), requestState(L"MalmarkSceneStateAttack"));

    state(L"MICRO_SCENE_STATE_APPEAR", L"stand")
        .passesThroughTiles()
        .enter(setVelX(250.0f))
        .once(isStateTimeLargerThan(3.0f), die());

    state(L"PATINETA_SCENE_STATE_STAND", L"stand")
        .once(always(), traceCurrentStateName());

    state(L"PORTAL_SCENE_STATE_NORMAL", L"stand")
        .enter(turnFacing(0))
        .once(isStateTimeLargerThan(19.8f), setVisible(false), die());

    state(L"SNORKEL_SCENE_STATE_APPEAR", L"stale")
        .passesThroughTiles()
        .enter(setVelX(200.0f))
        .once(isStateTimeLargerThan(1.0f), requestState(L"SnorkelSceneStateFalling"));

    state(L"SNORKEL_SCENE_STATE_FALLING", L"stale")
        .friction(200.0f).bounce(0.0f, -0.25f)
        .enter(setVelX(200.0f), setGravity(960.0f))
        .once(isStateTimeLargerThan(1.2f), setVelX(0.0f), setVelY(0.0f), setGravity(0.0f))
        .once(isStateTimeLargerThan(10.6f), throwAsEffect(L"Effect", L"powerUp", 0, 0, 1), die());

    state(L"WILLY_SCENE_STATE_AWAKE", L"awake")
        .once(isStateTimeLargerThan(21.0f), requestState(L"WillySceneStateFlying03"));

    state(L"WILLY_SCENE_STATE_FLYING", L"flying")
        .enter(setVelX(200.0f))
        .once(always(), throwCharacter(L"SnorkelForCutscenes", L"Snorkel", L"", 0, 20, 1, -1));

    state(L"WILLY_SCENE_STATE_FLYING_03", L"flying")
        .friction(200.0f).bounce(0.0f, -0.25f)
        .enter(playSound(L"cs_3B"), turnFacing(0), setVelX(-150.0f), jump(-200.0f), setGravity(960.0f))
        .once(isStateTimeLargerThan(12.0f), setVisible(false));

    state(L"WILLY_SCENE_STATE_FLYING_04", L"flying")
        .enter(setVelX(0.0f), setVelY(0.0f), setGravity(0.0f))
        .once(isStateTimeLargerThan(15.5f), requestState(L"WillySceneStateTakeOff"));

    state(L"WILLY_SCENE_STATE_SLEEPING", L"sleeping")
        .enter(setVelX(0.0f))
        .once(isStateTimeLargerThan(14.0f), requestState(L"WillySceneStateAwake"));

    state(L"WILLY_SCENE_STATE_TAKE_OFF", L"flying")
        .enter(turnFacing(0), setVelX(300.0f), setVelY(-500.0f), setGravity(0.0f))
        .once(isStateTimeLargerThan(2.0f), die());
}

}  // namespace script::data
