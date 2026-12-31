#include "game/DrawableTileMap.h"
#include <algorithm>
#include <cstdlib>
#include <map>
#include <sstream>
#include "assets/Animation.h"
#include "assets/AssetSets.h"
#include "assets/Xml.h"
#include "engine/Log.h"
#include "engine/MathUtil.h"
#include "engine/Settings.h"
#include "game/CharacterFactory.h"
#include "script/GameSubject.h"
#include "ui/Game.h"
#include "ui/Screens.h"

namespace {
constexpr int kTileSize = 32;
constexpr int kCharacterSprites = 300;
constexpr float kSlideTime = 1.5f;          // seconds the picture needs to slide back after a jump
constexpr int kLongestStep = 32;            // a camera movement of more pixels in one frame is a jump

std::vector<std::wstring> split(const std::wstring& text) {
    std::vector<std::wstring> parts;
    std::wistringstream stream(text);
    for (std::wstring part; std::getline(stream, part, L',');) parts.push_back(part);
    return parts;
}

// 0x4b7780: 0xAARRGGBB
bat::Color colorOf(unsigned argb) {
    return {static_cast<float>(argb >> 16 & 0xff) / 255.0f, static_cast<float>(argb >> 8 & 0xff) / 255.0f,
            static_cast<float>(argb & 0xff) / 255.0f, static_cast<float>(argb >> 24) / 255.0f};
}

// The number given to the next object of the level, or -1 if the object was collected or beaten for good.
int nextSpawnNumber() {
    const int number = LevelState::spawnCounter++;
    Game& game = Game::instance();
    if (!game.isNextRemovedSubject(number)) return number;
    game.skipRemovedSubject();
    return -1;
}

SpawnInfo spawnInfoOf(const std::wstring& name, const GameSubject& subject) {
    SpawnInfo info;
    info.name = name;
    info.x = subject.position().x;
    info.y = subject.position().y;
    info.firstState = subject.def.firstState;
    info.persistentState = subject.def.persistentState;
    return info;
}

// The feet go to the middle of the lower border of the object.
void placeInObject(GameSubject& subject, const MapObject& object) {
    subject.physics.setPosition(object.width / 2 + object.x, object.height - 1 + object.y);
}

// Tile 0 means "nothing here".
TileOpacity opacityOf(int tileNumber) {
    const std::vector<TileOpacity>& opacity = LevelAssets::instance().tileOpacity;
    const size_t index = static_cast<size_t>(tileNumber - 1);
    return tileNumber > 0 && index < opacity.size() ? opacity[index] : TileOpacity::Empty;
}

void showTile(bat::Sprite* sprite, int tileNumber, int x, int y) {
    if (!sprite) return;
    sprite->setFrame(LevelAssets::instance().tiles[static_cast<size_t>(tileNumber - 1)]);
    sprite->x = static_cast<float>(x);
    sprite->y = static_cast<float>(y);
}

int wrap(int index, int count) {
    while (index < 0) index += count;
    return index % count;
}
}  // namespace

// --- CameraJump ---

void CameraJump::add(float jump) {
    distance = share * distance + jump;
    share = 1.0f;
    time = 0.0f;
}

// 0x4992b0, 0x4c6a40: fast at first, then slower
void CameraJump::update(float dt) {
    time += dt;
    if (time > kSlideTime) time = kSlideTime;
    const float left = 1.0f - time / kSlideTime;
    share = 1.0f - (1.0f - left * left);
}

// --- Pool ---

// 0x475f20
template <class T> void DrawableGameTileMap::Pool<T>::grow(size_t count) {
    for (size_t i = 0; i < count; ++i) {
        sprites.push_back(std::make_unique<T>());
        layer->addChild(sprites.back().get());
    }
}

// 0x476030. Starts with the newest sprite, which is drawn last: what is asked for first ends up on top.
template <class T> T* DrawableGameTileMap::Pool<T>::next() {
    if (used == sprites.size()) return nullptr;
    T* sprite = sprites[sprites.size() - ++used].get();
    sprite->visible = true;
    return sprite;
}

// 0x4760a0
template <class T> void DrawableGameTileMap::Pool<T>::hideRest() {
    for (size_t i = used; i < sprites.size(); ++i) sprites[sprites.size() - 1 - i]->visible = false;
}

// --- DrawableGameTileMap ---

// 0x493ed0
DrawableGameTileMap::DrawableGameTileMap(const MapLoader& loader, bat::DisplayObject& parentLayer)
    : visibleRows(Stage::kViewHeight / kTileSize + 1), visibleColumns(Stage::kViewWidth / kTileSize + 1),
      tileNumbers(loader.tiles) {
    parentLayer.addChild(&display);
    display.addChild(&tileLayer);
    display.addChild(&characterLayer);
    display.addChild(&foregroundLayer);
    display.addChild(&interfaceLayer);

    tileSprites.layer = &tileLayer;
    characterSprites.layer = &characterLayer;
    foregroundSprites.layer = &foregroundLayer;
    tileSprites.grow(static_cast<size_t>(visibleRows * visibleColumns));
    characterSprites.grow(kCharacterSprites);
    CoverGrid grid;
    grid.covered.resize(static_cast<size_t>(visibleRows * visibleColumns));
    coverGrids.push_back(grid);

    map = std::make_unique<GameTileMap>(loader.rows, loader.columns, kTileSize);
    stage = new Stage;
    stage->attachInterface(interfaceLayer);
    stage->tileMap = map.get();
    addChild(stage);

    if (!loader.tileSet || loader.tileSet->tiles.empty()) return;
    for (int row = 0; row < map->rows; ++row)
        for (int column = 0; column < map->columns; ++column) {
            const TileProperties* properties =
                loader.tileSet->find(tileNumbers[static_cast<size_t>(row * map->columns + column)]);
            if (!properties) properties = &loader.tileSet->tiles.front();
            GameTile& tile = map->tile(row, column);
            tile.solid = properties->solid;
            tile.oneWay = properties->oneWay;
            tile.damage = properties->damage;
            tile.water = properties->water;
            tile.invisible = properties->invisible;
            tile.blocked = false;
        }
}

// 0x494560
DrawableGameTileMap::~DrawableGameTileMap() = default;

// Second half of 0x47f6f0. The order matters: it decides the spawn numbers that the save file refers to.
void DrawableGameTileMap::populate(const MapLoader& loader) {
    CharacterFactory& factory = CharacterFactory::instance();
    if (!loader.platformCharacter.empty()) factory.platformCharacter = loader.platformCharacter;

    applyTileAreas(loader.tileAreas);
    placeCamera(loader.camera);
    placeEnemies(loader.enemies);
    placeItems(loader.items);
    placePlatforms(loader.platforms);
    placeGeneral(loader.general, loader.playerName);
    addWinConditions(loader.winConditions);

    stage->nextLevel = loader.nextLevel;
    stage->toEnding = loader.toEnding;
    stage->winMusic = loader.winMusic;
    stage->winTime = loader.winTime;
    stage->loseMusic = loader.loseMusic;
    stage->loseTime = loader.loseTime;

    backgrounds = loader.backgrounds;                           // 0x497ce0
    for (const BackgroundLayer& layer : backgrounds) {
        tileSprites.grow(static_cast<size_t>((layer.columns + 1) * (layer.rows + 1)));
        CoverGrid grid;
        grid.covered.resize(static_cast<size_t>(visibleRows * visibleColumns));
        coverGrids.push_back(grid);
    }
    if (!loader.foreground.empty()) {                           // 0x497d90
        foreground = loader.foreground;
        foregroundSprites.grow(static_cast<size_t>((visibleColumns + 1) * (visibleRows + 1)));
    }
    factory.reserve(100);
}

// 0x4988f0
void DrawableGameTileMap::applyTileAreas(const std::list<MapObject>& areas) {
    for (const MapObject& area : areas) {
        const int firstColumn = area.x / kTileSize;
        const int firstRow = (kTileSize / 2 + area.y) / kTileSize;
        const std::vector<std::wstring> words = split(area.name);
        for (int c = 0; c < area.width / kTileSize; ++c)
            for (int r = 0; r < area.height / kTileSize; ++r) {
                GameTile& tile = map->tile(firstRow + r, firstColumn + c);
                for (const std::wstring& word : words) {
                    if (word == L"water") tile.water = true;
                    else if (word == L"solid") tile.solid = true;
                    else if (word == L"up") tile.oneWay = true;
                    else if (word == L"invisible") tile.invisible = true;
                }
            }
    }
}

// 0x496260. Points (named 1, 2, 3 ...) make an automatic camera path; lines and boxes are borders for the screen.
void DrawableGameTileMap::placeCamera(const std::list<MapObject>& objects) {
    constexpr float kPathSpeed = 60.0f;
    std::map<int, const MapObject*> points;
    for (const MapObject& object : objects) {
        if (object.width == 0 && object.height == 0) points[assets::toInt(object.name)] = &object;
        else lockZones.push_back({object.x, object.y, object.width, object.height});
    }
    int number = 1;
    for (auto point = points.find(number); point != points.end(); point = points.find(++number))
        stage->addPathPoint(static_cast<float>(point->second->x), static_cast<float>(point->second->y), kPathSpeed);
    if (number > 1 && stage->cameraSubject) {
        camera.follow(*stage->cameraSubject);
        centerCamera();
    }
}

// 0x496560
void DrawableGameTileMap::placeEnemies(const std::list<MapObject>& objects) {
    for (const MapObject& object : objects) {
        const int number = nextSpawnNumber();
        if (number < 0) continue;
        GameSubject* enemy = CharacterFactory::instance().createEnemy(object);
        if (!enemy) {
            bat::logWarning(L"[Warning] Enemy not found: " + object.name);
            continue;
        }
        enemy->spawnNumber = number;
        stage->addCharacter(*enemy);
        enemy->interaction->team = 1;
        placeInObject(*enemy, object);
        enemy->setSpawnInfo(spawnInfoOf(object.name, *enemy));
    }
}

// 0x497320, 0x4977c0. An item object is filled with items, one per tile.
void DrawableGameTileMap::placeItems(const std::list<MapObject>& objects) {
    const auto fill = [this](const MapObject& object) {
        const std::vector<std::wstring> parameters = split(object.type);
        for (int c = 0; c < object.width / kTileSize; ++c)
            for (int r = 0; r < object.height / kTileSize; ++r) {
                if (object.name == L"Coin") ++totalCoins;
                const int number = nextSpawnNumber();
                if (number < 0) continue;
                const int x = kTileSize / 2 + object.x + c * kTileSize;
                const int y = object.y + kTileSize + r * kTileSize;
                GameSubject* item = CharacterFactory::instance().createItem(object.name, L"", 1, x, y, true);
                if (!item) {
                    bat::logWarning(L"Cannot create the item: " + object.name + L" there's no space in the pool");
                    return;
                }
                item->spawnNumber = number;
                SpawnInfo info = spawnInfoOf(object.name, *item);
                info.x = static_cast<float>(x);
                info.y = static_cast<float>(y);
                item->setSpawnInfo(info);
                item->physics.collisionEnabled = false;
                stage->addItem(*item);
                item->creationParameters.insert(item->creationParameters.end(), parameters.begin(), parameters.end());
            }
    };
    for (const MapObject& object : objects) fill(object);
    Game::instance().totalCoins = totalCoins;
}

// 0x4973b0, 0x497570
void DrawableGameTileMap::placePlatforms(const std::list<MapObject>& objects) {
    for (const MapObject& object : objects) {
        const std::wstring* countText = object.property(L"count");
        const std::wstring* timeScaleText = object.property(L"timeScale");
        const int count = countText ? assets::toInt(*countText) : 1;
        const float timeScale = timeScaleText ? assets::toFloat(*timeScaleText) : 1.0f;
        for (int i = 0; i < count; ++i) {
            const int number = nextSpawnNumber();
            if (number < 0) continue;
            GameSubject* platform = CharacterFactory::instance().createPlatform(object, timeScale, count, i);
            if (!platform) {
                bat::logWarning(L"Cannot create the platform");
                continue;
            }
            platform->spawnNumber = number;
            stage->addPlatform(*platform);
        }
    }
}

// 0x4968e0
void DrawableGameTileMap::placeGeneral(const std::list<MapObject>& objects, const std::wstring& playerName) {
    for (const MapObject& object : objects) {
        if (object.name == L"Start") {
            placePlayer(object, playerName);
        } else if (object.name == L"SecretZone") {
            openSecretZone(object);
        } else if (!object.name.empty() && object.name[0] == L'*') {
            const int number = nextSpawnNumber();
            if (number < 0) continue;
            const std::wstring name = object.name.substr(1);
            GameSubject* actor = CharacterFactory::instance().createFromMap(name, object, SubjectKind::Actor);
            if (!actor) {
                bat::logWarning(L"[!]Actor missing: " + name);
                continue;
            }
            actor->spawnNumber = number;
            stage->addCharacter(*actor);
            actor->interaction->team = 0;
            placeInObject(*actor, object);
            actor->setSpawnInfo(spawnInfoOf(name, *actor));
        } else {
            bat::logWarning(L"Unused General-Layer data: " + object.name);
        }
    }
}

// Part of 0x4968e0
void DrawableGameTileMap::placePlayer(const MapObject& start, const std::wstring& playerName) {
    GameSubject* player = CharacterFactory::instance().createFromMap(playerName, start, SubjectKind::Player);
    if (!player) return;
    stage->addCharacter(*player);
    const Game& game = Game::instance();
    if (game.checkpointX == 0.0f && game.checkpointY == 0.0f) {
        placeInObject(*player, start);
    } else {
        const int x = floorToInt(game.checkpointX), y = floorToInt(game.checkpointY);
        player->physics.setPosition(x, y);
        if (stage->cameraSubject) stage->cameraSubject->physics.setPosition(x, y);
    }
    player->addAlias(L"player");
    player->interaction->team = 0;
    player->consumeItemsMode = 0;
    player->setSpawnInfo(spawnInfoOf(playerName, *player));
    if (stage->followsPath()) return;
    camera.follow(*player);
    centerCamera();
}

// Part of 0x4968e0: walls that the player can walk through.
void DrawableGameTileMap::openSecretZone(const MapObject& zone) {
    for (int y = kTileSize / 2; y < zone.height; y += kTileSize)
        for (int x = kTileSize / 2; x < zone.width; x += kTileSize)
            map->tileAtPixel(zone.x + x, zone.y + y).solid = false;
}

// 0x498d20: "*Name" must be there, "*Name,flag" must have the flag, "!Name" must be gone.
void DrawableGameTileMap::addWinConditions(const std::list<std::vector<std::wstring>>& conditions) {
    for (const std::vector<std::wstring>& words : conditions) {
        if (words.empty() || words[0].empty()) continue;
        const wchar_t sign = words[0][0];
        const std::wstring label = words[0].substr(1);
        if (sign == L'*' && words.size() == 1) {
            stage->winConditions.push_back([label](Stage& s) { return s.findActor(label) != nullptr; });
        } else if (sign == L'*') {
            stage->winConditions.push_back([label, flag = words[1]](Stage& s) {
                const GameSubject* subject = s.findActor(label);
                return subject && subject->states.hasFlag(flag);
            });
        } else if (sign == L'!') {
            stage->winConditions.push_back([label](Stage& s) { return s.findActor(label) == nullptr; });
        } else {
            bat::logWarning(L"Warning!! Condition not found");
        }
    }
}

// 0x4947c0
void DrawableGameTileMap::update(float dt) {
    if (Game::instance().paused) return;
    Entity::update(dt);
    for (BackgroundLayer& layer : backgrounds) layer.update(dt);
    if (stage->shakeRequested) {
        stage->shakeRequested = false;
        camera.shake(stage->shakeTime, stage->shakePixels);
    }
    updateCamera(dt);
}

// --- Camera ---

// 0x498570
void DrawableGameTileMap::updateCamera(float dt) {
    camera.update(dt);
    int x = camera.viewX(), y = camera.viewY();
    applyLockZones(x, y);
    if (std::abs(wantedX - x) > kLongestStep) jumpX.add(static_cast<float>(wantedX - x));
    if (std::abs(wantedY - y) > kLongestStep) jumpY.add(static_cast<float>(wantedY - y));
    wantedX = x;
    wantedY = y;
    jumpX.update(dt);
    jumpY.update(dt);
    cameraPosition.x = static_cast<float>(x) + bat::math::floor(jumpX.offset());
    cameraPosition.y = static_cast<float>(y) + bat::math::floor(jumpY.offset());

    int viewX = floorToInt(cameraPosition.x), viewY = floorToInt(cameraPosition.y);
    clampToMap(viewX, viewY);
    stage->view.x = viewX;
    stage->view.y = viewY;
}

// 0x4984d0
void DrawableGameTileMap::centerCamera() {
    int x = camera.viewX(), y = camera.viewY();
    applyLockZones(x, y);
    wantedX = x;
    wantedY = y;
    cameraPosition = {static_cast<float>(x), static_cast<float>(y)};
}

// 0x498160. A border that would be visible is moved to the edge of the screen, on the side where the subject is.
void DrawableGameTileMap::applyLockZones(int& x, int& y) const {
    const int subjectX = camera.subjectX(), subjectY = camera.subjectY();
    const auto lock = [](int& view, int size, int border, int subject) {
        if (border <= view || border >= view + size) return false;
        view = subject < border ? border - size : border;
        return true;
    };
    for (const IntRect& zone : lockZones) {
        const bool besideX = zone.y <= subjectY && subjectY <= zone.y + zone.h;
        const bool besideY = zone.x <= subjectX && subjectX <= zone.x + zone.w;
        if (zone.w == 0) {
            if (besideX) lock(x, Stage::kViewWidth, zone.x, subjectX);
        } else if (zone.h == 0) {
            if (besideY) lock(y, Stage::kViewHeight, zone.y, subjectY);
        } else {
            const bool inside = zone.x < subjectX && subjectX < zone.x + zone.w &&
                                zone.y < subjectY && subjectY < zone.y + zone.h;
            if (inside) continue;
            if (besideX && !lock(x, Stage::kViewWidth, zone.x, subjectX))
                lock(x, Stage::kViewWidth, zone.x + zone.w, subjectX);
            if (besideY && !lock(y, Stage::kViewHeight, zone.y, subjectY))
                lock(y, Stage::kViewHeight, zone.y + zone.h, subjectY);
        }
    }
}

// 0x498100
void DrawableGameTileMap::clampToMap(int& x, int& y) const {
    const auto clamp = [](int& view, int size, int mapSize) {
        if (view < 0) view = 0;
        else if (view + size > mapSize) view = mapSize - size;
    };
    clamp(x, Stage::kViewWidth, map->columns * map->tileSize());
    clamp(y, Stage::kViewHeight, map->rows * map->tileSize());
}

// --- Drawing ---

// 0x494c50
void DrawableGameTileMap::reset() {
    Entity::reset();
    int x = floorToInt(cameraPosition.x), y = floorToInt(cameraPosition.y);
    clampToMap(x, y);

    characterSprites.used = 0;
    tileSprites.used = 0;
    foregroundSprites.used = 0;
    usedCoverGrids = 0;

    drawCharacters(-x, -y);
    if (!foreground.empty()) drawForeground(x, y);
    drawTiles(x, y);
    if (bat::GlobalConfig::instance().unknown0c)
        for (auto layer = backgrounds.rbegin(); layer != backgrounds.rend(); ++layer) drawBackground(*layer, x, y);

    for (size_t i = characterSprites.used; i < characterSprites.sprites.size(); ++i)    // 0x475d50
        characterSprites.sprites[characterSprites.sprites.size() - 1 - i]->player = nullptr;
    characterSprites.hideRest();
    tileSprites.hideRest();
    foregroundSprites.hideRest();
}

// 0x495e10
void DrawableGameTileMap::drawCharacters(int offsetX, int offsetY) {
    for (auto it = stage->activeSubjects.rbegin(); it != stage->activeSubjects.rend(); ++it) {
        const GameSubject& subject = **it;
        if (!subject.visible || !subject.images) continue;
        SpriteAnim* sprite = characterSprites.next();
        if (!sprite) continue;
        sprite->color = colorOf(0xffffff);
        sprite->colorMode = bat::ColorMode::Multiply;
        sprite->blendMode = bat::BlendMode::Alpha;
        sprite->setLibrary(L"Character", subject.images);
        sprite->setPlayer(&subject.player);
        const bat::Vec2 position = subject.position();
        sprite->x = bat::math::floor(position.x) + static_cast<float>(offsetX) + static_cast<float>(subject.shakeOffsetX());
        sprite->y = bat::math::floor(position.y) + static_cast<float>(offsetY);
        sprite->scaleX = static_cast<float>(subject.facing);
        sprite->depth = subject.def.depth;
        const bool blinking = subject.stateBlend != bat::BlendMode::Alpha;
        const bat::BlendMode mode = blinking ? subject.stateBlend : subject.blend;
        if (mode != bat::BlendMode::Alpha) {
            sprite->blendMode = mode;
            sprite->color = colorOf(blinking ? subject.stateTint : subject.tint);
        }
    }
    characterLayer.sortChildrenByDepth();
}

// 0x495610
void DrawableGameTileMap::drawForeground(int cameraX, int cameraY) {
    const int firstRow = map->rowOf(cameraY), firstColumn = map->columnOf(cameraX);
    const int offsetX = cameraX % kTileSize, offsetY = cameraY % kTileSize;
    for (int r = 0; r < visibleRows; ++r)
        for (int c = 0; c < visibleColumns; ++c) {
            const size_t index = static_cast<size_t>(map->columns * (r + firstRow) + c + firstColumn);
            if (r + firstRow < 0 || c + firstColumn < 0 || index >= foreground.size()) continue;
            const int number = foreground[index];
            if (opacityOf(number) == TileOpacity::Empty) continue;
            showTile(foregroundSprites.next(), number, c * kTileSize - offsetX, r * kTileSize - offsetY);
        }
}

DrawableGameTileMap::CoverGrid& DrawableGameTileMap::nextCoverGrid(int offsetX, int offsetY) {
    CoverGrid& grid = coverGrids[usedCoverGrids++];
    grid.offsetX = offsetX;
    grid.offsetY = offsetY;
    return grid;
}

// 0x4958e0
void DrawableGameTileMap::drawTiles(int cameraX, int cameraY) {
    const int firstRow = map->rowOf(cameraY), firstColumn = map->columnOf(cameraX);
    const int offsetX = cameraX % kTileSize, offsetY = cameraY % kTileSize;
    CoverGrid& grid = nextCoverGrid(offsetX, offsetY);
    for (int r = 0; r < visibleRows; ++r)
        for (int c = 0; c < visibleColumns; ++c) {
            const int row = r + firstRow, column = c + firstColumn;
            const size_t cell = static_cast<size_t>(r * visibleColumns + c);
            const size_t index = static_cast<size_t>(map->columns * row + column);
            grid.covered[cell] = false;
            if (row < 0 || column < 0 || index >= tileNumbers.size()) continue;
            if (!foreground.empty() && opacityOf(foreground[index]) == TileOpacity::Opaque) {
                grid.covered[cell] = true;
                continue;
            }
            const int number = tileNumbers[index];
            const TileOpacity opacity = opacityOf(number);
            grid.covered[cell] = opacity == TileOpacity::Opaque;
            // original quirk: an invisible opaque tile still hides the backgrounds behind it
            if (opacity == TileOpacity::Empty || map->tile(index / map->columns, index % map->columns).invisible) continue;
            showTile(tileSprites.next(), number, c * kTileSize - offsetX, r * kTileSize - offsetY);
        }
}

// 0x495120. The layer repeats itself in both directions.
void DrawableGameTileMap::drawBackground(const BackgroundLayer& layer, int cameraX, int cameraY) {
    const int x = floorToInt(static_cast<float>(cameraX) * layer.scaleX) - layer.offsetX();
    const int y = floorToInt(static_cast<float>(cameraY) * layer.scaleY) - layer.offsetY();
    const int firstRow = map->rowOf(y), firstColumn = map->columnOf(x);
    const int offsetX = x % kTileSize, offsetY = y % kTileSize;
    const size_t nearerGrids = usedCoverGrids;
    CoverGrid& grid = nextCoverGrid(offsetX, offsetY);
    if (layer.rows <= 0 || layer.columns <= 0) return;
    for (int r = 0; r < visibleRows; ++r)
        for (int c = 0; c < visibleColumns; ++c) {
            const int row = wrap(r + firstRow, layer.rows), column = wrap(c + firstColumn, layer.columns);
            const int number = layer.tiles[static_cast<size_t>(row * layer.columns + column)];
            const TileOpacity opacity = opacityOf(number);
            grid.covered[static_cast<size_t>(r * visibleColumns + c)] = opacity == TileOpacity::Opaque;
            if (opacity == TileOpacity::Empty || !isUncovered(r, c, nearerGrids, offsetX, offsetY)) continue;
            showTile(tileSprites.next(), number, c * kTileSize - offsetX, r * kTileSize - offsetY);
        }
}

// 0x497eb0
bool DrawableGameTileMap::isUncovered(int row, int column, size_t gridCount, int offsetX, int offsetY) const {
    for (size_t i = 0; i < gridCount; ++i)
        if (!isUncoveredBy(coverGrids[i], row, column, offsetX, offsetY)) return false;
    return true;
}

// 0x497f10. A tile of another grid that is not aligned with this one lies over up to four of its squares.
bool DrawableGameTileMap::isUncoveredBy(const CoverGrid& grid, int row, int column, int offsetX, int offsetY) const {
    const auto isOpen = [&](int r, int c) {
        if (r < 0 || c < 0 || r >= visibleRows || c >= visibleColumns) return false;    // outside the screen
        return !grid.covered[static_cast<size_t>(r * visibleColumns + c)];
    };
    if (isOpen(row, column)) return true;
    const int nextColumn = grid.offsetX < offsetX ? column - 1 : column + 1;
    const int nextRow = grid.offsetY < offsetY ? row - 1 : row + 1;
    const bool shiftedX = grid.offsetX != offsetX, shiftedY = grid.offsetY != offsetY;
    return (shiftedX && isOpen(row, nextColumn)) || (shiftedY && isOpen(nextRow, column)) ||
           (shiftedX && shiftedY && isOpen(nextRow, nextColumn));
}
