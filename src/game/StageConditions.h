// StageConditions: how many of each item has been collected, by team and by character.
#pragma once
#include <map>
#include <string>

class StageConditions {
public:
    StageConditions() = default;                                        // 0x48a120
    void clear();                                                       // 0x48a1b0

    bool hasItem(int team, const std::wstring& item) const;             // 0x48a210
    int itemCount(int team, const std::wstring& item) const;            // 0x48a520
    int characterItemCount(const std::wstring& character, const std::wstring& item) const;  // 0x48a3b0

    // Inlined in 0x483eb0: counts for both the team and the character.
    void addItem(const std::wstring& item, int amount, int team, const std::wstring& character);
    // 0x48a6f0: takes items away, never below zero. True if there were not enough.
    bool consumeItem(const std::wstring& item, int amount, int team, const std::wstring& character);

    // Two lines: "character:item:count,..." and "team:item:count,...".
    std::wstring serialize() const;                                     // 0x48a7b0
    void deserialize(const std::wstring& byCharacter, const std::wstring& byTeam);  // 0x48b2e0

private:
    using ItemCounts = std::map<std::wstring, int>;
    std::map<int, ItemCounts> teamItems;                // +0x00
    std::map<std::wstring, ItemCounts> characterItems;  // +0x20
};
