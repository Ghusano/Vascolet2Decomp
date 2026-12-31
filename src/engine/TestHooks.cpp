#include "engine/TestHooks.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <vector>
#include <windows.h>
#include <d3dx9.h>
#include <shellapi.h>
#include "engine/FileSystem.h"
#include "engine/Keyboard.h"
#include "engine/Log.h"
#include "engine/Settings.h"

namespace bat {
namespace testhooks {

namespace {

struct KeyChange { unsigned char code; bool down; };

struct {
    bool mute = false;
    bool scripted = false;                              // --fixed, --shots or --input
    bool hasSeed = false;
    unsigned seed = 0;
    unsigned long quitAfter = 0;                        // 0 = never
    std::wstring shotFolder;
    std::set<unsigned long> shotSteps;
    std::multimap<unsigned long, KeyChange> keyScript;
} options;

unsigned long stepNumber = 0;
unsigned long lastShot = 0;
unsigned char scriptedKeys[256] = {};

bool fail(const std::wstring& message) {
    std::fprintf(stderr, "error: %ls\n", message.c_str());
    std::fflush(stderr);
    return false;
}

bool parseSteps(const std::wstring& list) {
    const wchar_t* position = list.c_str();
    while (*position) {
        wchar_t* end;
        const unsigned long step = std::wcstoul(position, &end, 10);
        if (end == position || step == 0) return false;
        options.shotSteps.insert(step);
        position = *end == L',' ? end + 1 : end;
        if (*end && *end != L',') return false;
    }
    return !options.shotSteps.empty();
}

bool readKeyScript(const std::wstring& path) {
    FILE* file = _wfopen(path.c_str(), L"r");
    if (!file) return fail(L"cannot open " + path);
    char line[256];
    bool good = true;
    for (int number = 1; good && std::fgets(line, sizeof line, file); ++number) {
        unsigned long step;
        char action[16], name[64];
        const int fields = std::sscanf(line, "%lu %15s %63s", &step, action, name);
        if (fields <= 0 || line[0] == '#') {
            good = line[0] == '#' || line[std::strspn(line, " \t\r\n")] == '\0';
        } else {
            Key key;
            const bool down = std::strcmp(action, "down") == 0;
            good = fields == 3 && (down || std::strcmp(action, "up") == 0) && Keyboard::keyFromName(name, key);
            if (good) options.keyScript.insert({step, KeyChange{Keyboard::scanCode(key), down}});
        }
        if (!good) fail(path + L", line " + std::to_wstring(number));
    }
    std::fclose(file);
    return good;
}

}  // namespace

bool parseCommandLine(AppSettings& settings) {
    int count = 0;
    wchar_t** list = CommandLineToArgvW(GetCommandLineW(), &count);
    const std::vector<std::wstring> words(list + 1, list + count);
    LocalFree(list);

    size_t next = 0;
    auto hasValues = [&](size_t wanted) { return next + wanted <= words.size(); };
    while (next < words.size()) {
        const std::wstring option = words[next++];
        const size_t values = option == L"--shots" ? 2 : option == L"--mute" || option == L"--log" ? 0 : 1;
        if (!hasValues(values)) return fail(option + L" needs a value");
        if (option == L"--game") {
            FileSystem::setGameFolder(words[next]);
        } else if (option == L"--shots") {
            options.shotFolder = words[next];
            if (!parseSteps(words[next + 1])) return fail(L"--shots DIR N,N,...");
            options.scripted = true;
            settings.renderer.vsync = false;
        } else if (option == L"--fixed") {
            settings.fixedStep = true;
            settings.stepTime = static_cast<float>(std::wcstod(words[next].c_str(), nullptr));
            if (!(settings.stepTime > 0.0f && settings.stepTime <= 1.0f)) return fail(L"--fixed SECONDS (0 to 1)");
            options.scripted = true;
        } else if (option == L"--input") {
            if (!readKeyScript(words[next])) return false;
            options.scripted = true;
        } else if (option == L"--state") {
            settings.firstState = words[next];
        } else if (option == L"--level") {
            GlobalConfig::instance().startLevel = words[next];
        } else if (option == L"--quit-after") {
            options.quitAfter = std::wcstoul(words[next].c_str(), nullptr, 10);
            if (options.quitAfter == 0) return fail(L"--quit-after STEPS");
        } else if (option == L"--seed") {
            options.hasSeed = true;
            options.seed = std::wcstoul(words[next].c_str(), nullptr, 10);
        } else if (option == L"--mute") {
            options.mute = true;
        } else if (option == L"--log") {
            setLogToStderr(true);
        } else {
            return fail(L"unknown option " + option);
        }
        next += values;
    }
    return true;
}

bool muted() { return options.mute; }
bool ignoresFocus() { return options.scripted || options.quitAfter != 0; }
bool scriptsKeyboard() { return options.scripted; }

bool chooseSeed(unsigned& seed) {
    if (options.hasSeed) seed = options.seed;
    return options.hasSeed;
}

void beginStep() {
    ++stepNumber;
    const auto range = options.keyScript.equal_range(stepNumber);
    for (auto it = range.first; it != range.second; ++it) scriptedKeys[it->second.code] = it->second.down ? 0x80 : 0;
}

void applyKeys(unsigned char keys[256]) { std::memcpy(keys, scriptedKeys, sizeof scriptedKeys); }

bool finished() { return options.quitAfter != 0 && stepNumber >= options.quitAfter; }

void beforePresent(IDirect3DDevice9* device) {
    if (stepNumber == lastShot || options.shotSteps.count(stepNumber) == 0) return;
    lastShot = stepNumber;
    IDirect3DSurface9* picture = nullptr;
    if (FAILED(device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &picture))) return;
    wchar_t name[32];
    swprintf(name, 32, L"/shot_%06lu.png", stepNumber);
    const std::wstring path = options.shotFolder + name;
    if (FAILED(D3DXSaveSurfaceToFileW(path.c_str(), D3DXIFF_PNG, picture, nullptr, nullptr)))
        fail(L"cannot save " + path);
    picture->Release();
}

}  // namespace testhooks
}  // namespace bat
