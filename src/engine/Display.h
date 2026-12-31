// Display: the game window.
#pragma once
#include <string>
#include "engine/Settings.h"

struct HWND__;

namespace bat {

class Display {
public:
    explicit Display(const DisplaySettings& settings);  // 0x4c9c30, window: 0x4c9e80
    ~Display();                                 // 0x4c9d30
    static Display& instance() { return *current; }
    static bool exists() { return current != nullptr; }

    void processMessages();                     // 0x4c9dc0: waits for a message while the program is paused
    void show();                                // 0x4ca5f0
    void toggleFullscreen();                    // 0x4ca610: takes effect at the next processMessages
    void applyTitle();                          // 0x4ca6a0

    // Middle of the picture, as the original computes it (whole pixels).
    float halfGameWidth() const { return static_cast<float>(gameWidth >> 1); }
    float halfGameHeight() const { return static_cast<float>(gameHeight >> 1); }

    unsigned gameWidth, gameHeight;             // +0x04: size of the picture the game draws (512x384)
    unsigned windowWidth, windowHeight;         // +0x0c: wanted size of the window's inside
    unsigned fullscreenWidth, fullscreenHeight; // +0x14
    unsigned outputWidth = 0, outputHeight = 0; // +0x1c: real size
    bool fullscreen;                            // +0x24
    std::wstring title;                         // +0x28
    HWND__* window = nullptr;                   // +0x68

private:
    friend struct WindowProcedure;
    void createWindow();                                        // 0x4c9e80
    void computeWindowRect(unsigned size[2], int position[2]);  // 0x4ca340
    void applyWindowMode(bool toggle);                          // 0x4ca6d0

    std::wstring className;                     // +0x48
    bool canToggle = true;                      // +0x88: false while a toggle is waiting
    bool displayModeChanged = false;            // +0x89
    bool acceptsClick = true;                   // +0x8a: false for the click that activates the window
    bool clicking = false;                      // +0x8b: a press arrived in this round of messages
    static Display* current;                    // 0x5abfb4
};

}  // namespace bat
