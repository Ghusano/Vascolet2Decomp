#include "script/Script.h"
#include <algorithm>
#include "engine/Log.h"
#include "script/GameSubject.h"
#include "script/data/Data.h"

namespace script {

void performAll(const ActionList& actions, GameSubject& subject) {
    for (const ActionPtr& action : actions) action->perform(subject);
}

// 0x463fe0
bool AndCondition::evaluate(GameSubject& subject) const {
    if (parts.empty()) return false;    // original quirk
    for (const ConditionPtr& part : parts)
        if (!part->evaluate(subject)) return false;
    return true;
}

// 0x4640c0
bool OrCondition::evaluate(GameSubject& subject) const {
    for (const ConditionPtr& part : parts)
        if (part->evaluate(subject)) return true;
    return false;
}

// 0x463fc0
bool NotCondition::evaluate(GameSubject& subject) const { return !inner->evaluate(subject); }

// 0x420850
void ActionGroup::perform(GameSubject& subject) const { performAll(parts, subject); }

void AndCondition::describe(Describer& out) const { out.begin("AndCondition"); out.conditions(parts); }
void OrCondition::describe(Describer& out) const { out.begin("OrCondition"); out.conditions(parts); }
void NotCondition::describe(Describer& out) const { out.begin("NotCondition"); out.condition(inner); }
void ActionGroup::describe(Describer& out) const { out.begin("ActionGroup"); out.actions(parts); }

// 0x488440
bool StateDescriptor::permits(const StateDescriptor& next) const {
    return std::find(permittedGroups.begin(), permittedGroups.end(), next.group) != permittedGroups.end();
}

// 0x46ea10, 0x48bce0
const StateDescriptor* StateDictionary::find(const std::wstring& name) const {
    auto found = states.find(name);
    return found == states.end() ? nullptr : found->second;
}

// ---------------------------------------------------------------- GameScripts

GameScripts* GameScripts::current = nullptr;

// 0x41f0e0
GameScripts::GameScripts() {
    current = this;
    data::addAllStates(*this);          // 0x42d170
    data::addAllDictionaries(*this);    // 0x420b20
}

GameScripts::~GameScripts() { if (current == this) current = nullptr; }

const StateDictionary* GameScripts::dictionary(const std::wstring& name) const {
    auto found = dictionaries.find(name);
    return found == dictionaries.end() ? nullptr : found->second.get();
}

void GameScripts::add(const std::wstring& name, StateDescriptor state) {
    states[name] = std::make_unique<StateDescriptor>(std::move(state));
}

// 0x429840, 0x429950
void GameScripts::addDictionary(const std::wstring& name,
                                std::initializer_list<std::pair<const wchar_t*, const wchar_t*>> nameToState) {
    auto dictionary = std::make_unique<StateDictionary>();
    for (const auto& [localName, stateName] : nameToState) {
        auto found = states.find(stateName);
        if (found == states.end()) {
            bat::logWarning(L"Dictionary " + name + L" names an unknown state: " + stateName);
            continue;
        }
        dictionary->states[localName] = found->second.get();
    }
    dictionaries[name] = std::move(dictionary);
}

// ---------------------------------------------------------------- StateMachine

// 0x486b00
void StateMachine::start(const StateDictionary& newDictionary, GameSubject& newOwner, const std::wstring& firstState) {
    owner = &newOwner;
    dictionary = &newDictionary;
    active.reset();
    if (const StateDescriptor* state = dictionary->find(firstState)) active = std::make_unique<RunningState>(state);
    else bat::logWarning(L"Unknown first state: " + firstState);
    currentName = firstState;

    persistentStates.clear();
    for (const std::wstring& name : persistentNames)
        if (const StateDescriptor* state = dictionary->find(name))
            persistentStates.push_back(std::make_unique<RunningState>(state));

    // 0x4882c0
    for (const auto& state : persistentStates) performAll(state->copy.enterActions, *owner);
    if (active) enter(*active);
}

// 0x486d00
void StateMachine::clear() {
    owner = nullptr;
    dictionary = nullptr;
    active.reset();
    currentName.clear();
    requestedName.clear();
    requested = nullptr;
    persistentNames.clear();
    persistentStates.clear();
    flags.clear();
    previousFlags.clear();
}

// 0x486e10. The enter actions of a state added while running are not performed (original quirk).
void StateMachine::addPersistentState(const std::wstring& name) {
    persistentNames.push_back(name);
    persistentNames.unique();
    if (!dictionary) return;
    if (const StateDescriptor* state = dictionary->find(name))
        persistentStates.push_back(std::make_unique<RunningState>(state));
}

// 0x487030
void StateMachine::runTriggers() {
    if (!active) return;
    previousFlags = flags;
    for (const auto& state : persistentStates) run(*state);
    run(*active);
}

// 0x488380
void StateMachine::run(RunningState& state) {
    auto& triggers = state.copy.triggers;
    for (auto entry = triggers.begin(); entry != triggers.end();) {
        if (entry->trigger->condition->evaluate(*owner)) {
            entry->trigger->action->perform(*owner);
            if (entry->remaining > 0 && --entry->remaining == 0) {
                entry = triggers.erase(entry);
                continue;
            }
        }
        ++entry;
    }
}

// 0x4870d0
void StateMachine::applyRequestedState() {
    if (!active || !requested) return;
    active->source = requested;
    active->copy = *requested;          // also restores the trigger counters
    requested = nullptr;
    currentName = requestedName;
    requestedName.clear();
    enter(*active);
}

// 0x488580
void StateMachine::enter(const RunningState& state) {
    owner->onStateEntering();
    performAll(state.copy.enterActions, *owner);
    owner->onStateEntered();
}

// 0x487150
void StateMachine::requestState(const std::wstring& name) {
    if (!dictionary) return;
    requestedName = name;
    requested = dictionary->find(name);
    if (!requested) bat::logWarning(L"Unknown state requested: " + name);
}

bool StateMachine::requestPermits(const std::wstring& name) const {
    if (!requested) return true;
    const StateDescriptor* next = dictionary->find(name);
    return next && requested->permits(*next);
}

// 0x42a2e0
bool StateMachine::currentPermits(const std::wstring& name) const {
    if (!dictionary || !active) return false;
    const StateDescriptor* next = dictionary->find(name);
    return next && active->copy.permits(*next);
}

// 0x486f00
void StateMachine::setFlag(const std::wstring& flag, bool on) {
    auto found = std::find(flags.begin(), flags.end(), flag);
    if (on && found == flags.end()) flags.push_back(flag);
    else if (!on && found != flags.end()) flags.erase(found);
}

// 0x486fc0
bool StateMachine::hasFlag(const std::wstring& flag) const {
    return std::find(flags.begin(), flags.end(), flag) != flags.end();
}

}  // namespace script
