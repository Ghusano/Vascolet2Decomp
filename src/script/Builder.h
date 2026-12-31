// Short names to write behaviour data with; see script/data. "all(a, b)" = both, "any(a, b)" = one of them, "no(a)".
// Written by tools/gen_scripts.py from the data the original builds at start-up.
#pragma once
#include "script/Actions.h"
#include "script/Conditions.h"

namespace script::build {

template <class... C> ConditionPtr all(C... parts) {
    return std::make_shared<AndCondition>(std::list<ConditionPtr>{parts...});
}
template <class... C> ConditionPtr any(C... parts) {
    return std::make_shared<OrCondition>(std::list<ConditionPtr>{parts...});
}
inline ConditionPtr no(ConditionPtr inner) { return std::make_shared<NotCondition>(std::move(inner)); }
template <class... A> ActionPtr group(A... parts) { return std::make_shared<ActionGroup>(ActionList{parts...}); }

// Describes one state; the calls fill in what differs from the defaults of StateDescriptor.
class StateBuilder {
public:
    explicit StateBuilder(const wchar_t* animation) { state.animation = animation; }

    StateBuilder& group(const wchar_t* name) { state.group = name; return *this; }
    template <class... N> StateBuilder& permits(N... groups) { state.permittedGroups = {groups...}; return *this; }
    StateBuilder& passesThroughTiles() { state.collidesWithStage = false; return *this; }
    StateBuilder& notMovedByAnimation() { state.movedByAnimation = false; return *this; }
    StateBuilder& friction(float v) { state.friction = v; return *this; }
    StateBuilder& maxSpeed(float x, float y) { state.maxSpeedX = x; state.maxSpeedY = y; return *this; }
    StateBuilder& bounce(float x, float y) { state.bounceX = x; state.bounceY = y; return *this; }
    StateBuilder& ignoresInteractions() { state.ignoresInteractions = true; return *this; }
    StateBuilder& usesGlobalAnimation() { state.usesGlobalAnimation = true; return *this; }
    StateBuilder& globalFrames(float offset, float frameTime) {
        state.globalAnimationOffset = offset;
        state.globalAnimationFrameTime = frameTime;
        return *this;
    }
    StateBuilder& cameraAnchor(float place, float speed) {
        state.cameraAnchor = place;
        state.cameraAnchorSpeed = speed;
        return *this;
    }
    template <class... A> StateBuilder& enter(A... actions) { state.enterActions = {actions...}; return *this; }
    // Every step in which the condition is true. Several actions run in the order given.
    template <class... A> StateBuilder& on(ConditionPtr when, A... actions) { return trigger(0, when, actions...); }
    // Only the first time after entering the state.
    template <class... A> StateBuilder& once(ConditionPtr when, A... actions) { return trigger(1, when, actions...); }

    StateDescriptor state;

private:
    template <class... A> StateBuilder& trigger(int times, ConditionPtr when, A... actions) {
        ActionPtr action;
        if constexpr (sizeof...(A) == 1) action = (actions, ...);
        else action = script::build::group(actions...);
        state.triggers.push_back({std::make_shared<Trigger>(Trigger{std::move(when), std::move(action), times}), times});
        return *this;
    }
};

// --- Conditions ---

inline ConditionPtr isStateNameEquals(const wchar_t* state) {
    return std::make_shared<conditions::IsStateNameEquals>(state);
}
inline ConditionPtr isStatePermitted(const wchar_t* state) {
    return std::make_shared<conditions::IsStatePermitted>(state);
}
inline ConditionPtr always() { return std::make_shared<conditions::Always>(); }
inline ConditionPtr isFlagEnabled(const wchar_t* flag) { return std::make_shared<conditions::IsFlagEnabled>(flag); }
inline ConditionPtr isFlagDisabled(const wchar_t* flag) { return std::make_shared<conditions::IsFlagDisabled>(flag); }
inline ConditionPtr instanceCountLargerThan(const wchar_t* alias, int count) {
    return std::make_shared<conditions::InstanceCountLargerThan>(alias, count);
}
inline ConditionPtr isLifeLargerThan(int life) { return std::make_shared<conditions::IsLifeLargerThan>(life); }
inline ConditionPtr hasStartingCommand(const wchar_t* command) {
    return std::make_shared<conditions::HasStartingCommand>(command);
}
inline ConditionPtr isTimerEnd(const wchar_t* timer, bool warnIfMissing) {
    return std::make_shared<conditions::IsTimerEnd>(timer, warnIfMissing);
}
inline ConditionPtr isTimerRunning(const wchar_t* timer, bool warnIfMissing) {
    return std::make_shared<conditions::IsTimerRunning>(timer, warnIfMissing);
}
inline ConditionPtr isInActiveArea() { return std::make_shared<conditions::IsInActiveArea>(); }
inline ConditionPtr isInsideCameraBounds() { return std::make_shared<conditions::IsInsideCameraBounds>(); }
inline ConditionPtr isTotallyInsideCameraBounds() {
    return std::make_shared<conditions::IsTotallyInsideCameraBounds>();
}
inline ConditionPtr isAutoCameraMode() { return std::make_shared<conditions::IsAutoCameraMode>(); }
inline ConditionPtr isStateTimeLargerThan(float seconds) {
    return std::make_shared<conditions::IsStateTimeLargerThan>(seconds);
}
inline ConditionPtr isSnapToFloor() { return std::make_shared<conditions::IsSnapToFloor>(); }
inline ConditionPtr canDescend() { return std::make_shared<conditions::CanDescend>(); }
inline ConditionPtr isBounceAgainstWall() { return std::make_shared<conditions::IsBounceAgainstWall>(); }
inline ConditionPtr isBounceAgainstFloor() { return std::make_shared<conditions::IsBounceAgainstFloor>(); }
inline ConditionPtr isVelXLargerThan(float speed) { return std::make_shared<conditions::IsVelXLargerThan>(speed); }
inline ConditionPtr isVelYLargerThan(float speed) { return std::make_shared<conditions::IsVelYLargerThan>(speed); }
inline ConditionPtr isUpToObject(const wchar_t* alias) { return std::make_shared<conditions::IsUpToObject>(alias); }
inline ConditionPtr isDownToObject(const wchar_t* alias) {
    return std::make_shared<conditions::IsDownToObject>(alias);
}
inline ConditionPtr isNearToObject(float distance, const wchar_t* alias, bool useX, bool useY) {
    return std::make_shared<conditions::IsNearToObject>(distance, alias, useX, useY);
}
inline ConditionPtr isIntersectsWithObject(const wchar_t* alias) {
    return std::make_shared<conditions::IsIntersectsWithObject>(alias);
}
inline ConditionPtr isInSolidTile() { return std::make_shared<conditions::IsInSolidTile>(); }
inline ConditionPtr isInFrontOfACliff() { return std::make_shared<conditions::IsInFrontOfACliff>(); }
inline ConditionPtr isPressed(const wchar_t* button) { return std::make_shared<conditions::IsPressed>(button); }
inline ConditionPtr isDown(const wchar_t* button) { return std::make_shared<conditions::IsDown>(button); }
inline ConditionPtr isDownDir(Direction direction) { return std::make_shared<conditions::IsDownDir>(direction); }
inline ConditionPtr isPressedDir(Direction direction) {
    return std::make_shared<conditions::IsPressedDir>(direction);
}
inline ConditionPtr isAnimationFlagEnabled(const wchar_t* flag) {
    return std::make_shared<conditions::IsAnimationFlagEnabled>(flag);
}
inline ConditionPtr isAnimationFlagFirstEnabled(const wchar_t* flag) {
    return std::make_shared<conditions::IsAnimationFlagFirstEnabled>(flag);
}
inline ConditionPtr isAnimEnd() { return std::make_shared<conditions::IsAnimEnd>(); }
inline ConditionPtr isUnderWaterTiles() { return std::make_shared<conditions::IsUnderWaterTiles>(); }
inline ConditionPtr isEnterToWaterTile() { return std::make_shared<conditions::IsEnterToWaterTile>(); }
inline ConditionPtr isGettingOutFromWaterTile() { return std::make_shared<conditions::IsGettingOutFromWaterTile>(); }
inline ConditionPtr isTouchDamageTile() { return std::make_shared<conditions::IsTouchDamageTile>(); }
inline ConditionPtr isRequestedStep(int stepKind) { return std::make_shared<conditions::IsRequestedStep>(stepKind); }
inline ConditionPtr isInRequestedPosH() { return std::make_shared<conditions::IsInRequestedPosH>(); }
inline ConditionPtr isMyStep() { return std::make_shared<conditions::IsMyStep>(); }
inline ConditionPtr hasItem(const wchar_t* item) { return std::make_shared<conditions::HasItem>(item); }

// --- Actions ---

inline ActionPtr setFlag(const wchar_t* flag, bool on) { return std::make_shared<actions::SetFlag>(flag, on); }
inline ActionPtr die() { return std::make_shared<actions::Die>(); }
template <class... A> ActionPtr requestStateWithActions(const wchar_t* state, A... actions) {
    return std::make_shared<actions::RequestStateWithActions>(ActionList{actions...}, state);
}
inline ActionPtr setSpeedScale(float scale) { return std::make_shared<actions::SetSpeedScale>(scale); }
inline ActionPtr setTimer(const wchar_t* timer, float seconds) {
    return std::make_shared<actions::SetTimer>(timer, seconds);
}
inline ActionPtr remTimer(const wchar_t* timer) { return std::make_shared<actions::RemTimer>(timer); }
inline ActionPtr addAlias(const wchar_t* alias) { return std::make_shared<actions::AddAlias>(alias); }
inline ActionPtr remAlias(const wchar_t* alias) { return std::make_shared<actions::RemAlias>(alias); }
inline ActionPtr setDepthRelative(float change) { return std::make_shared<actions::SetDepthRelative>(change); }
inline ActionPtr jump(float speed) { return std::make_shared<actions::Jump>(speed); }
inline ActionPtr setVelX(float speed) { return std::make_shared<actions::SetVelX>(speed); }
inline ActionPtr setVelY(float speed) { return std::make_shared<actions::SetVelY>(speed); }
inline ActionPtr setVel(float x, float y) { return std::make_shared<actions::SetVel>(x, y); }
inline ActionPtr addForce(float x, float y) { return std::make_shared<actions::AddForce>(x, y); }
inline ActionPtr tryForcePosToCamera() { return std::make_shared<actions::TryForcePosToCamera>(); }
inline ActionPtr descend(float speed) { return std::make_shared<actions::Descend>(speed); }
inline ActionPtr setMaxSpeedX(float speed) { return std::make_shared<actions::SetMaxSpeedX>(speed); }
inline ActionPtr turnFacing(int direction) { return std::make_shared<actions::TurnFacing>(direction); }
inline ActionPtr setFacingToVel() { return std::make_shared<actions::SetFacingToVel>(); }
inline ActionPtr setGravity(float gravity) { return std::make_shared<actions::SetGravity>(gravity); }
inline ActionPtr setFriction(float friction) { return std::make_shared<actions::SetFriction>(friction); }
inline ActionPtr seekObject(const wchar_t* alias, float x, float y, bool asForce, int offsetX, int offsetY) {
    return std::make_shared<actions::SeekObject>(alias, x, y, asForce, offsetX, offsetY);
}
inline ActionPtr faceToObject(const wchar_t* alias, bool towards) {
    return std::make_shared<actions::FaceToObject>(alias, towards);
}
inline ActionPtr setSpecificFacing(bool right) { return std::make_shared<actions::SetSpecificFacing>(right); }
inline ActionPtr setConsumeItemsMode(int mode) { return std::make_shared<actions::SetConsumeItemsMode>(mode); }
inline ActionPtr consumeAnItem(const wchar_t* item, int count) {
    return std::make_shared<actions::ConsumeAnItem>(item, count);
}
template <class... A> ActionPtr setInstantActionsForItem(const wchar_t* item, bool consume, int count, A... actions) {
    return std::make_shared<actions::SetInstantActionsForItem>(ActionList{actions...}, item, consume, count);
}
inline ActionPtr setAnim(const wchar_t* animation) { return std::make_shared<actions::SetAnim>(animation); }
inline ActionPtr changeAnim(const wchar_t* animation) { return std::make_shared<actions::ChangeAnim>(animation); }
inline ActionPtr setGlobalAnimFrameOffsetByPos(float scale, bool useX, bool useY, int cellSize) {
    return std::make_shared<actions::SetGlobalAnimFrameOffsetByPos>(scale, useX, useY, cellSize);
}
inline ActionPtr setInteractionPriority(int priority) {
    return std::make_shared<actions::SetInteractionPriority>(priority);
}
inline ActionPtr setInteractionCommunication(InteractionCommunication with) {
    return std::make_shared<actions::SetInteractionCommunication>(with);
}
inline ActionPtr setInteractionType(const wchar_t* type) {
    return std::make_shared<actions::SetInteractionType>(type);
}
inline ActionPtr setInteractionDirection(InteractionDirection direction) {
    return std::make_shared<actions::SetInteractionDirection>(direction);
}
template <class... A> ActionPtr setActionsForInteraction(const wchar_t* type, A... actions) {
    return std::make_shared<actions::SetActionsForInteraction>(ActionList{actions...}, type);
}
template <class... A> ActionPtr setActionsForWinInteraction(const wchar_t* type, A... actions) {
    return std::make_shared<actions::SetActionsForWinInteraction>(ActionList{actions...}, type);
}
template <class... A> ActionPtr setActionsForLoseInteraction(const wchar_t* type, A... actions) {
    return std::make_shared<actions::SetActionsForLoseInteraction>(ActionList{actions...}, type);
}
template <class... A> ActionPtr setActionsForDrawInteraction(const wchar_t* type, A... actions) {
    return std::make_shared<actions::SetActionsForDrawInteraction>(ActionList{actions...}, type);
}
inline ActionPtr applyDamage(int damage) { return std::make_shared<actions::ApplyDamage>(damage); }
inline ActionPtr addLife(int life) { return std::make_shared<actions::AddLife>(life); }
inline ActionPtr throwCharacter(const wchar_t* character, const wchar_t* alias, const wchar_t* state, int x, int y, int facing, int team) {
    return std::make_shared<actions::ThrowCharacter>(character, alias, state, x, y, facing, team);
}
inline ActionPtr throwAsEffect(const wchar_t* character, const wchar_t* state, int x, int y, int facing) {
    return std::make_shared<actions::ThrowAsEffect>(character, state, x, y, facing);
}
inline ActionPtr throwAsItem(const wchar_t* character, const wchar_t* state, int x, int y, int facing) {
    return std::make_shared<actions::ThrowAsItem>(character, state, x, y, facing);
}
inline ActionPtr setInvTime(float seconds) { return std::make_shared<actions::SetInvTime>(seconds); }
template <class... A> ActionPtr setActionsForTakenAsItem(A... actions) {
    return std::make_shared<actions::SetActionsForTakenAsItem>(ActionList{actions...});
}
inline ActionPtr addExtraLife() { return std::make_shared<actions::AddExtraLife>(); }
inline ActionPtr lose() { return std::make_shared<actions::Lose>(); }
inline ActionPtr saveCheckPoint() { return std::make_shared<actions::SaveCheckPoint>(); }
inline ActionPtr blockCurrentTiles() { return std::make_shared<actions::BlockCurrentTiles>(); }
inline ActionPtr unblockCurrentTiles() { return std::make_shared<actions::UnblockCurrentTiles>(); }
inline ActionPtr shakeScreen(float seconds, int strength) {
    return std::make_shared<actions::ShakeScreen>(seconds, strength);
}
inline ActionPtr showBossBar(const wchar_t* picture) { return std::make_shared<actions::ShowBossBar>(picture); }
inline ActionPtr acceptStep() { return std::make_shared<actions::AcceptStep>(); }
inline ActionPtr notifyEndStep() { return std::make_shared<actions::NotifyEndStep>(); }
inline ActionPtr moveToRequestedPos(float defaultSpeed, bool moveX, bool moveY) {
    return std::make_shared<actions::MoveToRequestedPos>(defaultSpeed, moveX, moveY);
}
inline ActionPtr traceCurrentStateName() { return std::make_shared<actions::TraceCurrentStateName>(); }
inline ActionPtr requestState(const wchar_t* state) { return std::make_shared<actions::RequestState>(state); }
inline ActionPtr setVisible(bool visible) { return std::make_shared<actions::SetVisible>(visible); }
inline ActionPtr shake(float seconds, int strength) { return std::make_shared<actions::Shake>(seconds, strength); }
inline ActionPtr blink(float seconds, float period, int color) {
    return std::make_shared<actions::Blink>(seconds, period, color);
}
inline ActionPtr showQuickInfo(const wchar_t* message, float seconds, const wchar_t* portrait, bool onRight, const wchar_t* panel) {
    return std::make_shared<actions::ShowQuickInfo>(message, seconds, portrait, onRight, panel);
}
inline ActionPtr showQuickInfoFromString(const wchar_t* key) {
    return std::make_shared<actions::ShowQuickInfoFromString>(key);
}
inline ActionPtr playSound(const wchar_t* sound) { return std::make_shared<actions::PlaySound>(sound); }
inline ActionPtr changeMusic(const wchar_t* music) { return std::make_shared<actions::ChangeMusic>(music); }
template <class... N> ActionPtr playRandomSound(N... sounds) {
    return std::make_shared<actions::PlayRandomSound>(std::vector<std::wstring>{sounds...});
}

}  // namespace script::build
