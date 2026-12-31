// The enemies of the levels.
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#include "script/data/Data.h"

namespace script::data {
using namespace script::build;

void addEnemies(GameScripts& scripts) {
    const StateAdder state{scripts};

    state(L"ANGUILA_ATTACK", L"attack")
        .group(L"action")
        .enter(
            setInteractionType(L"enemyAttack"), setInteractionPriority(10002),
            setInteractionDirection(InteractionDirection::Any),
            setInteractionCommunication(InteractionCommunication::Everyone),
            setActionsForLoseInteraction(L"simpleAttack", requestState(L"attack")), setGravity(0.0f),
            setVel(0.0f, 0.0f), addAlias(L"anguilaAttacking"))
        .once(isStateTimeLargerThan(2.0f), requestState(L"normal"));

    state(L"ANGUILA_NORMAL", L"normal")
        .group(L"base").bounce(-1.0f, -1.0f)
        .enter(
            setInteractionType(L"enemyAttack"), setInteractionPriority(2),
            setInteractionDirection(InteractionDirection::Any),
            setInteractionCommunication(InteractionCommunication::OtherTeams),
            setActionsForLoseInteraction(L"simpleAttack", requestState(L"attack")), setVel(30.0f, 15.0f),
            remAlias(L"anguilaAttacking"))
        .on(always(), setFacingToVel(), setGravity(0.0f))
        .on(isSnapToFloor(), jump(-15.0f))
        .once(no(isUnderWaterTiles()), requestState(L"waterOut"));

    state(L"ANGUILA_WATER_OUT", L"normal")
        .group(L"base")
        .once(always(), setGravity(400.0f))
        .on(
            isSnapToFloor(), seekObject(L"player", 30.0f, 0.0f, false, 0, 0), faceToObject(L"player", true),
            jump(-120.0f))
        .once(isUnderWaterTiles(), requestState(L"normal"));

    state(L"BAT_DAMAGE", L"dead")
        .group(L"action").passesThroughTiles().ignoresInteractions()
        .enter(setVel(0.0f, 0.0f), shake(1.0f, 1))
        .once(isStateTimeLargerThan(0.1f), shake(0.0f, 1), requestState(L"dead"));

    state(L"BAT_NORMAL", L"normal")
        .group(L"base").maxSpeed(240.0f, 120.0f).bounce(-0.5f, -0.5f)
        .enter(
            setVelX(100.0f), setInteractionCommunication(InteractionCommunication::OtherTeams),
            setInteractionType(L"enemyAttack"), setInteractionPriority(0),
            setInteractionDirection(InteractionDirection::Any),
            setActionsForLoseInteraction(L"stomp", requestState(L"damage")),
            setActionsForLoseInteraction(L"simpleAttack", requestState(L"damage")))
        .on(always(), seekObject(L"player", 120.0f, 60.0f, true, 0, 0), faceToObject(L"player", true))
        .on(isSnapToFloor(), jump(200.0f));

    state(L"BIRD_ATTACKING", L"flyingDown")
        .group(L"base").passesThroughTiles()
        .on(no(isStateTimeLargerThan(0.5f)), addForce(0.0f, 240.0f))
        .once(isStateTimeLargerThan(0.5f), setAnim(L"flying"))
        .on(isStateTimeLargerThan(0.5f), addForce(240.0f, -120.0f))
        .on(all(isStateTimeLargerThan(0.5f), no(isVelYLargerThan(0.0f))), setVelY(0.0f));

    state(L"BIRD_DAMAGE", L"damage")
        .group(L"action").passesThroughTiles().ignoresInteractions()
        .enter(setVel(0.0f, 0.0f), shake(1.0f, 1))
        .once(isStateTimeLargerThan(0.1f), shake(0.0f, 1), requestState(L"dead"));

    state(L"BIRD_WAITING", L"flying")
        .group(L"base").passesThroughTiles()
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(0), setInteractionDirection(InteractionDirection::Any),
            setActionsForLoseInteraction(L"stomp", requestState(L"damage")),
            setActionsForLoseInteraction(L"simpleAttack", requestState(L"damage")))
        .once(isNearToObject(240.0f, L"player", true, false), requestState(L"attacking"));

    state(L"BLOWFISH_ACTIVATED", L"activated")
        .group(L"base")
        .enter(setInteractionPriority(0))
        .on(always(), seekObject(L"player", 50.0f, 50.0f, false, 0, 0))
        .on(always(), faceToObject(L"player", true))
        .on(no(isNearToObject(250.0f, L"player", true, true)), requestState(L"deactivated"));

    state(L"BLOWFISH_DAMAGE", L"dead")
        .group(L"action").passesThroughTiles().ignoresInteractions()
        .enter(setVel(0.0f, 0.0f), shake(1.0f, 1))
        .once(isStateTimeLargerThan(0.1f), shake(0.0f, 1), requestState(L"dead"));

    state(L"BLOWFISH_DEACTIVATED", L"normal")
        .group(L"base").friction(400.0f).ignoresInteractions()
        .once(isStateTimeLargerThan(1.0f), requestState(L"normal"));

    state(L"BLOWFISH_NORMAL", L"normal")
        .group(L"base").friction(400.0f).ignoresInteractions()
        .enter(
            setVelX(0.0f), setVelY(0.0f), setInteractionCommunication(InteractionCommunication::OtherTeams),
            setInteractionType(L"enemyAttack"), setInteractionPriority(999),
            setInteractionDirection(InteractionDirection::Any),
            setActionsForLoseInteraction(L"simpleAttack", requestState(L"damage")))
        .once(isNearToObject(200.0f, L"player", true, true), requestState(L"activated"))
        .on(always(), faceToObject(L"player", true));

    state(L"FENIX_FLYING", L"flying")
        .group(L"base").passesThroughTiles()
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(999), setInteractionDirection(InteractionDirection::Any))
        .on(always(), addForce(240.0f, 0.0f));

    state(L"FISH_DAMAGE", L"dead")
        .group(L"action").passesThroughTiles().ignoresInteractions()
        .enter(setVel(0.0f, 0.0f), shake(1.0f, 1))
        .once(isStateTimeLargerThan(0.1f), shake(0.0f, 1), requestState(L"dead"));

    state(L"FISH_NORMAL", L"normal")
        .group(L"base")
        .enter(
            setVelX(100.0f), setInteractionCommunication(InteractionCommunication::OtherTeams),
            setInteractionType(L"enemyAttack"), setInteractionPriority(0),
            setInteractionDirection(InteractionDirection::Any),
            setActionsForLoseInteraction(L"simpleAttack", requestState(L"damage")))
        .on(isBounceAgainstWall(), turnFacing(0))
        .on(always(), setVelX(100.0f));

    state(L"GHOST_ATTACKING", L"attack")
        .group(L"base").passesThroughTiles().maxSpeed(240.0f, 120.0f)
        .on(always(), seekObject(L"player", 240.0f, 120.0f, true, 0, 0))
        .on(always(), setFacingToVel());

    state(L"GHOST_DAMAGE", L"damage")
        .group(L"action").passesThroughTiles().ignoresInteractions()
        .enter(setVel(0.0f, 0.0f), shake(1.0f, 1))
        .once(isStateTimeLargerThan(0.1f), shake(0.0f, 1), requestState(L"dead"));

    state(L"GHOST_WAITING", L"normal")
        .group(L"base")
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(999), setInteractionDirection(InteractionDirection::Any))
        .once(isNearToObject(200.0f, L"player", true, true), requestState(L"attacking"))
        .on(always(), faceToObject(L"player", true));

    state(L"HEDGEHOG_WAIT", L"normal")
        .group(L"base")
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(9999), setInteractionDirection(InteractionDirection::Any))
        .once(isStateTimeLargerThan(2.0f), requestState(L"walk"))
        .on(always(), setVelX(0.0f));

    state(L"HEDGEHOG_WALK", L"walking")
        .group(L"base")
        .on(
            all(
                isSnapToFloor(),
                any(isBounceAgainstWall(), all(hasStartingCommand(L"dontFall"), isInFrontOfACliff()))),
            turnFacing(0))
        .on(always(), setVelX(60.0f))
        .once(isStateTimeLargerThan(1.5f), requestState(L"wait"));

    state(L"OGRE_ATTACK", L"attack")
        .group(L"action")
        .enter(setVelX(0.0f))
        .once(isAnimEnd(), requestState(L"fail"))
        .once(isAnimationFlagEnabled(L"MakeEffect"), shakeScreen(0.5f, 1), playSound(L"v_explosion"));

    state(L"OGRE_DAMAGE", L"damage")
        .group(L"action")
        .enter(
            setVelX(0.0f), jump(-120.0f), setInteractionPriority(999), applyDamage(1), shakeScreen(0.5f, 1),
            playSound(L"enemy_hit"), showBossBar(L"headOgre"))
        .once(all(isStateTimeLargerThan(0.5f), isLifeLargerThan(0)), requestState(L"recovery"))
        .once(all(isStateTimeLargerThan(0.5f), no(isLifeLargerThan(0))), requestState(L"normalToStatue"));

    state(L"OGRE_FAIL", L"fail")
        .group(L"action")
        .enter(setInteractionPriority(0))
        .once(isStateTimeLargerThan(2.0f), requestState(L"recovery"));

    state(L"OGRE_NORMAL_TO_STATUE", L"die")
        .group(L"base").ignoresInteractions()
        .enter(shake(3.0f, 1), shakeScreen(3.0f, 2))
        .once(isStateTimeLargerThan(3.0f), setFlag(L"defeated", true), setAnim(L"dieStatue"))
        .once(
            all(isFlagEnabled(L"defeated"), hasStartingCommand(L"withKey")),
            throwAsItem(L"SkullKey", L"", 0, -128, 0), remAlias(L"Boss"));

    state(L"OGRE_RECOVERY", L"recovery")
        .group(L"action")
        .enter(setInteractionPriority(999))
        .once(isStateTimeLargerThan(1.0f), requestState(L"walk"));

    state(L"OGRE_STATUE_TO_NORMAL", L"statueTransform")
        .group(L"base")
        .once(isStateTimeLargerThan(1.5f), requestState(L"walk"), showBossBar(L"headOgre"));

    state(L"OGRE_WAIT_STATUE", L"statue")
        .group(L"base")
        .enter(addAlias(L"Boss"), addAlias(L"Ogre"), setSpecificFacing(false))
        .once(
            all(isFlagEnabled(L"malmarkCreated"), no(instanceCountLargerThan(L"MalmarkEffect", 0))),
            requestState(L"statueToNormal"))
        .once(
            all(isInsideCameraBounds(), isNearToObject(192.0f, L"player", true, false)),
            throwCharacter(L"MalmarkPuttingObstacles", L"MalmarkEffect", L"", 300, -200, -1, -1),
            setFlag(L"malmarkCreated", true), changeMusic(L"boss"));

    state(L"OGRE_WALK", L"walk")
        .group(L"base").permits(L"base", L"action")
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionDirection(InteractionDirection::Any), setInteractionPriority(999),
            setActionsForLoseInteraction(L"stomp", requestState(L"damage"), traceCurrentStateName()))
        .on(isBounceAgainstWall(), turnFacing(0), setVelX(60.0f))
        .on(
            all(isStateTimeLargerThan(0.0f), no(isNearToObject(64.0f, L"player", true, false))),
            seekObject(L"player", 60.0f, 0.0f, false, 0, 0), setFacingToVel())
        .once(isStateTimeLargerThan(3.0f), requestState(L"attack"));

    state(L"PIRANHA_ATTACK", L"attack")
        .group(L"base").friction(60.0f).bounce(1.0f, -0.5f)
        .enter(setVelX(-30.0f))
        .once(
            isStateTimeLargerThan(0.5f), seekObject(L"player", 180.0f, 180.0f, false, 0, -16), setFriction(0.0f),
            faceToObject(L"player", true))
        .once(isStateTimeLargerThan(1.0f), requestState(L"normal"))
        .once(no(isUnderWaterTiles()), requestState(L"waterOut"));

    state(L"PIRANHA_FALL", L"damage")
        .group(L"action").passesThroughTiles().ignoresInteractions()
        .enter(setVelX(-60.0f), jump(-120.0f), setGravity(560.0f))
        .once(no(isInActiveArea()), die());

    state(L"PIRANHA_NORMAL", L"normal")
        .group(L"base").friction(30.0f)
        .enter(
            setInteractionType(L"enemyAttack"), setInteractionPriority(2),
            setInteractionDirection(InteractionDirection::Any),
            setActionsForLoseInteraction(L"simpleAttack", requestState(L"fall")),
            setActionsForLoseInteraction(L"stomp", requestState(L"fall")))
        .once(always(), setVel(60.0f, 0.0f), setGravity(0.0f))
        .on(isBounceAgainstWall(), turnFacing(0), requestState(L"normal"))
        .on(isStateTimeLargerThan(2.0f), requestState(L"normal"))
        .once(
            all(isStateTimeLargerThan(1.0f), isNearToObject(128.0f, L"player", true, true)),
            requestState(L"attack"), faceToObject(L"player", true));

    state(L"PIRANHA_WATER_OUT", L"attack")
        .group(L"base").bounce(1.0f, 0.0f)
        .once(always(), setGravity(400.0f))
        .on(
            isSnapToFloor(), seekObject(L"player", 30.0f, 0.0f, false, 0, 0), faceToObject(L"player", true),
            jump(-120.0f), setAnim(L"pain"))
        .once(isUnderWaterTiles(), requestState(L"normal"));

    state(L"PTERODACTIL_GREEN_ATTACKING", L"flying")
        .group(L"base").passesThroughTiles()
        .on(always(), addForce(100.0f, 0.0f))
        .on(always(), faceToObject(L"player", true));

    state(L"PTERODACTIL_GREEN_DAMAGE", L"damage")
        .group(L"action").passesThroughTiles().ignoresInteractions()
        .enter(setVel(0.0f, 0.0f), shake(1.0f, 1))
        .once(isStateTimeLargerThan(0.1f), shake(0.0f, 1), requestState(L"dead"));

    state(L"PTERODACTIL_GREEN_WAITING", L"flying")
        .group(L"base").passesThroughTiles()
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(0), setInteractionDirection(InteractionDirection::Any),
            setActionsForLoseInteraction(L"stomp", requestState(L"damage")),
            setActionsForLoseInteraction(L"simpleAttack", requestState(L"damage")))
        .once(isNearToObject(40.0f, L"player", false, true), requestState(L"attacking"))
        .on(always(), faceToObject(L"player", true));

    state(L"PTERODACTIL_RED_ATTACKING", L"flying")
        .group(L"base").passesThroughTiles()
        .on(always(), seekObject(L"player", 80.0f, 60.0f, true, 0, 0))
        .on(always(), faceToObject(L"player", true));

    state(L"PTERODACTIL_RED_DAMAGE", L"damage")
        .group(L"action").passesThroughTiles().ignoresInteractions()
        .enter(setVel(0.0f, 0.0f), shake(1.0f, 1))
        .once(isStateTimeLargerThan(0.1f), shake(0.0f, 1), requestState(L"dead"));

    state(L"PTERODACTIL_RED_WAITING", L"flying")
        .group(L"base").passesThroughTiles()
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(0), setInteractionDirection(InteractionDirection::Any),
            setActionsForLoseInteraction(L"stomp", requestState(L"damage")),
            setActionsForLoseInteraction(L"simpleAttack", requestState(L"damage")))
        .once(isNearToObject(40.0f, L"player", false, true), requestState(L"attacking"))
        .on(always(), faceToObject(L"player", true));

    state(L"SCORP_DAMAGE", L"damage")
        .group(L"action").ignoresInteractions()
        .enter(setVelX(0.0f), shake(1.0f, 1))
        .once(isStateTimeLargerThan(0.1f), shake(0.0f, 1), requestState(L"dead"));

    state(L"SCORP_WALK", L"walk")
        .group(L"base").permits(L"base", L"action")
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(0), setInteractionDirection(InteractionDirection::Any),
            setActionsForLoseInteraction(L"stomp", requestState(L"damage")),
            setActionsForLoseInteraction(L"simpleAttack", requestState(L"damage")))
        .on(
            all(
                isSnapToFloor(),
                any(isBounceAgainstWall(), all(hasStartingCommand(L"dontFall"), isInFrontOfACliff()))),
            turnFacing(0))
        .on(always(), setVelX(60.0f));

    state(L"UGLYDRAGON_ATTACKING", L"flying")
        .group(L"base").passesThroughTiles()
        .on(always(), seekObject(L"player", 80.0f, 60.0f, true, 0, 0))
        .on(always(), faceToObject(L"player", true));

    state(L"UGLYDRAGON_DAMAGE", L"damage")
        .group(L"action").passesThroughTiles().ignoresInteractions()
        .enter(setVel(0.0f, 0.0f), shake(1.0f, 1))
        .once(isStateTimeLargerThan(0.1f), shake(0.0f, 1), requestState(L"dead"));

    state(L"UGLYDRAGON_WAITING", L"flying")
        .group(L"base").passesThroughTiles()
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams), setInteractionType(L"enemyAttack"),
            setInteractionPriority(0), setInteractionDirection(InteractionDirection::Any),
            setActionsForLoseInteraction(L"stomp", requestState(L"damage")),
            setActionsForLoseInteraction(L"simpleAttack", requestState(L"damage")))
        .once(isNearToObject(40.0f, L"player", false, true), requestState(L"attacking"))
        .on(always(), faceToObject(L"player", true));

    state(L"WITCH_FALL", L"damage")
        .group(L"action").passesThroughTiles().ignoresInteractions()
        .enter(setVelX(-60.0f), jump(-120.0f), setGravity(560.0f))
        .once(no(isInActiveArea()), die());

    state(L"WITCH_NORMAL", L"normal")
        .group(L"base").passesThroughTiles()
        .enter(
            setInteractionType(L"enemyAttack"), setInteractionPriority(2),
            setInteractionDirection(InteractionDirection::Any),
            setActionsForLoseInteraction(L"simpleAttack", requestState(L"fall")),
            setActionsForLoseInteraction(L"stomp", requestState(L"fall")))
        .on(isStateTimeLargerThan(0.2f), addForce(240.0f, 0.0f));
}

}  // namespace script::data
