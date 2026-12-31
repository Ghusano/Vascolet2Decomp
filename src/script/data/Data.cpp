// Written by tools/gen_scripts.py from the data the original builds at start-up.
#include "script/data/Data.h"

namespace script::data {

void addAllStates(GameScripts& scripts) {
    addCutscenes06(scripts);
    addCutscenes05(scripts);
    addCutscenes01(scripts);
    addCutscenesVascolet(scripts);
    addCutscenesOthers(scripts);
    addVascolet(scripts);
    addBosses(scripts);
    addItems(scripts);
    addDoors(scripts);
    addEffects(scripts);
    addBase(scripts);
    addEnemies(scripts);
}

}  // namespace script::data
