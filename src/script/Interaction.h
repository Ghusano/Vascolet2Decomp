// How characters affect each other by touching (attacks, stomps, ...). When two characters start to overlap,
// the one with the higher priority wins; each then performs its own actions for that type of interaction.
#pragma once
#include <list>
#include <map>
#include <memory>
#include <string>
#include "engine/Types.h"
#include "script/Script.h"

class GameSubject;

// Directions as seen from the character: forward is where it faces.
enum class Direction { Up = 0, Down = 1, Backward = 2, Forward = 3, Any = 4 };

// Whom a character interacts with. Used at Interaction+0x14.
enum class InteractionCommunication { SameTeam = 0, OtherTeams = 1, Everyone = 2 };

// Where the other character must come from. Used at Interaction+0x18.
enum class InteractionDirection { Below = 0, Above = 1, Sides = 2, SidesToo = 3, Any = 4 };  // 2 and 3 are the same

class Interaction {                                         // 0xe0 bytes
public:
    explicit Interaction(GameSubject* owner);               // 0x488ef0
    void reset();                                           // 0x489010
    void updateBounds();                                    // 0x489240: once per step

    // Checks every pair of the list once. Called by the stage.
    static void resolveAll(const std::list<Interaction*>& all);  // 0x4889e0

    using ActionTable = std::map<std::wstring, script::ActionList>;
    static void setActions(ActionTable& table, const std::wstring& type, const script::ActionList& actions);  // 0x489750

    int id;                                                 // +0x00: counts up, new after every reset
    int lastOther = 0;                                      // +0x04: id of the last character met (never read)
    bool enabled = false;                                   // +0x08: set by the current state
    int team = 0;                                           // +0x0c
    int priority = 0;                                       // +0x10
    InteractionCommunication communication = InteractionCommunication::Everyone;  // +0x14
    InteractionDirection direction = InteractionDirection::Any;                   // +0x18
    std::wstring type;                                      // +0x1c: "stomp", "simpleAttack", ...
    ActionTable winActions;                                 // +0x38: keyed by the own type
    ActionTable loseActions;                                // +0x58: keyed by the winner's type
    ActionTable drawActions;                                // +0x78: keyed by the own type
    ActionTable otherActions;                               // +0x98: keyed by the other's type, whatever the result
    GameSubject* owner;                                     // +0xb8
    bat::Rect bounds;                                       // +0xbc
    bat::Rect previousBounds;                               // +0xcc
    bool overlapCounts = false;                             // +0xdc: true = also interact if already overlapping
    bool vulnerable = true;                                 // +0xdd: false while invincible: losing has no effect

private:
    bool interactsWith(const Interaction& other) const;
    bool comesFromRightSide(const Interaction& other) const;     // 0x488d40
    static void resolve(Interaction& first, Interaction& second, bool firstHits, bool secondHits);  // 0x488e70
    void perform(const ActionTable& table, const std::wstring& type);  // 0x489590
    static int nextId;                                      // 0x5ac03c
};
