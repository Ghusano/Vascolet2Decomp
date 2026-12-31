// Hud: hearts, lives, coins, special items and keys at the edges of the screen during a level.
#pragma once
#include <memory>
#include "engine/Entity.h"
#include "engine/ImageMap.h"
#include "engine/Sprite.h"
#include "engine/TextSprite.h"

class LevelState;

class Hud : public bat::Entity {
public:
    static constexpr int kHearts = 5;
    explicit Hud(LevelState* level);                            // 0x4b5af0
    void onAdded(bat::DisplayObject* parent) override;          // 0x4b5e50
    void update(float) override {}                              // the numbers are refreshed in reset()
    void reset() override;                                      // 0x4b6d70

private:
    void showHearts(int health);                                // 0x4b7300

    LevelState* level;                                          // +0x16c
    bat::Sprite hearts[kHearts];                                // +0x188
    bat::Sprite lives, coins, sneaker, spring;                  // +0x520, +0x5d8, +0x690, +0x748
    bat::Sprite redKey, greenKey, blueKey;                      // +0x8b8, +0x970, +0xa28
    const bat::Image *blackHeart = nullptr, *colorHeart = nullptr;    // +0xae0
    const bat::Image *colorSneaker = nullptr, *greySneaker = nullptr; // +0xae8
    const bat::Image *colorSpring = nullptr, *greySpring = nullptr;   // +0xaf0
    std::unique_ptr<bat::TextSprite> livesText, coinsText;    // +0xb00
    std::unique_ptr<bat::TextSprite> redKeyText, greenKeyText, blueKeyText;  // +0xb08
};

// Skip: the "press Enter to skip" hint shown during cutscenes.
class Skip : public bat::Entity {
public:
    void onAdded(bat::DisplayObject* parent) override;          // 0x4b75c0
    void update(float) override {}
    void reset() override {}

private:
    bat::Sprite sprite;                                         // +0x16c
};
