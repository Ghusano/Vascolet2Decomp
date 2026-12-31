// Every condition the behaviour data uses. Section names are the original namespaces.
#pragma once
#include "script/Script.h"
#include "script/Interaction.h"

namespace script::conditions {

// --- Generic ---

// The current state is called this (the name in the character's own dictionary).
struct IsStateNameEquals : Condition {
    explicit IsStateNameEquals(std::wstring state) : state(std::move(state)) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42a230
    void describe(Describer& out) const override {
        out.begin("conditions::Generic::IsStateNameEquals");
        out.text(state);
    }
    std::wstring state;               // +0x04
};

// The current state allows changing to this one.
struct IsStatePermitted : Condition {
    explicit IsStatePermitted(std::wstring state) : state(std::move(state)) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42a2e0
    void describe(Describer& out) const override {
        out.begin("conditions::Generic::IsStatePermitted");
        out.text(state);
    }
    std::wstring state;               // +0x04
};

// --- General ---

struct Always : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42a330
    void describe(Describer& out) const override { out.begin("conditions::General::Always"); }
};

// A flag set with SetFlag is on.
struct IsFlagEnabled : Condition {
    explicit IsFlagEnabled(std::wstring flag) : flag(std::move(flag)) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42a3b0
    void describe(Describer& out) const override {
        out.begin("conditions::General::IsFlagEnabled");
        out.text(flag);
    }
    std::wstring flag;                // +0x04
};

struct IsFlagDisabled : Condition {
    explicit IsFlagDisabled(std::wstring flag) : flag(std::move(flag)) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42a440
    void describe(Describer& out) const override {
        out.begin("conditions::General::IsFlagDisabled");
        out.text(flag);
    }
    std::wstring flag;                // +0x04
};

// More than this many characters in the stage answer to the alias.
struct InstanceCountLargerThan : Condition {
    InstanceCountLargerThan(std::wstring alias, int count) : alias(std::move(alias)), count(count) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42a4d0
    void describe(Describer& out) const override {
        out.begin("conditions::General::InstanceCountLargerThan");
        out.text(alias);
        out.integer(count);
    }
    std::wstring alias;               // +0x04
    int count;                        // +0x20
};

struct IsLifeLargerThan : Condition {
    explicit IsLifeLargerThan(int life) : life(life) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42a540
    void describe(Describer& out) const override {
        out.begin("conditions::General::IsLifeLargerThan");
        out.integer(life);
    }
    int life;                         // +0x04
};

// The level (or whoever threw the character) gave it this command.
struct HasStartingCommand : Condition {
    explicit HasStartingCommand(std::wstring command) : command(std::move(command)) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42a5d0
    void describe(Describer& out) const override {
        out.begin("conditions::General::HasStartingCommand");
        out.text(command);
    }
    std::wstring command;             // +0x04
};

// The timer exists and has run out.
struct IsTimerEnd : Condition {
    IsTimerEnd(std::wstring timer, bool warnIfMissing) : timer(std::move(timer)), warnIfMissing(warnIfMissing) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42a660
    void describe(Describer& out) const override {
        out.begin("conditions::General::IsTimerEnd");
        out.text(timer);
        out.flag(warnIfMissing);
    }
    std::wstring timer;               // +0x04
    bool warnIfMissing;               // +0x20
};

struct IsTimerRunning : Condition {
    IsTimerRunning(std::wstring timer, bool warnIfMissing)
        : timer(std::move(timer)), warnIfMissing(warnIfMissing) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42a6f0
    void describe(Describer& out) const override {
        out.begin("conditions::General::IsTimerRunning");
        out.text(timer);
        out.flag(warnIfMissing);
    }
    std::wstring timer;               // +0x04
    bool warnIfMissing;               // +0x20
};

// --- Stage ---

struct IsInActiveArea : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42a710
    void describe(Describer& out) const override { out.begin("conditions::Stage::IsInActiveArea"); }
};

// At least partly on screen.
struct IsInsideCameraBounds : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42a730
    void describe(Describer& out) const override { out.begin("conditions::Stage::IsInsideCameraBounds"); }
};

struct IsTotallyInsideCameraBounds : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42a750
    void describe(Describer& out) const override { out.begin("conditions::Stage::IsTotallyInsideCameraBounds"); }
};

struct IsAutoCameraMode : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42a770
    void describe(Describer& out) const override { out.begin("conditions::Stage::IsAutoCameraMode"); }
};

// --- State ---

struct IsStateTimeLargerThan : Condition {
    explicit IsStateTimeLargerThan(float seconds) : seconds(seconds) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42a790
    void describe(Describer& out) const override {
        out.begin("conditions::State::IsStateTimeLargerThan");
        out.number(seconds);
    }
    float seconds;                    // +0x04
};

// --- Physic ---

// Standing on the floor, touching it in a bounce, or riding a platform.
struct IsSnapToFloor : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42a7c0
    void describe(Describer& out) const override { out.begin("conditions::Physic::IsSnapToFloor"); }
};

// Stands on something that can be dropped through.
struct CanDescend : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42a7f0
    void describe(Describer& out) const override { out.begin("conditions::Physic::CanDescend"); }
};

// Hit a wall in this step.
struct IsBounceAgainstWall : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42a820
    void describe(Describer& out) const override { out.begin("conditions::Physic::IsBounceAgainstWall"); }
};

struct IsBounceAgainstFloor : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42a840
    void describe(Describer& out) const override { out.begin("conditions::Physic::IsBounceAgainstFloor"); }
};

// Compared in the facing direction.
struct IsVelXLargerThan : Condition {
    explicit IsVelXLargerThan(float speed) : speed(speed) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42a860
    void describe(Describer& out) const override {
        out.begin("conditions::Physic::IsVelXLargerThan");
        out.number(speed);
    }
    float speed;                      // +0x04
};

// Positive is downwards.
struct IsVelYLargerThan : Condition {
    explicit IsVelYLargerThan(float speed) : speed(speed) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42a8a0
    void describe(Describer& out) const override {
        out.begin("conditions::Physic::IsVelYLargerThan");
        out.number(speed);
    }
    float speed;                      // +0x04
};

// This character is higher than the other.
struct IsUpToObject : Condition {
    explicit IsUpToObject(std::wstring alias) : alias(std::move(alias)) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42a940
    void describe(Describer& out) const override {
        out.begin("conditions::Physic::IsUpToObject");
        out.text(alias);
    }
    std::wstring alias;               // +0x04
};

struct IsDownToObject : Condition {
    explicit IsDownToObject(std::wstring alias) : alias(std::move(alias)) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42a9d0
    void describe(Describer& out) const override {
        out.begin("conditions::Physic::IsDownToObject");
        out.text(alias);
    }
    std::wstring alias;               // +0x04
};

// Distance measured along x, along y, or straight if both.
struct IsNearToObject : Condition {
    IsNearToObject(float distance, std::wstring alias, bool useX, bool useY)
        : distance(distance), alias(std::move(alias)), useX(useX), useY(useY) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42aa70
    void describe(Describer& out) const override {
        out.begin("conditions::Physic::IsNearToObject");
        out.number(distance);
        out.text(alias);
        out.flags(useX, useY);
    }
    float distance;                   // +0x04
    std::wstring alias;               // +0x08
    bool useX;                        // +0x24
    bool useY;                        // +0x25
};

struct IsIntersectsWithObject : Condition {
    explicit IsIntersectsWithObject(std::wstring alias) : alias(std::move(alias)) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42ab80
    void describe(Describer& out) const override {
        out.begin("conditions::Physic::IsIntersectsWithObject");
        out.text(alias);
    }
    std::wstring alias;               // +0x04
};

struct IsInSolidTile : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42abc0
    void describe(Describer& out) const override { out.begin("conditions::Physic::IsInSolidTile"); }
};

struct IsInFrontOfACliff : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42abe0
    void describe(Describer& out) const override { out.begin("conditions::Physic::IsInFrontOfACliff"); }
};

// --- Input ---

// Pressed in this step.
struct IsPressed : Condition {
    explicit IsPressed(std::wstring button) : button(std::move(button)) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42ac80
    void describe(Describer& out) const override { out.begin("conditions::Input::IsPressed"); out.text(button); }
    std::wstring button;              // +0x04
};

// Held.
struct IsDown : Condition {
    explicit IsDown(std::wstring button) : button(std::move(button)) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42ad10
    void describe(Describer& out) const override { out.begin("conditions::Input::IsDown"); out.text(button); }
    std::wstring button;              // +0x04
};

struct IsDownDir : Condition {
    explicit IsDownDir(Direction direction) : direction(direction) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42ad30
    void describe(Describer& out) const override {
        out.begin("conditions::Input::IsDownDir");
        out.integer(static_cast<int>(direction));
    }
    Direction direction;              // +0x04
};

struct IsPressedDir : Condition {
    explicit IsPressedDir(Direction direction) : direction(direction) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42adf0
    void describe(Describer& out) const override {
        out.begin("conditions::Input::IsPressedDir");
        out.integer(static_cast<int>(direction));
    }
    Direction direction;              // +0x04
};

// --- Animation ---

// The current animation frame carries this flag.
struct IsAnimationFlagEnabled : Condition {
    explicit IsAnimationFlagEnabled(std::wstring flag) : flag(std::move(flag)) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42b080
    void describe(Describer& out) const override {
        out.begin("conditions::Animation::IsFlagEnabled");
        out.text(flag);
    }
    std::wstring flag;                // +0x04
};

// It carries the flag and the frame before did not.
struct IsAnimationFlagFirstEnabled : Condition {
    explicit IsAnimationFlagFirstEnabled(std::wstring flag) : flag(std::move(flag)) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42b120
    void describe(Describer& out) const override {
        out.begin("conditions::Animation::IsFlagFirstEnabled");
        out.text(flag);
    }
    std::wstring flag;                // +0x04
};

struct IsAnimEnd : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42b150
    void describe(Describer& out) const override { out.begin("conditions::Animation::IsAnimEnd"); }
};

// --- Map ---

// Completely under water.
struct IsUnderWaterTiles : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42b170
    void describe(Describer& out) const override { out.begin("conditions::Map::IsUnderWaterTiles"); }
};

struct IsEnterToWaterTile : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42b190
    void describe(Describer& out) const override { out.begin("conditions::Map::IsEnterToWaterTile"); }
};

struct IsGettingOutFromWaterTile : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42b1c0
    void describe(Describer& out) const override { out.begin("conditions::Map::IsGettingOutFromWaterTile"); }
};

struct IsTouchDamageTile : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42b1f0
    void describe(Describer& out) const override { out.begin("conditions::Map::IsTouchDamageTile"); }
};

// --- Scenes ---

// The cutscene is waiting for this character to do such a step.
struct IsRequestedStep : Condition {
    explicit IsRequestedStep(int stepKind) : stepKind(stepKind) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42b210
    void describe(Describer& out) const override {
        out.begin("conditions::Scenes::IsRequestedStep");
        out.integer(stepKind);
    }
    int stepKind;                     // +0x04
};

struct IsInRequestedPosH : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42b240
    void describe(Describer& out) const override { out.begin("conditions::Scenes::IsInRequestedPosH"); }
};

// This character accepted the running cutscene step.
struct IsMyStep : Condition {
    bool evaluate(GameSubject& subject) const override;  // 0x42b260
    void describe(Describer& out) const override { out.begin("conditions::Scenes::IsMyStep"); }
};

// --- Items ---

// The character's team owns at least one.
struct HasItem : Condition {
    explicit HasItem(std::wstring item) : item(std::move(item)) {}
    bool evaluate(GameSubject& subject) const override;  // 0x42b310
    void describe(Describer& out) const override { out.begin("conditions::Items::HasItem"); out.text(item); }
    std::wstring item;                // +0x04
};

}  // namespace script::conditions
