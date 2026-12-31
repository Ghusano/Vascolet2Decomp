// Tiles of a level and the loader of the .tmx (Tiled) level files.
#pragma once
#include <list>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "engine/Types.h"

namespace assets { class XmlNode; }

// One 32x32 square of the level.
class GameTile {
public:
    bool isSolid() const { return blocked || solid; }   // 0x49b770

    int row = 0;                // +0x04
    int column = 0;             // +0x08
    int size = 32;              // +0x0c
    bool solid = false;         // +0x10
    bool oneWay = false;        // +0x11: "up": only stops what falls on it
    int damage = 0;             // +0x14
    bool water = false;         // +0x18
    bool invisible = false;     // +0x19: works but is not drawn
    bool blocked = false;       // +0x1a: made solid for a while by a door
};

class GameTileMap {
public:
    GameTileMap(int rows, int columns, int tileSize = 32);  // 0x49b790

    int tileSize() const { return size; }                   // slot 0, 0x409f00
    bool isInside(int x, int y) const;                      // slot 1, 0x49b8b0
    GameTile& tileAtPixel(int x, int y);                    // slot 2, 0x49b900: nearest border tile when outside
    const GameTile& tileAtPixel(int x, int y) const;
    int rowOf(int y) const { return y / size; }             // 0x49b980
    int columnOf(int x) const { return x / size; }
    GameTile& tile(int row, int column) { return tiles[static_cast<size_t>(row * columns + column)]; }

    int rows;                       // +0x04
    int columns;                    // +0x08

private:
    int size;                       // +0x0c
    std::vector<GameTile> tiles;    // +0x10
};

// Properties of one tile of a tileset (.tsx).
struct TileProperties {
    bool water = false, solid = false, oneWay = false, invisible = false;
    int damage = 0;
};

struct TileSet {
    std::wstring imagePath;             // relative to the game folder
    int firstId = 1;
    std::vector<TileProperties> tiles;  // indexed by tile number as written in the layers
    const TileProperties* find(int tileNumber) const;
};

// Rectangle with a name placed in Tiled. y is one less than in the file, as in the original.
struct MapObject {
    std::wstring name;                                              // +0x00
    std::wstring type;                                              // +0x1c
    int x = 0, y = 0, width = 0, height = 0;                        // +0x38
    std::list<std::pair<std::wstring, std::wstring>> properties;    // +0x48
    int number = 0;                                                 // +0x64
    const std::wstring* property(const std::wstring& name) const;
};

// Far layer that scrolls at its own speed.
class BackgroundLayer {
public:
    void update(float dt);              // 0x49c580
    int offsetX() const;                // 0x49c680
    int offsetY() const;                // 0x49c790

    std::wstring name;                  // +0x00
    float scaleX = 1.0f, scaleY = 1.0f; // +0x1c: share of the camera movement
    int rows = 0;                       // +0x24
    int columns = 0;                    // +0x28
    std::vector<int> tiles;             // +0x2c
    float speedX = 0.0f, scrollX = 0.0f;    // +0x44
    float speedY = 0.0f, scrollY = 0.0f;    // +0x4c
    float waveSizeX = 0.0f, waveTimeX = 0.0f, waveClockX = 0.0f;    // +0x54
    float waveSizeY = 0.0f, waveTimeY = 0.0f, waveClockY = 0.0f;    // +0x60
};

// Everything read from one level file (0x1e4 bytes in the original).
class MapLoader {
public:
    static constexpr const wchar_t* kMapFolder = L"assets/data/maps/";

    MapLoader() = default;                          // 0x49cb60
    // Reads assets/data/maps/<levelName>.tmx. Returns false when the file is missing or unreadable.
    bool load(const std::wstring& levelName);       // 0x49d0d0

    std::unique_ptr<TileSet> tileSet;               // +0x00
    std::list<BackgroundLayer> backgrounds;         // +0x04
    std::vector<int> tiles;                         // +0x08: layer "Tiles"
    std::vector<int> foreground;                    // +0x24: layer "foreground", may be empty
    int columns = 0;                                // +0x40
    int rows = 0;                                   // +0x44
    std::list<MapObject> scenes;                    // +0x48
    std::list<MapObject> platforms;                 // +0x64
    std::list<MapObject> enemies;                   // +0x80
    std::list<MapObject> items;                     // +0x9c
    std::list<MapObject> general;                   // +0xb8
    std::list<MapObject> camera;                    // +0xd4
    std::list<MapObject> tileAreas;                 // +0xf0: group "dataExt"
    std::list<std::vector<std::wstring>> winConditions;  // +0x10c
    std::wstring playerName;                        // +0x144
    std::wstring nextLevel;                         // +0x160
    bool toEnding = true;                           // +0x17c
    std::wstring winMusic;                          // +0x180
    float winTime = 0.0f;                           // +0x19c
    std::wstring loseMusic;                         // +0x1a0
    float loseTime = 0.0f;                          // +0x1bc
    bool useHud = false;                            // +0x1c4
    bool useSave = false;                           // +0x1c5
    std::wstring defaultMusic;                      // +0x1c8
    std::wstring platformCharacter;                 // written to CharacterFactory+0x34

private:
    void readProperties(const assets::XmlNode& map);           // 0x49d950
    bool readTileSet(const std::wstring& file, int firstId);   // 0x4a0160
    void readBackgrounds(const std::wstring& file);            // 0x4a0c60
    void readObjects(const assets::XmlNode& group, std::list<MapObject>& objects);
    int objectCounter = 0;                          // +0x1c0
};
