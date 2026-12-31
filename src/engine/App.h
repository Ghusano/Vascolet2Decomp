// App: the main loop, the current screen and the fades between screens.
#pragma once
#include <memory>
#include <string>
#include "engine/AppState.h"
#include "engine/Audio.h"
#include "engine/Camera.h"
#include "engine/Display.h"
#include "engine/Keyboard.h"
#include "engine/Mouse.h"
#include "engine/Renderer.h"
#include "engine/Settings.h"
#include "engine/Texture.h"
#include "engine/Timer.h"

namespace bat {

// Black fade between screens (App+0x358). The engine only counts; screens show `alpha` with a sprite of their own.
struct ScreenFade {
    enum State { FadingIn = 0, FadedIn = 1, FadingOut = 2, FadedOut = 3, Idle = 4 };

    void set(State newState);                   // 0x4c7940
    void update(float dt);                      // 0x4c78c0

    State state = Idle;                         // +0x00
    float alpha = 0.0f;                         // +0x04: 0 = screen visible, 1 = black
    float time = 0.0f;                          // +0x08
    float inTime = 0.8f;                        // +0x0c
    float outTime = 0.8f;                       // +0x10
};

using StateFactory = AppState* (*)(const std::wstring& name, DisplayObject* layer);

class App {
public:
    explicit App(const AppSettings& settings);  // 0x4b8df0
    ~App();                                     // 0x4b9290
    static App& instance() { return *current; }
    static bool exists() { return current != nullptr; }

    // Screens are created by name. Register them before the App is created (REGISTER_APP_STATE below).
    static bool registerState(const std::wstring& name, StateFactory factory);

    void run();                                 // 0x4b9690
    void quit() { running = false; }
    bool isReady() const { return ready; }      // false: the window or Direct3D could not be created
    float secondsSinceStart() const { return timer->sinceStart(); }

    void requestState(const std::wstring& name) { nextState = name; }   // fade out, change, fade in
    void requestPopup(const std::wstring& name) { nextPopup = name; }   // second screen on top of the current one
    void requestClosePopup() { closePopupRequested = true; }
    float transition() const { return fade.alpha; }     // +0x35c: 0 when no fade is running

    void draw();                                // 0x4b9c60
    bool releaseDevice();                       // 0x4b9e20
    bool restoreDevice();                       // 0x4b9ea0
    void pause(bool minimized);                 // 0x4b9f10
    void unpause(bool minimized);               // inlined in the window procedure 0x4c9fd0
    void skipElapsedTime();                     // 0x4b9fe0: the time until now does not count
    void notifyFullscreenChanged(bool fullscreen);      // end of 0x4ca6d0

    float timeScale;                            // +0x18
    bool running = false;                       // +0x29
    bool active = true;                         // +0x2a: false while paused by the window
    bool closePopupRequested = false;           // +0x2b
    DisplayObject stateLayer;                   // +0x30: moves with the camera
    DisplayObject popupLayer;                   // +0xc4: fixed
    DisplayObject overlayLayer;                 // +0x158: fixed, on top
    DisplayObject cursorLayer;                  // +0x1ec
    DisplayObject pauseLayer;                   // +0x280: replaces the cursor while paused
    AppEvents* events = nullptr;                // +0x314
    AppState* state = nullptr;                  // +0x318
    AppState* popup = nullptr;                  // +0x31c
    std::wstring nextState;                     // +0x320
    std::wstring nextPopup;                     // +0x33c
    ScreenFade fade;                            // +0x358

private:
    void step(float dt);                        // 0x4b98b0
    void checkStateChange();                    // 0x4b9ab0
    void changeState();                         // 0x4b9b30
    void openState(const std::wstring& name);   // 0x4b94b0
    void openPopup(const std::wstring& name);   // 0x4b9570
    void closePopup();                          // 0x4b9630
    static AppState* createState(const std::wstring& name, DisplayObject* layer);

    bool fixedStep;                             // +0x08
    float maxFrameTime;                         // +0x0c
    float maxStep;                              // +0x10
    float stepTime;                             // +0x14
    float minFrameTime;                         // +0x20
    float frameTime = 0.0f;                     // +0x24
    bool ready = false;
    bool eventsStarted = false;                 // +0x28
    bool timeIsValid = false;                   // +0x2c: cleared by skipElapsedTime

    // Created by the platform configuration (0x4c8890) and the App, destroyed in the reverse order.
    std::unique_ptr<Timer> timer;
    std::unique_ptr<Display> display;
    std::unique_ptr<Renderer> renderer;
    std::unique_ptr<TextureManager> textures;
    std::unique_ptr<Keyboard> keyboard;
    std::unique_ptr<MouseDispatcher> mouseDispatcher;
    std::unique_ptr<Mouse> mouse;
    std::unique_ptr<Audio> audio;
    std::unique_ptr<SoundManager> sounds;
    std::unique_ptr<Camera> camera;
    std::unique_ptr<KeyPressBuffer> keyBuffer;

    static App* current;                        // 0x5abfa4
};

// Put in the .cpp of a screen: REGISTER_APP_STATE(LoadingState). The constructor must take (name, layer).
#define REGISTER_APP_STATE(Class)                                                                              \
    static const bool registered##Class = ::bat::App::registerState(                                           \
        L"" #Class, [](const std::wstring& name, ::bat::DisplayObject* layer) -> ::bat::AppState* {            \
            return new Class(name, layer);                                                                     \
        });

}  // namespace bat
