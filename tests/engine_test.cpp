// Checks of the engine that need no window:  bash build.sh test
#include <cstdio>
#include <cstdlib>
#include <windows.h>
#include "engine/Audio.h"
#include "engine/FileSystem.h"
#include "engine/Keyboard.h"
#include "engine/MathUtil.h"
#include "engine/Motion.h"
#include "engine/Log.h"
#include "engine/Random.h"
#include "engine/Settings.h"

using bat::FileSystem;

static int failures = 0;

static void check(bool good, const char* what) {
    std::printf("%s %s\n", good ? "ok    " : "FAILED", what);
    if (!good) ++failures;
}

static std::wstring forwardSlashes(std::wstring path) {
    for (wchar_t& c : path) if (c == L'\\') c = L'/';
    return path;
}

static bool onDisk(const std::wstring& path) { return GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES; }

// Every write must be refused and leave nothing behind. The targets have names that nobody uses, so that even a
// broken check could not damage a real save.
static void testWriteProtection() {
    const std::wstring user = FileSystem::userFolder();
    const std::wstring appData = _wgetenv(L"APPDATA");
    check(forwardSlashes(user) == forwardSlashes(appData) + L"/Vascolet2-Rebuild", "user folder is %APPDATA%/Vascolet2-Rebuild");

    const std::wstring forbidden[] = {
        appData + L"/Batovi/rebuild-write-test.tmp",
        appData + L"/rebuild-write-test.tmp",
        user + L"/../rebuild-write-test.tmp",
        user + L"/../Batovi/rebuild-write-test.tmp",
        user + L"\\x\\..\\..\\rebuild-write-test.tmp",
        user + L"-other.tmp",                       // same beginning, different folder
        FileSystem::gameFolder() + L"/rebuild-write-test.tmp",
        L"rebuild-write-test.tmp",                  // relative: would be the game or current folder
        user + L"/no-such-folder/rebuild-write-test.tmp",
        user,
        L"",
    };
    for (const std::wstring& path : forbidden) {
        const bool existed = !path.empty() && onDisk(path);
        const bool written = FileSystem::writeUserFile(path, "x");
        const bool created = FileSystem::createDirectory(path);
        const bool deleted = path == user ? false : FileSystem::deleteFile(path);
        char text[600];
        std::snprintf(text, sizeof text, "refused: \"%ls\"", path.c_str());
        check(!written && !created && !deleted && (path.empty() || onDisk(path) == existed), text);
    }

    const std::wstring folder = user + L"/engine-test";
    const std::wstring file = folder + L"/file.tmp";
    check(FileSystem::createDirectory(folder), "a folder inside the user folder can be created");
    check(FileSystem::writeUserFile(file, std::string("a\0b\r\n", 5)), "a file inside it can be written");
    std::string bytes;
    check(FileSystem::readFile(file, bytes) && bytes == std::string("a\0b\r\n", 5), "and read back unchanged");
    check(FileSystem::deleteFile(file) && !FileSystem::exists(file), "and deleted");
    RemoveDirectoryW(folder.c_str());
}

static void testNumbers() {
    bat::Random::seed(1);
    check(bat::Random::next() == 41 && bat::Random::next() == 18467 && bat::Random::next() == 6334,
          "random numbers are those of Visual C++");
    check(bat::math::floor(-0.5f) == -1.0f && bat::math::round(2.5f) == 3.0f, "floor and round");
    check(bat::math::easeInOutCubic(0.0f) == 0.0f && bat::math::easeInOutCubic(0.5f) == 0.5f &&
          bat::math::easeInOutCubic(1.0f) == 1.0f, "easing");
    const bat::Transform t = bat::math::makeTransform(bat::Vec2{2.0f, 3.0f}, 0.7f, bat::Vec2{10.0f, 20.0f});
    bat::Transform back;
    back.tx = -10.0f;
    back.ty = -20.0f;
    bat::math::rotate(back, -0.7f);
    bat::math::scale(back, 1.0f / 2.0f, 1.0f / 3.0f);
    const bat::Vec2 p = bat::math::apply(back, bat::math::apply(t, bat::Vec2{5.0f, -4.0f}));
    check(bat::math::abs(p.x - 5.0f) < 0.0001f && bat::math::abs(p.y + 4.0f) < 0.0001f, "transform and its inverse");

    bat::AxisMotion axis;
    axis.acceleration = 100.0f;
    axis.maxSpeed = 5.0f;
    axis.step(0.1f);
    check(axis.velocity == 5.0f && axis.position == 0.5f, "motion respects the speed limit");
    axis.acceleration = 0.0f;
    axis.friction = 1000.0f;
    axis.step(0.1f);
    check(axis.velocity == 0.0f, "friction stops the motion");
    check(bat::Keyboard::scanCode(bat::Key::Up) == 0xc8 && bat::Keyboard::scanCode(bat::Key::Enter) == 0x1c &&
          bat::Keyboard::scanCode(bat::Key::MediaSelect) == 0xed, "key codes");
}

// First .ogg file of a folder of the installed game, or empty.
static std::wstring firstSound(const std::wstring& folder) {
    WIN32_FIND_DATAW entry;
    HANDLE search = FindFirstFileW((FileSystem::resolve(folder) + L"/*.ogg").c_str(), &entry);
    if (search == INVALID_HANDLE_VALUE) return std::wstring();
    FindClose(search);
    return folder + L"/" + entry.cFileName;
}

// Plays real sounds of the game at volume 0. Skipped (not failed) on a computer without a sound device.
static void testAudio() {
    bat::SoundManager manager;
    bat::AudioSettings settings;
    settings.effectsVolume = settings.musicVolume = 0.0f;
    bat::Audio audio(settings);
    if (!audio.enabled) {
        std::printf("SKIPPED audio: no sound device\n");
        return;
    }
    check(audio.sources.size() == 8, "8 channels");

    bat::AudioBufferDesc desc;
    desc.fileName = firstSound(L"assets/audio/fx/win");
    bat::AudioBuffer* buffer = audio.createBuffer(desc);
    check(buffer->handle != 0, "an effect is decoded");
    bat::Sound* sound = audio.createSound(buffer);
    sound->play(false);
    check(sound->state == bat::Sound::Playing && sound->source != 0, "it starts");
    manager.suspendAll();
    check(sound->state == bat::Sound::Paused, "suspendAll pauses it");
    manager.resumeAll();
    check(sound->state == bat::Sound::Playing, "resumeAll continues it");
    for (int i = 0; i < 1000 && sound->state == bat::Sound::Playing; ++i) {
        Sleep(10);
        manager.update(0.01f);
    }
    check(sound->state == bat::Sound::Stopped && sound->source == 0, "it ends by itself and frees its channel");

    bat::Sound* many[9];
    for (bat::Sound*& one : many) {
        one = audio.createSound(buffer);
        one->play(true);
    }
    check(many[7]->source != 0 && many[8]->source == 0, "the ninth sound at once is not played");
    many[0]->fadeOut(0.5f);
    manager.update(0.25f);
    const bool halfway = many[0]->state == bat::Sound::Playing;
    manager.update(0.3f);
    check(halfway && many[0]->state == bat::Sound::Stopped, "a fade ends with a stop");
    for (bat::Sound*& one : many) manager.destroy(one);
    manager.destroy(sound);
    check(sound == nullptr, "destroy clears the pointer");
    delete buffer;

    desc.kind = bat::SoundKind::Music;
    desc.fileName = firstSound(L"assets/audio/music/win");
    buffer = audio.createBuffer(desc);
    check(buffer->handle != 0, "a piece of music is decoded");
    delete buffer;
}

int main() {
    bat::setLogToStderr(true);
    testWriteProtection();
    testNumbers();
    testAudio();
    std::printf("%d failed\n", failures);
    return failures ? 1 : 0;
}
