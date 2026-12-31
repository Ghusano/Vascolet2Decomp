// The script engine: a character is a set of named states; a state is a list of
// triggers ("when this condition is true, do this action").
#pragma once
#include <list>
#include <map>
#include <memory>
#include <string>
#include <vector>

class GameSubject;

namespace script {

class Describer;

// A yes/no question about a character. Conditions never change after start-up and are shared by all characters.
class Condition {                                           // ICondition<GameSubject>
public:
    virtual ~Condition() = default;                         // slot 0
    virtual bool evaluate(GameSubject& subject) const = 0;  // slot 1
    virtual void describe(Describer& out) const = 0;        // for tests/script_test.cpp, not in the original
};

// Something a character does. Also shared and constant.
class Action {                                              // IAction<GameSubject>
public:
    virtual ~Action() = default;                            // slot 0
    virtual void perform(GameSubject& subject) const = 0;   // slot 1
    virtual void describe(Describer& out) const = 0;
};

using ConditionPtr = std::shared_ptr<const Condition>;
using ActionPtr = std::shared_ptr<const Action>;
using ActionList = std::list<ActionPtr>;

// Performs every action, in order.
void performAll(const ActionList& actions, GameSubject& subject);

// Receives the fields of a condition or action in their original memory order.
class Describer {
public:
    virtual ~Describer() = default;
    virtual void begin(const char* originalClassName) = 0;
    virtual void text(const std::wstring& value) = 0;
    virtual void number(float value) = 0;
    virtual void integer(int value) = 0;
    virtual void flag(bool value) = 0;
    virtual void flags(bool first, bool second) = 0;
    virtual void condition(const ConditionPtr& value) = 0;
    virtual void conditions(const std::list<ConditionPtr>& value) = 0;
    virtual void action(const ActionPtr& value) = 0;
    virtual void actions(const ActionList& value) = 0;
    virtual void texts(const std::vector<std::wstring>& value) = 0;
};

// --- Combining conditions ---

class AndCondition : public Condition {
public:
    explicit AndCondition(std::list<ConditionPtr> parts) : parts(std::move(parts)) {}
    bool evaluate(GameSubject& subject) const override;     // 0x463fe0: stops at the first false; empty = false
    void describe(Describer& out) const override;
    std::list<ConditionPtr> parts;                          // +0x04
};

class OrCondition : public Condition {
public:
    explicit OrCondition(std::list<ConditionPtr> parts) : parts(std::move(parts)) {}
    bool evaluate(GameSubject& subject) const override;     // 0x4640c0: stops at the first true; empty = false
    void describe(Describer& out) const override;
    std::list<ConditionPtr> parts;                          // +0x04
};

class NotCondition : public Condition {
public:
    explicit NotCondition(ConditionPtr inner) : inner(std::move(inner)) {}
    bool evaluate(GameSubject& subject) const override;     // 0x463fc0
    void describe(Describer& out) const override;
    ConditionPtr inner;                                     // +0x04
};

class ActionGroup : public Action {
public:
    explicit ActionGroup(ActionList parts) : parts(std::move(parts)) {}
    void perform(GameSubject& subject) const override;      // 0x420850
    void describe(Describer& out) const override;
    ActionList parts;                                       // +0x04
};

struct Trigger {
    ConditionPtr condition;                                 // +0x04
    ActionPtr action;                                       // +0x08
    int times = 0;                                          // +0x0c: how often it may fire per visit to the state, 0 = always
};
using TriggerPtr = std::shared_ptr<const Trigger>;

// One state of a character (GenericDescriptor<GameSubject, GameD>, 0xc0 bytes).
struct StateDescriptor {
    struct TriggerEntry {
        TriggerPtr trigger;
        int remaining = 0;                                  // counts down from Trigger::times; 0 = no limit
    };

    int unknown04 = 0;                                      // +0x04: always 0, never read
    bool collidesWithStage = true;                          // +0x08: solid tiles stop the character
    bool movedByAnimation = true;                           // +0x09: animation frames may push the character sideways
    std::wstring animation;                                 // +0x0c: started on entering; empty = keep the current one
    float friction = 0.0f;                                  // +0x28: horizontal slowing, units/s^2
    float maxSpeedX = 32000.0f;                             // +0x2c: ignored unless > 0
    float maxSpeedY = 500.0f;                               // +0x30: ignored unless > 0
    float bounceX = 0.0f;                                   // +0x34: speed factor after hitting a wall
    float bounceY = 0.0f;                                   // +0x38: speed factor after hitting the floor
    bool ignoresInteractions = false;                       // +0x3c
    bool usesGlobalAnimation = false;                       // +0x3d: frame taken from the stage clock (all in step)
    float globalAnimationOffset = 0.0f;                     // +0x40: in frames
    float globalAnimationFrameTime = 1.0f / 30.0f;          // +0x44: seconds per frame
    float cameraAnchor = 0.5f;                              // +0x48: where the camera wants to keep the character
    float cameraAnchorSpeed = 1.0f;                         // +0x4c: how fast the anchor moves there, per second
    std::list<TriggerEntry> triggers;                       // +0x50: tested in this order
    ActionList enterActions;                                // +0x6c
    std::wstring group;                                     // +0x88: kind of state, compared with permittedGroups
    std::list<std::wstring> permittedGroups;                // +0xa4: groups that may replace this state once requested

    bool permits(const StateDescriptor& next) const;        // 0x488440
};

// The states a type of character can be in: its own name for a state -> the state.
class StateDictionary {                                     // bat::MapManager<GenericDescriptor const>
public:
    const StateDescriptor* find(const std::wstring& name) const;  // 0x46ea10: nullptr if unknown (the original crashed)
    std::map<std::wstring, const StateDescriptor*> states;
};

// Owns all behaviour data (GameScripts, singleton 0x5abf90).
class GameScripts {
public:
    GameScripts();                                          // 0x41f0e0: builds everything
    ~GameScripts();
    GameScripts(const GameScripts&) = delete;
    GameScripts& operator=(const GameScripts&) = delete;
    static GameScripts& instance() { return *current; }
    static bool exists() { return current != nullptr; }

    const StateDictionary* dictionary(const std::wstring& name) const;  // nullptr if unknown

    // For the files in script/data.
    void add(const std::wstring& name, StateDescriptor state);
    void addDictionary(const std::wstring& name,
                       std::initializer_list<std::pair<const wchar_t*, const wchar_t*>> nameToState);

    std::map<std::wstring, std::unique_ptr<StateDescriptor>> states;       // +0x30
    std::map<std::wstring, std::unique_ptr<StateDictionary>> dictionaries; // +0x10

private:
    static GameScripts* current;
};

// Told about state changes (GenericDescriptorListener).
class StateListener {
public:
    virtual ~StateListener() = default;
    virtual void onStateEntering() = 0;                     // slot 0: before the enter actions
    virtual void onStateEntered() = 0;                      // slot 1: after them
};

// The running side: which state a character is in, plus its flags. Lives at GameSubject+0x178.
class StateMachine {
public:
    void start(const StateDictionary& dictionary, GameSubject& owner, const std::wstring& firstState);  // 0x486b00
    void clear();                                           // 0x486d00
    void addPersistentState(const std::wstring& name);      // 0x486e10

    // One step: persistent states first, then the current state, then the requested change of state.
    void runTriggers();                                     // 0x487030
    void applyRequestedState();                             // 0x4870d0

    void requestState(const std::wstring& name);            // 0x487150: replaces an earlier request
    bool hasRequest() const { return requested != nullptr; }
    // May 'name' replace the request already made in this step? True if there is none.
    bool requestPermits(const std::wstring& name) const;
    // Does the current state permit 'name'?
    bool currentPermits(const std::wstring& name) const;    // 0x42a2e0

    void setFlag(const std::wstring& flag, bool on);        // 0x486f00
    bool hasFlag(const std::wstring& flag) const;           // 0x486fc0
    const std::list<std::wstring>& activeFlags() const { return flags; }  // for the tests

    bool isRunning() const { return dictionary != nullptr; }
    const StateDescriptor* current() const { return active ? &active->copy : nullptr; }

    std::wstring currentName;                               // +0x0c (GameSubject+0x184)

private:
    // Each character works on its own copy of a state, because the trigger counters change.
    struct RunningState {                                   // GenericDescriptorContainer
        explicit RunningState(const StateDescriptor* source) : source(source), copy(*source) {}
        const StateDescriptor* source;                      // +0x04
        StateDescriptor copy;                               // +0x08
    };
    void enter(const RunningState& state);                  // 0x488580
    void run(RunningState& state);                          // 0x488380

    GameSubject* owner = nullptr;                           // +0x00
    const StateDictionary* dictionary = nullptr;            // +0x04
    std::unique_ptr<RunningState> active;                   // +0x08
    std::wstring requestedName;                             // +0x28
    const StateDescriptor* requested = nullptr;             // +0x44
    std::list<std::wstring> persistentNames;                // +0x48
    std::list<std::unique_ptr<RunningState>> persistentStates;  // +0x64
    std::list<std::wstring> flags;                          // +0x80
    std::list<std::wstring> previousFlags;                  // +0x9c: written every step, never read
};

}  // namespace script
