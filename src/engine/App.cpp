#include "engine/App.h"
#include <map>
#include "engine/Log.h"
#include "engine/TestHooks.h"

namespace bat {

// --- ScreenFade ---

// 0x4c7940
void ScreenFade::set(State newState) {
    state = newState;
    switch (newState) {
    case FadingIn:  time = 0.0f;    alpha = 1.0f; break;
    case FadedIn:   time = inTime;  alpha = 0.0f; break;
    case FadedOut:  time = outTime; alpha = 1.0f; break;
    case FadingOut:
    case Idle:      time = 0.0f;    alpha = 0.0f; break;
    }
}

// 0x4c78c0
void ScreenFade::update(float dt) {
    if (state == FadingIn) {
        time += dt;
        if (inTime < time) set(FadedIn);
        else alpha = (inTime - time) / inTime;
    } else if (state == FadingOut) {
        time += dt;
        if (outTime < time) set(FadedOut);
        else alpha = time / outTime;
    }
}

// --- Creation of screens ---

App* App::current = nullptr;

// 0x5ac040. Created at the first use: screens register themselves before main() starts.
static std::map<std::wstring, StateFactory>& stateFactories() {
    static std::map<std::wstring, StateFactory> factories;
    return factories;
}

bool App::registerState(const std::wstring& name, StateFactory factory) {
    stateFactories()[name] = factory;
    return true;
}

AppState* App::createState(const std::wstring& name, DisplayObject* layer) {
    auto found = stateFactories().find(name);
    if (found == stateFactories().end()) {
        logWarning(L"There is no screen called " + name);
        return nullptr;
    }
    return found->second(name, layer);
}

// --- Start and end ---

// 0x4b8df0
App::App(const AppSettings& settings)
    : timeScale(settings.timeScale), events(settings.events), fixedStep(settings.fixedStep),
      maxFrameTime(settings.maxFrameTime), maxStep(settings.maxStep), stepTime(settings.stepTime),
      minFrameTime(1.0f / static_cast<float>(settings.maxFps)) {
    current = this;
    fade.inTime = settings.fadeInTime;
    fade.outTime = settings.fadeOutTime;

    timer.reset(new Timer);
    mouseDispatcher.reset(new MouseDispatcher);
    sounds.reset(new SoundManager);
    display.reset(new Display(settings.display));
    renderer.reset(new Renderer(settings.renderer));
    textures.reset(new TextureManager);
    keyboard.reset(new Keyboard);
    mouse.reset(new Mouse);
    audio.reset(new Audio(settings.audio));
    if (!display->window || !renderer->device()) return;

    cursorLayer.addChild(&mouse->cursor);
    camera.reset(new Camera(display->halfGameWidth(), display->halfGameHeight()));
    keyBuffer.reset(new KeyPressBuffer(settings.keyBufferSize));
    if (events) {
        eventsStarted = true;
        events->onStart();
    }
    openState(settings.firstState);
    display->show();
    skipElapsedTime();
    ready = state != nullptr;
}

// 0x4b9290
App::~App() {
    running = false;        // the window procedure must not call a half-destroyed App
    closePopup();
    if (state) {
        state->onRemoved();
        delete state;
        state = nullptr;
    }
    if (events) {
        if (eventsStarted) events->onExit();
        delete events;
        events = nullptr;
    }
    keyBuffer.reset();
    camera.reset();
    audio.reset();
    mouse.reset();
    keyboard.reset();
    textures.reset();
    renderer.reset();
    display.reset();
    sounds.reset();
    mouseDispatcher.reset();
    timer.reset();
    current = nullptr;
}

// --- Main loop ---

// 0x4b9690
void App::run() {
    running = true;
    bool redraw = true;
    while (running) {
        if (active) {
            if (redraw) {
                mouseDispatcher->beforeDraw();
                draw();
                mouseDispatcher->afterDraw();
                checkStateChange();
                if (testhooks::finished()) running = false;
                if (!running) return;
            }
            const float elapsed = timer->restart();
            if (fixedStep) {
                const float dt = timeScale * stepTime;
                if (dt > 0.0f) step(dt);
            } else {
                frameTime += elapsed;
                redraw = frameTime >= minFrameTime;
                if (redraw) {
                    float remaining = timeScale * frameTime;
                    if (maxFrameTime < remaining) remaining = maxFrameTime;     // slow down rather than jump
                    frameTime = 0.0f;
                    timeIsValid = true;
                    while (maxStep < remaining && running && timeIsValid) {
                        step(maxStep);
                        remaining -= maxStep;
                    }
                    if (remaining > 0.0f && running && timeIsValid) step(remaining);
                }
            }
        }
        if (!running) return;
        display->processMessages();
    }
}

// 0x4b9fe0
void App::skipElapsedTime() {
    timeIsValid = false;
    timer->restart();
}

// 0x4b98b0
void App::step(float dt) {
    testhooks::beginStep();
    keyboard->update();
    mouse->update();
    sounds->update(dt);
    if (events) events->onUpdate(dt);

    AppState* const top = popup ? popup : state;
    switch (fade.state) {
    case ScreenFade::Idle:
        if (top) top->step(dt);
        break;
    case ScreenFade::FadingIn:
        fade.update(dt);
        if (top && top->runsDuringFade) top->step(dt);
        if (fade.state == ScreenFade::FadedIn) {
            MouseDispatcher::leaveScope();
            fade.set(ScreenFade::Idle);
            if (top) top->onEnter();
        }
        break;
    case ScreenFade::FadingOut:
        fade.update(dt);
        if (fade.state != ScreenFade::FadedOut) break;
        MouseDispatcher::leaveScope();
        if (popup) {
            // A popup closes without fading in the screen below it.
            MouseDispatcher::leaveScope();
            fade.set(ScreenFade::Idle);
            changeState();
        } else {
            changeState();
            fade.set(ScreenFade::FadingIn);
            MouseDispatcher::enterScope();
        }
        break;
    default:
        break;
    }

    if (events) events->onAfterUpdate(dt);
    checkStateChange();
}

// --- Changing screens ---

// 0x4b9ab0
void App::checkStateChange() {
    if (fade.state != ScreenFade::Idle) return;
    if (nextState.empty() && !closePopupRequested) {
        if (nextPopup.empty()) return;
        // A popup appears at once, and only fades in.
        MouseDispatcher::enterScope();
        changeState();
        MouseDispatcher::enterScope();
        fade.set(ScreenFade::FadingIn);
    } else {
        MouseDispatcher::enterScope();
        fade.set(ScreenFade::FadingOut);
    }
}

// 0x4b9b30
void App::changeState() {
    mouseDispatcher->forget();
    if (closePopupRequested) {
        closePopupRequested = false;
        closePopup();
    }
    if (!nextPopup.empty()) {
        const std::wstring name = nextPopup;
        nextPopup.clear();
        openPopup(name);
    } else if (!nextState.empty()) {
        const std::wstring name = nextState;
        nextState.clear();
        openState(name);
    }
}

// 0x4b94b0
void App::openState(const std::wstring& name) {
    if (state) {
        draw();
        state->onRemoved();
        delete state;
        state = nullptr;
        mouseDispatcher->forget();
    }
    state = createState(name, &stateLayer);
    if (!state) running = false;
    skipElapsedTime();
}

// 0x4b9570
void App::openPopup(const std::wstring& name) {
    if (popup) {
        draw();
        popup->onRemoved();
        delete popup;
        popup = nullptr;
    } else {
        if (events) events->onPopupOpened();
        if (state) state->onPopupOpened();
    }
    popup = createState(name, &popupLayer);
    skipElapsedTime();
}

// 0x4b9630
void App::closePopup() {
    if (!popup) return;
    popup->onRemoved();
    delete popup;
    popup = nullptr;
    if (events) events->onPopupClosed();
    if (state) state->onPopupClosed();
}

// --- Drawing ---

// 0x4b9c60
void App::draw() {
    if (events) events->onBeforeDraw();
    if (AppState* top = popup ? popup : state) top->reset();
    if (!renderer->begin(true)) return;

    // Everything is measured from the middle of the picture.
    const Transform identity;
    Transform origin;
    origin.tx = -camera->x;
    origin.ty = -camera->y;
    stateLayer.drawTree(origin, identity, 1.0f);
    origin.tx = -display->halfGameWidth();
    origin.ty = -display->halfGameHeight();
    popupLayer.drawTree(origin, identity, 1.0f);
    overlayLayer.drawTree(origin, identity, 1.0f);
    if (active) {
        mouse->updateCursor();
        cursorLayer.drawTree(origin, identity, 1.0f);
    } else {
        pauseLayer.drawTree(origin, identity, 1.0f);
    }
    renderer->end();
    if (events) events->onDraw();
}

// 0x4b9e20
bool App::releaseDevice() {
    if (state && !state->onDeviceLost()) return false;
    if (popup && !popup->onDeviceLost()) return false;
    if (events && !events->onDeviceLost()) return false;
    return renderer->releaseDevice();       // the textures are kept by Direct3D
}

// 0x4b9ea0
bool App::restoreDevice() {
    if (!renderer->restoreDevice()) return false;
    if (events && !events->onDeviceReset()) return false;
    if (popup && !popup->onDeviceReset()) return false;
    return !state || state->onDeviceReset();
}

// --- Pausing by the window ---

// 0x4b9f10
void App::pause(bool minimized) {
    if (!active || testhooks::ignoresFocus()) return;
    active = false;
    sounds->suspendAll();
    audio->suspend();
    mouse->showSystemCursor();
    if (minimized) {
        if (events) events->onMinimize(&pauseLayer);
        if (state) state->onMinimize(&pauseLayer);
    } else {
        if (events) events->onPause(&pauseLayer);
        if (state) state->onPause(&pauseLayer);
        if (!pauseLayer.children().empty()) draw();
    }
}

void App::unpause(bool minimized) {
    if (active) return;
    active = true;
    audio->process();
    sounds->resumeAll();
    if (minimized) {
        if (events) events->onRestore();
        if (state) state->onRestore();
    } else {
        if (events) events->onUnpause();
        if (state) state->onUnpause();
    }
    skipElapsedTime();
}

void App::notifyFullscreenChanged(bool fullscreen) {
    if (events) events->onFullscreenChanged(fullscreen);
    if (state) state->onFullscreenChanged(fullscreen);
}

}  // namespace bat
