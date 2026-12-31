// Every action the behaviour data uses. Section names are the original namespaces.
#pragma once
#include "script/Script.h"
#include "script/Interaction.h"

namespace script::actions {

// --- General ---

struct SetFlag : Action {
    SetFlag(std::wstring flag, bool on) : flag(std::move(flag)), on(on) {}
    void perform(GameSubject& subject) const override;  // 0x42b4f0
    void describe(Describer& out) const override {
        out.begin("actions::General::SetFlag");
        out.text(flag);
        out.flag(on);
    }
    std::wstring flag;                // +0x04
    bool on;                          // +0x20
};

// Leaves the stage at the end of the step.
struct Die : Action {
    void perform(GameSubject& subject) const override;  // 0x42b510
    void describe(Describer& out) const override { out.begin("actions::General::Die"); }
};

// Like RequestState; the actions run right after entering.
struct RequestStateWithActions : Action {
    RequestStateWithActions(ActionList actions, std::wstring state)
        : actions(std::move(actions)), state(std::move(state)) {}
    void perform(GameSubject& subject) const override;  // 0x42b5b0
    void describe(Describer& out) const override {
        out.begin("actions::General::RequestStateWithActions");
        out.actions(actions);
        out.text(state);
    }
    ActionList actions;               // +0x04
    std::wstring state;               // +0x20
};

// Speed of this character's time.
struct SetSpeedScale : Action {
    explicit SetSpeedScale(float scale) : scale(scale) {}
    void perform(GameSubject& subject) const override;  // 0x42b630
    void describe(Describer& out) const override {
        out.begin("actions::General::SetSpeedScale");
        out.number(scale);
    }
    float scale;                      // +0x04
};

struct SetTimer : Action {
    SetTimer(std::wstring timer, float seconds) : timer(std::move(timer)), seconds(seconds) {}
    void perform(GameSubject& subject) const override;  // 0x42b6b0
    void describe(Describer& out) const override {
        out.begin("actions::General::SetTimer");
        out.text(timer);
        out.number(seconds);
    }
    std::wstring timer;               // +0x04
    float seconds;                    // +0x20
};

struct RemTimer : Action {
    explicit RemTimer(std::wstring timer) : timer(std::move(timer)) {}
    void perform(GameSubject& subject) const override;  // 0x42b740
    void describe(Describer& out) const override { out.begin("actions::General::RemTimer"); out.text(timer); }
    std::wstring timer;               // +0x04
};

// Another name other characters can find this one by.
struct AddAlias : Action {
    explicit AddAlias(std::wstring alias) : alias(std::move(alias)) {}
    void perform(GameSubject& subject) const override;  // 0x42b7c0
    void describe(Describer& out) const override { out.begin("actions::General::AddAlias"); out.text(alias); }
    std::wstring alias;               // +0x04
};

struct RemAlias : Action {
    explicit RemAlias(std::wstring alias) : alias(std::move(alias)) {}
    void perform(GameSubject& subject) const override;  // 0x42b880
    void describe(Describer& out) const override { out.begin("actions::General::RemAlias"); out.text(alias); }
    std::wstring alias;               // +0x04
};

struct SetDepthRelative : Action {
    explicit SetDepthRelative(float change) : change(change) {}
    void perform(GameSubject& subject) const override;  // 0x42b8f0
    void describe(Describer& out) const override {
        out.begin("actions::General::SetDepthRelative");
        out.number(change);
    }
    float change;                     // +0x04
};

// --- Physic ---

// Negative is upwards.
struct Jump : Action {
    explicit Jump(float speed) : speed(speed) {}
    void perform(GameSubject& subject) const override;  // 0x42b910
    void describe(Describer& out) const override { out.begin("actions::Physic::Jump"); out.number(speed); }
    float speed;                      // +0x04
};

// In the facing direction.
struct SetVelX : Action {
    explicit SetVelX(float speed) : speed(speed) {}
    void perform(GameSubject& subject) const override;  // 0x42b960
    void describe(Describer& out) const override { out.begin("actions::Physic::SetVelX"); out.number(speed); }
    float speed;                      // +0x04
};

struct SetVelY : Action {
    explicit SetVelY(float speed) : speed(speed) {}
    void perform(GameSubject& subject) const override;  // 0x42b980
    void describe(Describer& out) const override { out.begin("actions::Physic::SetVelY"); out.number(speed); }
    float speed;                      // +0x04
};

struct SetVel : Action {
    SetVel(float x, float y) : x(x), y(y) {}
    void perform(GameSubject& subject) const override;  // 0x42b9a0
    void describe(Describer& out) const override {
        out.begin("actions::Physic::SetVel");
        out.number(x);
        out.number(y);
    }
    float x;                          // +0x04
    float y;                          // +0x08
};

// For one step only.
struct AddForce : Action {
    AddForce(float x, float y) : x(x), y(y) {}
    void perform(GameSubject& subject) const override;  // 0x42b9d0
    void describe(Describer& out) const override {
        out.begin("actions::Physic::AddForce");
        out.number(x);
        out.number(y);
    }
    float x;                          // +0x04
    float y;                          // +0x08
};

// Keeps the character on screen.
struct TryForcePosToCamera : Action {
    void perform(GameSubject& subject) const override;  // 0x42ba10
    void describe(Describer& out) const override { out.begin("actions::Physic::TryForcePosToCamera"); }
};

// Drops through the floor stood on.
struct Descend : Action {
    explicit Descend(float speed) : speed(speed) {}
    void perform(GameSubject& subject) const override;  // 0x42ba40
    void describe(Describer& out) const override { out.begin("actions::Physic::Descend"); out.number(speed); }
    float speed;                      // +0x04
};

struct SetMaxSpeedX : Action {
    explicit SetMaxSpeedX(float speed) : speed(speed) {}
    void perform(GameSubject& subject) const override;  // 0x42ba60
    void describe(Describer& out) const override { out.begin("actions::Physic::SetMaxSpeedX"); out.number(speed); }
    float speed;                      // +0x04
};

// 1 right, -1 left, 0 turn round.
struct TurnFacing : Action {
    explicit TurnFacing(int direction) : direction(direction) {}
    void perform(GameSubject& subject) const override;  // 0x42ba90
    void describe(Describer& out) const override {
        out.begin("actions::Physic::TurnFacing");
        out.integer(direction);
    }
    int direction;                    // +0x04
};

struct SetFacingToVel : Action {
    void perform(GameSubject& subject) const override;  // 0x42bac0
    void describe(Describer& out) const override { out.begin("actions::Physic::SetFacingToVel"); }
};

struct SetGravity : Action {
    explicit SetGravity(float gravity) : gravity(gravity) {}
    void perform(GameSubject& subject) const override;  // 0x42bb10
    void describe(Describer& out) const override { out.begin("actions::Physic::SetGravity"); out.number(gravity); }
    float gravity;                    // +0x04
};

struct SetFriction : Action {
    explicit SetFriction(float friction) : friction(friction) {}
    void perform(GameSubject& subject) const override;  // 0x42bb30
    void describe(Describer& out) const override {
        out.begin("actions::Physic::SetFriction");
        out.number(friction);
    }
    float friction;                   // +0x04
};

// Moves towards another character.
struct SeekObject : Action {
    SeekObject(std::wstring alias, float x, float y, bool asForce, int offsetX, int offsetY)
        : alias(std::move(alias)), x(x), y(y), asForce(asForce), offsetX(offsetX), offsetY(offsetY) {}
    void perform(GameSubject& subject) const override;  // 0x42bbe0
    void describe(Describer& out) const override {
        out.begin("actions::Physic::SeekObject");
        out.text(alias);
        out.number(x);
        out.number(y);
        out.flag(asForce);
        out.integer(offsetX);
        out.integer(offsetY);
    }
    std::wstring alias;               // +0x04
    float x;                          // +0x20
    float y;                          // +0x24
    bool asForce;                     // +0x28
    int offsetX;                      // +0x2c
    int offsetY;                      // +0x30
};

struct FaceToObject : Action {
    FaceToObject(std::wstring alias, bool towards) : alias(std::move(alias)), towards(towards) {}
    void perform(GameSubject& subject) const override;  // 0x42bc90
    void describe(Describer& out) const override {
        out.begin("actions::Physic::FaceToObject");
        out.text(alias);
        out.flag(towards);
    }
    std::wstring alias;               // +0x04
    bool towards;                     // +0x20
};

struct SetSpecificFacing : Action {
    explicit SetSpecificFacing(bool right) : right(right) {}
    void perform(GameSubject& subject) const override;  // 0x42bcb0
    void describe(Describer& out) const override {
        out.begin("actions::Physic::SetSpecificFacing");
        out.flag(right);
    }
    bool right;                       // +0x04
};

// --- Item ---

// 0 = may pick up items.
struct SetConsumeItemsMode : Action {
    explicit SetConsumeItemsMode(int mode) : mode(mode) {}
    void perform(GameSubject& subject) const override;  // 0x42bcf0
    void describe(Describer& out) const override {
        out.begin("actions::Item::SetConsumeItemsMode");
        out.integer(mode);
    }
    int mode;                         // +0x04
};

struct ConsumeAnItem : Action {
    ConsumeAnItem(std::wstring item, int count) : item(std::move(item)), count(count) {}
    void perform(GameSubject& subject) const override;  // 0x42bd70
    void describe(Describer& out) const override {
        out.begin("actions::Item::ConsumeAnItem");
        out.text(item);
        out.integer(count);
    }
    std::wstring item;                // +0x04
    int count;                        // +0x20
};

// What happens on picking up that many of an item.
struct SetInstantActionsForItem : Action {
    SetInstantActionsForItem(ActionList actions, std::wstring item, bool consume, int count)
        : actions(std::move(actions)), item(std::move(item)), consume(consume), count(count) {}
    void perform(GameSubject& subject) const override;  // 0x42be10
    void describe(Describer& out) const override {
        out.begin("actions::Item::SetInstantActionsForItem");
        out.actions(actions);
        out.text(item);
        out.flag(consume);
        out.integer(count);
    }
    ActionList actions;               // +0x04
    std::wstring item;                // +0x20
    bool consume;                     // +0x3c
    int count;                        // +0x40
};

// --- Animation ---

// Starts from the first frame.
struct SetAnim : Action {
    explicit SetAnim(std::wstring animation) : animation(std::move(animation)) {}
    void perform(GameSubject& subject) const override;  // 0x42bea0
    void describe(Describer& out) const override { out.begin("actions::Animation::SetAnim"); out.text(animation); }
    std::wstring animation;           // +0x04
};

// Keeps the frame if both animations match in length.
struct ChangeAnim : Action {
    explicit ChangeAnim(std::wstring animation) : animation(std::move(animation)) {}
    void perform(GameSubject& subject) const override;  // 0x42bf30
    void describe(Describer& out) const override {
        out.begin("actions::Animation::ChangeAnim");
        out.text(animation);
    }
    std::wstring animation;           // +0x04
};

struct SetGlobalAnimFrameOffsetByPos : Action {
    SetGlobalAnimFrameOffsetByPos(float scale, bool useX, bool useY, int cellSize)
        : scale(scale), useX(useX), useY(useY), cellSize(cellSize) {}
    void perform(GameSubject& subject) const override;  // 0x42bf70
    void describe(Describer& out) const override {
        out.begin("actions::Animation::SetGlobalAnimFrameOffsetByPos");
        out.number(scale);
        out.flags(useX, useY);
        out.integer(cellSize);
    }
    float scale;                      // +0x04
    bool useX;                        // +0x08
    bool useY;                        // +0x09
    int cellSize;                     // +0x0c
};

// --- Playability ---

struct SetInteractionPriority : Action {
    explicit SetInteractionPriority(int priority) : priority(priority) {}
    void perform(GameSubject& subject) const override;  // 0x42bfa0
    void describe(Describer& out) const override {
        out.begin("actions::Playability::SetInteractionPriority");
        out.integer(priority);
    }
    int priority;                     // +0x04
};

struct SetInteractionCommunication : Action {
    explicit SetInteractionCommunication(InteractionCommunication with) : with(with) {}
    void perform(GameSubject& subject) const override;  // 0x42bfc0
    void describe(Describer& out) const override {
        out.begin("actions::Playability::SetInteractionCommunication");
        out.integer(static_cast<int>(with));
    }
    InteractionCommunication with;    // +0x04
};

struct SetInteractionType : Action {
    explicit SetInteractionType(std::wstring type) : type(std::move(type)) {}
    void perform(GameSubject& subject) const override;  // 0x42c050
    void describe(Describer& out) const override {
        out.begin("actions::Playability::SetInteractionType");
        out.text(type);
    }
    std::wstring type;                // +0x04
};

struct SetInteractionDirection : Action {
    explicit SetInteractionDirection(InteractionDirection direction) : direction(direction) {}
    void perform(GameSubject& subject) const override;  // 0x42c080
    void describe(Describer& out) const override {
        out.begin("actions::Playability::SetInteractionDirection");
        out.integer(static_cast<int>(direction));
    }
    InteractionDirection direction;   // +0x04
};

// Whatever the result against this type.
struct SetActionsForInteraction : Action {
    SetActionsForInteraction(ActionList actions, std::wstring type)
        : actions(std::move(actions)), type(std::move(type)) {}
    void perform(GameSubject& subject) const override;  // 0x42c110
    void describe(Describer& out) const override {
        out.begin("actions::Playability::SetActionsForInteraction");
        out.actions(actions);
        out.text(type);
    }
    ActionList actions;               // +0x04
    std::wstring type;                // +0x20
};

struct SetActionsForWinInteraction : Action {
    SetActionsForWinInteraction(ActionList actions, std::wstring type)
        : actions(std::move(actions)), type(std::move(type)) {}
    void perform(GameSubject& subject) const override;  // 0x42c200
    void describe(Describer& out) const override {
        out.begin("actions::Playability::SetActionsForWinInteraction");
        out.actions(actions);
        out.text(type);
    }
    ActionList actions;               // +0x04
    std::wstring type;                // +0x20
};

struct SetActionsForLoseInteraction : Action {
    SetActionsForLoseInteraction(ActionList actions, std::wstring type)
        : actions(std::move(actions)), type(std::move(type)) {}
    void perform(GameSubject& subject) const override;  // 0x42c2a0
    void describe(Describer& out) const override {
        out.begin("actions::Playability::SetActionsForLoseInteraction");
        out.actions(actions);
        out.text(type);
    }
    ActionList actions;               // +0x04
    std::wstring type;                // +0x20
};

struct SetActionsForDrawInteraction : Action {
    SetActionsForDrawInteraction(ActionList actions, std::wstring type)
        : actions(std::move(actions)), type(std::move(type)) {}
    void perform(GameSubject& subject) const override;  // 0x42c340
    void describe(Describer& out) const override {
        out.begin("actions::Playability::SetActionsForDrawInteraction");
        out.actions(actions);
        out.text(type);
    }
    ActionList actions;               // +0x04
    std::wstring type;                // +0x20
};

struct ApplyDamage : Action {
    explicit ApplyDamage(int damage) : damage(damage) {}
    void perform(GameSubject& subject) const override;  // 0x42c370
    void describe(Describer& out) const override {
        out.begin("actions::Playability::ApplyDamage");
        out.integer(damage);
    }
    int damage;                       // +0x04
};

// Never above the starting life.
struct AddLife : Action {
    explicit AddLife(int life) : life(life) {}
    void perform(GameSubject& subject) const override;  // 0x42c390
    void describe(Describer& out) const override { out.begin("actions::Playability::AddLife"); out.integer(life); }
    int life;                         // +0x04
};

// Team -1 = the thrower's own.
struct ThrowCharacter : Action {
    ThrowCharacter(std::wstring character, std::wstring alias, std::wstring state, int x, int y, int facing, int team)
        : character(std::move(character)), alias(std::move(alias)), state(std::move(state)), x(x), y(y), facing(facing), team(team) {}
    void perform(GameSubject& subject) const override;  // 0x42c490
    void describe(Describer& out) const override {
        out.begin("actions::Playability::ThrowCharacter");
        out.text(character);
        out.text(alias);
        out.text(state);
        out.integer(x);
        out.integer(y);
        out.integer(facing);
        out.integer(team);
    }
    std::wstring character;           // +0x04
    std::wstring alias;               // +0x20
    std::wstring state;               // +0x3c
    int x;                            // +0x58
    int y;                            // +0x5c
    int facing;                       // +0x60
    int team;                         // +0x64
};

struct ThrowAsEffect : Action {
    ThrowAsEffect(std::wstring character, std::wstring state, int x, int y, int facing)
        : character(std::move(character)), state(std::move(state)), x(x), y(y), facing(facing) {}
    void perform(GameSubject& subject) const override;  // 0x42c610
    void describe(Describer& out) const override {
        out.begin("actions::Playability::ThrowAsEffect");
        out.text(character);
        out.text(state);
        out.integer(x);
        out.integer(y);
        out.integer(facing);
    }
    std::wstring character;           // +0x04
    std::wstring state;               // +0x20
    int x;                            // +0x3c
    int y;                            // +0x40
    int facing;                       // +0x44
};

struct ThrowAsItem : Action {
    ThrowAsItem(std::wstring character, std::wstring state, int x, int y, int facing)
        : character(std::move(character)), state(std::move(state)), x(x), y(y), facing(facing) {}
    void perform(GameSubject& subject) const override;  // 0x42c6e0
    void describe(Describer& out) const override {
        out.begin("actions::Playability::ThrowAsItem");
        out.text(character);
        out.text(state);
        out.integer(x);
        out.integer(y);
        out.integer(facing);
    }
    std::wstring character;           // +0x04
    std::wstring state;               // +0x20
    int x;                            // +0x3c
    int y;                            // +0x40
    int facing;                       // +0x44
};

// Cannot lose interactions for this long.
struct SetInvTime : Action {
    explicit SetInvTime(float seconds) : seconds(seconds) {}
    void perform(GameSubject& subject) const override;  // 0x42c790
    void describe(Describer& out) const override {
        out.begin("actions::Playability::SetInvTime");
        out.number(seconds);
    }
    float seconds;                    // +0x04
};

struct SetActionsForTakenAsItem : Action {
    explicit SetActionsForTakenAsItem(ActionList actions) : actions(std::move(actions)) {}
    void perform(GameSubject& subject) const override;  // 0x42c7c0
    void describe(Describer& out) const override {
        out.begin("actions::Playability::SetActionsForTakenAsItem");
        out.actions(actions);
    }
    ActionList actions;               // +0x04
};

struct AddExtraLife : Action {
    void perform(GameSubject& subject) const override;  // 0x42c7d0
    void describe(Describer& out) const override { out.begin("actions::Playability::AddExtraLife"); }
};

// --- Stage ---

// The player loses a life.
struct Lose : Action {
    void perform(GameSubject& subject) const override;  // 0x42c7e0
    void describe(Describer& out) const override { out.begin("actions::Stage::Lose"); }
};

struct SaveCheckPoint : Action {
    void perform(GameSubject& subject) const override;  // 0x42c800
    void describe(Describer& out) const override { out.begin("actions::Stage::SaveCheckPoint"); }
};

// Makes the tiles behind the character solid (a closed door).
struct BlockCurrentTiles : Action {
    void perform(GameSubject& subject) const override;  // 0x42c810
    void describe(Describer& out) const override { out.begin("actions::Stage::BlockCurrentTiles"); }
};

struct UnblockCurrentTiles : Action {
    void perform(GameSubject& subject) const override;  // 0x42c830
    void describe(Describer& out) const override { out.begin("actions::Stage::UnblockCurrentTiles"); }
};

// --- StageEffects ---

struct ShakeScreen : Action {
    ShakeScreen(float seconds, int strength) : seconds(seconds), strength(strength) {}
    void perform(GameSubject& subject) const override;  // 0x42c850
    void describe(Describer& out) const override {
        out.begin("actions::StageEffects::ShakeScreen");
        out.number(seconds);
        out.integer(strength);
    }
    float seconds;                    // +0x04
    int strength;                     // +0x08
};

struct ShowBossBar : Action {
    explicit ShowBossBar(std::wstring picture) : picture(std::move(picture)) {}
    void perform(GameSubject& subject) const override;  // 0x42c8e0
    void describe(Describer& out) const override {
        out.begin("actions::StageEffects::ShowBossBar");
        out.text(picture);
    }
    std::wstring picture;             // +0x04
};

// --- Scene ---

struct AcceptStep : Action {
    void perform(GameSubject& subject) const override;  // 0x42c910
    void describe(Describer& out) const override { out.begin("actions::Scene::AcceptStep"); }
};

struct NotifyEndStep : Action {
    void perform(GameSubject& subject) const override;  // 0x42c930
    void describe(Describer& out) const override { out.begin("actions::Scene::NotifyEndStep"); }
};

struct MoveToRequestedPos : Action {
    MoveToRequestedPos(float defaultSpeed, bool moveX, bool moveY)
        : defaultSpeed(defaultSpeed), moveX(moveX), moveY(moveY) {}
    void perform(GameSubject& subject) const override;  // 0x42c970
    void describe(Describer& out) const override {
        out.begin("actions::Scene::MoveToRequestedPos");
        out.number(defaultSpeed);
        out.flags(moveX, moveY);
    }
    float defaultSpeed;               // +0x04
    bool moveX;                       // +0x08
    bool moveY;                       // +0x09
};

// --- Other ---

// Leftover debugging aid: does nothing visible.
struct TraceCurrentStateName : Action {
    void perform(GameSubject& subject) const override;  // 0x42c990
    void describe(Describer& out) const override { out.begin("actions::TraceCurrentStateName"); }
};

// Change state at the end of the step.
struct RequestState : Action {
    explicit RequestState(std::wstring state) : state(std::move(state)) {}
    void perform(GameSubject& subject) const override;  // 0x42ca60
    void describe(Describer& out) const override { out.begin("actions::RequestState"); out.text(state); }
    std::wstring state;               // +0x04
};

// --- Effects ---

struct SetVisible : Action {
    explicit SetVisible(bool visible) : visible(visible) {}
    void perform(GameSubject& subject) const override;  // 0x42ca80
    void describe(Describer& out) const override { out.begin("actions::Effects::SetVisible"); out.flag(visible); }
    bool visible;                     // +0x04
};

struct Shake : Action {
    Shake(float seconds, int strength) : seconds(seconds), strength(strength) {}
    void perform(GameSubject& subject) const override;  // 0x42cab0
    void describe(Describer& out) const override {
        out.begin("actions::Effects::Shake");
        out.number(seconds);
        out.integer(strength);
    }
    float seconds;                    // +0x04
    int strength;                     // +0x08
};

// Colour as 0xRRGGBB.
struct Blink : Action {
    Blink(float seconds, float period, int color) : seconds(seconds), period(period), color(color) {}
    void perform(GameSubject& subject) const override;  // 0x42caf0
    void describe(Describer& out) const override {
        out.begin("actions::Effects::Blink");
        out.number(seconds);
        out.number(period);
        out.integer(color);
    }
    float seconds;                    // +0x04
    float period;                     // +0x08
    int color;                        // +0x0c
};

// Balloon with a text and a portrait.
struct ShowQuickInfo : Action {
    ShowQuickInfo(std::wstring message, float seconds, std::wstring portrait, bool onRight, std::wstring panel)
        : message(std::move(message)), seconds(seconds), portrait(std::move(portrait)), onRight(onRight), panel(std::move(panel)) {}
    void perform(GameSubject& subject) const override;  // 0x42cbf0
    void describe(Describer& out) const override {
        out.begin("actions::Effects::ShowQuickInfo");
        out.text(message);
        out.number(seconds);
        out.text(portrait);
        out.flag(onRight);
        out.text(panel);
    }
    std::wstring message;             // +0x04
    float seconds;                    // +0x20
    std::wstring portrait;            // +0x24
    bool onRight;                     // +0x40
    std::wstring panel;               // +0x44
};

// Text taken from the character's own strings in the level.
struct ShowQuickInfoFromString : Action {
    explicit ShowQuickInfoFromString(std::wstring key) : key(std::move(key)) {}
    void perform(GameSubject& subject) const override;  // 0x42cd30
    void describe(Describer& out) const override {
        out.begin("actions::Effects::ShowQuickInfoFromString");
        out.text(key);
    }
    std::wstring key;                 // +0x04
};

// --- Sound ---

struct PlaySound : Action {
    explicit PlaySound(std::wstring sound) : sound(std::move(sound)) {}
    void perform(GameSubject& subject) const override;  // 0x42cdc0
    void describe(Describer& out) const override { out.begin("actions::Sound::PlaySoundW"); out.text(sound); }
    std::wstring sound;               // +0x04
};

// Only while the level is being played.
struct ChangeMusic : Action {
    explicit ChangeMusic(std::wstring music) : music(std::move(music)) {}
    void perform(GameSubject& subject) const override;  // 0x42ce50
    void describe(Describer& out) const override { out.begin("actions::Sound::ChangeMusic"); out.text(music); }
    std::wstring music;               // +0x04
};

struct PlayRandomSound : Action {
    explicit PlayRandomSound(std::vector<std::wstring> sounds) : sounds(std::move(sounds)) {}
    void perform(GameSubject& subject) const override;  // 0x42d050
    void describe(Describer& out) const override {
        out.begin("actions::Sound::PlayRandomSound");
        out.texts(sounds);
    }
    std::vector<std::wstring> sounds; // +0x04
};

}  // namespace script::actions
