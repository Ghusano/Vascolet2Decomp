// The bosses and their weapons.
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#include "script/data/Data.h"

namespace script::data {
using namespace script::build;

void addBosses(GameScripts& scripts) {
    const StateAdder state{scripts};

    state(L"AXE_APPEAR", L"appear")
        .group(L"base").ignoresInteractions()
        .enter(
            setVisible(true), setVelX(0.0f), setVelY(0.0f),
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(0), setInteractionDirection(InteractionDirection::Any))
        .on(isAnimEnd(), requestState(L"normal"));

    state(L"AXE_DAMAGE", L"dead")
        .group(L"action").passesThroughTiles().ignoresInteractions()
        .enter(setVisible(false), setVel(0.0f, 0.0f), shake(1.0f, 1))
        .once(isStateTimeLargerThan(0.1f), shake(0.0f, 1), requestState(L"dead"));

    state(L"AXE_DISAPPEAR", L"disappear")
        .group(L"base").ignoresInteractions()
        .once(isAnimEnd(), requestState(L"dead"));

    state(L"AXE_NORMAL", L"normal")
        .group(L"base").bounce(-0.6f, -0.95f)
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(0), setInteractionDirection(InteractionDirection::Any))
        .once(isStateTimeLargerThan(0.5f), setGravity(960.0f), seekObject(L"player", 100.0f, 0.0f, false, 0, 0))
        .on(isStateTimeLargerThan(7.0f), requestState(L"disappear"));

    state(L"AXE_STALE", L"normal")
        .group(L"base").passesThroughTiles().ignoresInteractions()
        .enter(
            setVisible(false), setVelX(0.0f), setVelY(0.0f),
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(0), setInteractionDirection(InteractionDirection::Any))
        .once(isNearToObject(250.0f, L"player", true, true), requestState(L"appear"));

    state(L"BODY_STAND", L"Stand")
        .group(L"base").passesThroughTiles().ignoresInteractions()
        .once(always(), traceCurrentStateName());

    state(L"DRAGON_FALL", L"dead")
        .group(L"base").passesThroughTiles().ignoresInteractions()
        .enter(setVelX(-60.0f), jump(-120.0f), setGravity(560.0f))
        .once(no(isInActiveArea()), die());

    state(L"DRAGON_NORMAL", L"flying")
        .group(L"base").maxSpeed(90.0f, 120.0f).bounce(-0.5f, -1.0f)
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionDirection(InteractionDirection::Any), setInteractionPriority(0),
            setActionsForLoseInteraction(
                L"simpleAttack", blink(0.2f, 1.0f / 30.0f, 0xff0000), applyDamage(1), playSound(L"v_explosion"),
                showBossBar(L"headDragon")),
            setTimer(L"attackTime", 2.0f))
        .on(always(), faceToObject(L"player", true), seekObject(L"player", 0.0f, 120.0f, true, 0, 0))
        .on(isTimerEnd(L"closeMouth", false), changeAnim(L"flying"))
        .on(
            isTimerEnd(L"attackTime", false), throwCharacter(L"Fireball", L"fire", L"", 52, -50, 1, -1),
            setTimer(L"attackTime", 2.0f), setTimer(L"closeMouth", 1.0f), changeAnim(L"flyingAttack"))
        .once(no(isLifeLargerThan(0)), requestState(L"fall"), setFlag(L"defeated", true));

    state(L"DRAGON_TRANSFORM", L"transformation")
        .group(L"base")
        .once(isStateTimeLargerThan(1.0f), requestState(L"normal"), showBossBar(L"headDragon"));

    state(L"DRAGON_WAIT", L"original")
        .group(L"base")
        .enter(addAlias(L"Boss"), addAlias(L"Dragon"))
        .once(always(), faceToObject(L"player", true))
        .once(
            all(isFlagEnabled(L"malmarkCreated"), no(instanceCountLargerThan(L"MalmarkEffect", 0))),
            requestState(L"transform"))
        .once(
            all(isInsideCameraBounds(), isNearToObject(192.0f, L"player", true, false)),
            throwCharacter(L"MalmarkPuttingObstacles", L"MalmarkEffect", L"", 300, -200, -1, -1),
            setFlag(L"malmarkCreated", true), changeMusic(L"boss"));

    state(L"FEETBALL_JUMP", L"jump")
        .group(L"action").maxSpeed(200.0f, 500.0f).bounce(1.0f, 0.0f)
        .enter(jump(-360.0f))
        .once(isSnapToFloor(), requestState(L"seek"), setVelX(0.0f));

    state(L"FEETBALL_SEEK", L"normal")
        .group(L"base").maxSpeed(400.0f, 500.0f).bounce(1.0f, 0.0f)
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(999), setInteractionDirection(InteractionDirection::Any))
        .on(always(), seekObject(L"player", 400.0f, 0.0f, true, 0, 0), faceToObject(L"player", true))
        .on(
            any(
                all(isBounceAgainstWall(), isVelXLargerThan(120.0f)),
                all(no(isSnapToFloor()), no(isVelYLargerThan(60.0f)), no(isUpToObject(L"player")))),
            requestState(L"jump"));

    state(L"FIREBALL2_APPEAR", L"appear")
        .group(L"base").ignoresInteractions()
        .enter(
            setVisible(true), setVelX(0.0f), setVelY(0.0f),
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(0), setInteractionDirection(InteractionDirection::Any))
        .on(isAnimEnd(), requestState(L"normal"));

    state(L"FIREBALL2_DAMAGE", L"dead")
        .group(L"action").passesThroughTiles().ignoresInteractions()
        .enter(setVisible(false), setVel(0.0f, 0.0f), shake(1.0f, 1))
        .once(isStateTimeLargerThan(0.1f), shake(0.0f, 1), requestState(L"dead"));

    state(L"FIREBALL2_DISAPPEAR", L"disappear")
        .group(L"base").ignoresInteractions()
        .once(isAnimEnd(), requestState(L"dead"));

    state(L"FIREBALL2_NORMAL", L"normal")
        .group(L"base").bounce(-0.6f, -0.6f)
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(0), setInteractionDirection(InteractionDirection::Any))
        .once(isStateTimeLargerThan(2.0f), setGravity(960.0f), seekObject(L"player", 100.0f, 0.0f, false, 0, 0))
        .on(isStateTimeLargerThan(7.0f), requestState(L"disappear"));

    state(L"FIREBALL2_STALE", L"normal")
        .group(L"base").passesThroughTiles().ignoresInteractions()
        .enter(
            setVisible(false), setVelX(0.0f), setVelY(0.0f),
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(0), setInteractionDirection(InteractionDirection::Any))
        .once(isStateTimeLargerThan(2.0f), requestState(L"appear"));

    state(L"GOLEM_HAND", L"fist")
        .group(L"base")
        .enter(
            setInteractionType(L"enemyAttack"), setInteractionPriority(2),
            setInteractionDirection(InteractionDirection::Any))
        .on(
            all(
                no(isSnapToFloor()), no(isTimerRunning(L"wait", false)), no(isTimerRunning(L"raise", false)),
                isFlagDisabled(L"down!")),
            setVelY(640.0f), setFlag(L"down!", true))
        .on(
            all(isSnapToFloor(), isFlagEnabled(L"down!")), setTimer(L"wait", 2.0f), setFlag(L"down!", false),
            throwCharacter(L"Rocks", L"", L"", 0, -384, 1, -1), throwCharacter(L"Rocks", L"", L"", 60, -476, 1, -1),
            throwCharacter(L"Rocks", L"", L"", -20, -508, 1, -1),
            throwCharacter(L"Rocks", L"", L"", 96, -500, 1, -1), shakeScreen(1.0f, 2), playSound(L"v_explosion"))
        .on(all(isSnapToFloor(), no(isTimerRunning(L"wait", false))), jump(-60.0f), setTimer(L"raise", 1.0f))
        .once(instanceCountLargerThan(L"GolemFail", 0), requestState(L"handDead"));

    state(L"GOLEM_HAND_DEAD", L"fist")
        .group(L"base").passesThroughTiles().ignoresInteractions()
        .enter(setGravity(900.0f), jump(120.0f));

    state(L"GOLEM_HEAD_DAMAGE", L"headDamage")
        .group(L"base").ignoresInteractions()
        .enter(playSound(L"enemy_hit"))
        .once(isAnimEnd(), requestState(L"headWait"))
        .once(always(), applyDamage(1), showBossBar(L"headGolem"))
        .once(
            no(isLifeLargerThan(0)), requestState(L"headDead"), setFlag(L"defeated", true), addAlias(L"GolemFail"),
            shakeScreen(2.0f, 2))
        .once(
            all(no(isLifeLargerThan(0)), instanceCountLargerThan(L"GolemWithKey", 0)),
            throwAsItem(L"SkullKey", L"", 0, 64, 0));

    state(L"GOLEM_HEAD_DEAD", L"headAttack")
        .group(L"base").passesThroughTiles().ignoresInteractions()
        .enter(setVelX(-60.0f), jump(-120.0f), setGravity(560.0f))
        .once(no(isInActiveArea()), die());

    state(L"GOLEM_HEAD_WAIT", L"headAttack")
        .group(L"base")
        .enter(
            setInteractionPriority(2), setInteractionDirection(InteractionDirection::Any),
            setActionsForLoseInteraction(L"stomp", requestState(L"headDamage")), addAlias(L"Golem"),
            setTimer(L"changeAnim", 1.0f))
        .once(isTimerEnd(L"changeAnim", false), setAnim(L"head"))
        .once(always(), showBossBar(L"headGolem"));

    state(L"GOLEM_TORSO", L"torso")
        .group(L"base").ignoresInteractions()
        .enter(setDepthRelative(-1.0f))
        .once(instanceCountLargerThan(L"GolemFail", 0), requestState(L"torsoDead"));

    state(L"GOLEM_TORSO_DEAD", L"torso")
        .group(L"base").passesThroughTiles().ignoresInteractions()
        .enter(setGravity(600.0f), setVel(-60.0f, -60.0f));

    state(L"GOLEM_TRANSFORM", L"original")
        .group(L"base").ignoresInteractions()
        .enter(remAlias(L"Boss"), remAlias(L"Golem"), setDepthRelative(-2.0f))
        .once(hasStartingCommand(L"withKey"), addAlias(L"GolemWithKey"))
        .once(
            always(), throwCharacter(L"Golem", L"Boss", L"headWait", 96, -200, 1, -1),
            throwCharacter(L"Golem", L"", L"torso", 20, -80, 1, -1),
            throwCharacter(L"Golem", L"", L"hand", 158, -80, 1, -1),
            throwAsEffect(L"Effect", L"miniExplosion", 96, -200, 1),
            throwAsEffect(L"Effect", L"miniExplosion", 20, -80, 1),
            throwAsEffect(L"Effect", L"miniExplosion", 158, -80, 1));

    state(L"GOLEM_WAIT", L"original")
        .group(L"base").ignoresInteractions()
        .enter(addAlias(L"Boss"), addAlias(L"Golem"), setDepthRelative(-1.0f))
        .once(always(), setSpecificFacing(false))
        .once(
            all(isFlagEnabled(L"malmarkCreated"), no(instanceCountLargerThan(L"MalmarkEffect", 0))),
            requestState(L"transform"))
        .once(
            all(isInsideCameraBounds(), isNearToObject(192.0f, L"player", true, false)),
            throwCharacter(L"MalmarkPuttingObstacles", L"MalmarkEffect", L"", 300, -200, -1, -1),
            setFlag(L"malmarkCreated", true), changeMusic(L"boss"));

    state(L"HEAD_ATTACK", L"Attack")
        .group(L"base").bounce(-0.6f, -0.99f)
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(0), setInteractionDirection(InteractionDirection::Any))
        .on(always(), faceToObject(L"player", true))
        .once(always(), setGravity(960.0f), seekObject(L"player", 100.0f, 0.0f, false, 0, 0));

    state(L"HEAD_STAND", L"Stand")
        .group(L"base").passesThroughTiles()
        .enter(
            setVelX(0.0f), setVelY(0.0f), setInteractionCommunication(InteractionCommunication::OtherTeams),
            setInteractionType(L"enemyAttack"), setInteractionPriority(0),
            setInteractionDirection(InteractionDirection::Any))
        .on(always(), faceToObject(L"player", true))
        .once(isNearToObject(150.0f, L"player", true, false), requestState(L"attack"));

    state(L"IGUANA_ANGRY", L"angry")
        .group(L"base").maxSpeed(240.0f, 240.0f).bounce(-1.0f, -1.0f)
        .on(always(), faceToObject(L"player", true), seekObject(L"player", 240.0f, 180.0f, true, 0, 0))
        .on(isSnapToFloor(), jump(-60.0f))
        .once(isStateTimeLargerThan(4.0f), requestState(L"normal"))
        .on(no(isUnderWaterTiles()), setGravity(900.0f))
        .on(isUnderWaterTiles(), setGravity(0.0f))
        .on(isAnimationFlagFirstEnabled(L"PlaySound"), playSound(L"boomerang_wall_hit"));

    state(L"IGUANA_DAMAGE", L"damage")
        .group(L"base")
        .enter(applyDamage(1), showBossBar(L"headTriton"))
        .once(always(), setVel(0.0f, 0.0f))
        .once(all(isStateTimeLargerThan(1.0f), isLifeLargerThan(0)), requestState(L"angry"))
        .once(no(isLifeLargerThan(0)), requestState(L"fall"), setFlag(L"defeated", true))
        .once(
            all(isFlagEnabled(L"defeated"), hasStartingCommand(L"withKey")),
            throwAsItem(L"SkullKey", L"", 0, -64, 0), remAlias(L"Boss"))
        .on(isAnimationFlagFirstEnabled(L"PlaySound"), playSound(L"v_explosion"));

    state(L"IGUANA_FALL", L"damage")
        .group(L"base").passesThroughTiles().ignoresInteractions()
        .enter(setVelX(-60.0f), jump(-120.0f), setGravity(560.0f), playSound(L"v_explosion"))
        .once(no(isInActiveArea()), die());

    state(L"IGUANA_NORMAL", L"normal")
        .group(L"base").maxSpeed(90.0f, 120.0f).bounce(-0.5f, -1.0f)
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionDirection(InteractionDirection::Any), setInteractionPriority(999))
        .on(always(), faceToObject(L"player", true), seekObject(L"player", 120.0f, 30.0f, true, 0, 0))
        .on(isSnapToFloor(), jump(-60.0f))
        .once(isIntersectsWithObject(L"anguilaAttacking"), requestState(L"damage"))
        .on(no(isUnderWaterTiles()), setGravity(900.0f))
        .on(isUnderWaterTiles(), setGravity(0.0f))
        .on(isAnimationFlagFirstEnabled(L"PlaySound"), playSound(L"boomerang_wall_hit"));

    state(L"IGUANA_TRANSFORM", L"transformation")
        .group(L"base")
        .once(isStateTimeLargerThan(1.0f), requestState(L"normal"), showBossBar(L"headTriton"));

    state(L"IGUANA_WAIT", L"original")
        .group(L"base")
        .enter(addAlias(L"Boss"), addAlias(L"Iguana"))
        .once(always(), faceToObject(L"player", true))
        .once(
            all(isFlagEnabled(L"malmarkCreated"), no(instanceCountLargerThan(L"MalmarkEffect", 0))),
            requestState(L"transform"))
        .once(
            all(isInsideCameraBounds(), isNearToObject(192.0f, L"player", true, false)),
            throwCharacter(L"MalmarkPuttingObstacles", L"MalmarkEffect", L"", 300, -200, -1, -1),
            setFlag(L"malmarkCreated", true), changeMusic(L"boss"));

    state(L"MALMARK_ATTACK", L"attack")
        .group(L"action").bounce(-0.5f, -0.5f)
        .on(isSnapToFloor(), jump(200.0f))
        .on(
            no(isDownToObject(L"player")), seekObject(L"player", 60.0f, 120.0f, true, 0, -120),
            faceToObject(L"player", true))
        .on(isDownToObject(L"player"), seekObject(L"player", 60.0f, 60.0f, true, 0, -120))
        .on(isVelYLargerThan(120.0f), addForce(0.0f, -60.0f))
        .once(isAnimationFlagEnabled(L"Custom"), throwCharacter(L"MalmarkFireball", L"fire", L"", 32, -64, 1, -1))
        .once(isAnimEnd(), requestState(L"normal"));

    state(L"MALMARK_BASE_STATE", L"normal")
        .group(L"base").bounce(-0.5f, -0.5f)
        .on(isSnapToFloor(), jump(200.0f))
        .on(
            no(isDownToObject(L"player")), seekObject(L"player", 60.0f, 120.0f, true, 0, -120),
            faceToObject(L"player", true))
        .on(isDownToObject(L"player"), seekObject(L"player", 60.0f, 60.0f, true, 0, -120))
        .on(isVelYLargerThan(120.0f), addForce(0.0f, -60.0f));

    state(L"MALMARK_DAMAGE", L"damage")
        .group(L"action").bounce(-0.5f, -0.5f).ignoresInteractions()
        .enter(
            setVel(0.0f, 120.0f), shake(0.2f, 1), shakeScreen(0.2f, 1), blink(0.2f, 1.0f / 60.0f, 0xff0000),
            applyDamage(1), playSound(L"enemy_hit"), showBossBar(L"headMalmark"))
        .on(isSnapToFloor(), jump(200.0f))
        .on(always(), seekObject(L"player", 0.0f, 120.0f, true, 0, -240))
        .once(all(isStateTimeLargerThan(2.0f), isUpToObject(L"player")), requestState(L"normal"))
        .once(no(isLifeLargerThan(0)), requestState(L"dead"));

    state(L"MALMARK_DEAD", L"damage")
        .group(L"action").ignoresInteractions()
        .enter(
            shake(8.0f, 1), shakeScreen(8.0f, 3), blink(7.0f, 1.0f / 60.0f, 0xff0000), setFlag(L"defeated", true))
        .on(always(), setVel(0.0f, 0.0f));

    state(L"MALMARK_FIREBALL_DEAD", L"disappear")
        .group(L"base").passesThroughTiles().ignoresInteractions()
        .once(isAnimEnd(), die());

    state(L"MALMARK_FIREBALL_FREEZE", L"normal")
        .group(L"base").passesThroughTiles()
        .enter(setInteractionPriority(0), blink(2.0f, 1.0f / 15.0f, 0x007fff))
        .once(always(), setVel(0.0f, 0.0f))
        .once(isStateTimeLargerThan(2.0f), requestState(L"dead"));

    state(L"MALMARK_FIREBALL_NORMAL", L"appear")
        .group(L"base").passesThroughTiles()
        .enter(
            setInteractionType(L"enemyAttack"), setInteractionPriority(0),
            setInteractionDirection(InteractionDirection::Any),
            setActionsForInteraction(L"simpleAttack", requestState(L"freeze")))
        .once(isAnimEnd(), setAnim(L"normal"))
        .once(isStateTimeLargerThan(5.0f), requestState(L"dead"))
        .on(always(), seekObject(L"player", 60.0f, 60.0f, true, 0, -30), faceToObject(L"player", true));

    state(L"MALMARK_GOING_TO_BOSS", L"normal")
        .group(L"base").passesThroughTiles()
        .once(
            always(), throwAsEffect(L"Effect", L"powerUp", 0, -20, 1),
            throwAsEffect(L"Effect", L"powerUp", 0, -60, 1), throwAsEffect(L"Effect", L"powerUp", 0, -100, 1))
        .once(isNearToObject(32.0f, L"Boss", true, false), setAnim(L"attack"), setFlag(L"endMovement", true))
        .on(isFlagDisabled(L"endMovement"), seekObject(L"Boss", 120.0f, 60.0f, true, 0, -120))
        .on(isFlagEnabled(L"endMovement"), setVel(0.0f, 0.0f))
        .once(
            isAnimEnd(), throwAsEffect(L"Effect", L"powerUp", 0, -20, 1),
            throwAsEffect(L"Effect", L"powerUp", 0, -60, 1), throwAsEffect(L"Effect", L"powerUp", 0, -100, 1),
            die());

    state(L"MALMARK_INTRO", L"normal")
        .group(L"base").bounce(-0.5f, -0.5f)
        .once(
            isInsideCameraBounds(), requestState(L"normal"), changeMusic(L"finalBoss"), addAlias(L"FinalBoss"),
            showBossBar(L"headMalmark"));

    state(L"MALMARK_NORMAL", L"normal")
        .group(L"base").bounce(-0.5f, -0.5f)
        .enter(setActionsForLoseInteraction(L"stomp", requestState(L"damage")))
        .on(isSnapToFloor(), jump(200.0f))
        .on(
            no(isDownToObject(L"player")), seekObject(L"player", 60.0f, 120.0f, true, 0, -120),
            faceToObject(L"player", true))
        .on(isDownToObject(L"player"), seekObject(L"player", 60.0f, 60.0f, true, 0, -120))
        .on(isVelYLargerThan(120.0f), addForce(0.0f, -60.0f))
        .once(all(isStateTimeLargerThan(2.0f), no(instanceCountLargerThan(L"fire", 4))), requestState(L"attack"));
}

}  // namespace script::data
