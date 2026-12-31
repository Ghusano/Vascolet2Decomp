// CharacterFactory: owns the reusable pool of GameSubjects and prepares them from the character table.
#pragma once
#include <list>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "assets/CharacterDefs.h"
#include "engine/Types.h"

class GameSubject;
struct MapObject;

// What a subject is used for (GameSubject+0x4a4).
// Player: the level's "Start" and everything created by scripts; Actor: '*' objects of the "General" group.
enum class SubjectKind : int { Player = 0, Actor = 1, Enemy = 2, Item = 3, Platform = 4, Effect = 5 };

class CharacterFactory {
public:
    CharacterFactory();                                 // 0x4a50e0
    ~CharacterFactory();                                // 0x4a5210
    static CharacterFactory& instance() { return *current; }
    static bool exists() { return current != nullptr; }

    const CharacterDef* find(const std::wstring& name) const;   // 0x4a6a20
    void define(const CharacterDef& def);               // 0x4a5f30: ignores names already defined

    // All of these return null (and log) when the name is unknown.
    // initialState: empty = the state from the table. facing: 1 right, -1 left.
    // persistent: placed by the level, so it falls asleep and comes back instead of being removed.
    GameSubject* createCharacter(const std::wstring& name, const std::wstring& initialState, int facing,
                                 bool persistent, SubjectKind kind);    // 0x4a5630
    // Enemy with the comma separated creation parameters written in the object's type, and its properties.
    GameSubject* createEnemy(const MapObject& object);  // 0x4a5450, 0x4a6650
    GameSubject* createFromMap(const std::wstring& name, const MapObject& object, SubjectKind kind);  // 0x4a6770
    GameSubject* createItem(const std::wstring& name, const std::wstring& initialState, int facing,
                            int x, int y, bool persistent);  // 0x4a5aa0
    GameSubject* createEffect(const std::wstring& name, const std::wstring& initialState, int facing);  // 0x4a5b60
    // Moving platform number `index` of `count` along the rectangle.
    GameSubject* createPlatform(const MapObject& path, float timeScale, int count, int index);  // 0x4a56f0
    GameSubject* createCameraSubject();                 // 0x4a6160: invisible subject of the automatic camera

    void release(GameSubject* subject);                 // inlined in Stage: cleans it and gives it back
    void reserve(int extra);                            // 0x4a6530: 50 more when extra < 1
    int usedCount() const { return used; }              // +0x30

    std::wstring platformCharacter;                     // +0x34: character used for moving platforms

private:
    struct Slot { std::unique_ptr<GameSubject> subject; bool used = false; };
    GameSubject* takeSlot();
    // 0x4a5c20
    GameSubject* create(const std::wstring& name, const std::wstring& initialState, const std::wstring& label,
                        bool isCharacter, bool usesPersistentState, int facing, SubjectKind kind, bool persistent,
                        int x, int y);

    std::map<std::wstring, CharacterDef> defs;          // +0x04
    std::vector<Slot> slots;                            // +0x24 subjects, +0x28 used flags
    int used = 0;                                       // +0x30
    static CharacterFactory* current;                   // 0x5abf84
};
