#include "game/CharacterFactory.h"
#include <cmath>
#include <sstream>
#include "assets/AssetSets.h"
#include "engine/Log.h"
#include "engine/MathUtil.h"
#include "game/TileMap.h"
#include "script/GameSubject.h"

CharacterFactory* CharacterFactory::current = nullptr;

// 0x4a50e0
CharacterFactory::CharacterFactory() {
    current = this;
    reserve(2);
    for (const CharacterDef& def : characterDefs()) define(def);
}

// 0x4a5210
CharacterFactory::~CharacterFactory() {
    for (Slot& slot : slots) {
        if (slot.used) bat::logWarning(L"The Game subject: " + slot.subject->def.name + L" is assigned");
        slot.subject->onRemoved();
    }
    slots.clear();
    current = nullptr;
}

// 0x4a6a20
const CharacterDef* CharacterFactory::find(const std::wstring& name) const {
    auto found = defs.find(name);
    return found == defs.end() ? nullptr : &found->second;
}

// 0x4a5f30
void CharacterFactory::define(const CharacterDef& def) { defs.emplace(def.name, def); }

// 0x4a6530
void CharacterFactory::reserve(int extra) {
    if (extra < 1) extra = 50;
    for (int i = 0; i < extra; ++i) {
        slots.emplace_back();
        slots.back().subject = std::make_unique<GameSubject>();
    }
}

GameSubject* CharacterFactory::takeSlot() {
    size_t index = 0;
    while (index < slots.size() && slots[index].used) ++index;
    if (index == slots.size()) reserve(0);
    slots[index].used = true;
    ++used;
    return slots[index].subject.get();
}

void CharacterFactory::release(GameSubject* subject) {
    for (Slot& slot : slots) {
        if (slot.subject.get() != subject || !slot.used) continue;
        subject->clean();
        slot.used = false;
        --used;
    }
}

// 0x4a5c20
GameSubject* CharacterFactory::create(const std::wstring& name, const std::wstring& initialState,
                                      const std::wstring& label, bool isCharacter, bool usesPersistentState,
                                      int facing, SubjectKind kind, bool persistent, int x, int y) {
    const CharacterDef* def = find(name);
    if (!def) {
        bat::logWarning(L"WARNING!!! cannot create subject:{" + name + L"} Description not found!");
        return nullptr;
    }
    GameSubject* subject = takeSlot();
    if (kind == SubjectKind::Effect) persistent = false;
    subject->prepare(label, isCharacter, facing, AnimLibraryAssets::instance().library(def->animLibrary),
                     ImageLibraryAssets::instance().library(def->imageLibrary), kind, persistent, *def);
    if (kind == SubjectKind::Item) subject->physics.collisionEnabled = false;
    subject->physics.setPosition(x, y);
    // Before the first state: starting it also runs the enter actions of the persistent state.
    if (usesPersistentState && !def->persistentState.empty()) subject->states.addPersistentState(def->persistentState);
    subject->startState(initialState.empty() ? def->firstState : initialState);
    return subject;
}

// 0x4a5630
GameSubject* CharacterFactory::createCharacter(const std::wstring& name, const std::wstring& initialState, int facing,
                                               bool persistent, SubjectKind kind) {
    return create(name, initialState, name, true, true, facing, kind, persistent, 0, 0);
}

// 0x4a6650, 0x4a5450
GameSubject* CharacterFactory::createEnemy(const MapObject& object) {
    GameSubject* subject = createFromMap(object.name, object, SubjectKind::Enemy);
    if (!subject) return nullptr;
    std::wistringstream parameters(object.type);
    for (std::wstring parameter; std::getline(parameters, parameter, L',');)
        subject->creationParameters.push_back(parameter);
    return subject;
}

// 0x4a6770
GameSubject* CharacterFactory::createFromMap(const std::wstring& name, const MapObject& object, SubjectKind kind) {
    GameSubject* subject = createCharacter(name, L"", 1, true, kind);
    if (!subject) return nullptr;
    for (const auto& [key, value] : object.properties) {
        subject->initialProperties[key] = value;
        subject->properties[key] = value;
    }
    return subject;
}

// 0x4a5aa0
GameSubject* CharacterFactory::createItem(const std::wstring& name, const std::wstring& initialState, int facing,
                                          int x, int y, bool persistent) {
    return create(name, initialState, L"", false, true, facing, SubjectKind::Item, persistent, x, y);
}

// 0x4a5b60
GameSubject* CharacterFactory::createEffect(const std::wstring& name, const std::wstring& initialState, int facing) {
    return create(name, initialState, L"", false, false, facing, SubjectKind::Effect, false, 0, 0);
}

// 0x4a56f0
GameSubject* CharacterFactory::createPlatform(const MapObject& object, float timeScale, int count, int index) {
    GameSubject* subject = create(platformCharacter, L"", L"", false, true, 1, SubjectKind::Platform, true, 0, 0);
    if (!subject) return nullptr;
    subject->followsPath = true;
    subject->physics.collisionEnabled = false;

    constexpr float kSecondsPerPixel = 0.03125f;    // there and back along a line: 64 pixels per second
    const float share = static_cast<float>(index) / static_cast<float>(count);
    PathMotion& path = subject->path;
    if (object.width == 0) {                        // 0x488980
        path.origin = {static_cast<float>(object.x), static_cast<float>(object.y)};
        path.kind = PathMotion::kVertical;
        path.sizeY = static_cast<float>(object.height);
        path.period = kSecondsPerPixel * path.sizeY;
        path.phase = path.period * share;
        path.timeScale = bat::math::abs(timeScale);
    } else if (object.height == 0) {                // 0x488920
        path.origin = {static_cast<float>(object.x), static_cast<float>(object.y)};
        path.kind = PathMotion::kHorizontal;
        path.sizeX = static_cast<float>(object.width);
        path.period = kSecondsPerPixel * path.sizeX;
        path.phase = path.period * share;
        path.timeScale = bat::math::abs(timeScale);
    } else if (object.name == L"Circle") {          // a negative timeScale turns it the other way round
        path.origin = {static_cast<float>(object.width / 2 + object.x),
                       static_cast<float>(object.height / 2 + object.y)};
        path.kind = PathMotion::kEllipse;
        path.sizeX = static_cast<float>(object.width / 2);
        path.sizeY = static_cast<float>(object.height / 2);
        const float radius = std::sqrt((path.sizeY * path.sizeY + path.sizeX * path.sizeX) * 0.5f);
        path.period = radius * bat::math::kTwoPi * 0.5f * kSecondsPerPixel;
        path.phase = share * path.period;
        path.timeScale = timeScale;
    }
    return subject;
}

// 0x4a6160
GameSubject* CharacterFactory::createCameraSubject() {
    const CharacterDef* def = find(L"$AutoCamera");
    if (!def) {
        bat::logWarning(L"WARNING!!! cannot create camera: Description not found!");
        return nullptr;
    }
    GameSubject* subject = takeSlot();
    subject->prepare(L"", false, 1, nullptr, nullptr, SubjectKind::Player, false, *def);
    if (subject->cameraJumpShareTarget != 1.0f) subject->cameraKeepsFloor = true;
    subject->cameraJumpShareTarget = 1.0f;
    subject->cameraJumpShareSpeed = 1.0f;
    return subject;
}
