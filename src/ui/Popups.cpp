#include "ui/Popups.h"

#include <algorithm>
#include "assets/AssetSets.h"
#include "assets/AudioLibrary.h"
#include "assets/Fonts.h"
#include "engine/App.h"
#include "engine/Keyboard.h"
#include "ui/Game.h"
#include "ui/GameOptions.h"
#include "ui/Screens.h"

namespace {

// An extra read of the keyboard: a key that is still down no longer counts as just pressed.
void swallowKeys() { bat::Keyboard::instance().update(); }

const bat::Image* menuImage(const wchar_t* sheet, const std::wstring& name) {
    const ImageLibrary* library = MenuAssets::instance().library(sheet);
    return library ? library->image(name) : nullptr;
}

void show(bat::Sprite& sprite, const bat::Image* image, float x, float y) {
    if (image) sprite.setImage(*image);
    sprite.x = x;
    sprite.y = y;
}

void showBackground(bat::Sprite& sprite, const wchar_t* name) {
    if (const bat::Image* image = MenuAssets::instance().image(name)) sprite.setImage(*image);
}

// All buttons are a pair of pictures "<name>Up" and "<name>Over".
MenuButton* addButton(MenuObjectManager* menu, bat::DisplayObject* parent, const wchar_t* sheet,
                      const std::wstring& name, float x, float y, std::function<void()> action) {
    MenuButton* button = new MenuButton;
    button->setFrames(menuImage(sheet, name + L"Up"), menuImage(sheet, name + L"Over"));
    button->sprite.x = x;
    button->sprite.y = y;
    button->onAdded(parent);
    button->onActivate = std::move(action);
    menu->add(button);
    return button;
}

Checkbox* addCheckbox(MenuObjectManager* menu, bat::DisplayObject* parent, const std::wstring& off,
                      const std::wstring& on, float x, float y, bool checked, std::function<void(bool)> action) {
    Checkbox* box = new Checkbox;
    box->setFrames(menuImage(L"options", off), menuImage(L"options", on), menuImage(L"options", off + L"Selected"),
                   menuImage(L"options", on + L"Selected"));
    box->sprite.x = x;
    box->sprite.y = y;
    box->onAdded(parent);
    box->setChecked(checked);
    box->onChange = std::move(action);
    menu->add(box);
    return box;
}

void addSlider(MenuObjectManager* menu, bat::DisplayObject* parent, float x, float y, float length, float value,
               std::function<void(float)> action) {
    Slider* slider = new Slider;
    slider->setFrames(menuImage(L"options", L"volumeControl"), menuImage(L"options", L"volumeControlSelected"));
    slider->onAdded(parent);
    slider->setTrack(x, y, length);
    slider->setValue(value);
    slider->onChange = std::move(action);
    menu->add(slider);
}

}  // namespace

// --- MenuPopUp ---

void MenuPopUp::close() {
    markForRemoval();
    parent->onPopupClosed();
    swallowKeys();
}

void MenuPopUp::closeOnEscape() {
    if (bat::Keyboard::instance().wasPressed(bat::Key::Escape)) close();
}

// --- Help and credits ---

// 0x4aee80 / 0x4af090
void PicturePopUp::onAdded(bat::DisplayObject* displayParent) {
    showBackground(picture, image.c_str());
    displayParent->addChild(&picture);
}

// 0x4aef80
void PicturePopUp::update(float dt) {
    MenuPopUp::update(dt);
    if (bat::Keyboard::instance().anyPressed()) close();
}

// --- QuitConfirmDialog ---

// 0x4b47f0
QuitConfirmDialog::QuitConfirmDialog(PopupParent* parent, Purpose purpose, int level)
    : MenuPopUp(parent), purpose(purpose), level(level) {}

// 0x4b48e0
void QuitConfirmDialog::onAdded(bat::DisplayObject* displayParent) {
    const bat::Image* question = nullptr;
    switch (purpose) {
    case Purpose::ExitGame:
        showBackground(background, L"background_menu");
        question = menuImage(L"exit-game", L"exitGame");
        break;
    case Purpose::QuitLevel:    // the paused level stays visible behind the window
        question = menuImage(L"quit-confirmation", L"quitConfirmation");
        break;
    case Purpose::RestartLevel:
        showBackground(background, L"background_level");
        question = menuImage(L"quit-confirmation", L"confirmContinueLevel02");
        break;
    case Purpose::ContinueLevel:
        showBackground(background, L"background_level");
        question = menuImage(L"quit-confirmation", L"confirmContinueLevel01");
        break;
    }
    displayParent->addChild(&background);
    show(window, question, 256.0f, 192.0f);
    displayParent->addChild(&window);

    menu = new MenuObjectManager;
    addChild(menu);
    // The buttons are placed relative to the centre of the window.
    addButton(menu, &window, L"menu", L"si", 0.0f, 100.0f, [this] { answerYes(); });
    addButton(menu, &window, L"menu", L"no", 0.0f, 137.0f, [this] { answerNo(); });
}

// 0x4b52a0
void QuitConfirmDialog::update(float dt) {
    MenuPopUp::update(dt);
    closeOnEscape();
}

// 0x4b52f0
void QuitConfirmDialog::answerYes() {
    switch (purpose) {
    case Purpose::ExitGame:
        bat::App::instance().quit();
        break;
    case Purpose::QuitLevel:
        Game::instance().save();
        AudioLibrary::instance().unloadMusic();
        bat::App::instance().requestState(L"MainMenuState");
        break;
    case Purpose::RestartLevel:
        Game::instance().startLevelWithCutscene(level);
        break;
    case Purpose::ContinueLevel:
        LevelState::continuing = true;
        Game::instance().continueLevel(level);
        break;
    }
}

void QuitConfirmDialog::answerNo() {
    close();
    if (purpose == Purpose::ContinueLevel) Game::instance().startLevelWithCutscene(level);
}

// --- Options ---

// 0x4b2910
Options::Options(PopupParent* parent, bool ownBackground) : MenuPopUp(parent), ownBackground(ownBackground) {}

// 0x4b2a30
void Options::onAdded(bat::DisplayObject* displayParent) {
    if (ownBackground) {
        showBackground(background, L"background_menu");
        displayParent->addChild(&background);
    }
    show(window, menuImage(L"options", L"background"), 256.0f, 192.0f);
    layer.addChild(&window);

    menu = new MenuObjectManager;
    addChild(menu);
    menu->onAdded(&layer);

    GameOptions& options = GameOptions::instance();
    addCheckbox(menu, &layer, L"soundOff", L"soundOn", 307.0f, 155.0f, options.musicOn,
                [](bool on) { GameOptions::instance().setMusicOn(on); });
    addSlider(menu, &layer, 192.0f, 181.0f, 128.0f, options.musicVolume,
              [](float volume) { GameOptions::instance().setMusicVolume(volume); });
    addCheckbox(menu, &layer, L"soundOff", L"soundOn", 307.0f, 211.0f, options.effectsOn,
                [](bool on) { GameOptions::instance().setEffectsOn(on); });
    addSlider(menu, &layer, 192.0f, 237.0f, 128.0f, options.effectsVolume,
              [](float volume) { GameOptions::instance().setEffectsVolume(volume); });
    fullscreenBox = addCheckbox(menu, &layer, L"uncheck", L"check", 314.0f, 263.0f, options.fullscreen,
                                [](bool on) { GameOptions::instance().setFullscreen(on); });
    addCheckbox(menu, &layer, L"uncheck", L"check", 314.0f, 297.0f, options.stretchScreen,
                [](bool on) { GameOptions::instance().setStretchScreen(on); });
    addButton(menu, &layer, L"menu", L"volver", 256.0f, 330.0f, [this] { close(); });
    displayParent->addChild(&layer);
}

// 0x4b52a0
void Options::update(float dt) {
    MenuPopUp::update(dt);
    closeOnEscape();
}

// 0x4b3c20: Alt+Enter can change the setting while the window is open
void Options::reset() {
    MenuPopUp::reset();
    fullscreenBox->setChecked(GameOptions::instance().fullscreen);
}

// --- LevelSelect ---

// 0x4af190
LevelSelect::LevelSelect(PopupParent* parent) : MenuPopUp(parent) {}

// 0x4af300
void LevelSelect::onAdded(bat::DisplayObject* displayParent) {
    static const float kButtonX[kLevels] = {61.0f, 158.0f, 256.0f, 354.0f, 452.0f};
    static const float kPercentX[kLevels] = {75.0f, 172.0f, 265.0f, 366.0f, 461.0f};
    static const float kTitleX[kLevels] = {60.0f, 157.0f, 255.0f, 353.0f, 451.0f};

    menu = new MenuObjectManager;
    addChild(menu);
    menu->direction = MenuDirection::Horizontal;
    showBackground(background, L"background_level");
    displayParent->addChild(&background);
    displayParent->addChild(&popupLayer);

    const Game& game = Game::instance();
    bool hasCheckpoint = game.checkpointX != 0.0f || game.checkpointY != 0.0f;
    levelInProgress = hasCheckpoint ? game.level : 0;
    int startLevel = levelInProgress != 0 ? levelInProgress : game.maxLevel;

    int shownLevels = std::max(1, std::min(game.maxLevel, +kLevels));
    for (int i = 0; i < shownLevels; ++i) {
        int number = i + 1;
        addButton(menu, &background, L"level", L"level" + std::to_wstring(number), kButtonX[i], 198.0f,
                  [this, number] { chooseLevel(number); });

        percents[i] = std::make_unique<bat::TextSprite>(FontLibrary::instance().font(GameFont::Hud));
        percents[i]->setText(std::to_wstring(game.coinPercent(number)) + L"%");
        background.addChild(percents[i].get());
        percents[i]->x = kPercentX[i];
        percents[i]->y = 328.0f;
        percents[i]->alignCenter();
        percents[i]->alignMiddle();
    }
    addButton(menu, &background, L"level", L"volver", 445.0f, 367.0f, [this] { close(); });

    for (int i = 0; i < shownLevels; ++i) {
        show(titles[i], menuImage(L"level", L"level" + std::to_wstring(i + 1) + L"Title"), kTitleX[i], 75.0f);
        background.addChild(&titles[i]);
    }

    if (levelInProgress != 0) {
        disketteFrames[0] = menuImage(L"disktte", L"diskette00");
        disketteFrames[1] = menuImage(L"disktte", L"diskette01");
        show(diskette, disketteFrames[0], static_cast<float>((levelInProgress - 1) * 97 + 90), 290.0f);
        background.addChild(&diskette);
    }
    if (startLevel > 1) menu->select(static_cast<size_t>(startLevel - 1));
}

// 0x4b0770
void LevelSelect::update(float dt) {
    MenuPopUp::update(dt);
    if (levelInProgress != 0) {
        disketteTime += dt;
        if (disketteTime >= 0.5f) {
            disketteTime -= 0.5f;
            disketteFrame = disketteFrame == 0 ? 1 : 0;
        }
    }
    closeOnEscape();
}

// 0x4b0810
void LevelSelect::reset() {
    MenuPopUp::reset();
    if (levelInProgress != 0 && disketteFrames[disketteFrame]) diskette.setImage(*disketteFrames[disketteFrame]);
}

// 0x4b0890
void LevelSelect::chooseLevel(int number) {
    if (levelInProgress == 0 || levelInProgress != number) {
        Game::instance().startLevelWithCutscene(number);
    } else {
        openPopup(new QuitConfirmDialog(this, QuitConfirmDialog::Purpose::ContinueLevel, number));
    }
}

// 0x4b0d60
void LevelSelect::openPopup(MenuPopUp* popup) {
    background.visible = false;
    popupLayer.visible = true;
    addChild(popup);
    popup->onAdded(&popupLayer);
    menu->setActive(false);
    swallowKeys();
}

// 0x4b0dd0
void LevelSelect::onPopupClosed() {
    background.visible = true;
    popupLayer.visible = false;
    menu->setActive(true);
    swallowKeys();
}

// --- PauseMenu ---

// 0x4b3da0
PauseMenu::PauseMenu(PopupParent* parent) : MenuPopUp(parent) {}

// 0x4b4050
void PauseMenu::onAdded(bat::DisplayObject* displayParent) {
    displayParent->addChild(&display);
    show(window, menuImage(L"quit-confirmation", L"pause"), 256.0f, 192.0f);
    layer.addChild(&window);

    menu = new MenuObjectManager;
    addChild(menu);
    menu->onAdded(&layer);
    addButton(menu, &layer, L"menu", L"volver", 256.0f, 220.0f, [this] { close(); });
    addButton(menu, &layer, L"menu", L"opciones", 256.0f, 260.0f, [this] { openPopup(new Options(this, false)); });
    addButton(menu, &layer, L"menu", L"salir", 256.0f, 320.0f, [this] {
        openPopup(new QuitConfirmDialog(this, QuitConfirmDialog::Purpose::QuitLevel, 0));
    });
    displayParent->addChild(&layer);
    displayParent->addChild(&popupLayer);
}

// 0x4b52a0
void PauseMenu::update(float dt) {
    MenuPopUp::update(dt);
    closeOnEscape();
}

// 0x4b3fa0
void PauseMenu::openPopup(MenuPopUp* popup) {
    swallowKeys();
    layer.visible = false;
    menu->setActive(false);
    popupLayer.visible = true;
    addChild(popup);
    popup->onAdded(&popupLayer);
}

// 0x4b4020
void PauseMenu::onPopupClosed() {
    swallowKeys();
    layer.visible = true;
    menu->setActive(true);
    popupLayer.visible = false;
}
