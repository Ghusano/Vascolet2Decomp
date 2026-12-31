#include "ui/Hud.h"

#include "assets/AssetSets.h"
#include "assets/Fonts.h"
#include "script/GameSubject.h"
#include "ui/Game.h"
#include "ui/Screens.h"

namespace {

const bat::Image* hudImage(const wchar_t* name) {
    const ImageLibrary* library = MenuAssets::instance().library(L"hud");
    return library ? library->image(name) : nullptr;
}

void show(bat::Sprite& sprite, const bat::Image* image, float x, float y) {
    if (image) sprite.setImage(*image);
    sprite.x = x;
    sprite.y = y;
}

std::unique_ptr<bat::TextSprite> makeNumber(const std::wstring& text, float x, float y) {
    auto number = std::make_unique<bat::TextSprite>(FontLibrary::instance().font(GameFont::Hud));
    number->setText(text);
    number->x = x;
    number->y = y;
    number->alignCenter();
    number->alignMiddle();
    return number;
}

std::wstring itemCountText(const wchar_t* item) {
    return std::to_wstring(Game::instance().conditions.itemCount(0, item));
}

}  // namespace

// 0x4b5af0
Hud::Hud(LevelState* level) : level(level) {}

// 0x4b5e50
void Hud::onAdded(bat::DisplayObject* parent) {
    static const float kHeartX[kHearts] = {20.0f, 35.0f, 50.0f, 65.0f, 80.0f};
    parent->addChild(&display);

    blackHeart = hudImage(L"blackHeart");
    colorHeart = hudImage(L"colorHeart");
    colorSneaker = hudImage(L"colorSneaker");
    greySneaker = hudImage(L"greySneaker");
    colorSpring = hudImage(L"colorSpring");
    greySpring = hudImage(L"greySpring");

    for (int i = 0; i < kHearts; ++i) {
        show(hearts[i], blackHeart, kHeartX[i], 52.0f);
        display.addChild(&hearts[i]);
    }
    show(lives, hudImage(L"lives"), 50.0f, 26.0f);
    show(coins, hudImage(L"coins"), 140.0f, 25.0f);
    show(sneaker, greySneaker, 260.0f, 30.0f);
    show(spring, greySpring, 300.0f, 30.0f);
    show(redKey, hudImage(L"redKey"), 420.0f, 30.0f);
    show(greenKey, hudImage(L"greenKey"), 455.0f, 30.0f);
    show(blueKey, hudImage(L"blueKey"), 490.0f, 30.0f);
    for (bat::Sprite* sprite : {&lives, &coins, &sneaker, &spring, &redKey, &greenKey, &blueKey}) {
        display.addChild(sprite);
    }

    livesText = makeNumber(std::to_wstring(Game::instance().lives()), 77.0f, 22.0f);
    coinsText = makeNumber(itemCountText(L"Coin"), 155.0f, 21.0f);
    redKeyText = makeNumber(itemCountText(L"RedKey"), 420.0f, 41.0f);
    greenKeyText = makeNumber(itemCountText(L"GreenKey"), 455.0f, 41.0f);
    blueKeyText = makeNumber(itemCountText(L"BlueKey"), 490.0f, 41.0f);
    for (auto* text : {&livesText, &coinsText, &redKeyText, &greenKeyText, &blueKeyText}) {
        display.addChild(text->get());
    }
}

// 0x4b6d70
void Hud::reset() {
    const Game& game = Game::instance();
    if (const GameSubject* player = level->player()) showHearts(player->life);

    // 0x4b72a0 and 0x4b7240
    const bat::Image* sneakerImage = game.conditions.hasItem(0, L"ItemVascolet") ? colorSneaker : greySneaker;
    const bat::Image* springImage = game.conditions.hasItem(0, L"Cereals") ? colorSpring : greySpring;
    if (sneakerImage) sneaker.setImage(*sneakerImage);
    if (springImage) spring.setImage(*springImage);

    livesText->setText(std::to_wstring(game.lives()));
    coinsText->setText(itemCountText(L"Coin") + L"/" + std::to_wstring(game.totalCoins));
    redKeyText->setText(itemCountText(L"RedKey"));
    greenKeyText->setText(itemCountText(L"GreenKey"));
    blueKeyText->setText(itemCountText(L"BlueKey"));
}

// 0x4b7300
void Hud::showHearts(int health) {
    for (int i = 0; i < kHearts; ++i) {
        if (const bat::Image* image = i < health ? colorHeart : blackHeart) hearts[i].setImage(*image);
    }
}

// 0x4b75c0
void Skip::onAdded(bat::DisplayObject* parent) {
    parent->addChild(&display);
    const ImageLibrary* library = ImageLibraryAssets::instance().library(L"skip");
    show(sprite, library ? library->image(L"skip") : nullptr, 382.0f, 368.0f);
    display.addChild(&sprite);
}
