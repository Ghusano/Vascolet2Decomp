#include "ui/Game.h"

#include <cstdio>
#include <cstdlib>
#include <cwctype>
#include <sstream>
#include "engine/App.h"
#include "engine/Audio.h"
#include "engine/FileSystem.h"
#include "engine/Log.h"
#include "ui/GameOptions.h"
#include "ui/Screens.h"

Game* Game::current = nullptr;

namespace {

// Text form of a float as Visual C++ streams print it: 6 digits, exponents with three digits.
std::string floatToText(float value) {
    char text[32];
    std::snprintf(text, sizeof text, "%g", value);
    std::string result = text;
    size_t e = result.find('e');
    if (e != std::string::npos && result.size() - e == 4) result.insert(e + 2, "0");
    return result;
}

std::string narrow(const std::wstring& text) {
    std::string result;
    for (wchar_t c : text) result += static_cast<char>(c);
    return result;
}

std::wstring widen(const std::string& text) {
    std::wstring result;
    for (unsigned char c : text) result += static_cast<wchar_t>(c);
    return result;
}

int toInt(const std::string& text) {
    std::istringstream stream(text);
    int value = 0;
    stream >> value;
    return stream.fail() ? 0 : value;
}

float toFloat(const std::string& text) {
    std::istringstream stream(text);
    float value = 0.0f;
    stream >> value;
    return stream.fail() ? 0.0f : value;
}

// One line of the file. The original reads into fixed buffers: a longer line makes the stream fail, and
// then every following line reads as empty.
std::string readLine(std::istream& stream, size_t bufferSize = 0x800) {
    std::string buffer(bufferSize, '\0');
    stream.getline(&buffer[0], static_cast<std::streamsize>(bufferSize), '\n');
    return buffer.c_str();
}

const std::wstring kSaveFolders[] = {L"/Batovi", L"/Vascolet2"};
const std::wstring kSaveFile = L"/save.sav";

bool isSameFolder(const std::wstring& a, const std::wstring& b) {
    auto normal = [](const std::wstring& text) {
        std::wstring result;
        for (wchar_t c : text) result += c == L'\\' ? L'/' : static_cast<wchar_t>(std::towlower(c));
        while (!result.empty() && result.back() == L'/') result.pop_back();
        return result;
    };
    return normal(a) == normal(b);
}

// Full path of the save file; creates the folders when needed. Everything is below the engine's user folder,
// %APPDATA%/Vascolet2-Rebuild, so the save of the original game (%APPDATA%/Batovi) is never touched. Empty if the
// engine should ever answer %APPDATA% itself: then nothing is read or written.
std::wstring savePath() {
    std::wstring path = bat::FileSystem::userFolder();
    while (!path.empty() && (path.back() == L'/' || path.back() == L'\\')) path.pop_back();
    const wchar_t* appData = _wgetenv(L"APPDATA");
    if (path.empty() || (appData && isSameFolder(path, appData))) {
        bat::logWarning(L"No separate user folder: the game is not saved");
        return std::wstring();
    }
    for (const std::wstring& folder : kSaveFolders) {
        path += folder;
        if (!bat::FileSystem::exists(path)) bat::FileSystem::createDirectory(path);
    }
    return path + kSaveFile;
}

}  // namespace

// 0x4a7fe0
Game::Game() {
    current = this;
    for (int i = 1; i <= kLevelCount; ++i) levelNames[i] = L"level" + std::to_wstring(i);
    maxLevel = 1;
    savesProgress = true;
    resetAll();
}

// 0x4a81e0
Game::~Game() { current = nullptr; }

// 0x4a8280
void Game::resetAll() {
    characterProperties.clear();
    removedSubjects.clear();
    bat::SoundManager::instance().resumeAll();
    checkpointX = 0.0f;
    checkpointY = 0.0f;
    isLevel = false;
    paused = false;
    level = 0;
    cameraPathPoint = -1;
    totalCoins = 0;
    characterProperties[L"Game"][L"lives"] = 5;
}

// 0x4a8400
void Game::beginLevel() {
    removedSubjects.clear();
    bat::SoundManager::instance().resumeAll();
    checkpointX = 0.0f;
    isLevel = false;
    paused = false;
    checkpointY = 0.0f;
    totalCoins = 0;
    cameraPathPoint = -1;
}

// 0x4a8470
void Game::finishLevel() {
    if (savesProgress && isLevel && level < kLevelCount) ++level;
    if (maxLevel < level) maxLevel = level;
    isLevel = false;
    paused = false;
    bat::SoundManager::instance().resumeAll();
    removedSubjects.clear();
    conditions.clear();
    checkpointX = 0.0f;
    totalCoins = 0;
    checkpointY = 0.0f;
    cameraPathPoint = -1;
}

// The 15 lines of the file:
//   1 highest level          2 level in progress      3 checkpoint "x,y"     4 camera path point
//   5 removed subjects "a,b" 6 items by character "name:item:count,..."      7 items by team "0:item:count,..."
//   8 coins "level:percent,..."                       9 properties "character:name:value,..."
//   10 music on  11 music volume  12 effects on  13 effects volume  14 full screen  15 stretch screen
std::string Game::saveText() {
    if (maxLevel < level) maxLevel = level;

    std::ostringstream out;
    out << maxLevel << '\n' << level << '\n';
    out << floatToText(checkpointX) << ',' << floatToText(checkpointY) << '\n';
    out << cameraPathPoint << '\n';

    const char* separator = "";
    for (int number : removedSubjects) {
        out << separator << number;
        separator = ",";
    }
    out << '\n';

    out << narrow(conditions.serialize()) << '\n';

    if (totalCoins != 0) {
        int percent = conditions.itemCount(0, L"Coin") * 100 / totalCoins;
        int& best = coinPercents[level];
        if (percent >= best) best = percent;
    }
    separator = "";
    for (const auto& entry : coinPercents) {
        out << separator << entry.first << ':' << entry.second;
        separator = ",";
    }
    out << '\n';

    separator = "";
    for (const auto& character : characterProperties) {
        for (const auto& entry : character.second) {
            out << separator << narrow(character.first) << ':' << narrow(entry.first) << ':' << entry.second;
            separator = ",";
        }
    }
    out << '\n';

    const GameOptions& options = GameOptions::instance();
    out << (options.musicOn ? 1 : 0) << '\n' << floatToText(options.musicVolume) << '\n';
    out << (options.effectsOn ? 1 : 0) << '\n' << floatToText(options.effectsVolume) << '\n';
    out << (options.fullscreen ? 1 : 0) << '\n' << (options.stretchScreen ? 1 : 0) << '\n';
    return out.str();
}

void Game::loadText(const std::string& text) {
    std::istringstream in(text);
    std::string line = readLine(in);
    if (line.empty()) {
        bat::logWarning(L"NO FILE");
        return;
    }
    maxLevel = toInt(line);
    level = toInt(readLine(in));

    std::string part;
    std::istringstream checkpoint(readLine(in));
    if (std::getline(checkpoint, part, ',')) checkpointX = toFloat(part);
    if (std::getline(checkpoint, part, ',')) checkpointY = toFloat(part);

    cameraPathPoint = toInt(readLine(in));

    removedSubjects.clear();
    std::istringstream removed(readLine(in));
    while (std::getline(removed, part, ',')) removedSubjects.push_back(toInt(part));
    removedSubjects.sort();

    std::wstring itemsByCharacter = widen(readLine(in));
    std::wstring itemsByTeam = widen(readLine(in));
    conditions.deserialize(itemsByCharacter, itemsByTeam);

    std::istringstream percents(readLine(in));
    while (std::getline(percents, part, ',')) {
        std::istringstream entry(part);
        std::string key, value;
        std::getline(entry, key, ':');
        std::getline(entry, value, ':');
        coinPercents[toInt(key)] = toInt(value);
    }

    std::istringstream properties(readLine(in));
    while (std::getline(properties, part, ',')) {
        std::istringstream entry(part);
        std::string character, name, value;
        std::getline(entry, character, ':');
        std::getline(entry, name, ':');
        std::getline(entry, value, ':');
        characterProperties[widen(character)][widen(name)] = toInt(value);
    }

    GameOptions& options = GameOptions::instance();
    options.setMusicOn(toInt(readLine(in, 0x100)) != 0);
    options.setMusicVolume(toFloat(readLine(in, 0x100)));
    options.setEffectsOn(toInt(readLine(in, 0x100)) != 0);
    options.setEffectsVolume(toFloat(readLine(in, 0x100)));
    options.setFullscreen(toInt(readLine(in, 0x100)) != 0);
    options.setStretchScreen(toInt(readLine(in, 0x100)) != 0);
}

// 0x4a8510
void Game::load() {
    std::wstring path = savePath();
    bat::logWarning(L"PATH: " + path);
    if (path.empty()) return;
    std::string bytes, text;
    if (!bat::FileSystem::readFile(path, bytes)) return;
    for (char c : bytes) {
        if (c != '\r') text += c;
    }
    loadText(text);
}

// 0x4a9790
void Game::save() {
    if (!savesProgress) return;
    std::wstring path = savePath();
    if (path.empty()) return;
    std::string bytes;
    for (char c : saveText()) {     // the original writes in text mode: lines end in CR LF
        if (c == '\n') bytes += '\r';
        bytes += c;
    }
    bat::FileSystem::writeUserFile(path, bytes);
}

// 0x4aacc0
void Game::increaseProperty(const std::wstring& character, const std::wstring& property) {
    auto found = characterProperties.find(character);
    if (found == characterProperties.end()) {
        bat::logWarning(L"Warning!! Cannot find character: " + character);
    } else if (found->second.count(property) == 0) {
        bat::logWarning(L"Warning!! Cannot find property: " + property + L" for the character: " + character);
    } else {
        ++found->second[property];
        return;
    }
    characterProperties[character][property] = 1;
}

// 0x4ab000
void Game::decreaseProperty(const std::wstring& character, const std::wstring& property) {
    auto found = characterProperties.find(character);
    if (found == characterProperties.end()) {
        bat::logWarning(L"Warning!! Cannot find character: " + character);
        characterProperties[character][property] = 0;
        return;
    }
    auto entry = found->second.find(property);
    if (entry == found->second.end()) {
        bat::logWarning(L"Warning!! Cannot find property: " + property + L" for the character: " + character);
        found->second[property] = 1;  // original quirk: a missing number becomes 1, not 0
        return;
    }
    if (entry->second < 1) {
        bat::logWarning(L"Warning!! The property: " + property + L" for the character: " + character +
                        L" has less than 1");
        entry->second = 0;
    } else {
        --entry->second;
    }
}

// 0x4ab5e0
int Game::property(const std::wstring& character, const std::wstring& property) const {
    auto found = characterProperties.find(character);
    if (found == characterProperties.end()) {
        bat::logWarning(L"Warning!! Cannot find character: " + character);
        return 0;
    }
    auto entry = found->second.find(property);
    return entry == found->second.end() ? 0 : entry->second;
}

void Game::setProperty(const std::wstring& character, const std::wstring& property, int value) {
    characterProperties[character][property] = value;
}

// 0x480190
void Game::addRemovedSubject(int spawnNumber) {
    if (spawnNumber != -1) removedSubjects.push_back(spawnNumber);
}

// 0x4ab830
void Game::prepareRemovedSubjects() {
    removedSubjects.sort();
    removedSubjects.unique();
}

// 0x4801e0
bool Game::isNextRemovedSubject(int spawnNumber) const {
    return !removedSubjects.empty() && removedSubjects.front() == spawnNumber;
}

// 0x4ab740
void Game::skipRemovedSubject() {
    removedSubjects.push_back(removedSubjects.front());
    removedSubjects.pop_front();
}

// 0x4ab7c0
int Game::coinPercent(int levelNumber) const {
    auto found = coinPercents.find(levelNumber);
    return found == coinPercents.end() ? 0 : found->second;
}

// 0x4b09f0
void Game::startLevelWithCutscene(int number) {
    if (maxLevel < number) maxLevel = number;
    level = number;
    if (number < 1 || number > kLevelCount) return;
    LevelState::setNextMap(L"cutscene0" + std::to_wstring(number));
    bat::App::instance().requestState(L"LevelState");
}

// 0x4b5470
void Game::continueLevel(int number) {
    if (maxLevel < number) maxLevel = number;
    level = number;
    if (number < 1 || number > kLevelCount) return;
    LevelState::setNextMap(levelNames[number]);
    bat::App::instance().requestState(L"LevelState");
}

// 0x4ab860
void Game::setPaused(bool pause) {
    paused = pause;
    if (pause) bat::SoundManager::instance().suspendAll();
    else bat::SoundManager::instance().resumeAll();
}
