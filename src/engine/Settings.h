// Start-up settings, with the values the original uses.
#pragma once
#include <string>
#include "engine/Types.h"

namespace bat {

class AppEvents;

struct DisplaySettings {            // AppSettings+0x88
    unsigned gameWidth = 512;       // size of the picture the game draws
    unsigned gameHeight = 384;
    unsigned windowWidth = 800;
    unsigned windowHeight = 600;
    unsigned fullscreenWidth = 0;   // 0 = size of the desktop
    unsigned fullscreenHeight = 0;
    bool fullscreen = false;
    std::wstring title = L"La F\u00f3rmula Secreta";
    // The rebuild's own window class; the original's is different, so both can run side by side.
    std::wstring className = L"Vascolet2Rebuild";
};

struct RendererSettings {           // AppSettings+0xe4
    bool vsync = true;              // +0x04
    bool keepAspect = true;         // +0x05: black bars instead of a stretched picture
    Color borderColor{0, 0, 0, 1};  // +0x08
    Color clearColor{0, 0, 0, 1};   // +0x18
    bool sharpScaling = false;      // +0x28: false = the finished picture is scaled with linear filtering
};

struct AudioSettings {              // AppSettings+0x128
    unsigned channels = 8;
    float musicVolume = 0.5f;
    float effectsVolume = 0.5f;
    float musicMaster = 1.0f;
    float effectsMaster = 1.0f;
    bool softwareDevice = true;     // OpenAL's "Generic Software" device
    unsigned decodeBufferSize = 0x8000;
};

// 0x401420 (defaults) and 0x401000 (the game's choices)
struct AppSettings {
    std::wstring firstState = L"LoadingState";  // +0x08
    bool fixedStep = false;         // +0x24: false = step by the real time that passed
    float maxFrameTime = 1.0f / 30.0f;          // +0x28: longer frames slow the game down
    float maxStep = 1.0f / 30.0f;   // +0x2c
    float stepTime = 1.0f / 60.0f;  // +0x30: only for fixedStep
    float timeScale = 1.0f;         // +0x34
    float fadeInTime = 0.8f;        // +0x38
    float fadeOutTime = 0.8f;       // +0x3c
    unsigned maxFps = 100;          // +0x40
    unsigned keyBufferSize = 50;    // +0x44
    AppEvents* events = nullptr;    // +0x48: owned by App
    DisplaySettings display;
    RendererSettings renderer;
    AudioSettings audio;
};

// Developer switches (0x5abf64), all at the values of the released game.
struct GlobalConfig {
    bool showDebugPositions = false;    // +0x04
    bool slowMotionKey = false;         // +0x05: key 1 slows time down
    bool showBenchmark = false;         // +0x06: frames per second (not rebuilt)
    bool unknown07 = true;              // +0x07
    bool unknown08 = false;             // +0x08
    bool smallWindow = false;           // +0x09: 512x384 window
    bool startWithMenu = true;          // +0x0a: false = LoadingState goes straight to LevelState
    bool unknown0b = false;             // +0x0b
    bool unknown0c = true;              // +0x0c

    std::wstring startLevel;            // rebuild only: --level NAME, empty = normal start

    static GlobalConfig& instance();
};

}  // namespace bat
