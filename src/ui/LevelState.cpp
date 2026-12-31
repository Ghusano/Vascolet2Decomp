#include "assets/AssetSets.h"
#include "assets/AudioLibrary.h"
#include "assets/Controller.h"
#include "engine/App.h"
#include "engine/Audio.h"
#include "game/CutScene.h"
#include "game/DrawableTileMap.h"
#include "game/Stage.h"
#include "game/TileMap.h"
#include "script/GameSubject.h"
#include "ui/Game.h"
#include "ui/Hud.h"
#include "ui/Screens.h"

std::wstring LevelState::nextMap = L"cutscene01";
bool LevelState::mustLoadMap = true;
bool LevelState::continuing = false;
int LevelState::spawnCounter = 1;
MapLoader* LevelState::loader = nullptr;

// 0x480110
void LevelState::setNextMap(const std::wstring& mapName) { nextMap = mapName; }

// First half of 0x47f6f0. Skipped when a life was lost: the map in memory is played again.
void LevelState::loadMap() {
    if (!continuing) Game::instance().beginLevel();
    LevelAssets* assets = new LevelAssets;
    loader = new MapLoader;
    loader->load(nextMap);
    if (loader->tileSet) assets->loadTileSet(loader->tileSet->imagePath);
}

// 0x47f6f0
LevelState::LevelState(const std::wstring& name, bat::DisplayObject* root) : TransitionState(name, root) {
    runsDuringFade = true;
    background.visible = false;
    if (mustLoadMap) loadMap();
    mustLoadMap = true;
    continuing = false;

    Game& game = Game::instance();
    game.setPaused(false);
    game.isLevel = loader->useHud;
    game.savesProgress = loader->useSave;

    map = new DrawableGameTileMap(*loader, worldLayer);
    stage = map->stage;
    spawnCounter = 1;
    game.prepareRemovedSubjects();
    map->populate(*loader);
    addChild(map);

    if (!loader->defaultMusic.empty() && stage->state == Stage::State::Playing) {
        AudioLibrary& audio = AudioLibrary::instance();
        audio.stopMusic();
        audio.setMusic(loader->defaultMusic);
        audio.playMusic(true);
    }

    display.addChild(&worldLayer);
    display.addChild(&layer2);
    display.addChild(&layer3);
    display.addChild(&interfaceLayer);

    if (game.cameraPathPoint > -1) stage->setPathIndex(game.cameraPathPoint);

    if (game.isLevel) {
        hud = new Hud(this);
        hud->onAdded(&layer3);
        addChild(hud);
    } else {
        Skip* skip = new Skip;
        skip->onAdded(&layer3);
        addChild(skip);
    }
}

// 0x47fd60
LevelState::~LevelState() {
    if (CutSceneManager::exists()) delete &CutSceneManager::instance();
    new CutSceneManager;
    if (!mustLoadMap) return;   // the same map is about to be played again

    if (LevelAssets::exists()) delete &LevelAssets::instance();
    delete loader;
    loader = nullptr;
    AudioLibrary::instance().unloadMusic();
}

// 0x480230
GameSubject* LevelState::player() const { return stage->findActor(L"player"); }

// 0x47ff60
void LevelState::update(float dt) {
    TransitionState::update(dt);
    if (!Game::instance().isLevel || !controller->isPressed(L"cancel")) return;

    PauseMenu* menu = new PauseMenu(this);
    menu->onAdded(&interfaceLayer);
    addChild(menu);
    Game::instance().paused = true;
    bat::SoundManager::instance().suspendAll();
}

// 0x4800e0
void LevelState::onPopupClosed() {
    Game::instance().paused = false;
    bat::SoundManager::instance().resumeAll();
}
