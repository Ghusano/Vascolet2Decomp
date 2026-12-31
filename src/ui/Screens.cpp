#include "ui/Screens.h"

#include <algorithm>
#include <cstdio>
#include "assets/AssetSets.h"
#include "assets/AudioLibrary.h"
#include "assets/Controller.h"
#include "assets/Fonts.h"
#include "assets/StringTable.h"
#include "engine/App.h"
#include "engine/Display.h"
#include "engine/Keyboard.h"
#include "engine/MathUtil.h"
#include "engine/Random.h"
#include "engine/Timer.h"
#include "game/CharacterFactory.h"
#include "game/CutScene.h"
#include "script/Script.h"
#include "ui/Game.h"
#include "ui/GameOptions.h"

namespace {

template <class Screen>
bool registerScreen(const wchar_t* name) {
    return bat::App::registerState(name, [](const std::wstring& stateName, bat::DisplayObject* layer) -> bat::AppState* {
        return new Screen(stateName, layer);
    });
}

const bool registered[] = {
    registerScreen<LoadingState>(L"LoadingState"),   registerScreen<MainMenuState>(L"MainMenuState"),
    registerScreen<TitleCard>(L"TitleCard"),         registerScreen<LevelState>(L"LevelState"),
    registerScreen<GameOver>(L"GameOverState"),      registerScreen<Win>(L"WinState"),
    registerScreen<EmptyState>(L"EmptyState"),
};

void setImage(bat::Sprite& sprite, const bat::Image* image) {
    if (image) sprite.setImage(*image);
}

void setSheetImage(bat::Sprite& sprite, const ImageLibraryManager& sheets, const wchar_t* sheet, const wchar_t* name) {
    if (const ImageLibrary* library = sheets.library(sheet)) setImage(sprite, library->image(name));
}

void startMusic(const wchar_t* file) {
    AudioLibrary& audio = AudioLibrary::instance();
    audio.loadMusic(L"MenuMusic", file, 1.0f);
    audio.setMusic(L"MenuMusic");
    audio.playMusic(true);
}

// Centred text that wraps at 80% of the width of the picture.
std::unique_ptr<bat::TextSprite> makeText(GameFont font, float x, float y, const std::wstring& text) {
    auto sprite = std::make_unique<bat::TextSprite>(FontLibrary::instance().font(font));
    sprite->alignCenter();
    sprite->alignMiddle();
    sprite->x = x;
    sprite->y = y;
    sprite->maxWidth = static_cast<float>(bat::Display::instance().gameWidth) * 0.8f;
    sprite->setText(text);
    return sprite;
}

const bat::Timer programClock;

// 0x476140. The code shown after beating the game: seven digits, each followed by a check letter. The digits come
// from the fraction of a second on the clock; 0, 1 and 5 are replaced by a random allowed digit.
std::wstring makeWinCode() {
    static const char kDigits[] = "2346789";
    static const char kLetters[] = "ABCDEFGHJKMNPQRTUVWXYZ";
    constexpr int kLength = 7;

    float seconds = programClock.sinceStart();
    float fraction = seconds - bat::math::floor(seconds);
    char text[32];
    std::snprintf(text, sizeof text, "%.7f", fraction);
    char* digits = text + 2;    // behind "0."
    for (int i = 0; i < kLength; ++i) {
        if (!std::char_traits<char>::find(kDigits, kLength, digits[i])) {
            digits[i] = kDigits[bat::Random::next() % kLength];
        }
    }

    std::wstring code;
    for (int i = 0; i < kLength; ++i) {
        code += static_cast<wchar_t>(digits[i]);
        int sum = 0;
        for (int k = 0; k < 4; ++k) sum += digits[(k + i) % kLength] - '0';
        code += static_cast<wchar_t>(kLetters[std::min(sum - 8, 21)]);
    }
    return code;
}

}  // namespace

// --- LoadingState ---

// 0x4808b0
LoadingState::LoadingState(const std::wstring& name, bat::DisplayObject* root) : bat::AppState(name, root) {
    LoadingAssets* assets = new LoadingAssets;
    runsDuringFade = false;
    setSheetImage(background, *assets, L"loading", L"back");
    setSheetImage(continueHint, *assets, L"loading", L"continue");
    continueHint.visible = false;
    display.addChild(&background);
    display.addChild(&continueHint);
}

// 0x480bb0
LoadingState::~LoadingState() {
    if (LoadingAssets::exists()) delete &LoadingAssets::instance();
}

// Everything that lives until the program ends. Events::onExit deletes these objects.
void LoadingState::createSharedObjects() {
    new BatStringTable(L"assets/data/texts.xml");
    new FontLibrary(L"assets/lang/fonts/");
    new script::GameScripts;
    new ImageLibraryAssets;
    new AnimLibraryAssets;
    new GeneralAssets(L"assets/data/generalAssets.xml");
    new CutSceneManager;
    new CharacterFactory;
    new MenuAssets;
    (new AudioLibrary)->loadGameSounds();
    new Game;
    new GameOptions;
    Game::instance().load();
}

// 0x480c60
void LoadingState::update(float dt) {
    bat::AppState::update(dt);
    if (mustLoad) {
        createSharedObjects();
        mustLoad = false;
    }
    continueHint.visible = true;

    const bat::GlobalConfig& config = bat::GlobalConfig::instance();
    if (!config.startLevel.empty()) {   // rebuild only: --level NAME
        LevelState::setNextMap(config.startLevel);
        bat::App::instance().requestState(L"LevelState");
    } else if (bat::Keyboard::instance().anyDown()) {
        bat::App::instance().requestState(config.startWithMenu ? L"MainMenuState" : L"LevelState");
    }
}

// --- TransitionState ---

// 0x46e630
TransitionState::TransitionState(const std::wstring& name, bat::DisplayObject* root)
    : bat::AppState(name, root), controller(ControllerHelper(L"menu", L"debug").main) {
    setImage(background, GeneralAssets::instance().image(L"genericBackground"));
    display.addChild(&background);
    setImage(curtain, GeneralAssets::instance().image(L"transition"));
    curtain.alpha = 0.0f;
    root->addChild(&curtain);   // above everything the screen shows
}

// 0x46e980
void TransitionState::reset() {
    bat::AppState::reset();
    float alpha = bat::math::easeInOutCubic(bat::App::instance().transition());
    curtain.alpha = std::max(0.0f, std::min(alpha, 1.0f));
}

// --- TitleCard ---

// 0x480410
TitleCard::TitleCard(const std::wstring& name, bat::DisplayObject* root) : TransitionState(name, root) {
    setImage(background, GeneralAssets::instance().image(L"portada"));
    text = makeText(GameFont::PalatinoBig, bat::Display::instance().halfGameWidth(), 320.0f,
                    BatStringTable::instance().text(L"any_key_start"));
    display.addChild(text.get());
}

// 0x480760
void TitleCard::update(float dt) {
    TransitionState::update(dt);
    if (controller->isAnyDown()) bat::App::instance().requestState(L"LevelState");
}

// --- GameOver ---

// 0x481200
GameOver::GameOver(const std::wstring& name, bat::DisplayObject* root) : TransitionState(name, root) {
    setSheetImage(background, ImageLibraryAssets::instance(), L"gameover", L"gameover");
    startMusic(L"gameover.ogg");
}

// 0x481520
void GameOver::update(float dt) {
    TransitionState::update(dt);
    if (controller->isAnyDown()) bat::App::instance().requestState(L"MainMenuState");
}

// --- Win ---

// 0x481670
Win::Win(const std::wstring& name, bat::DisplayObject* root) : TransitionState(name, root) {
    setSheetImage(background, ImageLibraryAssets::instance(), L"win", L"win");
    text = makeText(GameFont::Vasco2, 393.0f, 288.0f, makeWinCode());
    display.addChild(text.get());
    startMusic(L"win_game.ogg");
}

// 0x481520
void Win::update(float dt) {
    TransitionState::update(dt);
    if (controller->isAnyDown()) bat::App::instance().requestState(L"MainMenuState");
}

// --- MainMenuState ---

// 0x4b1000
MainMenuState::MainMenuState(const std::wstring& name, bat::DisplayObject* root) : bat::AppState(name, root) {
    startMusic(L"menu.ogg");
    menu = addChild(new MenuObjectManager);

    setImage(background, MenuAssets::instance().image(L"background_menu"));
    root->addChild(&menuLayer);
    menuLayer.addChild(&background);
    buttonsLayer.x = 440.0f;
    buttonsLayer.y = 120.0f;
    menuLayer.addChild(&buttonsLayer);
    root->addChild(&popupLayer);

    const ImageLibrary* sheet = MenuAssets::instance().library(L"menu");
    auto addButton = [&](const std::wstring& image, float y, std::function<void()> action) {
        MenuButton* button = new MenuButton;
        if (sheet) button->setFrames(sheet->image(image + L"Up"), sheet->image(image + L"Over"));
        button->sprite.y = y;
        button->onAdded(&buttonsLayer);
        button->onActivate = std::move(action);
        menu->add(button);
    };
    addButton(L"jugar", 0.0f, [this] { openPopup(new LevelSelect(this)); });
    addButton(L"opciones", 40.0f, [this] { openPopup(new Options(this, true)); });
    addButton(L"ayuda", 80.0f, [this] { openPopup(new Help(this)); });
    addButton(L"creditos", 120.0f, [this] { openPopup(new Credits(this)); });
    addButton(L"salir", 200.0f, [this] {
        openPopup(new QuitConfirmDialog(this, QuitConfirmDialog::Purpose::ExitGame, 0));
    });
}

// 0x4b1ae0
void MainMenuState::update(float dt) {
    bat::AppState::update(dt);
    if (!popup && bat::Keyboard::instance().wasPressed(bat::Key::Escape)) {
        openPopup(new QuitConfirmDialog(this, QuitConfirmDialog::Purpose::ExitGame, 0));
    }
}

// 0x4b1dc0
void MainMenuState::openPopup(MenuPopUp* newPopup) {
    newPopup->onAdded(&popupLayer);
    addChild(newPopup);
    menu->setActive(false);
    menuLayer.visible = false;
    bat::Keyboard::instance().update();     // swallows the key that is still down
    popup = newPopup;
}

// 0x4b1e40
void MainMenuState::onPopupClosed() {
    menu->setActive(true);
    menuLayer.visible = true;
    popup = nullptr;
    bat::Keyboard::instance().update();     // swallows the key that is still down
}
