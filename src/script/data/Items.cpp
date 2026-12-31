// Things to collect, save points and signs.
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#include "script/data/Data.h"

namespace script::data {
using namespace script::build;

void addItems(GameScripts& scripts) {
    const StateAdder state{scripts};

    state(L"COIN_NORMAL", L"normal")
        .group(L"base").passesThroughTiles().usesGlobalAnimation().globalFrames(1.0f, 1.0f / 30.0f)
        .enter(
            setGlobalAnimFrameOffsetByPos(-1.0f, true, true, 32),
            setActionsForTakenAsItem(
                throwAsEffect(L"Effect", L"powerUp", 0, -16, 1),
                playRandomSound(L"coin", L"coin2", L"coin3", L"coin4")));

    state(L"ENERGY_NORMAL", L"normal")
        .group(L"base").passesThroughTiles().usesGlobalAnimation().globalFrames(1.0f, 1.0f / 30.0f)
        .enter(
            setGlobalAnimFrameOffsetByPos(-1.0f, true, true, 32),
            setActionsForTakenAsItem(throwAsEffect(L"Effect", L"powerUp", 0, -16, 1), playSound(L"energy")));

    state(L"FALLITEM_NORMAL", L"normal")
        .group(L"base").bounce(0.0f, -0.5f).usesGlobalAnimation().globalFrames(1.0f, 1.0f / 30.0f)
        .enter(
            setVelY(-120.0f),
            setActionsForTakenAsItem(throwAsEffect(L"Effect", L"powerUp", 0, -16, 1), playSound(L"energy")));

    state(L"KEY_NORMAL", L"normal")
        .group(L"base").passesThroughTiles().usesGlobalAnimation().globalFrames(1.0f, 1.0f / 30.0f)
        .enter(
            setGlobalAnimFrameOffsetByPos(-1.0f, true, true, 32),
            setActionsForTakenAsItem(throwAsEffect(L"Effect", L"powerUp", 0, -16, 1), playSound(L"key")));

    state(L"LIFE_NORMAL", L"normal")
        .group(L"base").passesThroughTiles().usesGlobalAnimation().globalFrames(1.0f, 1.0f / 30.0f)
        .enter(
            setGlobalAnimFrameOffsetByPos(-1.0f, true, true, 32),
            setActionsForTakenAsItem(throwAsEffect(L"Effect", L"powerUp", 0, -16, 1), playSound(L"extraLife")));

    state(L"POWER_UP_NORMAL", L"normal")
        .group(L"base").passesThroughTiles().usesGlobalAnimation().globalFrames(1.0f, 1.0f / 30.0f)
        .enter(
            setGlobalAnimFrameOffsetByPos(-1.0f, true, true, 32),
            setActionsForTakenAsItem(throwAsEffect(L"Effect", L"powerUp", 0, -16, 1), playSound(L"vascolet")));

    state(L"SAVEPOINT_NORMAL", L"saveStale")
        .group(L"base").bounce(0.0f, -0.5f)
        .on(
            isIntersectsWithObject(L"player"), showQuickInfoFromString(L"Juego salvado."), saveCheckPoint(),
            setAnim(L"savePoint"));

    state(L"SIGN_INFO", L"info")
        .group(L"base").bounce(0.0f, -0.5f)
        .on(isIntersectsWithObject(L"player"), showQuickInfoFromString(L"info"));
}

}  // namespace script::data
