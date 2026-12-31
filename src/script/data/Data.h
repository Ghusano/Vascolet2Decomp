// The behaviour of every character. Each function adds the states of one group.
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#pragma once
#include "script/Builder.h"

namespace script::data {

void addCutscenes06(GameScripts& scripts);
void addCutscenes05(GameScripts& scripts);
void addCutscenes01(GameScripts& scripts);
void addCutscenesVascolet(GameScripts& scripts);
void addCutscenesOthers(GameScripts& scripts);
void addVascolet(GameScripts& scripts);
void addBosses(GameScripts& scripts);
void addItems(GameScripts& scripts);
void addDoors(GameScripts& scripts);
void addEffects(GameScripts& scripts);
void addBase(GameScripts& scripts);
void addEnemies(GameScripts& scripts);

void addAllStates(GameScripts& scripts);        // 0x42d170, 0x450810
void addAllDictionaries(GameScripts& scripts);  // 0x420b20, 0x426980

// state(L"NAME", L"animation").group(...)... : the finished state is added at the end of the statement.
class PendingState : public build::StateBuilder {
public:
    PendingState(GameScripts& scripts, const wchar_t* name, const wchar_t* animation)
        : StateBuilder(animation), scripts(scripts), name(name) {}
    ~PendingState() { scripts.add(name, std::move(state)); }
    PendingState(const PendingState&) = delete;
    PendingState& operator=(const PendingState&) = delete;

private:
    GameScripts& scripts;
    const wchar_t* name;
};

struct StateAdder {
    GameScripts& scripts;
    PendingState operator()(const wchar_t* name, const wchar_t* animation) const { return {scripts, name, animation}; }
};

}  // namespace script::data
