// The screens of the game (bat::AppState subclasses). Screens.cpp registers them by their original names:
// LoadingState, MainMenuState, TitleCard, LevelState, GameOverState, WinState, EmptyState.
#pragma once
#include <memory>
#include <string>
#include "engine/AppState.h"
#include "engine/Sprite.h"
#include "engine/TextSprite.h"
#include "ui/Popups.h"

class DrawableGameTileMap;
class Hud;
class Stage;
class MapLoader;
class GameSubject;
class VirtualController;

class LoadingState : public bat::AppState {
public:
    LoadingState(const std::wstring& name, bat::DisplayObject* root);   // 0x4808b0
    ~LoadingState() override;                                           // 0x480bb0
    void update(float dt) override;                                     // 0x480c60

private:
    void createSharedObjects();
    bat::Sprite background;             // +0x198
    bat::Sprite continueHint;           // +0x250
    bool mustLoad = true;               // +0x308
};

// Base of the screens that fade in and out behind the "transition" picture.
class TransitionState : public bat::AppState {
public:
    TransitionState(const std::wstring& name, bat::DisplayObject* root);    // 0x46e630
    void reset() override;                                                  // 0x46e980

protected:
    VirtualController* controller;      // +0x198: the "menu" control set
    bat::Sprite background;             // +0x1a0
    bat::Sprite curtain;                // +0x258: opacity follows the change of screen
};

class TitleCard : public TransitionState {
public:
    TitleCard(const std::wstring& name, bat::DisplayObject* root);      // 0x480410
    void update(float dt) override;                                     // 0x480760

private:
    std::unique_ptr<bat::TextSprite> text;                              // +0x31c
};

class GameOver : public TransitionState {
public:
    GameOver(const std::wstring& name, bat::DisplayObject* root);       // 0x481200
    void update(float dt) override;                                     // 0x481520
};

class Win : public TransitionState {
public:
    Win(const std::wstring& name, bat::DisplayObject* root);            // 0x481670
    void update(float dt) override;                                     // 0x481520

private:
    std::unique_ptr<bat::TextSprite> text;                              // +0x31c
};

class EmptyState : public bat::AppState {
public:
    using bat::AppState::AppState;
};

class MainMenuState : public bat::AppState, public PopupParent {
public:
    MainMenuState(const std::wstring& name, bat::DisplayObject* root);  // 0x4b1000
    void update(float dt) override;                                     // 0x4b1ae0
    void onPopupClosed() override;                                      // 0x4b1e40

private:
    void openPopup(MenuPopUp* newPopup);                                // 0x4b1dc0

    bat::Sprite background;             // +0x1a0
    bat::DisplayObject menuLayer;       // +0x258: background and buttons, hidden while a popup is open
    bat::DisplayObject buttonsLayer;    // +0x2ec
    bat::DisplayObject popupLayer;      // +0x380
    MenuObjectManager* menu = nullptr;  // +0x428
    MenuPopUp* popup = nullptr;         // +0x42c
};

// A level or a cutscene: both are maps played by a Stage.
class LevelState : public TransitionState, public PopupParent {
public:
    LevelState(const std::wstring& name, bat::DisplayObject* root);     // 0x47f6f0
    ~LevelState() override;                                             // 0x47fd60
    void update(float dt) override;                                     // 0x47ff60
    void onPopupClosed() override;                                      // 0x4800e0

    GameSubject* player() const;                                        // 0x480230: subject with the key "player"

    // The next map to play, without folder or ".tmx" (0x480110). The Stage calls this when a level is won.
    static void setNextMap(const std::wstring& mapName);
    static std::wstring nextMap;        // 0x5a49f4: "cutscene01" (the original keeps ".tmx" at the end)

    // False only when a life was lost: the loaded map is used again and nothing is read from disk.
    static bool mustLoadMap;            // 0x5a491e
    // True when a saved level is continued, so that the checkpoint and removed subjects are kept.
    static bool continuing;             // 0x5ac038
    static int spawnCounter;            // 0x5a49ac: number given to each subject as the map is populated
    static MapLoader* loader;         // 0x5ac030: contents of the map file

    DrawableGameTileMap* map = nullptr; // +0x570
    Stage* stage = nullptr;             // +0x574: belongs to the map
    Hud* hud = nullptr;                 // +0x578

private:
    void loadMap();
    bat::DisplayObject worldLayer, layer2, layer3, interfaceLayer;      // +0x320, +0x3b4, +0x448, +0x4dc
};
