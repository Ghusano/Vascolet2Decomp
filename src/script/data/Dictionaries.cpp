// Which states each type of character has, under the names its own scripts use.
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#include "script/data/Data.h"

namespace script::data {

// 0x420b20, 0x426980
void addAllDictionaries(GameScripts& scripts) {
    scripts.addDictionary(L"AmigosDictionaryForCutscenes", {
        {L"Amigo01SceneStateMalmark", L"AMIGO01_SCENE_STATE_MALMARK"},
        {L"Amigo01SceneStateStand", L"AMIGO01_SCENE_STATE_STAND"},
        {L"Amigo01SceneStateStand06", L"AMIGO01_SCENE_STATE_STAND_06"},
        {L"Amigo01SceneStateWilly06", L"AMIGO01_SCENE_STATE_WILLY_06"},
        {L"Amigo02SceneStateMalmark", L"AMIGO02_SCENE_STATE_MALMARK"},
        {L"Amigo02SceneStateStand", L"AMIGO02_SCENE_STATE_STAND"},
        {L"Amigo02SceneStateStand06", L"AMIGO02_SCENE_STATE_STAND_06"},
        {L"Amigo02SceneStateWilly06", L"AMIGO02_SCENE_STATE_WILLY_06"},
        {L"Amigo03SceneStateMalmark", L"AMIGO03_SCENE_STATE_MALMARK"},
        {L"Amigo03SceneStateStand", L"AMIGO03_SCENE_STATE_STAND"},
        {L"Amigo03SceneStateStand06", L"AMIGO03_SCENE_STATE_STAND_06"},
        {L"Amigo03SceneStateWilly06", L"AMIGO03_SCENE_STATE_WILLY_06"},
    });

    scripts.addDictionary(L"Anguila", {
        {L"attack", L"ANGUILA_ATTACK"},
        {L"normal", L"ANGUILA_NORMAL"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
        {L"waterOut", L"ANGUILA_WATER_OUT"},
    });

    scripts.addDictionary(L"Axe", {
        {L"appear", L"AXE_APPEAR"},
        {L"damage", L"AXE_DAMAGE"},
        {L"dead", L"ENEMY_DEAD"},
        {L"disappear", L"AXE_DISAPPEAR"},
        {L"normal", L"AXE_NORMAL"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
        {L"stale", L"AXE_STALE"},
    });

    scripts.addDictionary(L"Bat", {
        {L"damage", L"BAT_DAMAGE"},
        {L"dead", L"ENEMY_DEAD"},
        {L"normal", L"BAT_NORMAL"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
    });

    scripts.addDictionary(L"Bird", {
        {L"attacking", L"BIRD_ATTACKING"},
        {L"damage", L"BIRD_DAMAGE"},
        {L"dead", L"ENEMY_DEAD"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
        {L"waiting", L"BIRD_WAITING"},
    });

    scripts.addDictionary(L"Blowfish", {
        {L"activated", L"BLOWFISH_ACTIVATED"},
        {L"damage", L"BLOWFISH_DAMAGE"},
        {L"deactivated", L"BLOWFISH_DEACTIVATED"},
        {L"dead", L"ENEMY_DEAD"},
        {L"normal", L"BLOWFISH_NORMAL"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
    });

    scripts.addDictionary(L"BlueDoor", {
        {L"openEffect", L"DOOR_OPEN_EFFECT"},
        {L"waitKey", L"BLUE_DOOR_WAIT_KEY"},
    });

    scripts.addDictionary(L"Body", {
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
        {L"stand", L"BODY_STAND"},
    });

    scripts.addDictionary(L"BookDictionaryForCutscenes", {
        {L"BookSceneStateAppear", L"BOOK_SCENE_STATE_APPEAR"},
        {L"BookSceneStateAppear01", L"BOOK_SCENE_STATE_APPEAR_01"},
        {L"BookSceneStateFalling", L"BOOK_SCENE_STATE_FALLING"},
        {L"BookSceneStateGoToMalmark01", L"BOOK_SCENE_STATE_GO_TO_MALMARK_01"},
    });

    scripts.addDictionary(L"Boomerang", {
        {L"back", L"BOOMERANG_BACK"},
        {L"bounce", L"BOOMERANG_BOUNCE"},
        {L"dead", L"BOOMERANG_DEAD"},
        {L"fast", L"BOOMERANG_FAST"},
    });

    scripts.addDictionary(L"Coin", {
        {L"normal", L"COIN_NORMAL"},
    });

    scripts.addDictionary(L"Door", {
        {L"openEffect", L"DOOR_OPEN_EFFECT"},
    });

    scripts.addDictionary(L"Dragon", {
        {L"fall", L"DRAGON_FALL"},
        {L"normal", L"DRAGON_NORMAL"},
        {L"transform", L"DRAGON_TRANSFORM"},
        {L"wait", L"DRAGON_WAIT"},
    });

    scripts.addDictionary(L"Effect", {
        {L"miniExplosion", L"EFFECT_MINI_EXPLOSION"},
        {L"powerUp", L"EFFECT_POWER_UP"},
    });

    scripts.addDictionary(L"Energy", {
        {L"normal", L"ENERGY_NORMAL"},
    });

    scripts.addDictionary(L"ExplosionDictionaryForCutscenes", {
        {L"ExplosionSceneStateAppear1", L"EXPLOSION_SCENE_STATE_APPEAR1"},
        {L"ExplosionSceneStateAppear2", L"EXPLOSION_SCENE_STATE_APPEAR2"},
    });

    scripts.addDictionary(L"FallItem", {
        {L"normal", L"FALLITEM_NORMAL"},
    });

    scripts.addDictionary(L"FeetBall", {
        {L"jump", L"FEETBALL_JUMP"},
        {L"seek", L"FEETBALL_SEEK"},
    });

    scripts.addDictionary(L"Fenix", {
        {L"flying", L"FENIX_FLYING"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
    });

    scripts.addDictionary(L"Fireball", {
        {L"extint", L"FIREBALL_EXTINT"},
        {L"normal", L"FIREBALL_NORMAL"},
    });

    scripts.addDictionary(L"Fireball2", {
        {L"appear", L"FIREBALL2_APPEAR"},
        {L"damage", L"FIREBALL2_DAMAGE"},
        {L"dead", L"ENEMY_DEAD"},
        {L"disappear", L"FIREBALL2_DISAPPEAR"},
        {L"normal", L"FIREBALL2_NORMAL"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
        {L"stale", L"FIREBALL2_STALE"},
    });

    scripts.addDictionary(L"Fish", {
        {L"damage", L"FISH_DAMAGE"},
        {L"dead", L"ENEMY_DEAD"},
        {L"normal", L"FISH_NORMAL"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
    });

    scripts.addDictionary(L"Ghost", {
        {L"attacking", L"GHOST_ATTACKING"},
        {L"damage", L"GHOST_DAMAGE"},
        {L"dead", L"ENEMY_DEAD"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
        {L"waiting", L"GHOST_WAITING"},
    });

    scripts.addDictionary(L"Golem", {
        {L"hand", L"GOLEM_HAND"},
        {L"handDead", L"GOLEM_HAND_DEAD"},
        {L"headDamage", L"GOLEM_HEAD_DAMAGE"},
        {L"headDead", L"GOLEM_HEAD_DEAD"},
        {L"headWait", L"GOLEM_HEAD_WAIT"},
        {L"torso", L"GOLEM_TORSO"},
        {L"torsoDead", L"GOLEM_TORSO_DEAD"},
        {L"transform", L"GOLEM_TRANSFORM"},
        {L"wait", L"GOLEM_WAIT"},
    });

    scripts.addDictionary(L"GreenDoor", {
        {L"openEffect", L"DOOR_OPEN_EFFECT"},
        {L"waitKey", L"GREEN_DOOR_WAIT_KEY"},
    });

    scripts.addDictionary(L"Head", {
        {L"attack", L"HEAD_ATTACK"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
        {L"stand", L"HEAD_STAND"},
    });

    scripts.addDictionary(L"Hedgehog", {
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
        {L"wait", L"HEDGEHOG_WAIT"},
        {L"walk", L"HEDGEHOG_WALK"},
    });

    scripts.addDictionary(L"Iguana", {
        {L"angry", L"IGUANA_ANGRY"},
        {L"damage", L"IGUANA_DAMAGE"},
        {L"fall", L"IGUANA_FALL"},
        {L"normal", L"IGUANA_NORMAL"},
        {L"transform", L"IGUANA_TRANSFORM"},
        {L"wait", L"IGUANA_WAIT"},
    });

    scripts.addDictionary(L"ItemVascoletDictionaryForCutscenes", {
        {L"ItemVascoletSceneStateNormal", L"ITEM_VASCOLET_SCENE_STATE_NORMAL"},
    });

    scripts.addDictionary(L"Key", {
        {L"normal", L"KEY_NORMAL"},
    });

    scripts.addDictionary(L"Life", {
        {L"normal", L"LIFE_NORMAL"},
    });

    scripts.addDictionary(L"Malmark", {
        {L"attack", L"MALMARK_ATTACK"},
        {L"damage", L"MALMARK_DAMAGE"},
        {L"dead", L"MALMARK_DEAD"},
        {L"intro", L"MALMARK_INTRO"},
        {L"normal", L"MALMARK_NORMAL"},
    });

    scripts.addDictionary(L"MalmarkDictionaryForCutscenes", {
        {L"MalmarkSceneStateAppear", L"MALMARK_SCENE_STATE_APPEAR"},
        {L"MalmarkSceneStateAppear05", L"MALMARK_SCENE_STATE_APPEAR_05"},
        {L"MalmarkSceneStateAttack", L"MALMARK_SCENE_STATE_ATTACK"},
        {L"MalmarkSceneStateBeforeGetBook", L"MALMARK_SCENE_STATE_BEFORE_GET_BOOK"},
        {L"MalmarkSceneStateDisappear", L"MALMARK_SCENE_STATE_DISAPPEAR"},
        {L"MalmarkSceneStateDisappear05", L"MALMARK_SCENE_STATE_DISAPPEAR_05"},
        {L"MalmarkSceneStateGetBook", L"MALMARK_SCENE_STATE_GET_BOOK"},
        {L"MalmarkSceneStateStop05", L"MALMARK_SCENE_STATE_STOP_05"},
        {L"MalmarkSceneStateVisible", L"MALMARK_SCENE_STATE_VISIBLE"},
    });

    scripts.addDictionary(L"MalmarkFireball", {
        {L"dead", L"MALMARK_FIREBALL_DEAD"},
        {L"freeze", L"MALMARK_FIREBALL_FREEZE"},
        {L"normal", L"MALMARK_FIREBALL_NORMAL"},
    });

    scripts.addDictionary(L"MalmarkPuttingObstacles", {
        {L"goingToBoss", L"MALMARK_GOING_TO_BOSS"},
    });

    scripts.addDictionary(L"MicroDictionaryForCutscenes", {
        {L"MicroSceneStateAppear", L"MICRO_SCENE_STATE_APPEAR"},
    });

    scripts.addDictionary(L"NA", {
        {L"NA", L"STATE_VOID"},
    });

    scripts.addDictionary(L"Ogre", {
        {L"attack", L"OGRE_ATTACK"},
        {L"damage", L"OGRE_DAMAGE"},
        {L"fail", L"OGRE_FAIL"},
        {L"normalToStatue", L"OGRE_NORMAL_TO_STATUE"},
        {L"recovery", L"OGRE_RECOVERY"},
        {L"statueToNormal", L"OGRE_STATUE_TO_NORMAL"},
        {L"waitStatue", L"OGRE_WAIT_STATUE"},
        {L"walk", L"OGRE_WALK"},
    });

    scripts.addDictionary(L"PatinetaDictionaryForCutscenes", {
        {L"PatinetaSceneStateStand", L"PATINETA_SCENE_STATE_STAND"},
    });

    scripts.addDictionary(L"Personaje", {
        {L"Acting", L"ACTING"},
        {L"Control_1", L"STATE_VOID"},
        {L"airToStand", L"VASCOLET_AIR_TO_STAND"},
        {L"attack", L"VASCOLET_ATTACK"},
        {L"damage", L"VASCOLET_DAMAGE"},
        {L"damageFall", L"VASCOLET_DAMAGE_FALL"},
        {L"damageRaise", L"VASCOLET_DAMAGE_RAISE"},
        {L"fallOff", L"VASCOLET_FALL_OFF"},
        {L"flyingWithWilly", L"VASCOLET_FLYING_WITH_WILLY"},
        {L"jump", L"JUMP"},
        {L"losing", L"VASCOLET_LOSING"},
        {L"normal", L"STAND"},
        {L"nullState", L"BASE_NULL_STATE"},
        {L"persistentState", L"VASCOLET_STATIC_STATE"},
        {L"prepareToRun", L"VASCOLET_PREPARE_TO_RUN"},
        {L"run", L"VASCOLET_RUN"},
        {L"runBrake", L"VASCOLET_RUN_BRAKE"},
        {L"runFallOff", L"VASCOLET_RUN_FALL_OFF"},
        {L"runJump", L"VASCOLET_RUN_JUMP"},
        {L"runSecondJump", L"VASCOLET_RUN_SECOND_JUMP"},
        {L"secondJump", L"VASCOLET_SECOND_JUMP"},
        {L"stand", L"VASCOLET_STAND"},
        {L"standJump", L"VASCOLET_STAND_JUMP"},
        {L"swimming", L"VASCOLET_SWIMMING"},
        {L"walk", L"VASCOLET_WALK"},
    });

    scripts.addDictionary(L"Piranha", {
        {L"attack", L"PIRANHA_ATTACK"},
        {L"fall", L"PIRANHA_FALL"},
        {L"normal", L"PIRANHA_NORMAL"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
        {L"waterOut", L"PIRANHA_WATER_OUT"},
    });

    scripts.addDictionary(L"PortalDictionaryForCutscenes", {
        {L"PortalSceneStateNormal", L"PORTAL_SCENE_STATE_NORMAL"},
        {L"PortalSceneStateNormal06", L"PORTAL_SCENE_STATE_NORMAL_06"},
        {L"PortalSceneStateNormalLevel1", L"PORTAL_SCENE_STATE_NORMAL_LEVEL_1"},
    });

    scripts.addDictionary(L"PowerUp", {
        {L"normal", L"POWER_UP_NORMAL"},
    });

    scripts.addDictionary(L"PterodactilGreen", {
        {L"attacking", L"PTERODACTIL_GREEN_ATTACKING"},
        {L"damage", L"PTERODACTIL_GREEN_DAMAGE"},
        {L"dead", L"ENEMY_DEAD"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
        {L"waiting", L"PTERODACTIL_GREEN_WAITING"},
    });

    scripts.addDictionary(L"PterodactilRed", {
        {L"attacking", L"PTERODACTIL_RED_ATTACKING"},
        {L"damage", L"PTERODACTIL_RED_DAMAGE"},
        {L"dead", L"ENEMY_DEAD"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
        {L"waiting", L"PTERODACTIL_RED_WAITING"},
    });

    scripts.addDictionary(L"RedDoor", {
        {L"openEffect", L"DOOR_OPEN_EFFECT"},
        {L"waitKey", L"RED_DOOR_WAIT_KEY"},
    });

    scripts.addDictionary(L"Rocks", {
        {L"fall", L"ROCK_FALL"},
    });

    scripts.addDictionary(L"Save", {
        {L"normal", L"SAVEPOINT_NORMAL"},
    });

    scripts.addDictionary(L"Scorpion", {
        {L"damage", L"SCORP_DAMAGE"},
        {L"dead", L"ENEMY_DEAD"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
        {L"walk", L"SCORP_WALK"},
    });

    scripts.addDictionary(L"Sign", {
        {L"info", L"SIGN_INFO"},
    });

    scripts.addDictionary(L"SkullDoor", {
        {L"openEffect", L"DOOR_OPEN_EFFECT"},
        {L"waitKey", L"SKULL_DOOR_WAIT_KEY"},
    });

    scripts.addDictionary(L"SnorkelDictionaryForCutscenes", {
        {L"SnorkelSceneStateAppear", L"SNORKEL_SCENE_STATE_APPEAR"},
        {L"SnorkelSceneStateFalling", L"SNORKEL_SCENE_STATE_FALLING"},
    });

    scripts.addDictionary(L"Spyke", {
        {L"normal", L"SPYKE_NORMAL"},
    });

    scripts.addDictionary(L"UglyDragon", {
        {L"attacking", L"UGLYDRAGON_ATTACKING"},
        {L"damage", L"UGLYDRAGON_DAMAGE"},
        {L"dead", L"ENEMY_DEAD"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
        {L"waiting", L"UGLYDRAGON_WAITING"},
    });

    scripts.addDictionary(L"VascoletAndWilly", {
        {L"damage", L"VW_DAMAGE"},
        {L"dead", L"VW_DEAD"},
        {L"flying", L"VW_FLYING"},
        {L"persistentState", L"VW_STATIC_STATE"},
    });

    scripts.addDictionary(L"VascoletDictionaryForCutscenes", {
        {L"SkipSceneHandlerState", L"SKIP_SCENE_HANDLER_STATE"},
        {L"VascoletSceneStateDoubleJumpFromWater", L"VASCOLET_SCENE_STATE_DOUBLE_JUMP_FROM_WATER"},
        {L"VascoletSceneStateDoubleJumpToPortal", L"VASCOLET_SCENE_STATE_DOUBLE_JUMP_TO_PORTAL"},
        {L"VascoletSceneStateDoubleJumpToWater", L"VASCOLET_SCENE_STATE_DOUBLE_JUMP_TO_WATER"},
        {L"VascoletSceneStateEnteringCastle05", L"VASCOLET_SCENE_STATE_ENTERING_CASTLE_05"},
        {L"VascoletSceneStateEnteringFlyingWilly", L"VASCOLET_SCENE_STATE_ENTERING_FLYING_WILLY"},
        {L"VascoletSceneStateEnteringSwimming", L"VASCOLET_SCENE_STATE_ENTERING_SWIMMING"},
        {L"VascoletSceneStateFall06", L"VASCOLET_SCENE_STATE_FALL_06"},
        {L"VascoletSceneStateFallBackwards01", L"VASCOLET_SCENE_STATE_FALL_BACKWARDS_01"},
        {L"VascoletSceneStateFallBackwards05", L"VASCOLET_SCENE_STATE_FALL_BACKWARDS_05"},
        {L"VascoletSceneStateGiveVascoletToWilly", L"VASCOLET_SCENE_STATE_GIVE_VASCOLET_TO_WILLY"},
        {L"VascoletSceneStateInitialState01", L"VASCOLET_SCENE_STATE_INITIAL_STATE_01"},
        {L"VascoletSceneStateJumpFromPortal06", L"VASCOLET_SCENE_STATE_JUMP_FROM_PORTAL_06"},
        {L"VascoletSceneStateJumpFromWater", L"VASCOLET_SCENE_STATE_JUMP_FROM_WATER"},
        {L"VascoletSceneStateJumpToPortal", L"VASCOLET_SCENE_STATE_JUMP_TO_PORTAL"},
        {L"VascoletSceneStateJumpToWater", L"VASCOLET_SCENE_STATE_JUMP_TO_WATER"},
        {L"VascoletSceneStateJumpingFromSkate", L"VASCOLET_SCENE_STATE_JUMPING_FROM_SKATE"},
        {L"VascoletSceneStateJumpingFromWilly", L"VASCOLET_SCENE_STATE_JUMPING_FROM_WILLY"},
        {L"VascoletSceneStateJumpingToWilly", L"VASCOLET_SCENE_STATE_JUMPING_TO_WILLY"},
        {L"VascoletSceneStateLookingWilly", L"VASCOLET_SCENE_STATE_LOOKING_WILLY"},
        {L"VascoletSceneStateLookingWilly04", L"VASCOLET_SCENE_STATE_LOOKING_WILLY_04"},
        {L"VascoletSceneStateLookingWilly2", L"VASCOLET_SCENE_STATE_LOOKING_WILLY_2"},
        {L"VascoletSceneStateLookingWilly3", L"VASCOLET_SCENE_STATE_LOOKING_WILLY_3"},
        {L"VascoletSceneStateRaise01", L"VASCOLET_SCENE_STATE_RAISE_01"},
        {L"VascoletSceneStateRaise05", L"VASCOLET_SCENE_STATE_RAISE_05"},
        {L"VascoletSceneStateRaise06", L"VASCOLET_SCENE_STATE_RAISE_06"},
        {L"VascoletSceneStateRunToPortal", L"VASCOLET_SCENE_STATE_RUN_TO_PORTAL"},
        {L"VascoletSceneStateRunning", L"VASCOLET_SCENE_STATE_RUNNING"},
        {L"VascoletSceneStateRunning05", L"VASCOLET_SCENE_STATE_RUNNING_05"},
        {L"VascoletSceneStateRunning2", L"VASCOLET_SCENE_STATE_RUNNING2"},
        {L"VascoletSceneStateRunningToMountain", L"VASCOLET_SCENE_STATE_RUNNING_TO_MOUNTAIN"},
        {L"VascoletSceneStateSkating", L"VASCOLET_SCENE_STATE_SKATING"},
        {L"VascoletSceneStateStale06", L"VASCOLET_SCENE_STATE_STALE_06"},
        {L"VascoletSceneStateStand", L"VASCOLET_SCENE_STATE_STAND"},
        {L"VascoletSceneStateStand01", L"VASCOLET_SCENE_STATE_STAND_01"},
        {L"VascoletSceneStateStand05", L"VASCOLET_SCENE_STATE_STAND_05"},
        {L"VascoletSceneStateStand06", L"VASCOLET_SCENE_STATE_STAND_06"},
        {L"VascoletSceneStateStop", L"VASCOLET_SCENE_STATE_STOP"},
        {L"VascoletSceneStateStopFalling01", L"VASCOLET_SCENE_STATE_STOP_FALLING_01"},
        {L"VascoletSceneStateStopFalling05", L"VASCOLET_SCENE_STATE_STOP_FALLING_05"},
        {L"VascoletSceneStateStopRunning", L"VASCOLET_SCENE_STATE_STOP_RUNNING"},
        {L"VascoletSceneStateStopRunning05", L"VASCOLET_SCENE_STATE_STOP_RUNNING_05"},
        {L"VascoletSceneStateSwimming", L"VASCOLET_SCENE_STATE_SWIMMING"},
        {L"VascoletSceneStateVascoletRidesWilly", L"VASCOLET_SCENE_STATE_VASCOLET_RIDES_WILLY"},
        {L"VascoletSceneStateWait05", L"VASCOLET_SCENE_STATE_WAIT_05"},
        {L"VascoletSceneStateWalkingWilly", L"VASCOLET_SCENE_STATE_WALKING_WILLY"},
        {L"VascoletSceneStateWalkingWilly2", L"VASCOLET_SCENE_STATE_WALKING_WILLY_2"},
    });

    scripts.addDictionary(L"WillyDictionaryForCutscenes", {
        {L"WillySceneStateAwake", L"WILLY_SCENE_STATE_AWAKE"},
        {L"WillySceneStateFlying", L"WILLY_SCENE_STATE_FLYING"},
        {L"WillySceneStateFlying03", L"WILLY_SCENE_STATE_FLYING_03"},
        {L"WillySceneStateFlying04", L"WILLY_SCENE_STATE_FLYING_04"},
        {L"WillySceneStateFlying06", L"WILLY_SCENE_STATE_FLYING_06"},
        {L"WillySceneStateSleeping", L"WILLY_SCENE_STATE_SLEEPING"},
        {L"WillySceneStateTakeOff", L"WILLY_SCENE_STATE_TAKE_OFF"},
    });

    scripts.addDictionary(L"Witch", {
        {L"fall", L"WITCH_FALL"},
        {L"normal", L"WITCH_NORMAL"},
        {L"persistentState", L"BASE_SITUABLE_STATIC_STATE"},
    });
}

}  // namespace script::data
