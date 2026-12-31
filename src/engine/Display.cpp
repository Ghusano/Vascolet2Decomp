#include "engine/Display.h"
#include <windows.h>
#include "engine/App.h"
#include "engine/FileSystem.h"
#include "engine/Keyboard.h"
#include "engine/Log.h"
#include "engine/MathUtil.h"
#include "engine/Mouse.h"
#include "engine/TestHooks.h"

namespace bat {

namespace {

constexpr UINT kToggleFullscreen = WM_USER;             // 0x400
constexpr UINT kDisplayModeChanged = WM_USER + 1;       // 0x401
constexpr DWORD kWindowStyle = WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;   // 0x10ca0000
constexpr DWORD kFullscreenStyle = WS_VISIBLE | WS_POPUP | WS_EX_TOPMOST;               // 0x90000008

DWORD windowStyle(bool fullscreen) { return fullscreen ? kFullscreenStyle : kWindowStyle; }

// The original's icon is resource 1 of its program. It is read from the installed game, not copied.
HICON loadIcon(int size) {
    HMODULE program = LoadLibraryExW(FileSystem::resolve(L"vascolet2.exe").c_str(), nullptr, LOAD_LIBRARY_AS_DATAFILE);
    if (!program) return nullptr;
    HICON icon = static_cast<HICON>(LoadImageW(program, MAKEINTRESOURCEW(1), IMAGE_ICON, size, size, 0));
    FreeLibrary(program);
    return icon;
}

}  // namespace

struct WindowProcedure {
    static LRESULT CALLBACK handle(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
};

Display* Display::current = nullptr;

// 0x4c9c30
Display::Display(const DisplaySettings& settings)
    : gameWidth(settings.gameWidth), gameHeight(settings.gameHeight), windowWidth(settings.windowWidth),
      windowHeight(settings.windowHeight), fullscreenWidth(settings.fullscreenWidth),
      fullscreenHeight(settings.fullscreenHeight), fullscreen(settings.fullscreen), title(settings.title),
      className(settings.className) {
    current = this;
    createWindow();
}

// 0x4c9d30
Display::~Display() {
    if (window) DestroyWindow(window);
    UnregisterClassW(className.c_str(), GetModuleHandleW(nullptr));
    current = nullptr;
}

// 0x4c9e80
void Display::createWindow() {
    WNDCLASSEXW info = {};
    info.cbSize = sizeof info;
    info.style = CS_HREDRAW | CS_VREDRAW;
    info.lpfnWndProc = WindowProcedure::handle;
    info.hInstance = GetModuleHandleW(nullptr);
    info.hIcon = loadIcon(32);
    info.hIconSm = loadIcon(16);
    info.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
    info.hbrBackground = CreateSolidBrush(0);
    info.lpszClassName = className.c_str();
    RegisterClassExW(&info);

    unsigned size[2];
    int position[2];
    computeWindowRect(size, position);
    window = CreateWindowExW(0, className.c_str(), title.c_str(), windowStyle(fullscreen), position[0], position[1],
                             size[0], size[1], nullptr, nullptr, info.hInstance, nullptr);
    if (!window) logWarning(L"The window could not be created");
}

// 0x4ca340
void Display::computeWindowRect(unsigned size[2], int position[2]) {
    const unsigned screenWidth = GetSystemMetrics(SM_CXSCREEN), screenHeight = GetSystemMetrics(SM_CYSCREEN);
    if (fullscreen) {
        size[0] = fullscreenWidth ? fullscreenWidth : screenWidth;
        size[1] = fullscreenWidth ? fullscreenHeight : screenHeight;
        position[0] = position[1] = 0;
        outputWidth = size[0];
        outputHeight = size[1];
        return;
    }
    RECT rect = {0, 0, static_cast<LONG>(windowWidth), static_cast<LONG>(windowHeight)};
    AdjustWindowRect(&rect, kWindowStyle, FALSE);
    const unsigned fullWidth = rect.right - rect.left, fullHeight = rect.bottom - rect.top;
    size[0] = fullWidth;
    size[1] = fullHeight;
    outputWidth = windowWidth;
    outputHeight = windowHeight;
    if (fullWidth > screenWidth || fullHeight > screenHeight) {
        // Too big for the screen: 90% of it, in the same proportions.
        const float aspect = static_cast<float>(fullWidth) / static_cast<float>(fullHeight);
        if (fullWidth < fullHeight) {
            size[1] = static_cast<unsigned>(math::floor(static_cast<float>(screenHeight) * 0.9f));
            size[0] = static_cast<unsigned>(math::floor(static_cast<float>(size[1]) * aspect));
        } else {
            size[0] = static_cast<unsigned>(math::floor(static_cast<float>(screenWidth) * 0.9f));
            size[1] = static_cast<unsigned>(math::floor(static_cast<float>(size[0]) / aspect));
        }
        outputWidth = size[0] - (fullWidth - windowWidth);
        outputHeight = size[1] - (fullHeight - windowHeight);
    }
    position[0] = static_cast<int>((screenWidth >> 1) - (size[0] >> 1));
    position[1] = static_cast<int>((screenHeight >> 1) - (size[1] >> 1));
}

// 0x4c9dc0
void Display::processMessages() {
    MSG message = {};
    bool quit = false;
    auto dispatch = [&] {
        if (message.message == WM_QUIT) quit = true;
        TranslateMessage(&message);
        DispatchMessageW(&message);
    };
    if (!App::instance().active) {
        if (GetMessageW(&message, nullptr, 0, 0) > 0) dispatch();
        else quit = true;
    } else {
        if (displayModeChanged) {
            displayModeChanged = false;
            if (window) PostMessageW(window, kDisplayModeChanged, 0, 0);
        }
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) dispatch();
    }
    clicking = false;
    if (quit || !window) App::instance().running = false;
}

// 0x4ca5f0
void Display::show() {
    ShowWindow(window, SW_SHOW);
    UpdateWindow(window);
}

// 0x4ca610
void Display::toggleFullscreen() {
    if (!canToggle) return;
    canToggle = false;
    PostMessageW(window, kToggleFullscreen, 0, 0);
}

// 0x4ca6a0
void Display::applyTitle() { SetWindowTextW(window, title.c_str()); }

// 0x4ca6d0
void Display::applyWindowMode(bool toggle) {
    App& app = App::instance();
    app.releaseDevice();
    if (toggle) fullscreen = !fullscreen;
    unsigned size[2];
    int position[2];
    computeWindowRect(size, position);
    app.restoreDevice();
    SetWindowLongW(window, GWL_STYLE, windowStyle(fullscreen));
    SetWindowPos(window, fullscreen ? HWND_TOP : HWND_NOTOPMOST, position[0], position[1], size[0], size[1],
                 SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    if (toggle) app.notifyFullscreenChanged(fullscreen);
    app.skipElapsedTime();
}

// 0x4c9fd0
LRESULT CALLBACK WindowProcedure::handle(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (!App::exists() || !App::instance().running || !Display::exists())
        return DefWindowProcW(window, message, wParam, lParam);
    App& app = App::instance();
    Display& display = Display::instance();

    switch (message) {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_PAINT:
        app.draw();
        ValidateRect(window, nullptr);
        return 0;
    case WM_CLOSE:
        DestroyWindow(window);
        display.window = nullptr;
        return 0;
    case WM_SIZE:
        if (wParam == SIZE_MINIMIZED) app.pause(true);
        else app.unpause(true);
        break;
    case WM_SYSCOMMAND:
        if (wParam == SC_MINIMIZE) app.pause(true);
        else if (wParam == SC_RESTORE) app.unpause(true);
        break;
    case WM_ACTIVATE:
        if (LOWORD(wParam) == WA_CLICKACTIVE) display.acceptsClick = false;
        break;
    case WM_ACTIVATEAPP:
        if (wParam == TRUE) app.unpause(false);
        else app.pause(display.fullscreen);
        break;
    case WM_ENTERSIZEMOVE:
        app.pause(false);
        break;
    case WM_EXITSIZEMOVE:
        app.unpause(false);
        break;
    case WM_DISPLAYCHANGE:
        display.displayModeChanged = true;
        return 0;
    case WM_CHAR:
        if (KeyPressBuffer* buffer = KeyPressBuffer::instance())
            if (buffer->enabled) buffer->push(static_cast<wchar_t>(wParam));
        return 0;
    case WM_LBUTTONDOWN:
        if (display.acceptsClick) {
            display.clicking = true;
            SetCapture(window);
            Mouse::instance().buttonDown(0);
        }
        return 0;
    case WM_LBUTTONUP:
        if (display.acceptsClick) {
            ReleaseCapture();
            Mouse::instance().buttonUp(0, display.clicking);
        }
        display.acceptsClick = true;
        return 0;
    case kToggleFullscreen:
        display.canToggle = true;
        display.applyWindowMode(true);
        return 0;
    case kDisplayModeChanged:
        display.applyWindowMode(false);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

}  // namespace bat
