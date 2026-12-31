// Physics of everything that moves: integration, collision with solid tiles and one-way platforms.
#pragma once
#include "engine/Motion.h"

class GameTile;
class GameTileMap;

// 0x4bafc0: largest whole number not above the value (the original rounds down, also below zero).
int floorToInt(float value);

// Body with a box: x is the middle of the box and y its bottom (the feet).
class PlatformPhysicsEntity {
public:
    PlatformPhysicsEntity() = default;
    virtual ~PlatformPhysicsEntity() = default;

    void update(float dt);                  // 0x47ebd0
    void setPosition(int x, int y);         // 0x47ec90: teleports, then pushes out of walls
    void moveTo(int x, int y);              // 0x487260: moves there, stopped by walls on the way
    void descend();                         // 0x4871b0: one pixel down, to fall through a one-way platform
    void landOnPlatform();                  // 0x483a10: stands on a moving platform
    void leavePlatform();                   // inlined: the moving platform is gone or was left
    void placeX(int newX);                  // inlined in 0x483260: like setPosition, but only sideways
    void placeY(int newY);

    bool touchesWater() const;              // 0x487580: any tile behind the box is water
    bool isFullyInWater() const;            // 0x487720: all tiles behind the box are water
    bool touchesDamage() const;             // 0x4878c0: any tile behind the box hurts
    bool canDescend() const;                // 0x4872d0: no solid tile half a tile below the feet
    bool isCliffRight() const;              // 0x487360: neither solid nor one-way tile below, next to the feet
    bool isCliffLeft() const;               // 0x4873c0
    bool isInSolidTile() const;             // 0x487420
    void blockTiles();                      // 0x487a60: makes the covered tiles solid (doors)
    void unblockTiles();                    // 0x487bd0

    GameTileMap* tileMap = nullptr;         // +0x04
    bat::AxisMotion x;                      // +0x0c
    bat::AxisMotion y;                      // +0x28: its acceleration is the gravity
    bat::Vec2 previousPosition;             // +0x44: before the last update
    bat::Vec2 lastPosition;                 // +0x4c: where the collision sweep starts
    bat::Vec2 targetPosition;               // +0x54: where the collision sweep ends
    bool collisionEnabled = true;           // +0x5c
    int halfWidth = 0;                      // +0x60: used against walls
    int halfFeetWidth = 0;                  // +0x64: used against floors and ceilings
    int height = 0;                         // +0x68
    float wallBounce = 0.0f;                // +0x6c: speed factor after hitting a wall
    float floorBounce = 0.0f;               // +0x70: speed factor after hitting a floor or ceiling
    float fallStartSpeed = 0.0f;            // +0x74: vertical speed when the floor ends
    bool onFloor = false;                   // +0x78
    bool onPlatform = false;                // +0x79: carried by a moving platform
    bool unknown7a = false;                 // +0x7a
    bool hitWall = false;                   // +0x7b: during the last update
    bool hitFloor = false;                  // +0x7c: during the last update

protected:
    virtual void onUpdate(float /*dt*/) {}  // slot 1: called at the end of update
    // Slot 2, 0x4a2de0: does this tile stop a box edge that moves from prev to pos?
    virtual bool isCollision(int prev, int pos, bool vertical, const GameTile& tile, bool ignoreOneWay) const;

private:
    void resolve();                         // 0x47ed40
    void resolveX();                        // 0x47eee0
    void resolveY();                        // 0x47f2a0
    bool checkRow(int xStart, int xEnd, int previousY, int rowY, bool ignoreOneWay) const;        // 0x47ee60
    bool checkColumn(int yStart, int yEnd, int previousX, int columnX, bool ignoreOneWay) const;  // 0x47f5e0
    // Looks at the tiles behind the box; true as soon as one fulfils the test.
    template <class Test> bool anyCoveredTile(Test test) const;
    bool isCliffAt(int xBesideFeet) const;
    void setBlockedTiles(bool blocked);
};

// The body of every GameSubject; adds nothing in the original.
class CharacterPhysicsEntity : public PlatformPhysicsEntity {};
