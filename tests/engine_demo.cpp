// Proves that the window, the picture loader and the renderer work, without any code of the game itself:
//   bash build.sh demo && build/engine_demo.exe --fixed 0.0166667 --shots build 5 --quit-after 5 --log
#include <windows.h>
#include "engine/App.h"
#include "engine/ImageMap.h"
#include "engine/TestHooks.h"

namespace {

class DemoState : public bat::AppState {
public:
    DemoState(const std::wstring& name, bat::DisplayObject* layer) : AppState(name, layer) {
        bat::ImageMapDesc desc;
        desc.fileName = L"assets/gui/menu/background.jpg";
        picture.reset(new bat::ImageMap(desc));
        // Upper left corner of the picture at the upper left corner of the screen.
        background.setImage(picture->image(0));
        background.x = picture->image(0).registration.x;
        background.y = picture->image(0).registration.y;
        display.addChild(&background);
        // A small, turned, half transparent red copy on top: checks scale, rotation, colour and alpha.
        copy.setImage(picture->image(0));
        copy.x = 256.0f;
        copy.y = 192.0f;
        copy.scaleX = copy.scaleY = 0.25f;
        copy.rotation = 0.5f;
        copy.alpha = 0.75f;
        copy.color = bat::Color{1.0f, 0.3f, 0.3f, 1.0f};
        display.addChild(&copy);
    }

private:
    std::unique_ptr<bat::ImageMap> picture;
    bat::Sprite background, copy;
};

REGISTER_APP_STATE(DemoState)

}  // namespace

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    bat::AppSettings settings;
    settings.firstState = L"DemoState";
    if (!registeredDemoState || !bat::testhooks::parseCommandLine(settings)) return 2;
    bat::App app(settings);
    if (!app.isReady()) return 1;
    app.run();
    return 0;
}
