// Short effects, falling rocks and spikes.
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#include "script/data/Data.h"

namespace script::data {
using namespace script::build;

void addEffects(GameScripts& scripts) {
    const StateAdder state{scripts};

    state(L"EFFECT_MINI_EXPLOSION", L"miniExplosion")
        .group(L"base").passesThroughTiles().ignoresInteractions()
        .on(isAnimEnd(), die());

    state(L"EFFECT_POWER_UP", L"getPowerUp")
        .group(L"base").passesThroughTiles().ignoresInteractions()
        .on(isAnimEnd(), die());

    state(L"ROCK_FALL", L"bigRock")
        .group(L"base").passesThroughTiles()
        .enter(
            setInteractionType(L"enemyAttack"), setInteractionPriority(999),
            setInteractionDirection(InteractionDirection::Any))
        .once(always(), setGravity(600.0f), setVelY(60.0f));

    state(L"SPYKE_NORMAL", L"normal")
        .group(L"base").bounce(-1.0f, -1.0f)
        .enter(
            setInteractionType(L"enemyAttack"), setInteractionPriority(999),
            setInteractionDirection(InteractionDirection::Any))
        .once(hasStartingCommand(L"up"), setVelY(-120.0f))
        .once(hasStartingCommand(L"down"), setVelY(120.0f))
        .once(hasStartingCommand(L"left"), setVelX(-120.0f))
        .once(hasStartingCommand(L"right"), setVelX(120.0f));
}

}  // namespace script::data
