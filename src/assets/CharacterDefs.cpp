// Character types. The rows were printed by running the original's own table code (0x4a63e0, 0x465a10, 0x4692c0)
// in the emulator, so names and numbers are exact.
#include "assets/CharacterDefs.h"

namespace {

// Short form of a row; the columns that are the same almost everywhere are set below the table.
struct Row {
    const wchar_t *name, *imageLibrary, *animLibrary, *persistentState, *dictionary, *firstState;
    bool alwaysActive, staysRemoved;
    float gravity, unknownB0;
    int maxEnergy, halfWidth, feetHalfWidth, height, activeX, activeTop, activeBottom, sleepX, sleepTop, sleepBottom;
    float depth;
};

const Row kRows[] = {
    // name, pictures, animations, persistent state, dictionary, first state,
    //     always active, stays removed, gravity, unknownB0, energy, half width, feet, height,
    //     active margins x/top/bottom, sleep margins x/top/bottom, depth
    {L"$AutoCamera", L"", L"", L"", L"Personaje", L"",
     true, false, 0.0f, 1.0f, 1, 2, 2, 2, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"Vascolet", L"av", L"Vascolet", L"persistentState", L"Personaje", L"stand",
     true, true, 900.0f, 1.0f, 5, 6, 4, 60, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"VascoletAndWilly", L"av", L"Vascolet", L"persistentState", L"VascoletAndWilly", L"flying",
     true, false, 450.0f, 1.0f, 5, 6, 4, 60, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"WillyActor", L"Mina", L"Mina", L"", L"NA", L"NA",
     false, false, 0.0f, 1.0f, 999999, 20, 18, 50, 0, 0, 0, 128, 256, 256, 0.0f},
    {L"Ogre", L"ogro", L"ogro", L"", L"Ogre", L"waitStatue",
     true, false, 900.0f, 1.0f, 5, 32, 20, 100, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Iguana", L"Iguana", L"iguana", L"", L"Iguana", L"wait",
     false, false, 0.0f, 1.0f, 3, 32, 20, 100, 5200, 1100, 1100, 128, 256, 256, 0.0f},
    {L"Dragon", L"dragon", L"bigDragon", L"", L"Dragon", L"wait",
     false, false, 0.0f, 1.0f, 70, 64, 63, 100, 1200, 1100, 1100, 128, 256, 256, 0.0f},
    {L"Golem", L"golem", L"golem", L"", L"Golem", L"wait",
     false, false, 0.0f, 1.0f, 5, 24, 23, 75, 5200, 1100, 1100, 128, 256, 256, 0.0f},
    {L"Rocks", L"rocas", L"rocks", L"", L"Rocks", L"fall",
     false, false, 0.0f, 1.0f, 3, 12, 11, 75, 1200, 60, 1100, 128, 256, 256, 0.0f},
    {L"Malmark", L"malmark", L"Malmark", L"", L"Malmark", L"intro",
     true, false, 0.0f, 1.0f, 5, 16, 15, 120, 1200, 1100, 1100, 128, 256, 256, 0.0f},
    {L"MalmarkFireball", L"fireball2", L"Fireball2", L"", L"MalmarkFireball", L"normal",
     true, false, 0.0f, 1.0f, 999999, 24, 16, 16, 64, 64, 64, 128, 256, 256, 0.0f},
    {L"Scorpion", L"escorpion", L"escorpion", L"persistentState", L"Scorpion", L"walk",
     false, false, 900.0f, 1.0f, 999999, 32, 20, 20, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"FeetBall", L"feetball", L"feetball", L"", L"FeetBall", L"seek",
     false, false, 900.0f, 1.0f, 999999, 16, 15, 48, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Hedgehog", L"puercoespin", L"hedgehog", L"persistentState", L"Hedgehog", L"wait",
     false, false, 900.0f, 1.0f, 999999, 20, 18, 32, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Bird", L"pajaro", L"pajaro", L"persistentState", L"Bird", L"waiting",
     false, false, 0.0f, 1.0f, 999999, 32, 20, 32, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Boomerang", L"boomerang", L"boomerang", L"", L"Boomerang", L"fast",
     false, false, 0.0f, 1.0f, 999999, 14, 13, 16, 64, 32, 32, 0, 0, 0, 0.0f},
    {L"Effect", L"particles", L"particles", L"", L"Effect", L"powerUp",
     false, false, 0.0f, 1.0f, 999999, 16, 16, 32, 200, 100, 100, 128, 256, 256, 100.0f},
    {L"Fireball", L"fireball", L"fireball", L"", L"Fireball", L"normal",
     true, false, 0.0f, 1.0f, 999999, 16, 16, 32, 10, 10, 10, 0, 0, 0, 0.0f},
    {L"Spyke", L"bola-de-pinchos", L"spyke", L"", L"Spyke", L"normal",
     false, false, 0.0f, 1.0f, 999999, 20, 19, 40, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Witch", L"bruja", L"witch", L"persistentState", L"Witch", L"normal",
     false, false, 0.0f, 1.0f, 999999, 30, 20, 58, 64, 32, 32, 32, 32, 32, 0.0f},
    {L"Piranha", L"pirana", L"piranha", L"persistentState", L"Piranha", L"normal",
     false, false, 0.0f, 1.0f, 999999, 23, 20, 32, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Anguila", L"anguila", L"anguila", L"persistentState", L"Anguila", L"normal",
     false, false, 0.0f, 1.0f, 999999, 34, 32, 28, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"MalmarkPuttingObstacles", L"malmark", L"Malmark", L"", L"MalmarkPuttingObstacles", L"goingToBoss",
     true, false, 0.0f, 0.0f, 3, 6, 4, 60, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Coin", L"moneda", L"moneda", L"", L"Coin", L"normal",
     false, true, 0.0f, 1.0f, 999999, 14, 14, 30, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"Cereals", L"spring", L"spring", L"", L"PowerUp", L"normal",
     false, true, 0.0f, 1.0f, 999999, 16, 16, 32, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"ItemVascolet", L"sneaker", L"sneaker", L"", L"PowerUp", L"normal",
     false, true, 0.0f, 1.0f, 3, 16, 16, 32, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"RedKey", L"llave-roja", L"redKey", L"", L"Key", L"normal",
     false, true, 0.0f, 1.0f, 3, 16, 16, 32, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"GreenKey", L"llave-verde", L"greenKey", L"", L"Key", L"normal",
     false, true, 0.0f, 1.0f, 3, 16, 16, 32, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"BlueKey", L"llave-azul", L"blueKey", L"", L"Key", L"normal",
     false, true, 0.0f, 1.0f, 3, 16, 16, 32, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"SkullKey", L"skullkey", L"skullKey", L"", L"FallItem", L"normal",
     true, true, 600.0f, 1.0f, 3, 16, 16, 32, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"Energy", L"vaso", L"itemVascolet", L"", L"Energy", L"normal",
     false, true, 0.0f, 1.0f, 3, 16, 16, 32, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"Energy2", L"bowl", L"itemCereals", L"", L"Energy", L"normal",
     false, true, 0.0f, 1.0f, 999999, 16, 16, 32, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"ExtraLive", L"vida-extra", L"extraLive", L"", L"Life", L"normal",
     false, true, 0.0f, 1.0f, 3, 16, 16, 32, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"RedDoor", L"puerta-roja", L"redDoor", L"", L"RedDoor", L"waitKey",
     false, true, 0.0f, 1.0f, 3, 16, 16, 128, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"GreenDoor", L"puerta-verde", L"greenDoor", L"", L"GreenDoor", L"waitKey",
     false, true, 0.0f, 1.0f, 3, 16, 16, 128, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"BlueDoor", L"puerta-azul", L"blueDoor", L"", L"BlueDoor", L"waitKey",
     false, true, 0.0f, 1.0f, 3, 16, 16, 128, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"SkullDoor", L"puerta-calavera", L"skullDoor", L"", L"SkullDoor", L"waitKey",
     true, false, 0.0f, 1.0f, 3, 16, 16, 128, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"Platform", L"plataforma", L"platform", L"", L"Coin", L"normal",
     false, false, 0.0f, 1.0f, 999999, 45, 44, 28, 10, 10, 10, 128, 256, 256, -100.0f},
    {L"Info", L"carteles-ayuda-guardar", L"signs", L"", L"Sign", L"info",
     false, false, 900.0f, 1.0f, 999999, 16, 15, 32, 32, 256, 32, 128, 0, 256, -100.0f},
    {L"Save", L"carteles-ayuda-guardar", L"signs", L"", L"Save", L"normal",
     false, false, 900.0f, 1.0f, 999999, 16, 15, 32, 32, 256, 32, 128, 0, 256, -100.0f},
    {L"PterodactilRed", L"pterodactilo", L"Pterodactil", L"persistentState", L"PterodactilRed", L"waiting",
     false, false, 0.0f, 1.0f, 999999, 20, 19, 25, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"PterodactilGreen", L"pterodactilo-verde", L"Pterodactil", L"persistentState", L"PterodactilGreen", L"waiting",
     false, false, 0.0f, 1.0f, 999999, 20, 19, 25, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"UglyDragon", L"uglyDragon", L"UglyDragon", L"persistentState", L"UglyDragon", L"waiting",
     false, false, 0.0f, 1.0f, 999999, 20, 19, 25, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Blowfish", L"blowfish", L"Blowfish", L"persistentState", L"Blowfish", L"normal",
     false, false, 0.0f, 1.0f, 999999, 15, 14, 30, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Fish", L"fish", L"Fish", L"persistentState", L"Fish", L"normal",
     false, false, 0.0f, 1.0f, 999999, 16, 15, 14, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Body", L"body", L"Body", L"persistentState", L"Body", L"stand",
     false, false, 0.0f, 1.0f, 999999, 32, 20, 32, 200, 100, 100, 128, 256, 256, -100.0f},
    {L"Head", L"head", L"Head", L"persistentState", L"Head", L"stand",
     false, false, 0.0f, 1.0f, 999999, 12, 11, 30, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Fenix", L"fenix", L"Fenix", L"persistentState", L"Fenix", L"flying",
     false, false, 0.0f, 1.0f, 999999, 32, 31, 14, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Fireball2", L"fireball2", L"Fireball2", L"persistentState", L"Fireball2", L"stale",
     false, false, 0.0f, 1.0f, 999999, 16, 10, 10, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Ghost", L"ghost", L"Ghost", L"persistentState", L"Ghost", L"waiting",
     false, false, 0.0f, 1.0f, 999999, 23, 22, 32, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Bat", L"bat", L"Bat", L"persistentState", L"Bat", L"normal",
     false, false, 0.0f, 1.0f, 999999, 16, 15, 14, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"Axe", L"axe", L"Axe", L"persistentState", L"Axe", L"stale",
     false, false, 0.0f, 1.0f, 999999, 16, 10, 10, 200, 100, 100, 128, 256, 256, 0.0f},
    {L"VascoletForCutscenes01", L"av", L"Vascolet", L"SkipSceneHandlerState", L"VascoletDictionaryForCutscenes", L"VascoletSceneStateInitialState01",
     true, false, 900.0f, 1.0f, 3, 6, 4, 60, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"VascoletForCutscenes02", L"av", L"Vascolet", L"SkipSceneHandlerState", L"VascoletDictionaryForCutscenes", L"VascoletSceneStateStand",
     true, false, 900.0f, 1.0f, 3, 6, 4, 60, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"VascoletForCutscenes03", L"av", L"Vascolet", L"SkipSceneHandlerState", L"VascoletDictionaryForCutscenes", L"VascoletSceneStateEnteringSwimming",
     true, false, 900.0f, 1.0f, 3, 6, 4, 60, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"VascoletForCutscenes04", L"av", L"Vascolet", L"SkipSceneHandlerState", L"VascoletDictionaryForCutscenes", L"VascoletSceneStateEnteringFlyingWilly",
     true, false, 900.0f, 1.0f, 3, 6, 4, 60, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"VascoletForCutscenes05", L"av", L"Vascolet", L"SkipSceneHandlerState", L"VascoletDictionaryForCutscenes", L"VascoletSceneStateRunning05",
     true, false, 900.0f, 1.0f, 3, 6, 4, 60, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"VascoletForCutscenes06", L"av", L"Vascolet", L"SkipSceneHandlerState", L"VascoletDictionaryForCutscenes", L"VascoletSceneStateStale06",
     true, false, 900.0f, 1.0f, 3, 6, 4, 60, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"MalmarkForCutscenes", L"malmark", L"Malmark", L"", L"MalmarkDictionaryForCutscenes", L"MalmarkSceneStateAppear",
     true, false, 0.0f, 0.0f, 3, 6, 4, 60, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"MalmarkForCutscenes05", L"malmark", L"Malmark", L"", L"MalmarkDictionaryForCutscenes", L"MalmarkSceneStateAppear05",
     true, false, 0.0f, 0.0f, 3, 6, 4, 60, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"SnorkelForCutscenes", L"snorkel", L"Snorkel", L"", L"SnorkelDictionaryForCutscenes", L"SnorkelSceneStateAppear",
     true, true, 0.0f, 1.0f, 999999, 14, 14, 30, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"WillyForCutscenes02", L"willy", L"Willy", L"", L"WillyDictionaryForCutscenes", L"WillySceneStateFlying",
     true, false, 0.0f, 0.0f, 3, 6, 4, 60, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"WillyForCutscenes03", L"willy", L"Willy", L"", L"WillyDictionaryForCutscenes", L"WillySceneStateSleeping",
     true, false, 0.0f, 0.0f, 3, 6, 4, 60, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"WillyForCutscenes04", L"willy", L"Willy", L"", L"WillyDictionaryForCutscenes", L"WillySceneStateFlying04",
     true, false, 0.0f, 0.0f, 3, 6, 4, 60, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"WillyForCutscenes06", L"willy", L"Willy", L"", L"WillyDictionaryForCutscenes", L"WillySceneStateFlying06",
     true, false, 0.0f, 0.0f, 3, 6, 4, 60, 20, 10, 5, 128, 256, 256, 0.0f},
    {L"BookForCutscenes01", L"libro", L"Libro", L"", L"BookDictionaryForCutscenes", L"BookSceneStateAppear01",
     true, true, 0.0f, 1.0f, 999999, 14, 14, 30, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"BookForCutscenes06", L"libro", L"Libro", L"", L"BookDictionaryForCutscenes", L"BookSceneStateAppear",
     true, true, 0.0f, 1.0f, 999999, 14, 14, 30, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"MicroForCutscenes", L"micro", L"Micro", L"", L"MicroDictionaryForCutscenes", L"MicroSceneStateAppear",
     true, true, 0.0f, 1.0f, 999999, 14, 14, 30, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"ExplosionForCutscenes1", L"explosion", L"Explosion", L"", L"ExplosionDictionaryForCutscenes", L"ExplosionSceneStateAppear1",
     true, true, 0.0f, 1.0f, 999999, 14, 14, 30, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"ExplosionForCutscenes2", L"explosion", L"Explosion", L"", L"ExplosionDictionaryForCutscenes", L"ExplosionSceneStateAppear2",
     true, true, 0.0f, 1.0f, 999999, 14, 14, 30, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"PatinetaForCutscenes", L"patineta", L"Patineta", L"", L"PatinetaDictionaryForCutscenes", L"PatinetaSceneStateStand",
     true, true, 0.0f, 1.0f, 999999, 14, 14, 30, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"Amigo01ForCutscenes", L"friends", L"Friends", L"", L"AmigosDictionaryForCutscenes", L"Amigo01SceneStateStand",
     true, true, 0.0f, 1.0f, 999999, 14, 14, 30, 10, 10, 10, 128, 256, 256, -100.0f},
    {L"Amigo02ForCutscenes", L"friends", L"Friends", L"", L"AmigosDictionaryForCutscenes", L"Amigo02SceneStateStand",
     true, true, 0.0f, 1.0f, 999999, 14, 14, 30, 10, 10, 10, 128, 256, 256, -100.0f},
    {L"Amigo03ForCutscenes", L"friends", L"Friends", L"", L"AmigosDictionaryForCutscenes", L"Amigo03SceneStateStand",
     true, true, 0.0f, 1.0f, 999999, 14, 14, 30, 10, 10, 10, 128, 256, 256, -100.0f},
    {L"Amigo01ForCutscenes06", L"friends", L"Friends", L"", L"AmigosDictionaryForCutscenes", L"Amigo01SceneStateStand06",
     true, true, 0.0f, 1.0f, 999999, 14, 14, 30, 10, 10, 10, 128, 256, 256, -100.0f},
    {L"Amigo02ForCutscenes06", L"friends", L"Friends", L"", L"AmigosDictionaryForCutscenes", L"Amigo02SceneStateStand06",
     true, true, 0.0f, 1.0f, 999999, 14, 14, 30, 10, 10, 10, 128, 256, 256, -100.0f},
    {L"Amigo03ForCutscenes06", L"friends", L"Friends", L"", L"AmigosDictionaryForCutscenes", L"Amigo03SceneStateStand06",
     true, true, 0.0f, 1.0f, 999999, 14, 14, 30, 10, 10, 10, 128, 256, 256, -100.0f},
    {L"ItemVascoletForCutscenes", L"vaso", L"itemVascolet", L"", L"ItemVascoletDictionaryForCutscenes", L"ItemVascoletSceneStateNormal",
     false, true, 0.0f, 1.0f, 3, 16, 16, 32, 10, 10, 10, 128, 256, 256, 0.0f},
    {L"PortalForCutscenes", L"portal", L"Portal", L"", L"PortalDictionaryForCutscenes", L"PortalSceneStateNormal",
     false, true, 0.0f, 1.0f, 3, 16, 16, 32, 10, 10, 10, 128, 256, 256, -100.0f},
    {L"PortalForCutscenes06", L"portal", L"Portal", L"", L"PortalDictionaryForCutscenes", L"PortalSceneStateNormal06",
     false, true, 0.0f, 1.0f, 3, 16, 16, 32, 10, 10, 10, 128, 256, 256, -100.0f},
    {L"PortalForCutscenesLevel1", L"portal", L"Portal", L"", L"PortalDictionaryForCutscenes", L"PortalSceneStateNormalLevel1",
     false, true, 0.0f, 1.0f, 3, 16, 16, 32, 10, 10, 10, 128, 256, 256, -100.0f},
};

std::vector<CharacterDef> buildTable() {
    std::vector<CharacterDef> table;
    for (const Row& row : kRows) {
        CharacterDef def;
        def.name = row.name;
        def.imageLibrary = row.imageLibrary;
        def.animLibrary = row.animLibrary;
        def.persistentState = row.persistentState;
        def.dictionary = row.dictionary;
        def.firstState = row.firstState;
        def.alwaysActive = row.alwaysActive;
        def.staysRemoved = row.staysRemoved;
        def.gravity = row.gravity;
        def.unknownB0 = row.unknownB0;
        def.maxEnergy = row.maxEnergy;
        def.halfWidth = row.halfWidth;
        def.feetHalfWidth = row.feetHalfWidth;
        def.height = row.height;
        def.activeMarginX = row.activeX;
        def.activeMarginTop = row.activeTop;
        def.activeMarginBottom = row.activeBottom;
        def.sleepMarginX = row.sleepX;
        def.sleepMarginTop = row.sleepTop;
        def.sleepMarginBottom = row.sleepBottom;
        def.depth = row.depth;
        table.push_back(def);
    }
    return table;
}

}  // namespace

// 0x4a63e0, 0x465a10, 0x4692c0
const std::vector<CharacterDef>& characterDefs() {
    static const std::vector<CharacterDef> table = buildTable();
    return table;
}

const CharacterDef* findCharacterDef(const std::wstring& name) {
    for (const CharacterDef& def : characterDefs())
        if (def.name == name) return &def;
    return nullptr;
}
