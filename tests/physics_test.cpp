// Runs the cases of tests/physics_cases.py through the rebuilt physics and prints the state after every step as exact
// float bits, to compare with what the original code gave.   physics_test CASES_FILE
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include "game/Physics.h"
#include "game/TileMap.h"

namespace {
float readFloat(std::istream& in) {
    std::string text;
    in >> text;
    const unsigned bits = static_cast<unsigned>(std::stoul(text, nullptr, 16));
    float value;
    std::memcpy(&value, &bits, 4);
    return value;
}
unsigned bitsOf(float value) {
    unsigned bits;
    std::memcpy(&bits, &value, 4);
    return bits;
}
}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) { std::puts("physics_test CASES_FILE"); return 1; }
    std::ifstream in(argv[1]);
    int rows, columns;
    while (in >> rows >> columns) {
        std::string tiles;
        in >> tiles;
        GameTileMap map(rows, columns);
        for (int i = 0; i < rows * columns; ++i) {
            GameTile& tile = map.tile(i / columns, i % columns);
            const char kind = tiles[static_cast<size_t>(i)];
            tile.solid = kind == '#';
            tile.oneWay = kind == '^';
            tile.water = kind == '~';
            tile.damage = kind == 'x' ? 1 : 0;
        }
        CharacterPhysicsEntity body;
        body.tileMap = &map;
        in >> body.halfWidth >> body.halfFeetWidth >> body.height;
        body.y.acceleration = readFloat(in);
        body.x.friction = readFloat(in);
        body.x.maxSpeed = readFloat(in);
        body.y.maxSpeed = readFloat(in);
        body.wallBounce = readFloat(in);
        body.floorBounce = readFloat(in);
        body.fallStartSpeed = readFloat(in);
        int steps;
        in >> steps;
        while (steps-- > 0) {
            char step;
            int a, b;
            in >> step;
            switch (step) {
                case 'U': body.update(readFloat(in)); break;
                case 'S': in >> a >> b; body.setPosition(a, b); break;
                case 'M':
                    in >> a >> b;
                    body.moveTo(static_cast<int>(body.x.position) + a, static_cast<int>(body.y.position) + b);
                    break;
                case 'D': body.descend(); break;
                case 'L': body.landOnPlatform(); break;
                case 'B': body.blockTiles(); break;
                case 'N': body.unblockTiles(); break;
                case 'V': body.x.velocity = readFloat(in); body.y.velocity = readFloat(in); break;
                case 'F': body.x.force = readFloat(in); body.y.force = readFloat(in); break;
                case 'J': body.onFloor = body.onPlatform = false; body.y.velocity = readFloat(in); break;
            }
            std::printf("%c %08x %08x %08x %08x %d%d%d%d %d%d%d%d%d%d%d\n", step, bitsOf(body.x.position),
                        bitsOf(body.y.position), bitsOf(body.x.velocity), bitsOf(body.y.velocity), body.onFloor,
                        body.onPlatform, body.hitWall, body.hitFloor, body.touchesWater(), body.isFullyInWater(),
                        body.touchesDamage(), body.canDescend(), body.isCliffRight(), body.isCliffLeft(),
                        body.isInSolidTile());
        }
    }
}
