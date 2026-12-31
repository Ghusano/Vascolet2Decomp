#include "script/GameSubject.h"
#include <algorithm>
#include "assets/Controller.h"
#include "engine/Log.h"
#include "engine/MathUtil.h"
#include "game/CharacterFactory.h"
#include "game/Stage.h"
#include "ui/Game.h"

int GameSubject::nextId = 1;

namespace {
// Seconds left on a clock that stops at zero.
void countDown(float& seconds, float dt) {
    if (seconds > 0.0f) {
        seconds -= dt;
        if (seconds < 0.0f) seconds = 0.0f;
    }
}
}  // namespace

// 0x481bc0
GameSubject::GameSubject() : interaction(new Interaction(this)) {
    const ControllerHelper controllers(L"player", L"debug");
    controller = controllers.main;
    debugController = controllers.debug;
}

// 0x482090
GameSubject::~GameSubject() { delete interaction; }

// 0x4821d0
void GameSubject::onRemoved() {
    animations = nullptr;
    images = nullptr;
    stage = nullptr;
    player.markForRemoval();
    player.onRemoved();
    delete interaction;
    interaction = nullptr;
    Entity::onRemoved();
}

// 0x482250
void GameSubject::clean() {
    resetBasics();
    id = -1;
    spawnNumber = -1;
    images = nullptr;
    animations = nullptr;
    followsPath = false;
    lastPlatformId = -1;
    platformId = -1;
    interacts = false;
    itemActions.clear();
    creationParameters.clear();
    labels.clear();
    interaction->reset();
    spawn = SpawnInfo();
    asleep = false;
    wasActive = true;
    usesGlobalAnimation = false;
    persistent = false;
    initialProperties.clear();
    globalAnimationOffset = 0.0f;
    player.animation = nullptr;
    states.clear();
}

// 0x4823f0
void GameSubject::resetBasics() {
    moveSpeed = 0.0f;
    animationPause = 0.0f;
    stage = nullptr;
    invincibleTime = 0.0f;
    skipNextTimeStep = false;
    facing = 1;
    moveX = moveY = false;
    pendingEnterActions = nullptr;
    wasOnFloor = false;
    life = 0;
    alwaysActive = false;
    consumeItemsMode = 3;

    physics.wallBounce = physics.floorBounce = 0.0f;
    physics.fallStartSpeed = 0.0f;
    physics.tileMap = nullptr;
    physics.halfWidth = physics.halfFeetWidth = physics.height = 0;
    physics.onFloor = physics.onPlatform = physics.unknown7a = physics.hitWall = physics.hitFloor = false;
    physics.collisionEnabled = true;
    physics.x = bat::AxisMotion();
    physics.y = bat::AxisMotion();

    speedScale = 1.0f;
    wasInWater = inWater = false;
    timers.clear();
    shakeTime = 0.0f;
    shakeStrength = 1;
    visible = true;
    cameraJumpShareTarget = cameraJumpShare = 0.5f;
    cameraJumpShareSpeed = 1.0f;
    cameraKeepsFloor = false;
    blend = stateBlend = bat::BlendMode::Alpha;
    tint = 0xffffff;
    stateTint = 0;
    blinkTime = blinkPeriod = 0.0f;
    properties.clear();
}

// 0x482570
void GameSubject::prepare(const std::wstring& label, bool isCharacter, int newFacing, const AnimLibrary* newAnimations,
                          const ImageLibrary* newImages, SubjectKind newKind, bool isPersistent,
                          const CharacterDef& definition, bool newId) {
    if (newId) id = nextId++;
    labels.push_back(label);
    interacts = isCharacter;
    if (newFacing != 0) facing = newFacing;
    animations = newAnimations;
    images = newImages;
    physics.halfWidth = definition.halfWidth;
    physics.halfFeetWidth = definition.feetHalfWidth;
    physics.height = definition.height;
    physics.y.acceleration = definition.gravity;
    stateTime = 0.0f;
    removalRequested = false;
    firstStepOfState = true;
    stage = nullptr;
    consumeItemsMode = 3;
    kind = newKind;
    amount = definition.amount;
    def = definition;
    alwaysActive = def.alwaysActive;
    visible = true;
    persistent = isPersistent;
    if (cameraJumpShareTarget != 0.5f) cameraKeepsFloor = true;
    cameraJumpShareTarget = 0.5f;
    cameraJumpShareSpeed = 1.0f;
    life = def.maxEnergy;
    if (states.isRunning()) applyStateSettings();
}

// 0x482860
void GameSubject::respawn() {
    Stage* const sameStage = stage;
    const int sameAmount = amount;
    resetBasics();
    // original quirk: the first label is added once more every time
    const std::wstring label = labels.empty() ? std::wstring() : labels.front();
    const CharacterDef definition = def;
    prepare(label, interacts, spawn.facing, animations, images, kind, persistent, definition, false);
    amount = sameAmount;
    stage = sameStage;
    physics.tileMap = stage->tileMap;
    if (kind == SubjectKind::Item) physics.collisionEnabled = false;
    physics.setPosition(static_cast<int>(spawn.x), static_cast<int>(spawn.y));
    stateTime = 0.0f;
    asleep = false;
    firstStepOfState = true;
    states.clear();
    if (!spawn.firstState.empty()) startState(spawn.firstState);
    if (!spawn.persistentState.empty()) states.addPersistentState(spawn.persistentState);
    properties.clear();
    for (const auto& [key, value] : initialProperties) properties[key] = value;
    consumeItemsMode = spawn.consumeItemsMode;
}

// 0x483550
void GameSubject::startState(const std::wstring& firstState) {
    const script::StateDictionary* dictionary = script::GameScripts::instance().dictionary(def.dictionary);
    if (!dictionary) {
        bat::logWarning(L"Unknown script dictionary: " + def.dictionary);
        return;
    }
    states.start(*dictionary, *this, firstState);
}

// ---------------------------------------------------------------- One step

// 0x482a90. The order matters: movement, animation, scripts, change of state, interaction box.
void GameSubject::update(float dt) {
    cameraKeepsFloor = false;
    if (asleep) return;

    for (auto& timer : timers) countDown(timer.second, dt);
    updateEffects(dt);

    const float scaledDt = dt * speedScale;
    Entity::update(scaledDt);

    wasInWater = inWater;
    inWater = interacts && physics.touchesWater();
    if (!followsPath) {
        physics.update(scaledDt);
        moveTowardsTarget(scaledDt);
    }

    if (animationPause > 0.0f) animationPause -= dt;
    if (animationPause <= 0.0f) {
        if (usesGlobalAnimation) player.frameIndex = globalAnimationFrame();
        else player.update(scaledDt);
    }

    if (invincibleTime > 0.0f) {
        invincibleTime -= dt;
        if (invincibleTime <= 0.0f) {
            invincibleTime = 0.0f;
            interaction->vulnerable = true;
        }
    }

    const bool onFloor = physics.onFloor || physics.onPlatform;
    if (onFloor && !wasOnFloor) lastPlatformId = -1;
    wasOnFloor = onFloor;

    states.runTriggers();
    states.applyRequestedState();

    // Some animations push the character sideways when their frame changes.
    const script::StateDescriptor* state = states.current();
    if (states.isRunning() && state && state->movedByAnimation && player.previousFrameIndex != player.frameIndex) {
        if (const AnimFrame* frame = player.currentFrame()) {
            const int push = static_cast<int>(frame->displacement.x) * facing;
            if (push != 0)
                physics.moveTo(static_cast<int>(physics.x.position) + push, static_cast<int>(physics.y.position));
        }
    }
    interaction->updateBounds();

    if (skipNextTimeStep) {
        skipNextTimeStep = false;
    } else {
        firstStepOfState = false;
        stateTime += scaledDt;
    }
}

// Part of 0x482a90
void GameSubject::updateEffects(float dt) {
    countDown(shakeTime, dt);

    if (blinkTime > 0.0f) {
        const int before = static_cast<int>(bat::math::floor(blinkTime / blinkPeriod));
        blinkTime -= dt;
        const int after = static_cast<int>(bat::math::floor(blinkTime / blinkPeriod));
        if (blinkTime < 0.0f) {
            blinkTime = 0.0f;
            stateBlend = bat::BlendMode::Alpha;
        } else if (after != before) {
            stateBlend = stateBlend == bat::BlendMode::Alpha ? bat::BlendMode::Silhouette : bat::BlendMode::Alpha;
        }
    }

    if (cameraJumpShareTarget != cameraJumpShare) {
        const float direction = bat::math::sign(cameraJumpShareTarget - cameraJumpShare);
        cameraJumpShare = direction * dt * cameraJumpShareSpeed + cameraJumpShare;
        if (cameraJumpShareTarget != cameraJumpShare &&
            bat::math::sign(cameraJumpShareTarget - cameraJumpShare) != direction)
            cameraJumpShare = cameraJumpShareTarget;
    }
}

// 0x483260: the movement a cutscene step asked for with MoveToRequestedPos
void GameSubject::moveTowardsTarget(float dt) {
    const float step = moveSpeed * dt * static_cast<float>(moveDirection);
    auto next = [step](float from, float target) {
        float to = step + from;
        if (step <= 0.0f ? to < target : target < to) to = target;
        return static_cast<int>(bat::math::floor(to));
    };
    if (moveX) physics.placeX(next(physics.x.position, moveTarget.x));
    if (moveY) physics.placeY(next(physics.y.position, moveTarget.y));
    moveX = moveY = false;
}

// 0x4843c0
int GameSubject::globalAnimationFrame() const {
    if (!player.animation || player.animation->frames.empty()) return 0;
    const float time = globalAnimationOffset * globalAnimationFrameTime + stage->time;
    const int count = static_cast<int>(player.animation->frames.size());
    const float length = static_cast<float>(count) * globalAnimationFrameTime;
    const float rest = time - bat::math::floor(time / length) * length;
    const int frame = static_cast<int>(bat::math::floor(rest / globalAnimationFrameTime));
    if (frame == count) return count - 1;       // rounding
    if (frame < 0) return 0;
    return frame % count;
}

// ---------------------------------------------------------------- States

// 0x4836b0
void GameSubject::onStateEntering() {
    stateTime = 0.0f;
    firstStepOfState = true;
    applyStateSettings();
    if (pendingEnterActions) {
        script::performAll(*pendingEnterActions, *this);
        pendingEnterActions = nullptr;
    }
}

// 0x483770
void GameSubject::onStateEntered() { skipNextTimeStep = true; }

// 0x4838e0
void GameSubject::applyStateSettings() {
    const script::StateDescriptor* state = states.current();
    if (!state) return;
    if (!state->animation.empty()) setAnimation(state->animation);
    physics.collisionEnabled = state->collidesWithStage;
    physics.x.friction = state->friction;
    if (state->maxSpeedX > 0.0f) {
        physics.x.maxSpeed = state->maxSpeedX;
        bat::math::clampMagnitude(physics.x.velocity, state->maxSpeedX);
    }
    if (state->maxSpeedY > 0.0f) {
        physics.y.maxSpeed = state->maxSpeedY;
        bat::math::clampMagnitude(physics.y.velocity, state->maxSpeedY);
    }
    physics.wallBounce = state->bounceX;
    physics.floorBounce = state->bounceY;
    if (interacts) interaction->enabled = !state->ignoresInteractions;
    usesGlobalAnimation = state->usesGlobalAnimation;
    globalAnimationOffset = state->globalAnimationOffset;
    globalAnimationFrameTime = state->globalAnimationFrameTime;
    if (state->cameraAnchor != cameraJumpShareTarget) cameraKeepsFloor = true;
    cameraJumpShareTarget = state->cameraAnchor;
    cameraJumpShareSpeed = state->cameraAnchorSpeed;
}

// 0x483660. A request made earlier in the same step is only replaced if its state permits the new one.
void GameSubject::requestState(const std::wstring& name) {
    if (states.isRunning() && states.requestPermits(name)) states.requestState(name);
    pendingEnterActions = nullptr;
}

// 0x483780
void GameSubject::requestStateWithActions(const std::wstring& name, const script::ActionList& actions) {
    if (states.isRunning() && states.requestPermits(name)) states.requestState(name);
    pendingEnterActions = &actions;     // original quirk: also when the request was refused
}

// ---------------------------------------------------------------- Position and names

// 0x483500
bat::Vec2 GameSubject::position() const {
    if (followsPath) return path.position;
    if (asleep) return {spawn.x, spawn.y};
    return {physics.x.position, physics.y.position};
}

bat::Vec2 GameSubject::previousPosition() const {
    return followsPath ? path.previousPosition : physics.previousPosition;
}

// 0x483d90
IntRect GameSubject::box() const {
    const bat::Vec2 feet = position();
    return {static_cast<int>(bat::math::floor(feet.x)) - physics.halfWidth,
            static_cast<int>(bat::math::floor(feet.y)) - physics.height, physics.halfWidth * 2, physics.height};
}

// 0x4849b0
int GameSubject::shakeOffsetX() const {
    if (shakeTime == 0.0f) return 0;
    static const int kOffsets[12] = {-1, 1, -1, 1, -1, 1, -1, 1, -1, 1, -1, 1};      // 0x56a234
    return kOffsets[static_cast<int>(bat::math::floor(shakeTime * 30.0f)) % 12] * shakeStrength;
}

// 0x4835b0
void GameSubject::addAlias(const std::wstring& alias) { labels.push_back(alias); }

// 0x4835f0
bool GameSubject::hasAlias(const std::wstring& alias) const {
    return std::find(labels.begin(), labels.end(), alias) != labels.end();
}

// 0x483a90
bool GameSubject::hasStartingCommand(const std::wstring& command) const {
    return std::find(creationParameters.begin(), creationParameters.end(), command) != creationParameters.end();
}

// ---------------------------------------------------------------- Services for the actions

// 0x483440
void GameSubject::setAnimation(const std::wstring& name) {
    if (animations) player.setAnimation(animations->animation(name));
}

// 0x4834a0
void GameSubject::changeAnimation(const std::wstring& name) {
    if (animations) player.changeAnimation(animations->animation(name));
}

// Inlined in 0x42b910
void GameSubject::jump(float speed) {
    lastPlatformId = -1;
    platformId = -1;
    physics.leavePlatform();
    physics.onFloor = false;
    physics.y.velocity = speed;
}

// 0x483800
void GameSubject::descend(float speed) {
    lastPlatformId = platformId;
    platformId = -1;
    physics.leavePlatform();
    physics.descend();
    physics.y.velocity = speed;
    physics.onFloor = false;
}

// 0x483860
void GameSubject::moveToRequested(bool alongX, bool alongY, float defaultSpeed) {
    if (!stage || !stage->cutScene) return;     // the original would crash without a cutscene
    moveX = alongX;
    moveY = alongY;
    moveSpeed = stage->cutScene->walkSpeed;
    moveDirection = stage->cutScene->walkDirection;
    if (moveSpeed == 0.0f) moveSpeed = defaultSpeed;
    moveTarget = stage->cutScene->targetPosition;
}

// 0x484570
void GameSubject::setGlobalAnimationOffsetByPosition(float scale, int cellSize, bool useX, bool useY) {
    const float cell = static_cast<float>(cellSize);
    const float cellsX = useX ? position().x / cell : 0.0f;
    const float cellsY = useY ? position().y / cell : 0.0f;
    globalAnimationOffset = (cellsY + cellsX) * scale;
}

// 0x483bf0
void GameSubject::applyDamage(int damage) { life = std::max(0, life - damage); }

// 0x42c390
void GameSubject::addLife(int amount) { life = std::min(life + amount, def.maxEnergy); }

// 0x42c790
void GameSubject::giveInvincibility(float seconds) {
    invincibleTime = seconds;
    if (interacts) interaction->vulnerable = false;
}

// 0x484220
void GameSubject::addExtraLife() {
    Game& game = Game::instance();
    if (game.lives() < 99) game.increaseProperty(L"Game", L"lives");
}

// 0x4850c0
void GameSubject::saveCheckPoint() {
    const bat::Vec2 here = position();
    Game::instance().checkpointX = here.x;
    Game::instance().checkpointY = here.y;
}

// 0x485130
void GameSubject::shakeScreen(float seconds, int strength) { stage->shakeCamera(seconds, strength); }

// 0x484ae0
void GameSubject::showQuickInfo(const std::wstring& message, float seconds, const std::wstring& portrait,
                                bool onRight, const std::wstring& panel) {
    const size_t mark = message.find(L'#');
    const std::wstring text = message.substr(0, mark);
    std::wstring board = panel;
    if (mark != std::wstring::npos && mark + 1 < message.size()) {
        const size_t end = message.find(L'#', mark + 1);
        board = message.substr(mark + 1, end == std::wstring::npos ? end : end - mark - 1);
    }
    stage->showDialog(board, portrait, text, seconds, onRight);
}

// 0x484e40
void GameSubject::showQuickInfoFromString(const std::wstring& key) {
    auto found = properties.find(key);
    showQuickInfo(found != properties.end() ? found->second : key, 2.7f, L"", false, L"cartelDialogos");
}

// ---------------------------------------------------------------- Items

// 0x483eb0
void GameSubject::receiveItem(const std::wstring& item, int count) {
    Game::instance().conditions.addItem(item, count, interaction->team, def.name);
}

// 0x483fc0
void GameSubject::onItemReceived(const std::wstring& item) {
    auto actions = itemActions.find(item);
    if (actions == itemActions.end()) return;
    StageConditions& conditions = Game::instance().conditions;
    if (conditions.characterItemCount(def.name, item) < itemNeeded[item]) return;
    script::performAll(*actions->second, *this);
    if (itemConsumed[item] != 0) conditions.consumeItem(item, itemNeeded[item], interaction->team, def.name);
}

// 0x483f30
void GameSubject::performCollectedActions() {
    if (takenActions) script::performAll(*takenActions, *this);
}

// 0x484120
void GameSubject::setInstantActionsForItem(const std::wstring& item, const script::ActionList& actions, int count,
                                           bool consume) {
    itemActions[item] = &actions;
    itemNeeded[item] = count;
    itemConsumed[item] = consume ? 1 : 0;
}
