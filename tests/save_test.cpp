// Reads a save file, writes it again and compares the bytes. Usage: save_test SAMPLE.SAV TEMP_FOLDER
// Link it with Game, GameOptions, StageConditions and Log ONLY. Do not add engine/FileSystem.cpp: its userFolder()
// creates a folder in the real %APPDATA%. The FileSystem below stays inside TEMP_FOLDER.
#include <cstdio>
#include <cstdlib>
#include <direct.h>
#include <fstream>
#include <io.h>
#include <iterator>
#include <memory>
#include <new>
#include <string>
#include "engine/App.h"
#include "engine/Audio.h"
#include "engine/Display.h"
#include "engine/FileSystem.h"
#include "engine/Renderer.h"
#include "ui/Game.h"
#include "ui/GameOptions.h"
#include "ui/Screens.h"

// --- Stand-ins for the window, the renderer and the sound card: zeroed memory that is never drawn or played ---
namespace {
alignas(16) char fakeAudio[sizeof(bat::Audio)];
alignas(16) char fakeRenderer[sizeof(bat::Renderer)];
alignas(16) char fakeDisplay[sizeof(bat::Display)];
alignas(16) char fakeApp[sizeof(bat::App)];
alignas(16) char fakeSounds[sizeof(bat::SoundManager)];
int fullscreenToggles = 0;
}
bat::Audio* bat::Audio::current = reinterpret_cast<bat::Audio*>(fakeAudio);
bat::Renderer* bat::Renderer::current = reinterpret_cast<bat::Renderer*>(fakeRenderer);
bat::Display* bat::Display::current = reinterpret_cast<bat::Display*>(fakeDisplay);
bat::App* bat::App::current = reinterpret_cast<bat::App*>(fakeApp);
bat::SoundManager* bat::SoundManager::current = reinterpret_cast<bat::SoundManager*>(fakeSounds);
void bat::SoundManager::suspendAll() {}
void bat::SoundManager::resumeAll() {}
void bat::SoundManager::updateVolumes() {}
void bat::Display::toggleFullscreen() { ++fullscreenToggles; fullscreen = !fullscreen; }

static std::wstring testUserFolder;     // TEMP_FOLDER/Vascolet2-Rebuild
static bool insideTestFolder(const std::wstring& path) {
    return !testUserFolder.empty() && path.find(L"..") == std::wstring::npos &&
           path.compare(0, testUserFolder.size() + 1, testUserFolder + L"/") == 0;
}
const std::wstring& bat::FileSystem::userFolder() { return testUserFolder; }
bool bat::FileSystem::exists(const std::wstring& path) { return _waccess(path.c_str(), 0) == 0; }
bool bat::FileSystem::createDirectory(const std::wstring& path) {
    return insideTestFolder(path) && _wmkdir(path.c_str()) == 0;
}
bool bat::FileSystem::readFile(const std::wstring& path, std::string& bytes) {
    FILE* file = insideTestFolder(path) ? _wfopen(path.c_str(), L"rb") : nullptr;
    if (!file) return false;
    bytes.clear();
    for (int c; (c = std::fgetc(file)) != EOF;) bytes += static_cast<char>(c);
    std::fclose(file);
    return true;
}
bool bat::FileSystem::writeUserFile(const std::wstring& path, const std::string& bytes) {
    FILE* file = insideTestFolder(path) ? _wfopen(path.c_str(), L"wb") : nullptr;
    if (!file) return false;
    std::fwrite(bytes.data(), 1, bytes.size(), file);
    return std::fclose(file) == 0;
}

bool LevelState::continuing = false;
void LevelState::setNextMap(const std::wstring&) {}

namespace {

int failures = 0;

void check(bool ok, const char* what) {
    std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) ++failures;
}

std::string toFile(const std::string& text) {
    std::string bytes;
    for (char c : text) {
        if (c == '\n') bytes += '\r';
        bytes += c;
    }
    return bytes;
}

std::string toText(const std::string& bytes) {
    std::string text;
    for (char c : bytes) {
        if (c != '\r') text += c;
    }
    return text;
}

std::string readAll(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 3) {
        std::puts("usage: save_test SAMPLE.SAV TEMP_FOLDER");
        return 2;
    }
    const std::string temp = argv[2];
    const std::string user = temp + "/Vascolet2-Rebuild";
    testUserFolder.assign(user.begin(), user.end());
    _wmkdir(testUserFolder.c_str());

    auto options = std::make_unique<GameOptions>();
    auto resetOptions = [&options] {     // the old object must go first: it clears the shared pointer
        options.reset();
        options = std::make_unique<GameOptions>();
    };

    // 1. The sample, read and written again
    std::string sample = readAll(argv[1]);
    check(!sample.empty(), "sample file can be read");
    {
        Game game;
        game.loadText(toText(sample));
        std::string written = toFile(game.saveText());
        std::string outPath = std::string(argv[2]) + "/save_roundtrip.sav";
        std::ofstream(outPath, std::ios::binary) << written;
        check(readAll(outPath) == sample, "sample -> game -> file gives the same bytes");
        std::printf("      %u bytes, level %d of %d, %d lives, coins of level 1: %d%%\n",
                    static_cast<unsigned>(sample.size()), game.level, game.maxLevel, game.lives(), game.coinPercent(1));
    }

    // 2. A new game
    resetOptions();
    {
        Game game;
        check(game.saveText() == "1\n0\n0,0\n-1\n\n\n\n\nGame:lives:5\n1\n0.5\n1\n0.5\n0\n0\n", "new game");
    }

    // 3. Every field filled in
    const std::string full =
        "3\n2\n1234.5,96\n4\n3,7,12\nVascolet:Coin:12,Vascolet:RedKey:1\n0:Coin:12,0:RedKey:1\n1:36,2:35\n"
        "Game:lives:3\n0\n0.3\n1\n1\n1\n1\n";
    {
        Game game;
        game.loadText(full);
        check(game.saveText() == full, "file with every field filled in");
        check(game.conditions.itemCount(0, L"Coin") == 12, "items by team are on line 7");
        check(game.conditions.characterItemCount(L"Vascolet", L"Coin") == 12, "items by character are on line 6");
        check(fullscreenToggles == 1, "full screen is switched on once");

        game.totalCoins = 24;   // 12 of 24 = 50%, better than the stored 35%
        game.saveText();
        check(game.coinPercent(2) == 50, "a better coin result replaces the old one");
        game.totalCoins = 100;
        game.saveText();
        check(game.coinPercent(2) == 50, "a worse coin result is ignored");
    }

    // 4. Starting over and finishing a level
    {
        Game game;
        game.loadText(full);
        game.isLevel = true;
        game.finishLevel();
        check(game.level == 3 && game.maxLevel == 3 && game.checkpointX == 0.0f && game.removedSubjects.empty(),
              "finishing level 2 leads to level 3");
        game.resetAll();
        check(game.level == 0 && game.maxLevel == 3 && game.lives() == 5, "after a game over: 5 lives, levels stay open");
    }

    // 5. save() and load()
    {
        const std::string file = user + "/Batovi/Vascolet2/save.sav";
        resetOptions();
        {
            Game game;
            game.loadText(toText(sample));
            game.save();
        }
        check(readAll(file) == sample, "save() writes the same bytes below the user folder");
        check(readAll(temp + "/Batovi/Vascolet2/save.sav").empty(), "nothing is written next to the user folder");
        Game game;
        game.load();
        check(toFile(game.saveText()) == sample, "load() reads it back");
        game.savesProgress = false;
        game.resetAll();
        game.save();
        check(readAll(file) == sample, "maps without saving leave the file alone");

        // The guard in Game: a user folder that is %APPDATA% itself is refused.
        _putenv_s("APPDATA", user.c_str());
        game.savesProgress = true;
        game.save();
        check(readAll(file) == sample, "save() refuses %APPDATA% itself");
    }

    std::printf("%d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}
