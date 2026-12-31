#include "game/Stage.h"
#include <algorithm>
#include <cmath>
#include "assets/AssetSets.h"
#include "assets/AudioLibrary.h"
#include "assets/Fonts.h"
#include "assets/StringTable.h"
#include "engine/App.h"
#include "engine/Log.h"
#include "engine/MathUtil.h"
#include "game/CharacterFactory.h"
#include "script/GameSubject.h"
#include "ui/Game.h"
#include "ui/Screens.h"

namespace {
// Sets a sprite to a picture of the "hud" sheet.
void setHudPicture(bat::Sprite& sprite, const std::wstring& name) {
    const ImageLibrary* hud = ImageLibraryAssets::instance().library(L"hud");
    if (const bat::Image* image = hud ? hud->image(name) : nullptr) sprite.setImage(*image);
}

int truncatedX(const GameSubject& subject) { return static_cast<int>(subject.position().x); }
int truncatedY(const GameSubject& subject) { return static_cast<int>(subject.position().y); }

// 0x4910c0
bool isOverPlatform(const GameSubject& subject, const GameSubject& platform) {
    const float x = subject.position().x, platformX = platform.position().x;
    const float feet = static_cast<float>(subject.physics.halfFeetWidth);
    const float half = static_cast<float>(platform.physics.halfWidth);
    return platformX - half <= x + feet && platformX + half >= x - feet;
}
}  // namespace

// 0x48da20
Stage::Stage() {
    cameraSubject = CharacterFactory::instance().createCameraSubject();
    if (!cameraSubject) bat::logWarning(L"Warning!!! AutoCamera was not created.");

    setHudPicture(dialogBoard, L"cartelDialogos");
    dialogBoard.x = 256.0f;
    dialogBoard.y = Game::instance().isLevel ? 69.0f : 14.0f;
    dialogText = std::make_unique<bat::TextSprite>(FontLibrary::instance().font(GameFont::Vasco2));
    dialogText->alignCenter();
    dialogText->alignMiddle();
    dialogText->x = 0.0f;
    dialogText->y = 26.0f;
    dialogText->maxWidth = static_cast<float>(kViewWidth) * 0.8f;
    dialogText->setText(L"text");
    dialogBoard.addChild(dialogText.get());
    dialogBoard.visible = false;
    dialogBoard.addChild(&speakerPicture);
    speakerPicture.x = -224.0f;
    speakerPicture.y = 0.0f;
    speakerPicture.visible = false;

    setHudPicture(bossBarFrame, L"bossEnergyBase");
    bossBarFrame.x = 374.0f;
    bossBarFrame.y = 360.0f;
    bossIcon.x = 483.0f;
    bossIcon.y = 360.0f;
    setHudPicture(bossBarFill, L"bossEnergy");
    bossBarFill.x = 374.0f;
    bossBarFill.y = 360.0f;
    bossBarFullWidth = bossBarFill.image.rect.w;
    bossBarFill.image.rect.w = 0.0f;
    showBossBarParts(false);
}

// 0x48e280
Stage::~Stage() {
    CharacterFactory& factory = CharacterFactory::instance();
    for (GameSubject* subject : allSubjects) factory.release(subject);
    for (GameSubject* subject : toAdd) factory.release(subject);
    if (cameraSubject) factory.release(cameraSubject);
}

// 0x4932b0
void Stage::attachInterface(bat::DisplayObject& layer) {
    layer.addChild(&dialogBoard);
    layer.addChild(&bossBarFrame);
    layer.addChild(&bossBarFill);
    layer.addChild(&bossIcon);
}

// ---------------------------------------------------------------- One step

// 0x48ec90
void Stage::update(float dt) {
    updateBossBar(dt);
    updateDialog(dt);
    if (hasPath) updatePath(dt);

    allSubjects.insert(allSubjects.end(), toAdd.begin(), toAdd.end());
    toAdd.clear();
    // Characters created on the way are added to the end of this list and updated as well.
    for (GameSubject* subject : activeSubjects) subject->update(dt);

    refreshActivity();
    collectItems();
    carryOnPlatforms();
    landOnPlatforms();
    time += dt;
    Interaction::resolveAll(interactions);
    if (cutScene) cutScene->update(dt);

    processRemovals();
    updateResult(dt);
}

void Stage::updateBossBar(float dt) {
    if (!Game::instance().isLevel || bossBarTime <= 0.0f) return;
    if (shownBossEnergy != bossEnergy) {
        // original quirk: moves by a share per step, whatever the length of the step
        if (shownBossEnergy < bossEnergy) {
            shownBossEnergy += std::max(bossEnergy - shownBossEnergy, 0.02f) * 0.1f;
            if (shownBossEnergy > bossEnergy) shownBossEnergy = bossEnergy;
        } else {
            shownBossEnergy -= std::max(shownBossEnergy - bossEnergy, 0.02f) * 0.1f;
            if (shownBossEnergy < bossEnergy) shownBossEnergy = bossEnergy;
        }
        bossBarFill.image.rect.w = bossBarFullWidth * shownBossEnergy;
    } else if (shownBossEnergy == 0.0f) {       // the boss is gone: blink and disappear
        bossBarTime -= dt;
        showBossBarParts(static_cast<int>(bat::math::floor(bossBarTime / 0.05f)) % 2 != 0);
        if (bossBarTime <= 0.0f) {
            bossBarTime = 0.0f;
            showBossBarParts(false);
        }
    }
}

void Stage::showBossBarParts(bool visible) {
    bossBarFrame.visible = visible;
    bossIcon.visible = visible;
    bossBarFill.visible = visible;
}

void Stage::updateDialog(float dt) {
    if (dialogTime <= 0.0f) return;
    dialogTime -= dt;
    if (dialogTime <= 0.0f) {
        dialogTime = 0.0f;
        dialogBoard.visible = false;
        speakerPicture.visible = false;
    }
}

void Stage::processRemovals() {
    for (GameSubject* subject : toRemove) {
        allSubjects.remove(subject);
        toAdd.remove(subject);
        activeSubjects.remove(subject);
        CharacterFactory::instance().release(subject);
    }
    toRemove.clear();
}

void Stage::playMusicOnce(const std::wstring& music, bool loop) {
    if (music.empty() || state != State::Playing) return;
    AudioLibrary& audio = AudioLibrary::instance();
    audio.stopMusic();
    audio.setMusic(music);
    audio.playMusic(loop);
}

void Stage::updateResult(float dt) {
    if (state == State::Playing) {
        if (allConditionsMet()) {
            playMusicOnce(winMusic, false);
            state = State::Won;
            winTimer = winTime;
        }
        return;
    }
    Game& game = Game::instance();
    if (state == State::Lost) {
        loseTimer -= dt;
        if (loseTimer > 0.0f) return;
        if (game.lives() == 0) {
            game.resetAll();
            game.save();
            bat::App::instance().requestState(L"GameOverState");
        } else {
            state = State::Playing;
            LevelState::mustLoadMap = false;
            bat::App::instance().requestState(L"LevelState");
        }
        return;
    }
    winTimer -= dt;
    if (winTimer > 0.0f) return;
    game.save();
    game.finishLevel();
    if (toEnding) {
        bat::App::instance().requestState(L"WinState");
    } else {
        LevelState::setNextMap(nextLevel);
        bat::App::instance().requestState(L"LevelState");
    }
}

// 0x492b80
bool Stage::allConditionsMet() {
    if (winConditions.empty()) return false;
    return std::all_of(winConditions.begin(), winConditions.end(),
                       [this](const Condition& condition) { return condition(*this); });
}

// 0x492c30
void Stage::lose() {
    Game::instance().decreaseProperty(L"Game", L"lives");
    playMusicOnce(loseMusic, false);
    state = State::Lost;
    loseTimer = loseTime;
}

// ---------------------------------------------------------------- Adding and removing

void Stage::enter(GameSubject& subject) {
    requestAdd(subject);
    subject.stage = this;
    subject.physics.tileMap = tileMap;
}

// 0x490540
void Stage::addCharacter(GameSubject& subject) {
    activeSubjects.push_back(&subject);
    characters.push_back(&subject);
    interactions.push_back(subject.interaction);
    enter(subject);
}

// 0x490600
void Stage::addPlatform(GameSubject& subject) {
    platforms.push_back(&subject);
    enter(subject);
}

// 0x490660
void Stage::addEffect(GameSubject& subject) {
    effects.push_back(&subject);
    enter(subject);
}

// 0x4906c0
void Stage::addItem(GameSubject& subject) {
    activeSubjects.push_back(&subject);
    items.push_back(&subject);
    enter(subject);
}

// 0x490750
void Stage::requestAdd(GameSubject& subject) {
    if (std::find(toRemove.begin(), toRemove.end(), &subject) != toRemove.end()) toRemove.remove(&subject);
    else toAdd.push_back(&subject);
}

// 0x491ad0
void Stage::remove(GameSubject& subject) {
    if (subject.persistent && !subject.def.staysRemoved) {
        subject.asleep = true;
        return;
    }
    interactions.remove(subject.interaction);
    characters.remove(&subject);
    platforms.remove(&subject);
    items.remove(&subject);
    effects.remove(&subject);
    toRemove.push_back(&subject);
    if (subject.persistent) Game::instance().addRemovedSubject(subject.spawnNumber);
}

// ---------------------------------------------------------------- Who is near the screen

// The subject's box, made larger by the margins, against the screen. Touching counts.
bool Stage::pictureOverlaps(const GameSubject& subject, int marginX, int marginTop, int marginBottom) const {
    const int halfWidth = subject.physics.halfWidth, height = subject.physics.height;
    const int left = truncatedX(subject) - halfWidth - marginX;
    const int right = left + 2 * halfWidth + 2 * marginX;
    const int top = truncatedY(subject) - height - marginTop;
    const int bottom = top + marginTop + marginBottom + height;
    return right >= view.x && left <= view.x + view.w && bottom >= view.y && top <= view.y + view.h;
}

// 0x491bc0
bool Stage::isInActiveArea(const GameSubject& subject) const {
    const CharacterDef& def = subject.def;
    // original quirk: the lower margin counts twice and sleepMarginBottom is ignored
    return pictureOverlaps(subject, def.activeMarginX + def.sleepMarginX, def.activeMarginTop + def.sleepMarginTop,
                           2 * def.activeMarginBottom);
}

// 0x491d10
bool Stage::isStillInView(const GameSubject& subject) const {
    const CharacterDef& def = subject.def;
    return pictureOverlaps(subject, def.activeMarginX, def.activeMarginTop, def.activeMarginBottom);
}

// 0x4912f0
bool Stage::isInsideCamera(const GameSubject& subject) const { return pictureOverlaps(subject, 0, 0, 0); }

// 0x4913d0
bool Stage::isTotallyInsideCamera(const GameSubject& subject) const {
    const int left = truncatedX(subject) - subject.physics.halfWidth;
    const int bottom = truncatedY(subject);
    return left >= view.x && left + 2 * subject.physics.halfWidth <= view.x + view.w &&
           bottom - subject.physics.height >= view.y && bottom <= view.y + view.h;
}

// 0x491e50
void Stage::refreshActivity() {
    activeSubjects.clear();
    for (GameSubject* subject : allSubjects) {
        if (subject->followsPath) subject->path.update(time);

        if (!subject->asleep && (subject->alwaysActive || isInActiveArea(*subject))) {
            if (!subject->wasActive) interactions.push_back(subject->interaction);
            subject->wasActive = true;
            activeSubjects.push_back(subject);
        } else {
            if (subject->wasActive) {
                if (subject->persistent) {
                    subject->asleep = true;
                } else if (!subject->removalRequested) {
                    remove(*subject);
                    subject->removalRequested = true;
                }
                interactions.remove(subject->interaction);
            }
            subject->wasActive = false;
        }
        // Subjects of the level return to their starting place once that is out of sight.
        if (subject->asleep && !subject->alwaysActive && !isStillInView(*subject)) subject->respawn();
    }
}

// ---------------------------------------------------------------- Items and platforms

// 0x492250
void Stage::collectItems() {
    for (GameSubject* receiver : activeSubjects) {
        const bool canCollect = receiver->kind == SubjectKind::Player || receiver->kind == SubjectKind::Actor ||
                                receiver->kind == SubjectKind::Enemy;
        if (receiver->consumeItemsMode != 0 || !canCollect) continue;
        for (auto it = activeSubjects.begin(); it != activeSubjects.end();) {
            GameSubject* const item = *it;
            if (item->kind != SubjectKind::Item || !boxesOverlap(*receiver, *item)) {
                ++it;
                continue;
            }
            if (item->persistent && item->def.staysRemoved && item->spawnNumber != -1)
                Game::instance().removedSubjects.push_back(item->spawnNumber);
            receiver->receiveItem(item->def.name, item->amount);
            receiver->onItemReceived(item->def.name);
            item->performCollectedActions();
            items.remove(item);
            allSubjects.remove(item);
            it = activeSubjects.erase(it);
            CharacterFactory::instance().release(item);
        }
    }
}

// 0x490f50
void Stage::checkPlatformBelow(GameSubject& subject) {
    const GameSubject* platform = findPlatform(subject.platformId);
    if (!platform) return;
    const int top = floorToInt(platform->position().y) - platform->physics.height;
    if (isOverPlatform(subject, *platform) && floorToInt(subject.position().y) == top + 1) return;
    subject.platformId = -1;
    subject.physics.leavePlatform();
}

// 0x490850
void Stage::landOnPlatforms() {
    for (GameSubject* subject : allSubjects) {
        const float previousY = subject->previousPosition().y;
        const int oldPlatform = subject->platformId;
        if (oldPlatform != -1) checkPlatformBelow(*subject);
        if (!subject->physics.collisionEnabled || !(subject->physics.y.velocity >= 0.0f)) continue;
        for (GameSubject* platform : platforms) {
            if (platform->id == subject->id || platform->id == oldPlatform || platform->id == subject->lastPlatformId)
                continue;
            const float height = static_cast<float>(platform->physics.height);
            const float top = platform->position().y - height;
            if (top <= subject->position().y && previousY < platform->previousPosition().y - height &&
                isOverPlatform(*subject, *platform)) {
                subject->platformId = platform->id;
                subject->physics.landOnPlatform();
                subject->physics.moveTo(floorToInt(subject->position().x), floorToInt(top) + 1);
                break;
            }
        }
    }
}

// 0x490b50
void Stage::carryOnPlatforms() {
    for (GameSubject* subject : allSubjects) {
        if (subject->platformId == -1) continue;
        const GameSubject* platform = findPlatform(subject->platformId);
        if (!platform) {
            subject->platformId = -1;
            subject->physics.leavePlatform();
            continue;
        }
        const bat::Vec2 now = platform->position(), before = platform->previousPosition();
        const bat::Vec2 place = subject->position();
        subject->physics.moveTo(floorToInt(place.x) + floorToInt(now.x) - floorToInt(before.x),
                                floorToInt(place.y) + floorToInt(now.y) - floorToInt(before.y));
    }
}

// ---------------------------------------------------------------- Finding

// 0x4903d0
GameSubject* Stage::findActor(const std::wstring& label) {
    for (GameSubject* subject : characters)
        if (subject->hasAlias(label)) return subject;
    return nullptr;
}

// 0x4920a0
GameSubject* Stage::findActive(const std::wstring& label) const {
    for (GameSubject* subject : activeSubjects)
        if (subject->hasAlias(label)) return subject;
    return nullptr;
}

// 0x490ec0
GameSubject* Stage::findPlatform(int id) const {
    for (GameSubject* platform : platforms)
        if (platform->id == id) return platform;
    return nullptr;
}

// 0x4911c0
bool Stage::hasMoreThan(const std::wstring& label, int count) const {
    return std::count_if(allSubjects.begin(), allSubjects.end(),
                         [&label](const GameSubject* subject) { return subject->hasAlias(label); }) > count;
}

// ---------------------------------------------------------------- Questions asked by the scripts

// 0x4914b0
bool Stage::isAbove(const GameSubject& subject, const std::wstring& other) const {
    const GameSubject* found = findActive(other);
    return found && subject.position().y < found->position().y;
}

// 0x491510
bool Stage::isBelow(const GameSubject& subject, const std::wstring& other) const {
    const GameSubject* found = findActive(other);
    return found && subject.position().y > found->position().y;
}

// 0x491570
bool Stage::isNear(const GameSubject& subject, const std::wstring& other, float distance, bool horizontal,
                   bool straightLine) const {
    const GameSubject* found = findActive(other);
    if (!found) return false;
    const bat::Vec2 a = subject.position(), b = found->position();
    const bat::Vec2 gap{a.x - b.x, a.y - b.y};
    if (!horizontal) return bat::math::abs(gap.y) < distance;
    return (straightLine ? bat::math::length(gap) : bat::math::abs(gap.x)) < distance;
}

// 0x4921e0
bool Stage::boxesOverlap(const GameSubject& a, const GameSubject& b) {
    const IntRect first = a.box(), second = b.box();
    return first.x <= second.x + second.w && second.x <= first.x + first.w && first.y <= second.y + second.h &&
           second.y <= first.y + first.h;
}

// 0x490040
bool Stage::isAtStepTarget(const GameSubject& subject) const {
    return cutScene && floorToInt(subject.position().x) == floorToInt(cutScene->targetPosition.x);
}

// 0x490100
bool Stage::isActorInZone(const std::wstring& label, const std::wstring& zone) {
    const GameSubject* actor = cutScene ? findActor(label) : nullptr;
    const CutSceneZone* found = actor ? cutScene->findZone(zone) : nullptr;
    return found && bat::math::contains(found->area, actor->position());
}

// 0x490170
void Stage::requestActorState(const std::wstring& label, const std::wstring& stateName) {
    GameSubject* actor = findActor(label);
    if (!actor) return;
    actor->states.requestState(stateName);
    actor->pendingEnterActions = nullptr;
}

// ---------------------------------------------------------------- Things done by the scripts

// 0x491610
void Stage::turnTowards(GameSubject& subject, const std::wstring& other, bool towards) {
    const GameSubject* found = findActive(other);
    if (!found) {
        bat::logWarning(subject.def.name + L" cannot find: " + other);
        return;
    }
    const float x = subject.position().x, otherX = found->position().x;
    if (x < otherX) subject.facing = towards ? 1 : -1;
    else if (x > otherX) subject.facing = towards ? -1 : 1;
}

// 0x490220
void Stage::steerTowards(GameSubject& subject, const std::wstring& other, float speedX, float speedY, bool useForce,
                         int offsetX, int offsetY) {
    const GameSubject* found = findActive(other);
    if (!found) return;
    CharacterPhysicsEntity& body = subject.physics;
    const bat::Vec2 target = found->position();
    const float dx = static_cast<float>(found->facing * offsetX) + target.x - body.x.position;
    const float dy = target.y + static_cast<float>(offsetY) - body.y.position;
    const float towardsX = bat::math::sign(dx) * speedX, towardsY = bat::math::sign(dy) * speedY;
    if (useForce) {
        body.x.force += towardsX;
        body.y.force += towardsY;
    } else {
        body.x.velocity = towardsX;
        body.y.velocity = towardsY;
    }
}

// 0x493300
void Stage::keepInsideCamera(GameSubject& subject) {
    if (isTotallyInsideCamera(subject)) return;
    CharacterPhysicsEntity& body = subject.physics;
    const int x = truncatedX(subject), y = truncatedY(subject);
    const int right = view.x + view.w, bottom = view.y + view.h;
    if (x - body.halfWidth < view.x) {
        body.moveTo(view.x + body.halfWidth, y);
        if (body.x.velocity < 0.0f) body.x.velocity = 0.0f;
    } else if (x + body.halfWidth > right) {
        body.moveTo(right - body.halfWidth, y);
        if (body.x.velocity > 0.0f) body.x.velocity = 0.0f;
    }
    const int newX = truncatedX(subject);
    if (y - body.height < view.y) {
        body.moveTo(newX, view.y + body.height);
        if (body.y.velocity < 0.0f) body.y.velocity = 0.0f;
    } else if (y > bottom) {
        body.moveTo(newX, bottom);
        if (body.y.velocity > 0.0f) body.y.velocity = 0.0f;
    }
}

// Starts at the creator and moves from there, so that it does not end up behind a wall.
void Stage::spawned(GameSubject* subject, const GameSubject& creator, int offsetX, int offsetY) {
    const int x = truncatedX(creator), y = truncatedY(creator);
    subject->physics.setPosition(x, y);
    subject->physics.moveTo(creator.facing * offsetX + x, y + offsetY);
}

// 0x491800
void Stage::spawnEffect(const GameSubject& creator, const std::wstring& name, const std::wstring& stateName,
                        int offsetX, int offsetY, int facing) {
    GameSubject* effect = CharacterFactory::instance().createEffect(name, stateName, creator.facing * facing);
    if (!effect) return;
    addEffect(*effect);
    spawned(effect, creator, offsetX, offsetY);
}

// 0x4918d0
void Stage::spawnItem(const GameSubject& creator, const std::wstring& name, const std::wstring& stateName,
                      int offsetX, int offsetY, int facing) {
    GameSubject* item = CharacterFactory::instance().createItem(
        name, stateName, creator.facing * facing, creator.facing * offsetX + truncatedX(creator),
        truncatedY(creator) + offsetY, false);
    if (item) addItem(*item);
}

// 0x4919c0
void Stage::spawnCharacter(const GameSubject& creator, const std::wstring& name, const std::wstring& alias,
                           const std::wstring& stateName, int offsetX, int offsetY, int facing, int team) {
    GameSubject* subject = CharacterFactory::instance().createCharacter(name, stateName, creator.facing * facing,
                                                                        false, SubjectKind::Player);
    if (!subject) return;
    subject->addAlias(alias);
    subject->interaction->team = team == -1 ? creator.interaction->team : team;
    addCharacter(*subject);
    spawned(subject, creator, offsetX, offsetY);
}

// 0x492f00
void Stage::showDialog(const std::wstring& background, const std::wstring& speaker, const std::wstring& text,
                       float seconds, bool speakerOnRight) {
    setHudPicture(dialogBoard, background);
    const std::wstring& translated = BatStringTable::instance().text(text);
    dialogText->setText(translated.empty() ? text : translated);
    dialogBoard.visible = true;
    if (!speaker.empty()) {
        setHudPicture(speakerPicture, speaker);
        // The whole board is mirrored for a speaker on the right; the text is mirrored back.
        const float side = speakerOnRight ? -1.0f : 1.0f;
        speakerPicture.scaleX = side;
        speakerPicture.x = speakerOnRight ? 224.0f : -224.0f;
        speakerPicture.y = speakerPicture.image.rect.h * 0.5f;
        dialogBoard.scaleX = side;
        dialogText->scaleX = side;
        speakerPicture.visible = true;
    }
    dialogTime = seconds;
}

// 0x493490
void Stage::showBossBar(const std::wstring& icon, float energy) {
    if (!Game::instance().isLevel) return;
    setHudPicture(bossIcon, icon);
    showBossBarParts(true);
    bossEnergy = std::clamp(energy, 0.0f, 1.0f);
    bossBarTime = 2.0f;
}

void Stage::shakeCamera(float seconds, int pixels) {
    shakeTime = seconds;
    shakePixels = pixels;
    shakeRequested = true;
}

// ---------------------------------------------------------------- Automatic camera path

Stage::PathPoint Stage::pathPoint(unsigned number) const {
    auto point = pathPoints.begin();
    for (unsigned i = 1; i < number; ++i) ++point;
    return *point;
}

void Stage::placeCameraSubject(float x, float y) {
    if (cameraSubject) cameraSubject->physics.setPosition(floorToInt(x), floorToInt(y));
}

// From point number pathIndex to the next one (the last point leads to itself).
void Stage::aimPath() {
    pathFrom = pathPoint(pathIndex);
    pathTo = pathIndex < pathPoints.size() ? pathPoint(pathIndex + 1) : pathFrom;
    segmentLength = bat::math::length({pathTo.x - pathFrom.x, pathTo.y - pathFrom.y});
    segmentDuration = segmentLength / pathTo.speed;
}

// 0x492540
void Stage::addPathPoint(float x, float y, float speed) {
    if (pathPoints.empty()) {
        hasPath = true;
        placeCameraSubject(x, y);
        pathFrom = pathTo = {x, y, speed};
        pathIndex = 1;
        segmentTime = segmentLength = 0.0f;
    } else if (pathPoints.size() == 1) {
        pathTo = {x, y, speed};
        segmentLength = bat::math::length({pathTo.x - pathFrom.x, pathTo.y - pathFrom.y});
        segmentDuration = segmentLength / speed;
    }
    pathPoints.push_back({x, y, speed});
    if (Game::instance().cameraPathPoint == static_cast<int>(pathPoints.size())) placeCameraSubject(x, y);
}

// 0x492a40
void Stage::setPathIndex(int index) {
    pathIndex = static_cast<unsigned>(index);
    aimPath();
    Game::instance().cameraPathPoint = index;
}

// 0x492760
void Stage::beginPathSegment() {
    aimPath();
    // Reaching a point is a checkpoint, except at these places of the only level with a path (level 3).
    const bool unsafe = pathIndex == 5 || pathIndex == 7 || pathIndex == 9 || pathIndex == 11 || pathIndex == 13;
    if (state != State::Playing || unsafe) return;
    Game& game = Game::instance();
    game.cameraPathPoint = static_cast<int>(pathIndex);
    game.checkpointX = pathFrom.x;
    game.checkpointY = pathFrom.y;
}

void Stage::updatePath(float dt) {
    segmentTime += dt;
    float distance = 0.0f;
    if (segmentTime <= segmentDuration) {
        distance = segmentTime * segmentLength / segmentDuration;
    } else if (pathIndex < pathPoints.size()) {
        ++pathIndex;
        segmentTime -= segmentDuration;
        beginPathSegment();
        if (pathIndex < pathPoints.size()) distance = segmentLength * segmentTime / segmentDuration;
    } else {
        distance = segmentLength;
    }

    if (pathIndex == pathPoints.size()) {
        placeCameraSubject(pathFrom.x, pathFrom.y);
        return;
    }
    bat::Vec2 direction{pathTo.x - pathFrom.x, pathTo.y - pathFrom.y};
    bat::math::normalize(direction);
    placeCameraSubject(direction.x * distance + pathFrom.x, direction.y * distance + pathFrom.y);
}
