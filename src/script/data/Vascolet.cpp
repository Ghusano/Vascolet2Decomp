// The player, the player riding Willy, and what they throw.
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#include "script/data/Data.h"

namespace script::data {
using namespace script::build;

void addVascolet(GameScripts& scripts) {
    const StateAdder state{scripts};

    state(L"BOOMERANG_BACK", L"fast")
        .group(L"base").maxSpeed(320.0f, 240.0f).bounce(-1.0f, -1.0f)
        .on(isStateTimeLargerThan(0.0f), seekObject(L"player", 960.0f, 240.0f, true, 0, -32))
        .once(isIntersectsWithObject(L"player"), playSound(L"boomerang_wall_hit"), die())
        .once(isBounceAgainstWall(), requestState(L"bounce"))
        .once(any(isSnapToFloor(), isBounceAgainstFloor()), requestState(L"dead"))
        .once(no(isInActiveArea()), die());

    state(L"BOOMERANG_BOUNCE", L"normal")
        .group(L"base").ignoresInteractions()
        .enter(
            throwAsEffect(L"Effect", L"powerUp", 0, 0, 1), setVelY(-120.0f), setFacingToVel(), setVelX(60.0f),
            setGravity(960.0f), playSound(L"enemy_boomerang_hit"))
        .on(isSnapToFloor(), requestState(L"dead"))
        .once(no(isInActiveArea()), die());

    state(L"BOOMERANG_DEAD", L"normal")
        .group(L"base").ignoresInteractions()
        .enter(setVel(0.0f, 0.0f))
        .on(isStateTimeLargerThan(0.25f), die());

    state(L"BOOMERANG_FAST", L"fast")
        .group(L"base").maxSpeed(320.0f, 240.0f).bounce(-1.0f, -1.0f)
        .enter(
            setInteractionType(L"simpleAttack"), setInteractionCommunication(InteractionCommunication::OtherTeams),
            setInteractionPriority(3), setInteractionDirection(InteractionDirection::Any),
            setActionsForLoseInteraction(L"enemyAttack", requestState(L"bounce")),
            setActionsForWinInteraction(L"simpleAttack", requestState(L"bounce")),
            setActionsForDrawInteraction(L"enemyAttack", requestState(L"bounce")))
        .once(always(), setVelX(320.0f), playSound(L"boomerang"))
        .once(isBounceAgainstWall(), requestState(L"bounce"))
        .once(isStateTimeLargerThan(0.35f), requestState(L"back"))
        .once(isInSolidTile(), die());

    state(L"FIREBALL_EXTINT", L"ending")
        .group(L"base").passesThroughTiles().ignoresInteractions()
        .on(any(isAnimEnd(), no(isInActiveArea())), die());

    state(L"FIREBALL_NORMAL", L"normal")
        .group(L"base").passesThroughTiles()
        .enter(
            setInteractionType(L"simpleAttack"), setInteractionCommunication(InteractionCommunication::OtherTeams),
            setInteractionPriority(3), setInteractionDirection(InteractionDirection::Any),
            setActionsForLoseInteraction(L"enemyAttack", setFlag(L"mustDie", true)),
            setActionsForWinInteraction(L"simpleAttack", setFlag(L"mustDie", true)),
            setActionsForDrawInteraction(L"enemyAttack", setFlag(L"mustDie", true)),
            blink(0.25f, 1.0f / 60.0f, 0xffffff), setVel(480.0f, 0.0f), playSound(L"willyFire"))
        .on(
            any(isInSolidTile(), no(isInActiveArea()), isFlagEnabled(L"mustDie")), die(),
            throwAsEffect(L"Fireball", L"extint", 0, 0, 1));

    state(L"VASCOLET_AIR_TO_STAND", L"fallGround")
        .group(L"base").permits(L"base", L"action").friction(800.0f).maxSpeed(100.0f, 500.0f)
        .enter(playSound(L"fall1"))
        .on(no(isSnapToFloor()), requestStateWithActions(L"fallOff", setFlag(L"canDoubleJump", true)))
        .on(isPressedDir(Direction::Backward), turnFacing(0))
        .on(isPressedDir(Direction::Forward), requestState(L"walk"))
        .on(isAnimEnd(), requestState(L"stand"))
        .on(isDownDir(Direction::Forward), addForce(800.0f, 0.0f))
        .on(isDownDir(Direction::Backward), addForce(-400.0f, 0.0f))
        .on(all(isSnapToFloor(), isPressed(L"jump")), requestStateWithActions(L"standJump", playSound(L"jumpAir")));

    state(L"VASCOLET_ATTACK", L"standAttack")
        .group(L"action").friction(200.0f).maxSpeed(100.0f, 500.0f)
        .once(isAnimationFlagEnabled(L"Custom"), throwCharacter(L"Boomerang", L"boomerang", L"", 30, -28, 1, -1))
        .on(all(isAnimEnd(), isSnapToFloor()), requestState(L"stand"))
        .on(all(isAnimEnd(), no(isSnapToFloor())), requestState(L"fallOff"))
        .on(all(isDownDir(Direction::Backward)), turnFacing(0))
        .once(
            all(
                isFlagEnabled(L"DoubleJumpEnabled"), no(isSnapToFloor()), isPressed(L"jump"),
                isFlagEnabled(L"canDoubleJump")),
            setFlag(L"canDoubleJump", false), jump(-300.0f))
        .on(all(isSnapToFloor(), isPressed(L"jump")), setFlag(L"canDoubleJump", true), jump(-500.0f))
        .once(all(no(isDown(L"jump")), no(isVelYLargerThan(-240.0f))), setVelY(-240.0f));

    state(L"VASCOLET_DAMAGE", L"")
        .group(L"action").ignoresInteractions()
        .enter(jump(-240.0f), setVelX(-240.0f), setFlag(L"damaged", true), applyDamage(1))
        .once(always(), playSound(L"v_death1"))
        .once(isFlagEnabled(L"hasLosing"), requestState(L"nullState"))
        .on(always(), setTimer(L"timer_invencible", 1.0f), setInvTime(1.0f))
        .once(isUnderWaterTiles(), setAnim(L"damageUnderWater"))
        .once(no(isUnderWaterTiles()), setAnim(L"damage"))
        .once(
            all(isSnapToFloor(), no(isUnderWaterTiles())), requestState(L"damageFall"),
            blink(1.0f, 1.0f / 30.0f, 0xffff00))
        .once(
            all(isStateTimeLargerThan(0.5f), isUnderWaterTiles()), requestState(L"swimming"),
            blink(1.0f, 1.0f / 30.0f, 0xffff00))
        .once(
            all(isFlagDisabled(L"hasLosing"), no(isLifeLargerThan(0))),
            throwAsEffect(L"Vascolet", L"losing", 0, 0, 1), lose(), setFlag(L"hasLosing", true));

    state(L"VASCOLET_DAMAGE_FALL", L"damageFall")
        .group(L"action").permits(L"action").ignoresInteractions()
        .enter(setVelX(0.0f), playSound(L"fall1"))
        .on(always(), setTimer(L"timer_invencible", 1.0f))
        .once(isStateTimeLargerThan(1.0f), requestState(L"damageRaise"));

    state(L"VASCOLET_DAMAGE_RAISE", L"damageRaise")
        .group(L"action").permits(L"action").ignoresInteractions()
        .once(isAnimEnd(), requestState(L"stand"));

    state(L"VASCOLET_FALL_OFF", L"fall")
        .group(L"base").permits(L"base", L"action").maxSpeed(200.0f, 500.0f)
        .on(isDownDir(Direction::Forward), addForce(800.0f, 0.0f))
        .on(isDownDir(Direction::Backward), turnFacing(0))
        .once(
            all(isPressed(L"jump"), isFlagEnabled(L"DoubleJumpEnabled"), isFlagEnabled(L"canDoubleJump")),
            requestState(L"secondJump"))
        .on(isSnapToFloor(), requestState(L"airToStand"))
        .once(all(no(isDown(L"jump")), no(isVelYLargerThan(-240.0f))), setVelY(-240.0f));

    state(L"VASCOLET_FLYING_WITH_WILLY", L"flyingWithWilly")
        .group(L"super").friction(200.0f).maxSpeed(360.0f, 360.0f).bounce(-0.5f, 0.0f).cameraAnchor(1.0f, 1.0f)
        .enter(setVel(0.0f, -100.0f))
        .on(isDownDir(Direction::Backward), turnFacing(0))
        .on(isDownDir(Direction::Forward), addForce(800.0f, 0.0f))
        .on(isPressed(L"jump"), setVelY(-250.0f), playSound(L"wings"))
        .on(isSnapToFloor(), jump(-250.0f))
        .on(
            all(isPressed(L"attack"), no(instanceCountLargerThan(L"willyFireball", 2))),
            changeAnim(L"flyingWithWillyAttack"), setTimer(L"returnToPrevAnim", 0.25f),
            throwCharacter(L"Fireball", L"willyFireball", L"", 16, -8, 1, -1))
        .on(isTimerEnd(L"returnToPrevAnim", false), remTimer(L"returnToPrevAnim"), changeAnim(L"flyingWithWilly"));

    state(L"VASCOLET_LOSING", L"damage")
        .group(L"super").passesThroughTiles().maxSpeed(32000.0f, 1000.0f).ignoresInteractions()
        .enter(setGravity(0.0f))
        .once(always(), jump(-480.0f), setVelX(-60.0f), setGravity(1800.0f))
        .once(no(isInActiveArea()), die());

    state(L"VASCOLET_PREPARE_TO_RUN", L"stand")
        .group(L"base").permits(L"base", L"action").friction(400.0f).maxSpeed(100.0f, 500.0f)
        .on(no(isSnapToFloor()), requestStateWithActions(L"fallOff", setFlag(L"canDoubleJump", true)))
        .once(any(isStateTimeLargerThan(0.25f), isDownDir(Direction::Backward)), requestState(L"stand"))
        .on(all(isPressedDir(Direction::Forward), isFlagEnabled(L"RunEnabled")), requestState(L"run"));

    state(L"VASCOLET_RUN", L"run")
        .group(L"base").permits(L"base", L"action").friction(400.0f).maxSpeed(360.0f, 500.0f)
        .enter(playSound(L"fall1"))
        .on(no(isSnapToFloor()), requestStateWithActions(L"fallOff", setFlag(L"canDoubleJump", true)))
        .on(isDownDir(Direction::Forward), addForce(1200.0f, 0.0f))
        .on(all(isStateTimeLargerThan(0.5f), no(isDownDir(Direction::Forward))), requestState(L"runBrake"))
        .on(all(no(isStateTimeLargerThan(0.5f)), no(isDownDir(Direction::Forward))), requestState(L"prepareToRun"))
        .on(all(isSnapToFloor(), isPressed(L"jump")), requestStateWithActions(L"runJump", playSound(L"jumpAir")))
        .on(no(isSnapToFloor()), requestStateWithActions(L"runFallOff", setFlag(L"canDoubleJump", true)))
        .on(isAnimationFlagFirstEnabled(L"PlaySound"), playRandomSound(L"footStep1", L"footStep2"));

    state(L"VASCOLET_RUN_BRAKE", L"runBreak")
        .group(L"base").permits(L"base", L"action").friction(800.0f).maxSpeed(360.0f, 500.0f)
        .on(no(isSnapToFloor()), requestStateWithActions(L"fallOff", setFlag(L"canDoubleJump", true)))
        .on(isAnimEnd(), requestState(L"stand"))
        .on(
            all(no(isStateTimeLargerThan(0.25f)), isPressedDir(Direction::Forward), isFlagEnabled(L"RunEnabled")),
            requestState(L"run"))
        .on(all(isStateTimeLargerThan(0.25f), isPressedDir(Direction::Forward)), requestState(L"walk"))
        .on(all(isSnapToFloor(), isPressed(L"jump")), requestStateWithActions(L"standJump", playSound(L"jumpAir")));

    state(L"VASCOLET_RUN_FALL_OFF", L"fall")
        .group(L"base").permits(L"base", L"action").maxSpeed(360.0f, 500.0f)
        .on(isDownDir(Direction::Forward), addForce(1200.0f, 0.0f))
        .on(isDownDir(Direction::Backward), turnFacing(0))
        .once(
            all(isPressed(L"jump"), isFlagEnabled(L"DoubleJumpEnabled"), isFlagEnabled(L"canDoubleJump")),
            requestState(L"runSecondJump"))
        .on(all(isSnapToFloor(), no(isDownDir(Direction::Forward))), requestState(L"airToStand"))
        .on(
            all(isSnapToFloor(), isDownDir(Direction::Forward), isFlagEnabled(L"RunEnabled")), requestState(L"run"))
        .once(all(no(isDown(L"jump")), no(isVelYLargerThan(-240.0f))), setVelY(-240.0f));

    state(L"VASCOLET_RUN_JUMP", L"runJump")
        .group(L"action").permits(L"action").maxSpeed(360.0f, 500.0f)
        .enter(setFlag(L"canDoubleJump", true), jump(-500.0f))
        .on(isDownDir(Direction::Forward), addForce(1200.0f, 0.0f))
        .on(isDownDir(Direction::Backward), turnFacing(0))
        .once(
            all(isPressed(L"jump"), isFlagEnabled(L"DoubleJumpEnabled"), isFlagEnabled(L"canDoubleJump")),
            requestState(L"runSecondJump"))
        .on(all(isSnapToFloor(), no(isDownDir(Direction::Forward))), requestState(L"airToStand"))
        .on(
            all(isSnapToFloor(), isDownDir(Direction::Forward), isFlagEnabled(L"RunEnabled")), requestState(L"run"))
        .once(all(no(isDown(L"jump")), no(isVelYLargerThan(-240.0f))), setVelY(-240.0f))
        .once(isVelYLargerThan(-120.0f), setAnim(L"runJumpMid"))
        .once(all(no(isDown(L"jump")), no(isVelYLargerThan(-240.0f))), setVelY(-240.0f));

    state(L"VASCOLET_RUN_SECOND_JUMP", L"runJumpMid")
        .group(L"action").permits(L"base", L"action").maxSpeed(360.0f, 500.0f)
        .enter(playSound(L"double_jump"), jump(-300.0f), setFlag(L"canDoubleJump", false))
        .on(isDownDir(Direction::Forward), addForce(800.0f, 0.0f))
        .on(isDownDir(Direction::Backward), turnFacing(0))
        .on(isSnapToFloor(), requestState(L"airToStand"))
        .once(all(no(isDown(L"jump")), no(isVelYLargerThan(-240.0f))), setVelY(-240.0f))
        .on(all(isSnapToFloor(), no(isDownDir(Direction::Forward))), requestState(L"airToStand"))
        .on(
            all(isSnapToFloor(), isDownDir(Direction::Forward), isFlagEnabled(L"RunEnabled")), requestState(L"run"));

    state(L"VASCOLET_SECOND_JUMP", L"runJumpMid")
        .group(L"action").permits(L"base", L"action").maxSpeed(200.0f, 500.0f)
        .enter(playSound(L"double_jump"), jump(-300.0f), setFlag(L"canDoubleJump", false))
        .on(isDownDir(Direction::Forward), addForce(800.0f, 0.0f))
        .on(isDownDir(Direction::Backward), turnFacing(0))
        .on(isSnapToFloor(), requestState(L"airToStand"))
        .once(all(no(isDown(L"jump")), no(isVelYLargerThan(-240.0f))), setVelY(-240.0f));

    state(L"VASCOLET_STAND", L"stand")
        .group(L"base").permits(L"base", L"action").friction(400.0f).maxSpeed(200.0f, 500.0f)
        .on(no(isSnapToFloor()), requestStateWithActions(L"fallOff", setFlag(L"canDoubleJump", true)))
        .on(isDownDir(Direction::Backward), turnFacing(0))
        .on(isDownDir(Direction::Forward), requestState(L"walk"));

    state(L"VASCOLET_STAND_JUMP", L"standJump")
        .group(L"action").permits(L"action").maxSpeed(200.0f, 500.0f)
        .enter(setFlag(L"canDoubleJump", true), jump(-500.0f))
        .on(isDownDir(Direction::Forward), addForce(800.0f, 0.0f))
        .on(isDownDir(Direction::Backward), turnFacing(0))
        .once(
            all(isPressed(L"jump"), isFlagEnabled(L"DoubleJumpEnabled"), isFlagEnabled(L"canDoubleJump")),
            requestState(L"secondJump"))
        .on(isSnapToFloor(), requestState(L"airToStand"))
        .once(all(no(isDown(L"jump")), no(isVelYLargerThan(-240.0f))), setVelY(-240.0f))
        .once(isVelYLargerThan(-120.0f), setAnim(L"standJumpMid"))
        .once(all(no(isDown(L"jump")), no(isVelYLargerThan(-240.0f))), setVelY(-240.0f));

    state(L"VASCOLET_STATIC_STATE", L"")
        .group(L"base")
        .enter(
            setInteractionCommunication(InteractionCommunication::OtherTeams),
            setInteractionDirection(InteractionDirection::Below), setInteractionType(L"stomp"),
            setInteractionPriority(3),
            setActionsForWinInteraction(
                L"stomp", requestStateWithActions(L"standJump"), playSound(L"enemy_hit"), jump(-500.0f),
                throwAsEffect(L"Effect", L"miniExplosion", 0, 0, 1), traceCurrentStateName()),
            setActionsForLoseInteraction(L"enemyAttack", requestState(L"damage")), setConsumeItemsMode(0),
            setInstantActionsForItem(L"Energy", true, 1, addLife(1)),
            setInstantActionsForItem(L"Energy2", true, 1, addLife(1)),
            setInstantActionsForItem(L"ExtraLive", true, 1, addExtraLife()), setFlag(L"AttackEnabled", true))
        .on(isEnterToWaterTile(), setSpeedScale(0.5f))
        .on(isGettingOutFromWaterTile(), setSpeedScale(1.0f))
        .once(all(hasItem(L"SkullKey"), isFlagDisabled(L"firstCheckIn")), consumeAnItem(L"SkullKey", 99))
        .once(always(), setFlag(L"firstCheckIn", true))
        .once(hasItem(L"ItemVascolet"), setFlag(L"RunEnabled", true))
        .once(hasItem(L"Cereals"), setFlag(L"DoubleJumpEnabled", true))
        .on(
            all(
                isPressed(L"attack"), isStatePermitted(L"attack"), isFlagEnabled(L"AttackEnabled"),
                no(instanceCountLargerThan(L"boomerang", 2))),
            requestState(L"attack"))
        .on(
            all(
                isSnapToFloor(), isPressed(L"jump"), isStatePermitted(L"standJump"),
                no(all(canDescend(), isDownDir(Direction::Down)))),
            requestStateWithActions(L"standJump", playSound(L"jumpAir")))
        .on(
            all(
                isSnapToFloor(), canDescend(), isPressed(L"jump"), isDownDir(Direction::Down),
                isStatePermitted(L"standJump")),
            requestState(L"fallOff"), descend(120.0f))
        .on(
            all(isStatePermitted(L"attack"), isUnderWaterTiles()), requestState(L"swimming"),
            setInteractionPriority(-996))
        .on(isGettingOutFromWaterTile(), setInteractionPriority(3))
        .on(
            all(
                isFlagDisabled(L"hasLosing"), no(isStateNameEquals(L"damage")),
                no(isTimerRunning(L"timer_invencible", false)), isTouchDamageTile()),
            requestState(L"damage"));

    state(L"VASCOLET_SWIMMING", L"swimming")
        .group(L"action").maxSpeed(400.0f, 400.0f).cameraAnchor(1.0f, 1.0f)
        .enter(setFlag(L"happy", true))
        .on(
            all(
                isPressed(L"attack"), isFlagEnabled(L"AttackEnabled"), no(instanceCountLargerThan(L"boomerang", 2))),
            throwCharacter(L"Boomerang", L"boomerang", L"", 30, -28, 1, -1))
        .on(isDownDir(Direction::Backward), turnFacing(0))
        .on(isDownDir(Direction::Forward), addForce(800.0f, 0.0f))
        .on(
            all(isPressed(L"jump"), isTimerRunning(L"fastSwim", false)), jump(-375.0f), setAnim(L"swimming"),
            setTimer(L"fastSwim", 0.4f))
        .on(
            all(isPressed(L"jump"), no(isTimerRunning(L"fastSwim", false))), jump(-250.0f), setAnim(L"swimming"),
            setTimer(L"fastSwim", 0.4f))
        .on(
            all(no(isVelYLargerThan(-60.0f)), no(isUnderWaterTiles())),
            requestStateWithActions(L"standJump", playSound(L"jumpAir")))
        .on(all(isSnapToFloor(), no(isUnderWaterTiles())), requestState(L"stand"));

    state(L"VASCOLET_WALK", L"walk")
        .group(L"base").permits(L"base", L"action").friction(400.0f).maxSpeed(200.0f, 500.0f)
        .on(no(isSnapToFloor()), requestStateWithActions(L"fallOff", setFlag(L"canDoubleJump", true)))
        .on(isDownDir(Direction::Forward), addForce(800.0f, 0.0f))
        .on(all(no(isDownDir(Direction::Forward)), isFlagEnabled(L"RunEnabled")), requestState(L"prepareToRun"))
        .on(
            all(no(isDownDir(Direction::Forward)), no(isFlagEnabled(L"RunEnabled"))), requestState(L"stand"),
            setMaxSpeedX(60.0f))
        .on(isAnimationFlagFirstEnabled(L"PlaySound"), playRandomSound(L"footStep1", L"footStep2"));

    state(L"VW_DAMAGE", L"flyingWithWillyDamage")
        .group(L"base")
        .once(isFlagEnabled(L"mustDie"), die())
        .once(
            always(), setVel(-60.0f, -120.0f), blink(1.5f, 1.0f / 30.0f, 0xffff00), setInvTime(1.5f),
            setTimer(L"timer_invencible", 1.5f), applyDamage(1))
        .once(isStateTimeLargerThan(0.6f), requestState(L"flying"))
        .on(
            all(isStateTimeLargerThan(0.1f), isAutoCameraMode(), no(isTotallyInsideCameraBounds())),
            tryForcePosToCamera())
        .once(
            all(isStateTimeLargerThan(0.1f), no(isTotallyInsideCameraBounds())), setFlag(L"mustDie", true),
            throwAsEffect(L"VascoletAndWilly", L"dead", 0, 0, 1), lose())
        .once(
            no(isLifeLargerThan(0)), setFlag(L"mustDie", true),
            throwAsEffect(L"VascoletAndWilly", L"dead", 0, 0, 1), lose());

    state(L"VW_DEAD", L"flyingWithWillyDamage")
        .group(L"base").passesThroughTiles()
        .enter(setVel(-60.0f, -120.0f))
        .once(no(isInActiveArea()), die());

    state(L"VW_FLYING", L"flyingWithWilly")
        .group(L"super").friction(300.0f).maxSpeed(360.0f, 200.0f).bounce(-0.5f, 0.0f).cameraAnchor(1.0f, 1.0f)
        .enter(setVel(0.0f, -100.0f))
        .on(isDownDir(Direction::Backward), turnFacing(0))
        .on(isDownDir(Direction::Forward), addForce(800.0f, 0.0f))
        .on(isPressed(L"jump"), setVelY(-250.0f))
        .on(isSnapToFloor(), jump(-250.0f))
        .on(
            all(isPressed(L"attack"), no(instanceCountLargerThan(L"willyFireball", 2))),
            changeAnim(L"flyingWithWillyAttack"), setTimer(L"returnToPrevAnim", 0.25f),
            throwCharacter(L"Fireball", L"willyFireball", L"", 16, -8, 1, -1))
        .on(isTimerEnd(L"returnToPrevAnim", false), remTimer(L"returnToPrevAnim"), changeAnim(L"flyingWithWilly"))
        .on(
            all(
                no(isTimerRunning(L"timer_invencible", false)),
                any(isTouchDamageTile(), isIntersectsWithObject(L"Boss"))),
            requestState(L"damage"))
        .on(
            all(isStateTimeLargerThan(0.1f), isAutoCameraMode(), no(isTotallyInsideCameraBounds())),
            tryForcePosToCamera())
        .once(
            all(isStateTimeLargerThan(0.1f), no(isTotallyInsideCameraBounds())), requestState(L"damage"),
            applyDamage(99999));

    state(L"VW_STATIC_STATE", L"")
        .group(L"base")
        .enter(
            setConsumeItemsMode(0), setInstantActionsForItem(L"Energy", true, 1, addLife(1)),
            setInstantActionsForItem(L"Energy2", true, 1, addLife(1)),
            setInstantActionsForItem(L"ExtraLive", true, 1, addExtraLife()),
            setActionsForLoseInteraction(L"enemyAttack", requestState(L"damage")),
            setActionsForLoseInteraction(L"simpleAttack", requestState(L"damage")), setInteractionPriority(-999));
}

}  // namespace script::data
