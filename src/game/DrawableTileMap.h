// DrawableGameTileMap: the level on the screen. Owns the tiles, the stage and the camera; draws what is visible.
#pragma once
#include <list>
#include <memory>
#include <vector>
#include "engine/Entity.h"
#include "engine/Sprite.h"
#include "game/AutoCamera.h"
#include "game/Stage.h"
#include "game/TileMap.h"

class SpriteAnim;

// Slides the picture back to its place after the camera had to jump.
class CameraJump {
public:
    void add(float jump);               // starts again with what is left of the last one
    void update(float dt);              // 0x4992b0
    float offset() const { return distance * share; }

private:
    float distance = 0.0f;              // DrawableGameTileMap+0x470
    float share = 0.0f;                 // +0x43c: goes from 1 to 0
    float time = 1.5f;                  // +0x440
};

class DrawableGameTileMap : public bat::Entity {
public:
    // Puts its layers under `parent`. Tile numbers and backgrounds are copied from the loader.
    DrawableGameTileMap(const MapLoader& loader, bat::DisplayObject& parent);       // 0x493ed0
    ~DrawableGameTileMap() override;                            // 0x494560

    // Places everything of the map, in the order of 0x47f6f0: from the tile areas to factory.reserve(100).
    void populate(const MapLoader& loader);

    void update(float dt) override;                             // 0x4947c0
    void reset() override;                                      // 0x494c50: prepares the sprites of this frame

    std::unique_ptr<GameTileMap> map;   // +0x480
    Stage* stage;                       // +0x47c: a child of this entity
    AutoCamera camera;                  // +0x478
    int totalCoins = 0;                 // +0x544

private:
    // Sprites that are used again in every frame.
    template <class T> struct Pool {
        bat::DisplayObject* layer = nullptr;
        std::vector<std::unique_ptr<T>> sprites;
        size_t used = 0;
        void grow(size_t count);        // 0x475f20
        T* next();                      // 0x476030: null when all are used
        void hideRest();                // 0x4760a0
    };

    // Screen squares hidden by an opaque tile of a nearer layer (0x34 bytes, 0x497e10).
    struct CoverGrid {
        int offsetX = 0, offsetY = 0;   // +0x2c
        std::vector<bool> covered;
    };

    void applyTileAreas(const std::list<MapObject>& areas);     // 0x4988f0
    void placeCamera(const std::list<MapObject>& objects);      // 0x496260
    void placeEnemies(const std::list<MapObject>& objects);     // 0x496560
    void placeItems(const std::list<MapObject>& objects);       // 0x497320, 0x4977c0
    void placePlatforms(const std::list<MapObject>& objects);   // 0x4973b0, 0x497570
    void placeGeneral(const std::list<MapObject>& objects, const std::wstring& playerName);     // 0x4968e0
    void placePlayer(const MapObject& start, const std::wstring& playerName);
    void openSecretZone(const MapObject& zone);
    void addWinConditions(const std::list<std::vector<std::wstring>>& conditions);              // 0x498d20

    void updateCamera(float dt);                                // 0x498570
    void centerCamera();                                        // 0x4984d0: without sliding
    void applyLockZones(int& x, int& y) const;                  // 0x498160
    void clampToMap(int& x, int& y) const;                      // 0x498100

    void drawCharacters(int offsetX, int offsetY);              // 0x495e10
    void drawForeground(int cameraX, int cameraY);              // 0x495610
    void drawTiles(int cameraX, int cameraY);                   // 0x4958e0
    void drawBackground(const BackgroundLayer& layer, int cameraX, int cameraY);    // 0x495120
    CoverGrid& nextCoverGrid(int offsetX, int offsetY);
    bool isUncovered(int row, int column, size_t gridCount, int offsetX, int offsetY) const;    // 0x497eb0
    bool isUncoveredBy(const CoverGrid& grid, int row, int column, int offsetX, int offsetY) const;  // 0x497f10

    bat::DisplayObject foregroundLayer;     // +0x178
    bat::DisplayObject tileLayer;           // +0x20c: backgrounds and tiles
    bat::DisplayObject characterLayer;      // +0x2a0
    bat::DisplayObject interfaceLayer;      // +0x334
    int visibleRows, visibleColumns;        // +0x3d8
    std::vector<int> tileNumbers;           // +0x484: 1 = first tile of the set
    std::vector<int> foreground;            // +0x3e4
    std::list<BackgroundLayer> backgrounds; // +0x400: nearest last
    std::list<IntRect> lockZones;           // +0x404: lines and boxes the screen must not cross
    bat::Vec2 cameraPosition;               // +0x420
    int wantedX = 0, wantedY = 0;           // +0x428
    CameraJump jumpX, jumpY;                // +0x430
    Pool<SpriteAnim> characterSprites;      // +0x49c
    Pool<bat::Sprite> tileSprites;          // +0x4c8
    Pool<bat::Sprite> foregroundSprites;    // +0x4f4
    std::vector<CoverGrid> coverGrids;      // +0x520
    size_t usedCoverGrids = 0;              // +0x538
};
