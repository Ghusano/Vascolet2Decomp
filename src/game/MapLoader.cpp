// Reading of the level files (.tmx of the program Tiled), their tilesets (.tsx) and backgrounds.
#include <sstream>
#include "assets/AudioLibrary.h"
#include "assets/Xml.h"
#include "engine/Log.h"
#include "engine/Settings.h"
#include "game/TileMap.h"

namespace {
// Pieces between the separators; nothing after a separator at the very end.
std::vector<std::wstring> split(const std::wstring& text, wchar_t separator) {
    std::vector<std::wstring> parts;
    std::wistringstream in(text);
    for (std::wstring part; std::getline(in, part, separator);) parts.push_back(part);
    return parts;
}

bool startsWith(const std::wstring& text, const std::wstring& start) { return text.compare(0, start.size(), start) == 0; }

// 0x49ff70: numbers separated by commas. 0 (no tile in Tiled) becomes 1, the empty first tile of every tileset.
std::vector<int> readTiles(const assets::XmlNode& layer) {
    std::vector<int> tiles;
    const assets::XmlNode* data = layer.child(L"data");
    if (!data) return tiles;
    for (const std::wstring& number : split(data->text, L',')) {
        const int tile = assets::toInt(number);
        tiles.push_back(tile == 0 ? 1 : tile);
    }
    return tiles;
}

// "winEffect" and "loseEffect": "music,seconds"
void readEffect(const std::wstring& value, const wchar_t* property, std::wstring& music, float& seconds) {
    const std::vector<std::wstring> parts = split(value, L',');
    if (parts.size() < 2) bat::logWarning(std::wstring(L"Not matching ") + property + L" property on the map");
    if (!parts.empty()) music = parts[0];
    if (parts.size() > 1) seconds = assets::toFloat(parts[1]);
}

// "music,NAME" or "music,NAME,VOLUME" = file
void loadMusic(const std::wstring& key, const std::wstring& file) {
    const std::vector<std::wstring> parts = split(key, L',');
    if (file.empty()) {
        bat::logWarning(L"Warning!! Music Path is not set in the map");
        return;
    }
    const std::wstring name = parts.size() > 1 ? parts[1] : L"";
    const float volume = parts.size() > 2 && !parts[2].empty() ? assets::toFloat(parts[2]) : 1.0f;
    AudioLibrary::instance().loadMusic(name, file, volume);
}
}  // namespace

// 0x49d0d0
bool MapLoader::load(const std::wstring& levelName) {
    objectCounter = 0;
    assets::XmlDocument file;
    if (!file.load(kMapFolder + levelName + L".tmx")) return false;
    const assets::XmlNode* map = file.document.child(L"map");
    if (!map) return false;

    columns = map->intAttribute(L"width");
    rows = map->intAttribute(L"height");
    readProperties(*map);
    for (const assets::XmlNode* set : map->childrenNamed(L"tileset"))
        readTileSet(set->attribute(L"source"), set->intAttribute(L"firstgid"));

    for (const assets::XmlNode* layer : map->childrenNamed(L"layer")) {
        const std::wstring name = layer->attribute(L"name");
        if (name == L"Tiles") tiles = readTiles(*layer);
        else if (name == L"foreground") foreground = readTiles(*layer);
    }

    const std::pair<const wchar_t*, std::list<MapObject>*> groups[] = {
        {L"Scenes", &scenes}, {L"Platforms", &platforms}, {L"Enemies", &enemies}, {L"Items", &items},
        {L"General", &general}, {L"Camera", &camera}, {L"dataExt", &tileAreas}};
    for (const assets::XmlNode* group : map->childrenNamed(L"objectgroup"))
        for (const auto& [name, objects] : groups)
            if (group->attribute(L"name") == name) readObjects(*group, *objects);
    return true;
}

// 0x49d950
void MapLoader::readProperties(const assets::XmlNode& map) {
    std::wstring backgroundFile;
    for (const assets::XmlNode* property : map.select(L"properties/property")) {
        const std::wstring key = property->attribute(L"name");
        const std::wstring value = property->attribute(L"value");
        if (key == L"background") {
            backgroundFile = L"backgrounds/" + value + L".tmx";
        } else if (key == L"platforms") {
            platformCharacter = value;
        } else if (key == L"player") {
            playerName = value;
        } else if (key == L"winAction") {
            if (value == L"toEnding") {
                toEnding = true;
            } else if (startsWith(value, L"goto:")) {
                nextLevel = value.substr(5);
                toEnding = false;
            }
        } else if (key == L"winEffect") {
            readEffect(value, L"winEffect", winMusic, winTime);
        } else if (key == L"loseEffect") {
            readEffect(value, L"loseEffect", loseMusic, loseTime);
        } else if (key == L"defaultMusic") {
            defaultMusic = value;
        } else if (key == L"useHud") {
            useHud = true;
        } else if (key == L"useSave") {
            useSave = true;
        } else if (startsWith(key, L"winCondition")) {
            winConditions.push_back(split(value, L','));
        } else if (startsWith(key, L"music")) {
            loadMusic(key, value);
        }
    }
    if (!bat::GlobalConfig::instance().unknown0c) backgroundFile = L"backgrounds/testOpt.tmx";
    readBackgrounds(backgroundFile);
}

void MapLoader::readObjects(const assets::XmlNode& group, std::list<MapObject>& objects) {
    for (const assets::XmlNode* node : group.childrenNamed(L"object")) {
        MapObject object;
        object.name = node->attribute(L"name");
        object.type = node->attribute(L"type");
        object.x = node->intAttribute(L"x");
        object.y = node->intAttribute(L"y") - 1;        // original quirk
        object.width = node->intAttribute(L"width");
        object.height = node->intAttribute(L"height");
        for (const assets::XmlNode* property : node->select(L"properties/property"))
            object.properties.emplace_back(property->attribute(L"name"), property->attribute(L"value"));
        object.number = objectCounter++;
        objects.push_back(std::move(object));
    }
}

// 0x4a0160
bool MapLoader::readTileSet(const std::wstring& file, int firstId) {
    assets::XmlDocument document;
    if (!document.load(kMapFolder + file)) return false;
    const assets::XmlNode* set = document.document.child(L"tileset");
    if (!set) return false;

    tileSet = std::make_unique<TileSet>();
    tileSet->firstId = firstId;
    if (const assets::XmlNode* image = set->child(L"image")) {
        const std::wstring folder = file.substr(0, file.find_last_of(L"/\\"));
        tileSet->imagePath = kMapFolder + folder + L"/" + image->attribute(L"source");
    }
    for (const assets::XmlNode* node : set->childrenNamed(L"tile")) {
        const size_t number = static_cast<size_t>(node->intAttribute(L"id") + firstId);
        if (tileSet->tiles.size() <= number) tileSet->tiles.resize(number + 1);
        TileProperties& tile = tileSet->tiles[number];
        for (const assets::XmlNode* property : node->select(L"properties/property")) {
            const std::wstring key = property->attribute(L"name");
            if (key == L"water") tile.water = true;
            else if (key == L"solid") tile.solid = true;
            else if (key == L"up") tile.oneWay = true;
            else if (key == L"invisible") tile.invisible = true;
            else if (key == L"damage") tile.damage = 1;     // the value is not looked at
        }
    }
    return true;
}

// 0x4a0c60
void MapLoader::readBackgrounds(const std::wstring& file) {
    if (file.empty()) return;
    assets::XmlDocument document;
    if (!document.load(kMapFolder + file)) return;
    for (const assets::XmlNode* node : document.document.select(L"map/layer")) {
        BackgroundLayer layer;
        layer.name = node->attribute(L"name");
        layer.columns = node->intAttribute(L"width");
        layer.rows = node->intAttribute(L"height");
        for (const assets::XmlNode* property : node->select(L"properties/property")) {
            const std::wstring key = property->attribute(L"name");
            const float value = assets::toFloat(property->attribute(L"value"));
            if (key == L"hScale") layer.scaleX = value;
            else if (key == L"vScale") layer.scaleY = value;
            else if (key == L"hSpeed") layer.speedX = value;
            else if (key == L"vSpeed") layer.speedY = value;
            else if (key == L"hWaveScale") layer.waveSizeX = value;
            else if (key == L"hWaveTime") layer.waveTimeX = value;
            else if (key == L"vWaveScale") layer.waveSizeY = value;
            else if (key == L"vWaveTime") layer.waveTimeY = value;
        }
        layer.tiles = readTiles(*node);
        backgrounds.push_back(std::move(layer));
    }
}
