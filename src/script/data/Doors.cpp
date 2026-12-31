// Doors and the keys they need.
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#include "script/data/Data.h"

namespace script::data {
using namespace script::build;

void addDoors(GameScripts& scripts) {
    const StateAdder state{scripts};

    state(L"BLUE_DOOR_WAIT_KEY", L"normal")
        .group(L"base").passesThroughTiles()
        .once(always(), faceToObject(L"player", true), blockCurrentTiles())
        .on(
            no(
                all(
                    no(isInActiveArea()), isNearToObject(32.0f, L"player", true, false),
                    isNearToObject(96.0f, L"player", false, true), no(isUpToObject(L"player")))),
            setFlag(L"playerNear", false))
        .on(
            all(
                isInActiveArea(), isNearToObject(32.0f, L"player", true, false),
                isNearToObject(96.0f, L"player", false, true), no(isUpToObject(L"player"))),
            setFlag(L"playerNear", true))
        .once(isFlagEnabled(L"mustOpen"), consumeAnItem(L"BlueKey", 1), unblockCurrentTiles(), die())
        .once(
            all(isFlagEnabled(L"playerNear"), hasItem(L"BlueKey")), setFlag(L"mustOpen", true),
            throwAsEffect(L"BlueDoor", L"openEffect", 0, 0, 1));

    state(L"DOOR_OPEN_EFFECT", L"open")
        .group(L"base").passesThroughTiles()
        .once(always(), playSound(L"door"))
        .once(isAnimEnd(), die());

    state(L"GENERIC_DOOR_WAIT_KEY", L"")
        .group(L"base")
        .once(always(), faceToObject(L"player", true), blockCurrentTiles())
        .on(
            no(
                all(
                    no(isInActiveArea()), isNearToObject(32.0f, L"player", true, false),
                    isNearToObject(96.0f, L"player", false, true), no(isUpToObject(L"player")))),
            setFlag(L"playerNear", false))
        .on(
            all(
                isInActiveArea(), isNearToObject(32.0f, L"player", true, false),
                isNearToObject(96.0f, L"player", false, true), no(isUpToObject(L"player"))),
            setFlag(L"playerNear", true));

    state(L"GREEN_DOOR_WAIT_KEY", L"normal")
        .group(L"base").passesThroughTiles()
        .once(always(), faceToObject(L"player", true), blockCurrentTiles())
        .on(
            no(
                all(
                    no(isInActiveArea()), isNearToObject(32.0f, L"player", true, false),
                    isNearToObject(96.0f, L"player", false, true), no(isUpToObject(L"player")))),
            setFlag(L"playerNear", false))
        .on(
            all(
                isInActiveArea(), isNearToObject(32.0f, L"player", true, false),
                isNearToObject(96.0f, L"player", false, true), no(isUpToObject(L"player"))),
            setFlag(L"playerNear", true))
        .once(isFlagEnabled(L"mustOpen"), consumeAnItem(L"GreenKey", 1), unblockCurrentTiles(), die())
        .once(
            all(isFlagEnabled(L"playerNear"), hasItem(L"GreenKey")), setFlag(L"mustOpen", true),
            throwAsEffect(L"GreenDoor", L"openEffect", 0, 0, 1));

    state(L"RED_DOOR_WAIT_KEY", L"normal")
        .group(L"base").passesThroughTiles()
        .once(always(), faceToObject(L"player", true), blockCurrentTiles())
        .on(
            no(
                all(
                    no(isInActiveArea()), isNearToObject(32.0f, L"player", true, false),
                    isNearToObject(96.0f, L"player", false, true), no(isUpToObject(L"player")))),
            setFlag(L"playerNear", false))
        .on(
            all(
                isInActiveArea(), isNearToObject(32.0f, L"player", true, false),
                isNearToObject(96.0f, L"player", false, true), no(isUpToObject(L"player"))),
            setFlag(L"playerNear", true))
        .once(isFlagEnabled(L"mustOpen"), consumeAnItem(L"RedKey", 1), unblockCurrentTiles(), die())
        .once(
            all(isFlagEnabled(L"playerNear"), hasItem(L"RedKey")), setFlag(L"mustOpen", true),
            throwAsEffect(L"RedDoor", L"openEffect", 0, 0, 1));

    state(L"SKULL_DOOR_WAIT_KEY", L"normal")
        .group(L"base").passesThroughTiles()
        .once(always(), faceToObject(L"player", true), blockCurrentTiles())
        .on(
            no(
                all(
                    no(isInActiveArea()), isNearToObject(32.0f, L"player", true, false),
                    isNearToObject(96.0f, L"player", false, true), no(isUpToObject(L"player")))),
            setFlag(L"playerNear", false))
        .on(
            all(
                isInActiveArea(), isNearToObject(32.0f, L"player", true, false),
                isNearToObject(96.0f, L"player", false, true), no(isUpToObject(L"player"))),
            setFlag(L"playerNear", true))
        .once(isFlagEnabled(L"mustOpen"), consumeAnItem(L"SkullKey", 1), unblockCurrentTiles(), die())
        .once(
            all(isFlagEnabled(L"playerNear"), hasItem(L"SkullKey")), setFlag(L"mustOpen", true),
            throwAsEffect(L"SkullDoor", L"openEffect", 0, 0, 1));
}

}  // namespace script::data
