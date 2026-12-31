// Game: everything that is remembered between screens (lives, level, collected items) and the save file.
#pragma once
#include <list>
#include <map>
#include <string>
#include "game/StageConditions.h"

class Game {
public:
    static constexpr int kLevelCount = 5;

    Game();                                 // 0x4a7fe0
    ~Game();                                // 0x4a81e0
    static Game& instance() { return *current; }
    static bool exists() { return current != nullptr; }

    // --- Starting over ---
    void resetAll();                        // 0x4a8280: after a game over: 5 lives, no level in progress
    void beginLevel();                      // 0x4a8400: clears what belongs to one attempt at a level
    void finishLevel();                     // 0x4a8470: moves on to the next level and clears the items

    // --- Save file (%user folder%/Batovi/Vascolet2/save.sav) ---
    void load();                            // 0x4a8510
    void save();                            // 0x4a9790
    std::string saveText();                 // contents of the save file, lines ended by \n
    void loadText(const std::string& text); // the opposite; also applies the saved options

    // --- Numbers kept per character, for example ("Game", "lives") ---
    void increaseProperty(const std::wstring& character, const std::wstring& property);  // 0x4aacc0
    void decreaseProperty(const std::wstring& character, const std::wstring& property);  // 0x4ab000
    int property(const std::wstring& character, const std::wstring& property) const;     // 0x4ab5e0: 0 if unknown
    void setProperty(const std::wstring& character, const std::wstring& property, int value);
    int lives() const { return property(L"Game", L"lives"); }

    // --- Subjects that must not come back (collected or beaten for good) ---
    void addRemovedSubject(int spawnNumber);        // 0x480190: ignores -1
    void prepareRemovedSubjects();                  // 0x4ab830: sorts, drops repeats; call before spawning
    bool isNextRemovedSubject(int spawnNumber) const;  // 0x4801e0: is it the first of the list?
    void skipRemovedSubject();                      // 0x4ab740: moves the first of the list to the end

    // --- Levels ---
    int coinPercent(int level) const;       // 0x4ab7c0: best result of a level, 0 if never finished
    void startLevelWithCutscene(int level); // 0x4b09f0: "cutscene0N" then the level
    void continueLevel(int level);          // 0x4b5470: straight into "levelN"

    void setPaused(bool pause);             // 0x4ab860: also pauses or resumes all sounds

    StageConditions conditions;             // +0x24: items collected, by team and by character
    int level = 0;                          // +0x68: level in progress, 0 = none
    int maxLevel = 0;                       // +0x6c: highest level reached (unlocked in the level menu)
    int cameraPathPoint = -1;               // +0x70: reached point of an automatic camera path, -1 = none
    std::map<int, std::wstring> levelNames; // +0x74: 1 -> "level1" ...
    int totalCoins = 0;                     // +0x94: coins placed in the current level
    std::map<int, int> coinPercents;        // +0x98: level -> best percentage of coins
    float checkpointX = 0.0f;               // +0xb8: both 0 = no checkpoint
    float checkpointY = 0.0f;               // +0xbc
    std::list<int> removedSubjects;         // +0xc0: spawn numbers
    bool isLevel = false;                   // +0xdc: playing a level (true) or a cutscene (false)
    bool paused = false;                    // +0xdd
    bool savesProgress = true;              // +0xde: maps can switch saving off

private:
    std::map<std::wstring, std::map<std::wstring, int>> characterProperties;  // +0x04
    static Game* current;                   // 0x5abf9c
};
