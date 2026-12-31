// Start of the program (0x41f070).
#include <ctime>
#include <memory>
#include <windows.h>
#include "assets/Events.h"
#include "engine/App.h"
#include "engine/Random.h"
#include "engine/TestHooks.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    bat::AppSettings settings;
    if (!bat::testhooks::parseCommandLine(settings)) return 2;
    if (bat::GlobalConfig::instance().smallWindow) {
        settings.display.windowWidth = settings.display.gameWidth;
        settings.display.windowHeight = settings.display.gameHeight;
    }

    // Only one copy at a time: a second start brings the first one to the front.
    if (!bat::testhooks::ignoresFocus()) {
        CreateMutexW(nullptr, FALSE, settings.display.className.c_str());
        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            if (HWND other = FindWindowW(settings.display.className.c_str(), nullptr)) {
                SetForegroundWindow(other);
                ShowWindow(other, SW_RESTORE);
            }
            return 0;
        }
    }

    unsigned seed = static_cast<unsigned>(std::time(nullptr));
    bat::testhooks::chooseSeed(seed);
    bat::Random::seed(seed);

    settings.events = new Events;       // App deletes it
    auto app = std::make_unique<bat::App>(settings);
    if (!app->isReady()) {
        app.reset();
        if (!bat::testhooks::ignoresFocus())
            MessageBoxW(nullptr, L"The game could not be started.", settings.display.title.c_str(), MB_ICONERROR);
        return 1;
    }
    app->run();
    return 0;
}
