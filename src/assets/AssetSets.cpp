// Which files each group loads. The tables were printed by running the original's own constructors in the emulator.
#include "assets/AssetSets.h"

#include <algorithm>
#include <cstdio>

#include "assets/Xml.h"
#include "engine/Log.h"
#include "engine/Texture.h"

namespace {

struct SheetEntry { const wchar_t* name; const wchar_t* directory; };

// 0x479cc0
const SheetEntry kCharacterSheets[] = {
    {L"av", L"assets/characters/vascolet/images/"},
    {L"Mina", L"assets/characters/mina/minaImages/"},
    {L"escorpion", L"assets/characters/escorpion/images/"},
    {L"pajaro", L"assets/characters/pajaro/images/"},
    {L"bola-de-pinchos", L"assets/characters/bola-de-pinchos/images/"},
    {L"feetball", L"assets/characters/feetball/images/"},
    {L"bruja", L"assets/characters/bruja/images/"},
    {L"puercoespin", L"assets/characters/puercoespin/images/"},
    {L"pirana", L"assets/characters/pirana/images/"},
    {L"anguila", L"assets/characters/anguila/images/"},
    {L"pterodactilo", L"assets/characters/pterodactilo/images/"},
    {L"pterodactilo-verde", L"assets/characters/pterodactilo-verde/images/"},
    {L"blowfish", L"assets/characters/blowfish/images/"},
    {L"fireball2", L"assets/characters/fireball2/images/"},
    {L"body", L"assets/characters/body/images/"},
    {L"head", L"assets/characters/head/images/"},
    {L"fenix", L"assets/characters/fenix/images/"},
    {L"fish", L"assets/characters/fish/images/"},
    {L"axe", L"assets/characters/axe/images/"},
    {L"ghost", L"assets/characters/ghost/images/"},
    {L"bat", L"assets/characters/bat/images/"},
    {L"uglyDragon", L"assets/characters/uglyDragon/images/"},
    {L"ogro", L"assets/characters/ogro/images/"},
    {L"Iguana", L"assets/characters/iguana/images/"},
    {L"dragon", L"assets/characters/dragon/images/"},
    {L"golem", L"assets/characters/golem/images/"},
    {L"rocas", L"assets/characters/rocas/images/"},
    {L"malmark", L"assets/characters/malmark/images/"},
    {L"moneda", L"assets/characters/moneda/images/"},
    {L"bowl", L"assets/characters/itemCereals/images/"},
    {L"vaso", L"assets/characters/vaso/images/"},
    {L"llave-roja", L"assets/characters/llave-roja/images/"},
    {L"llave-verde", L"assets/characters/llave-verde/images/"},
    {L"llave-azul", L"assets/characters/llave-azul/images/"},
    {L"skullkey", L"assets/characters/skullkey/images/"},
    {L"energia", L"assets/characters/energia/images/"},
    {L"vida-extra", L"assets/characters/vida-extra/images/"},
    {L"spring", L"assets/characters/spring/images/"},
    {L"sneaker", L"assets/characters/sneaker/images/"},
    {L"plataforma", L"assets/characters/plataforma/images/"},
    {L"fireball", L"assets/characters/fireball/images/"},
    {L"boomerang", L"assets/characters/boomerang/images/"},
    {L"particles", L"assets/characters/particles/images/"},
    {L"carteles-ayuda-guardar", L"assets/characters/carteles-ayuda-guardar/images/"},
    {L"puerta-roja", L"assets/characters/puerta-roja/images/"},
    {L"puerta-verde", L"assets/characters/puerta-verde/images/"},
    {L"puerta-azul", L"assets/characters/puerta-azul/images/"},
    {L"puerta-calavera", L"assets/characters/puerta-calavera/images/"},
    {L"hud", L"assets/images/hud/"},
    {L"skip", L"assets/gui/menu/"},
    {L"win", L"assets/gui/win/"},
    {L"gameover", L"assets/gui/gameover/"},
    {L"snorkel", L"assets/characters/snorkel/images/"},
    {L"willy", L"assets/characters/willy/images/"},
    {L"libro", L"assets/characters/libro/images/"},
    {L"micro", L"assets/characters/micro/images/"},
    {L"explosion", L"assets/characters/explosion/images/"},
    {L"patineta", L"assets/characters/patineta/images/"},
    {L"amigos", L"assets/characters/amigos/images/"},
    {L"friends", L"assets/characters/friends/images/"},
    {L"portal", L"assets/characters/portal/images/"},
};

// 0x47cc70
const SheetEntry kMenuSheets[] = {
    {L"menu", L"assets/gui/menu/"},
    {L"options", L"assets/gui/options/"},
    {L"level", L"assets/gui/level/"},
    {L"disktte", L"assets/gui/level/"},
    {L"exit-game", L"assets/gui/menu/"},
    {L"user-help-buttons", L"assets/gui/menu/"},
    {L"hud", L"assets/images/hud/"},
    {L"quit-confirmation", L"assets/gui/hud/"},
};

struct AnimEntry { const wchar_t* key; const wchar_t* fileName; const wchar_t* directory; };

// 0x476440
const AnimEntry kAnimations[] = {
    {L"Mina", L"Mina", L"assets/characters/mina/animData/"},
    {L"Vascolet", L"Vascolet", L"assets/characters/vascolet/animData/"},
    {L"escorpion", L"Scorpion", L"assets/characters/escorpion/animData/"},
    {L"pajaro", L"Bird", L"assets/characters/pajaro/animData/"},
    {L"spyke", L"Spykes", L"assets/characters/bola-de-pinchos/animData/"},
    {L"feetball", L"SpykeFeet", L"assets/characters/feetball/animData/"},
    {L"witch", L"Witch", L"assets/characters/bruja/animData/"},
    {L"hedgehog", L"Hedgehog", L"assets/characters/puercoespin/animData/"},
    {L"piranha", L"Piranha", L"assets/characters/pirana/animData/"},
    {L"anguila", L"Anguila", L"assets/characters/anguila/animData/"},
    {L"Pterodactil", L"Pterodactil", L"assets/characters/pterodactilo/animData/"},
    {L"Blowfish", L"Blowfish", L"assets/characters/blowfish/animData/"},
    {L"Body", L"Body", L"assets/characters/body/animData/"},
    {L"Head", L"Head", L"assets/characters/head/animData/"},
    {L"Fenix", L"Fenix", L"assets/characters/fenix/animData/"},
    {L"Fish", L"Fish", L"assets/characters/fish/animData/"},
    {L"UglyDragon", L"UglyDragon", L"assets/characters/uglyDragon/animData/"},
    {L"ogro", L"Ogre", L"assets/characters/ogro/animData/"},
    {L"iguana", L"Iguana", L"assets/characters/iguana/animData/"},
    {L"bigDragon", L"BigDragon", L"assets/characters/dragon/animData/"},
    {L"golem", L"Golem", L"assets/characters/golem/animData/"},
    {L"rocks", L"Rocks", L"assets/characters/rocas/animData/"},
    {L"Malmark", L"Malmark", L"assets/characters/malmark/animData/"},
    {L"moneda", L"Coin", L"assets/characters/moneda/animData/"},
    {L"itemCereals", L"ItemCereals", L"assets/characters/itemCereals/animData/"},
    {L"itemVascolet", L"ItemVascolet", L"assets/characters/vaso/animData/"},
    {L"redKey", L"RedKey", L"assets/characters/llave-roja/animData/"},
    {L"greenKey", L"GreenKey", L"assets/characters/llave-verde/animData/"},
    {L"blueKey", L"BlueKey", L"assets/characters/llave-azul/animData/"},
    {L"skullKey", L"SkullKey", L"assets/characters/skullkey/animData/"},
    {L"energy", L"Energy", L"assets/characters/energia/animData/"},
    {L"extraLive", L"ExtraLive", L"assets/characters/vida-extra/animData/"},
    {L"spring", L"Spring", L"assets/characters/spring/animData/"},
    {L"sneaker", L"Sneaker", L"assets/characters/sneaker/animData/"},
    {L"platform", L"Platform", L"assets/characters/plataforma/animData/"},
    {L"boomerang", L"Boomerang", L"assets/characters/boomerang/animData/"},
    {L"particles", L"Particles", L"assets/characters/particles/animData/"},
    {L"fireball", L"Fireball", L"assets/characters/fireball/animData/"},
    {L"signs", L"Signs", L"assets/characters/carteles-ayuda-guardar/animData/"},
    {L"Fireball2", L"Fireball2", L"assets/characters/fireball2/animData/"},
    {L"Axe", L"Axe", L"assets/characters/axe/animData/"},
    {L"Ghost", L"Ghost", L"assets/characters/ghost/animData/"},
    {L"Bat", L"Bat", L"assets/characters/bat/animData/"},
    {L"redDoor", L"RedDoor", L"assets/characters/puerta-roja/animData/"},
    {L"greenDoor", L"GreenDoor", L"assets/characters/puerta-verde/animData/"},
    {L"blueDoor", L"BlueDoor", L"assets/characters/puerta-azul/animData/"},
    {L"skullDoor", L"SkullDoor", L"assets/characters/puerta-calavera/animData/"},
    {L"Snorkel", L"Snorkel", L"assets/characters/snorkel/animData/"},
    {L"Willy", L"Willy", L"assets/characters/willy/animData/"},
    {L"Libro", L"Libro", L"assets/characters/libro/animData/"},
    {L"Micro", L"Micro", L"assets/characters/micro/animData/"},
    {L"Explosion", L"Explosion", L"assets/characters/explosion/animData/"},
    {L"Patineta", L"Patineta", L"assets/characters/patineta/animData/"},
    {L"Amigos", L"Amigos", L"assets/characters/amigos/animData/"},
    {L"Friends", L"Friends", L"assets/characters/friends/animData/"},
    {L"Portal", L"Portal", L"assets/characters/portal/animData/"},
};

bat::ImageMapDesc singlePicture(const std::wstring& path, const bat::Rect& rect) {
    bat::ImageMapDesc description;
    description.mode = bat::ImageMapDesc::Single;
    description.fileName = path;
    description.rect = rect;
    description.regPointMode = 1;
    description.regPoint = {0.0f, 0.0f};
    return description;
}

// Position of `text` in `names`, or `fallback`.
int indexOf(const std::wstring& text, std::initializer_list<const wchar_t*> names, int fallback) {
    int index = 0;
    for (const wchar_t* name : names) {
        if (text == name) return index;
        ++index;
    }
    return fallback;
}

}  // namespace

// ------------------------------------------------------------ ImageMapManager

void ImageMapManager::add(const std::wstring& name, const bat::ImageMapDesc& description) {
    maps_[name] = std::make_unique<bat::ImageMap>(description);
}

// 0x47c8d0
void ImageMapManager::remove(const std::wstring& name) { maps_.erase(name); }

const bat::ImageMap* ImageMapManager::imageMap(const std::wstring& name) const {
    const auto found = maps_.find(name);
    if (found == maps_.end()) {
        bat::logWarning(L"Image not found: " + name);
        return nullptr;
    }
    return found->second.get();
}

const bat::Image* ImageMapManager::image(const std::wstring& name) const {
    const bat::ImageMap* map = imageMap(name);
    return map ? &map->image(0) : nullptr;
}

// ------------------------------------------------------------ XMLAssetsParser

// 0x46fee0, one asset: 0x470110
std::vector<std::wstring> XMLAssetsParser::parse(const std::wstring& path, ImageMapManager& target) {
    std::vector<std::wstring> names;
    if (std::find(parsedFiles_.begin(), parsedFiles_.end(), path) != parsedFiles_.end()) return names;
    parsedFiles_.push_back(path);

    assets::XmlDocument file;
    file.load(path);
    const assets::XmlNode* root = file.root();
    if (!root) return names;
    for (const assets::XmlNode* node : root->childrenNamed(L"asset")) {
        bat::ImageMapDesc description;
        description.fileName = node->attribute(L"location");
        description.mode = static_cast<bat::ImageMapDesc::Mode>(
            indexOf(node->attribute(L"mode"), {L"FULL", L"CELL", L"CELL_COUNT", L"SINGLE", L"CUSTOM"}, description.mode));
        description.renderingMode = indexOf(node->attribute(L"renderingMode"),
                                            {L"ALPHA", L"AUTO", L"COLOR_KEY", L"SOLID"}, description.renderingMode);
        description.regPointMode =
            indexOf(node->attribute(L"regPointMode"), {L"CENTER", L"CUSTOM"}, description.regPointMode);
        description.cellCountX = node->intAttribute(L"cellCountX", description.cellCountX);
        description.cellCountY = node->intAttribute(L"cellCountY", description.cellCountY);
        description.count = node->intAttribute(L"count", description.count);
        if (const std::wstring* rowOrder = node->findAttribute(L"rowOrder"))
            description.rowOrder = *rowOrder == L"true" || *rowOrder == L"1";

        struct OrderedRect { int order; bat::Rect rect; bat::Vec2 regPoint; };
        std::vector<OrderedRect> rects;
        for (const assets::XmlNode* rect : node->childrenNamed(L"rect"))
            rects.push_back({rect->intAttribute(L"order"),
                             {rect->floatAttribute(L"x"), rect->floatAttribute(L"y"), rect->floatAttribute(L"w"),
                              rect->floatAttribute(L"h")},
                             {rect->floatAttribute(L"regx"), rect->floatAttribute(L"regy")}});
        if (description.mode == bat::ImageMapDesc::Custom) {
            // 0x471510
            std::stable_sort(rects.begin(), rects.end(),
                             [](const OrderedRect& a, const OrderedRect& b) { return a.order < b.order; });
            for (const OrderedRect& entry : rects) {
                description.rects.push_back(entry.rect);
                description.regPoints.push_back(entry.regPoint);
            }
        } else if (!rects.empty()) {
            description.rect = rects.front().rect;
            description.regPoint = rects.front().regPoint;
        }
        const std::wstring name = node->attribute(L"nameId");
        target.add(name, description);
        names.push_back(name);
    }
    return names;
}

// ----------------------------------------------------------------- the groups

// 0x479cc0
ImageLibraryAssets::ImageLibraryAssets() {
    for (const SheetEntry& sheet : kCharacterSheets) load(sheet.name, sheet.directory);
}

// 0x476440
AnimLibraryAssets::AnimLibraryAssets() {
    for (const AnimEntry& entry : kAnimations)
        libraries_[entry.key] = std::make_unique<AnimLibrary>(entry.directory, entry.fileName);
}

const AnimLibrary* AnimLibraryAssets::library(const std::wstring& name) const {
    const auto found = libraries_.find(name);
    if (found == libraries_.end()) {
        bat::logWarning(L"Animation library not found: " + name);
        return nullptr;
    }
    return found->second.get();
}

// 0x479a50
GeneralAssets::GeneralAssets(const std::wstring& path) { names_ = parser_.parse(path, *this); }

// 0x47cc70
MenuAssets::MenuAssets() {
    for (const SheetEntry& sheet : kMenuSheets) load(sheet.name, sheet.directory);
    const bat::Rect screen{0.0f, 0.0f, 512.0f, 384.0f};
    add(L"background_menu", singlePicture(L"assets/gui/menu/background.jpg", screen));
    add(L"background_credits", singlePicture(L"assets/gui/credits/credits.jpg", screen));
    add(L"background_help", singlePicture(L"assets/gui/help/help.jpg", screen));
    add(L"background_level", singlePicture(L"assets/gui/level/background.jpg", screen));
}

// 0x47ca70
LoadingAssets::LoadingAssets() { load(L"loading", L"assets/images/load/"); }

// 0x47bdc0
void LevelAssets::loadTileSet(const std::wstring& imagePath) {
    const float size = static_cast<float>(kTileSize);

    bat::ImageMapDesc whole;
    whole.mode = bat::ImageMapDesc::Full;
    whole.fileName = imagePath;
    add(L"tiles_full", whole);
    const bat::Texture* texture = image(L"tiles_full")->texture;
    const unsigned columns = texture->width / kTileSize;
    const unsigned rows = texture->height / kTileSize;

    for (unsigned index = 0; index < columns * rows; ++index) {
        const bat::Rect rect{(index % columns) * size, (index / columns) * size, size, size};
        const int transparent = texture->countTransparentPixels(rect);
        tileOpacity.push_back(transparent == 0                                        ? TileOpacity::Opaque
                              : transparent == static_cast<int>(kTileSize * kTileSize) ? TileOpacity::Empty
                                                                                       : TileOpacity::PartlyTransparent);
    }
    for (unsigned index = 0; index < columns * rows; ++index) {
        if (tileOpacity[index] == TileOpacity::Empty) {
            tiles.push_back(nullptr);
            continue;
        }
        const std::wstring name = L"tiles" + std::to_wstring(index);
        add(name, singlePicture(imagePath, {(index % columns) * size, (index / columns) * size, size, size}));
        tiles.push_back(image(name));
    }
    remove(L"tiles_full");
}
