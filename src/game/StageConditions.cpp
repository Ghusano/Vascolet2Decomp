#include "game/StageConditions.h"
#include <algorithm>
#include <sstream>
#include "assets/Xml.h"

namespace {
int countIn(const std::map<std::wstring, int>& counts, const std::wstring& item) {
    auto found = counts.find(item);
    return found == counts.end() ? 0 : found->second;
}

// Takes `amount` away, but not below zero. True if there were not enough.
bool takeFrom(int& count, int amount) {
    const bool missing = count < amount;
    count = missing ? 0 : count - amount;
    return missing;
}

// Calls use(first, second, third) for every "first:second:third" of a list separated by commas.
template <class Use>
void forEachEntry(const std::wstring& text, Use use) {
    std::wistringstream entries(text);
    for (std::wstring entry; std::getline(entries, entry, L',');) {
        std::wistringstream parts(entry);
        std::wstring owner, item, count;
        std::getline(parts, owner, L':');
        std::getline(parts, item, L':');
        std::getline(parts, count, L':');
        use(owner, item, assets::toInt(count));
    }
}
}  // namespace

// 0x48a1b0
void StageConditions::clear() {
    teamItems.clear();
    characterItems.clear();
}

// 0x48a210
bool StageConditions::hasItem(int team, const std::wstring& item) const {
    auto found = teamItems.find(team);
    // original quirk: still true after the last one was used up
    return found != teamItems.end() && found->second.count(item) != 0;
}

// 0x48a520
int StageConditions::itemCount(int team, const std::wstring& item) const {
    auto found = teamItems.find(team);
    return found == teamItems.end() ? 0 : countIn(found->second, item);
}

// 0x48a3b0
int StageConditions::characterItemCount(const std::wstring& character, const std::wstring& item) const {
    auto found = characterItems.find(character);
    return found == characterItems.end() ? 0 : countIn(found->second, item);
}

void StageConditions::addItem(const std::wstring& item, int amount, int team, const std::wstring& character) {
    teamItems[team][item] += amount;
    characterItems[character][item] += amount;
}

// 0x48a6f0
bool StageConditions::consumeItem(const std::wstring& item, int amount, int team, const std::wstring& character) {
    const bool teamMissing = takeFrom(teamItems[team][item], amount);
    const bool characterMissing = takeFrom(characterItems[character][item], amount);
    return teamMissing || characterMissing;
}

// 0x48a7b0
std::wstring StageConditions::serialize() const {
    std::wostringstream out;
    const wchar_t* separator = L"";
    for (const auto& [character, counts] : characterItems)
        for (const auto& [item, count] : counts) {
            out << separator << character << L':' << item << L':' << count;
            separator = L",";
        }
    out << L'\n';
    separator = L"";
    for (const auto& [team, counts] : teamItems)
        for (const auto& [item, count] : counts) {
            out << separator << team << L':' << item << L':' << count;
            separator = L",";
        }
    return out.str();
}

// 0x48b2e0
void StageConditions::deserialize(const std::wstring& byCharacter, const std::wstring& byTeam) {
    clear();
    forEachEntry(byCharacter, [this](const std::wstring& character, const std::wstring& item, int count) {
        characterItems[character][item] = count;
    });
    forEachEntry(byTeam, [this](const std::wstring& team, const std::wstring& item, int count) {
        teamItems[assets::toInt(team)][item] = count;
    });
}
