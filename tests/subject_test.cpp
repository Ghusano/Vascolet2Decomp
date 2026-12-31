// Plays the player character on a flat floor with scripted keys: the real scripts, physics, animations and key
// bindings, but a stand-in for the stage, sounds and keyboard. Reads the animations from the installed game.
// The expected results are the observations in docs/REFERENCE.md (rows 12-16) and the rules of the original's code.
#include <algorithm>
#include <cstdio>
#include <vector>
#include "assets/Animation.h"
#include "assets/AudioLibrary.h"
#include "assets/Controller.h"
#include "engine/App.h"
#include "engine/Camera.h"
#include "engine/Display.h"
#include "engine/Keyboard.h"
#include "engine/Renderer.h"
#include "game/CharacterFactory.h"
#include "game/Stage.h"
#include "game/TileMap.h"
#include "script/GameSubject.h"
#include "script/Script.h"
#include "ui/Game.h"

// ---------------------------------------------------------------- Stand-ins

namespace {
bool g_keys[static_cast<int>(bat::Key::Count)], g_keysBefore[static_cast<int>(bat::Key::Count)];
std::vector<std::string> g_log;
std::string narrow(const std::wstring& t) { return std::string(t.begin(), t.end()); }
void note(const char* what, const std::wstring& name = L"") { g_log.push_back(what + narrow(name)); }
}  // namespace

namespace bat {
Keyboard* Keyboard::current = nullptr;
Keyboard::Keyboard() { current = this; }
Keyboard::~Keyboard() { current = nullptr; }
bool Keyboard::isDown(Key k) const { return g_keys[static_cast<int>(k)]; }
bool Keyboard::wasPressed(Key k) const { return g_keys[static_cast<int>(k)] && !g_keysBefore[static_cast<int>(k)]; }
}  // namespace bat

// Nothing is drawn.
bat::Camera* bat::Camera::current = nullptr;
bat::Display* bat::Display::current = nullptr;
bat::Renderer* bat::Renderer::current = nullptr;
void bat::Renderer::drawImage(const Image&, const Transform&, float, const Color&, ColorMode, BlendMode, bool) {}

AudioLibrary* AudioLibrary::current_ = nullptr;
AudioLibrary::AudioLibrary() { current_ = this; }
AudioLibrary::~AudioLibrary() { current_ = nullptr; }
void AudioLibrary::playSound(const std::wstring& name) { note("sound ", name); }
void AudioLibrary::setMusic(const std::wstring& name) { note("music ", name); }
void AudioLibrary::playMusic(bool) {}
void AudioLibrary::stopMusic() {}

// The controllers only ask the App whether a screen change is running: a block of zeros says no.
alignas(16) static unsigned char g_noApp[sizeof(bat::App)];
bat::App* bat::App::current = reinterpret_cast<bat::App*>(g_noApp);

Stage::Stage() {}
Stage::~Stage() {}
void Stage::update(float) {}
GameSubject* Stage::findActor(const std::wstring&) { return nullptr; }
GameSubject* Stage::findActive(const std::wstring&) const { return nullptr; }
bool Stage::hasMoreThan(const std::wstring&, int) const { return false; }
bool Stage::isInActiveArea(const GameSubject&) const { return true; }
bool Stage::isInsideCamera(const GameSubject&) const { return true; }
bool Stage::isTotallyInsideCamera(const GameSubject&) const { return true; }
bool Stage::isAbove(const GameSubject&, const std::wstring&) const { return false; }
bool Stage::isBelow(const GameSubject&, const std::wstring&) const { return false; }
bool Stage::isNear(const GameSubject&, const std::wstring&, float, bool, bool) const { return false; }
bool Stage::boxesOverlap(const GameSubject&, const GameSubject&) { return false; }
bool Stage::isAtStepTarget(const GameSubject&) const { return false; }
bool Stage::isActorInZone(const std::wstring&, const std::wstring&) { return false; }
void Stage::requestActorState(const std::wstring&, const std::wstring&) {}
void Stage::turnTowards(GameSubject&, const std::wstring&, bool) {}
void Stage::steerTowards(GameSubject&, const std::wstring&, float, float, bool, int, int) {}
void Stage::keepInsideCamera(GameSubject&) {}
void Stage::remove(GameSubject&) { note("remove"); }
void Stage::spawnEffect(const GameSubject&, const std::wstring& name, const std::wstring& state, int, int, int) {
    note("effect ", name + L"/" + state);
}
void Stage::spawnItem(const GameSubject&, const std::wstring& name, const std::wstring&, int, int, int) { note("item ", name); }
void Stage::spawnCharacter(const GameSubject&, const std::wstring& name, const std::wstring& alias, const std::wstring&,
                           int, int, int, int) {
    note("character ", name + L"/" + alias);
}
void Stage::showDialog(const std::wstring&, const std::wstring&, const std::wstring& text, float, bool) { note("dialog ", text); }
void Stage::showBossBar(const std::wstring&, float) {}
void Stage::shakeCamera(float, int) { note("shake"); }
void Stage::lose() { note("lose"); }
bool CutScenePlayer::isStepRequested(CutSceneStepKind, const GameSubject&) const { return false; }
bool CutScenePlayer::isStepOf(const GameSubject&) const { return false; }
void CutScenePlayer::acceptStep(GameSubject&) {}
void CutScenePlayer::notifyStepEnd(const GameSubject&) {}

// Items: nobody has any.
int StageConditions::itemCount(int, const std::wstring&) const { return 0; }
int StageConditions::characterItemCount(const std::wstring&, const std::wstring&) const { return 0; }
void StageConditions::addItem(const std::wstring&, int, int, const std::wstring&) {}
bool StageConditions::consumeItem(const std::wstring&, int, int, const std::wstring&) { return true; }
Game* Game::current = nullptr;
Game::Game() { current = this; }
Game::~Game() { current = nullptr; }
int Game::property(const std::wstring&, const std::wstring&) const { return 5; }
void Game::increaseProperty(const std::wstring&, const std::wstring&) {}

// ---------------------------------------------------------------- The test

namespace {

constexpr float kDt = 1.0f / 60.0f;
int g_failures = 0;

void expect(bool ok, const char* what) {
    std::printf("  %s: %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) ++g_failures;
}

struct World {
    GameTileMap map{40, 100};
    Stage stage;
    std::unique_ptr<GameSubject> subject = std::make_unique<GameSubject>();
    AnimLibrary animations;

    World() : animations(L"assets/characters/vascolet/animData/", L"Vascolet") {
        for (int column = 0; column < 100; ++column) map.tile(20, column).solid = true;
        stage.tileMap = &map;
    }

    void start(const wchar_t* type, int x, int y) {
        GameSubject& s = *subject;
        s.clean();
        const CharacterDef& def = *findCharacterDef(type);
        s.prepare(def.name, true, 1, &animations, nullptr, SubjectKind::Player, true, def);
        s.interaction->team = 0;
        SpawnInfo spawn;
        spawn.x = static_cast<float>(x);
        spawn.y = static_cast<float>(y);
        spawn.firstState = def.firstState;
        spawn.persistentState = def.persistentState;
        s.setSpawnInfo(spawn);
        // The order of the original's factory (0x4a5c20): starting also runs the enter actions of the persistent state.
        s.stage = &stage;
        s.physics.tileMap = &map;
        s.physics.setPosition(x, y);
        s.states.addPersistentState(def.persistentState);
        s.startState(def.firstState);
        s.addAlias(L"player");
    }

    void step() {
        VirtualControllerManager::instance().update(kDt);
        subject->update(kDt);
        stage.time += kDt;
        for (int i = 0; i < static_cast<int>(bat::Key::Count); ++i) g_keysBefore[i] = g_keys[i];
    }
    void run(float seconds) { for (int i = static_cast<int>(seconds / kDt + 0.5f); i > 0; --i) step(); }
    void hold(bat::Key key, float seconds) {
        g_keys[static_cast<int>(key)] = true;
        run(seconds);
        g_keys[static_cast<int>(key)] = false;
    }
    void show(const char* when) const {
        const GameSubject& s = *subject;
        std::printf("%-28s x %7.2f y %7.2f  vx %7.2f vy %7.2f  %-14ls anim %-16ls frame %d life %d\n", when,
                    s.position().x, s.position().y, s.physics.x.velocity, s.physics.y.velocity,
                    s.states.currentName.c_str(), s.player.animation ? s.player.animation->name.c_str() : L"-",
                    s.player.frameIndex, s.life);
    }
};

}  // namespace

int main() {
    bat::Keyboard keyboard;
    VirtualControllerManager controllers;
    controllers.createGameControllers();
    AudioLibrary audio;
    Game game;
    script::GameScripts scripts;
    World world;
    GameSubject& s = *world.subject;
    const float floorY = 20 * 32;

    world.start(L"Vascolet", 210, 20 * 32 - 5);
    world.run(1.0f);
    world.show("standing for 1 s");
    const float startX = s.position().x, standY = s.position().y;
    expect(s.states.currentName == L"stand" && startX == 210.0f, "row 12-13: idle player stands and does not move");
    // The original's physics code (0x47ebd0, run in the emulator) also comes to rest 2 units above the tile.
    expect(standY == floorY - 2 && s.physics.onFloor, "its feet are on the floor");

    world.hold(bat::Key::Right, 1.0f);
    world.show("Right held for 1 s");
    expect(s.states.currentName == L"walk", "it walks");
    world.run(1.0f);
    world.show("released for 1 s");
    std::printf("  walked %.1f units\n", s.position().x - startX);
    expect(s.physics.x.velocity == 0.0f && s.states.currentName == L"stand", "row 14: stopped again");
    expect(s.position().x - startX > 110 && s.position().x - startX < 220, "row 14: about 150 units (+-0.1 s of holding)");

    const float beforeJump = s.position().y;
    float top = beforeJump;
    g_keys[static_cast<int>(bat::Key::Z)] = true;
    for (int i = 0; i < 18; ++i) { world.step(); top = std::min(top, s.position().y); }
    g_keys[static_cast<int>(bat::Key::Z)] = false;
    world.show("jump held for 0.3 s");
    expect(beforeJump - s.position().y > 60.0f, "row 15: high in the air");
    int steps = 18;
    while (!s.physics.onFloor && steps < 300) { world.step(); ++steps; top = std::min(top, s.position().y); }
    std::printf("  highest point %.1f units, in the air for %.2f s\n", beforeJump - top, steps * kDt);
    world.run(1.0f);
    world.show("1 s after landing");
    expect(s.states.currentName == L"stand" && s.position().y == beforeJump, "row 16: landed and stands");

    // A short press gives a lower jump.
    float shortTop = beforeJump;
    g_keys[static_cast<int>(bat::Key::Z)] = true;
    for (int i = 0; i < 4; ++i) { world.step(); shortTop = std::min(shortTop, s.position().y); }
    g_keys[static_cast<int>(bat::Key::Z)] = false;
    for (int i = 0; i < 120; ++i) { world.step(); shortTop = std::min(shortTop, s.position().y); }
    std::printf("  highest point after a 0.07 s press: %.1f units\n", beforeJump - shortTop);
    expect(shortTop > top, "a longer press jumps higher (the text of row 17)");

    g_log.clear();
    world.hold(bat::Key::X, 0.1f);
    world.show("shoot held for 0.1 s");
    expect(s.states.currentName == L"attack", "row 16: throwing pose");
    world.run(1.0f);
    world.show("1 s later");
    for (const std::string& line : g_log) std::printf("  event: %s\n", line.c_str());
    int boomerangs = 0;
    for (const std::string& line : g_log) boomerangs += line.find("character Boomerang/boomerang") == 0;
    expect(boomerangs == 1, "exactly one boomerang was thrown");
    expect(s.states.currentName == L"stand", "it stands again");

    // Interaction: something with the type "enemyAttack" and a higher priority touches the player.
    GameSubject enemy;
    enemy.clean();
    enemy.prepare(L"enemy", true, -1, &world.animations, nullptr, SubjectKind::Player, true, *findCharacterDef(L"Vascolet"));
    enemy.stage = &world.stage;
    enemy.interaction->enabled = true;
    enemy.interaction->team = 1;
    enemy.interaction->type = L"enemyAttack";
    enemy.interaction->priority = 10000;
    enemy.physics.setPosition(static_cast<int>(s.position().x) + 200, static_cast<int>(s.position().y));
    enemy.interaction->updateBounds();
    enemy.interaction->updateBounds();
    const std::list<Interaction*> both = {s.interaction, enemy.interaction};
    Interaction::resolveAll(both);
    world.step();
    expect(s.life == 5, "a far enemy does nothing");
    enemy.physics.setPosition(static_cast<int>(s.position().x) + 5, static_cast<int>(s.position().y));
    enemy.interaction->updateBounds();
    Interaction::resolveAll(both);
    world.step();
    world.show("touched by an enemy");
    expect(s.life == 4, "touching it costs one life point");
    expect(s.states.currentName.find(L"damage") == 0, "the player shows the damage state");
    enemy.interaction->updateBounds();
    Interaction::resolveAll(both);
    world.step();
    expect(s.life == 4, "still touching it does no further damage");
    world.run(3.0f);
    world.show("3 s later");
    expect(s.states.currentName == L"stand" && s.interaction->vulnerable, "recovered, and vulnerable again");

    // Respawning gives everything back.
    s.respawn();
    world.show("respawned");
    expect(s.life == 5 && s.position().x == 210.0f, "respawn: full life at the starting place");

    std::printf("%d failures\n", g_failures);
    return g_failures != 0;
}
