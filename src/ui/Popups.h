// The windows that open on top of the main menu or a level.
#pragma once
#include <functional>
#include <memory>
#include <string>
#include "engine/Entity.h"
#include "engine/ImageMap.h"
#include "engine/Sprite.h"
#include "engine/TextSprite.h"
#include "ui/MenuObject.h"

// Whoever opened a popup; told when it closes.
class PopupParent {
public:
    virtual ~PopupParent() = default;
    virtual void onPopupClosed() = 0;
};

class MenuPopUp : public bat::Entity {
public:
    explicit MenuPopUp(PopupParent* parent) : parent(parent) {}

protected:
    void close();               // marks for removal, tells the parent, swallows the key that did it
    void closeOnEscape();       // 0x4b52a0 (second half)
    PopupParent* parent;        // +0x16c
};

// A full-screen picture that closes with any key: help and credits.
class PicturePopUp : public MenuPopUp {
public:
    PicturePopUp(PopupParent* parent, std::wstring image) : MenuPopUp(parent), image(std::move(image)) {}
    void onAdded(bat::DisplayObject* displayParent) override;   // 0x4aee80 / 0x4af090
    void update(float dt) override;                             // 0x4aef80

private:
    std::wstring image;
    bat::Sprite picture;                                        // +0x170
};

class Help : public PicturePopUp {
public:
    explicit Help(PopupParent* parent) : PicturePopUp(parent, L"background_help") {}        // 0x4aefe0
};

class Credits : public PicturePopUp {
public:
    explicit Credits(PopupParent* parent) : PicturePopUp(parent, L"background_credits") {}  // 0x4aedc0
};

// Yes/no question; what the answers do depends on the purpose.
class QuitConfirmDialog : public MenuPopUp {
public:
    enum class Purpose { ExitGame = 0, QuitLevel = 1, RestartLevel = 2, ContinueLevel = 3 };
    QuitConfirmDialog(PopupParent* parent, Purpose purpose, int level);     // 0x4b47f0
    void onAdded(bat::DisplayObject* displayParent) override;               // 0x4b48e0
    void update(float dt) override;                                         // 0x4b52a0

private:
    void answerYes();           // 0x4b52f0
    void answerNo();            // 0x4b52f0

    bat::Sprite background;                 // +0x170
    bat::Sprite window;                     // +0x228
    MenuObjectManager* menu = nullptr;      // +0x2e0
    Purpose purpose;                        // +0x2ec
    int level;                              // +0x2f0
};

class Options : public MenuPopUp {
public:
    Options(PopupParent* parent, bool ownBackground);                       // 0x4b2910
    void onAdded(bat::DisplayObject* displayParent) override;               // 0x4b2a30
    void update(float dt) override;                                         // 0x4b52a0
    void reset() override;                                                  // 0x4b3c20

private:
    bat::DisplayObject layer;               // +0x178
    bat::Sprite window;                     // +0x20c
    MenuObjectManager* menu = nullptr;      // +0x2c4
    Checkbox* fullscreenBox = nullptr;      // +0x2d4
    bat::Sprite background;                 // +0x2e4: only when opened from the main menu
    bool ownBackground;                     // +0x39c
};

class LevelSelect : public MenuPopUp, public PopupParent {
public:
    static constexpr int kLevels = 5;
    explicit LevelSelect(PopupParent* parent);                              // 0x4af190
    void onAdded(bat::DisplayObject* displayParent) override;               // 0x4af300
    void update(float dt) override;                                         // 0x4b0770
    void reset() override;                                                  // 0x4b0810
    void onPopupClosed() override;                                          // 0x4b0dd0

private:
    void chooseLevel(int level);            // 0x4b0890
    void openPopup(MenuPopUp* popup);       // 0x4b0d60

    bat::Sprite background;                 // +0x174
    MenuObjectManager* menu = nullptr;      // +0x22c
    std::unique_ptr<bat::TextSprite> percents[kLevels];     // +0x5e0
    bat::Sprite titles[kLevels];            // +0x248
    bat::Sprite diskette;                   // +0x5f4: blinks over the level in progress
    float disketteTime = 0.0f;              // +0x6ac
    int disketteFrame = 0;                  // +0x6b0
    const bat::Image* disketteFrames[2] = {nullptr, nullptr};         // +0x6b4
    int levelInProgress = 0;                // +0x6bc: 0 = none
    bat::DisplayObject popupLayer;          // +0x6c0
};

class PauseMenu : public MenuPopUp, public PopupParent {
public:
    explicit PauseMenu(PopupParent* parent);                                // 0x4b3da0
    void onAdded(bat::DisplayObject* displayParent) override;               // 0x4b4050
    void update(float dt) override;                                         // 0x4b52a0
    void onPopupClosed() override;                                          // 0x4b4020

private:
    void openPopup(MenuPopUp* popup);       // 0x4b3fa0

    bat::DisplayObject layer;               // +0x170
    bat::DisplayObject popupLayer;          // +0x204
    bat::Sprite window;                     // +0x298
    MenuObjectManager* menu = nullptr;      // +0x350
};
