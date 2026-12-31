// CutScene: scripted scenes made of steps that the characters accept and carry out.
// Leftover: the released game never creates a CutScene. Its "cutscene" levels are ordinary maps whose
// characters are driven by their own scripts.
#pragma once
#include <list>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "engine/Types.h"

class GameSubject;

// What the cutscene player needs from the stage (vtable 0x5776a8).
class CutSceneConsumer {
public:
    virtual ~CutSceneConsumer() = default;
    virtual GameSubject* findActor(const std::wstring& label) = 0;                          // slot 0
    virtual bool isActorInZone(const std::wstring& label, const std::wstring& zone) = 0;    // slot 1
    virtual bool unknownQuery2() { return false; }                                          // slot 2, 0x41a590
    virtual bool unknownQuery3() { return false; }                                          // slot 3, 0x4c46d0
    virtual void unknownNotice4() {}                                                        // slot 4, 0x490160
    virtual void requestActorState(const std::wstring& label, const std::wstring& state) = 0;  // slot 5
};

struct CutSceneCondition {
    virtual ~CutSceneCondition() = default;
    virtual bool evaluate(CutSceneConsumer& stage) = 0;
};
struct CutSceneAction {
    virtual ~CutSceneAction() = default;
    virtual void perform(CutSceneConsumer& stage) = 0;
};

enum class CutSceneStepKind { WalkToOther = 0, FacingToOther = 1, Act = 2, Wait = 3, FreeWalk = 5 };

struct CutSceneStep {
    CutSceneStep(CutSceneStepKind kind, std::wstring actor) : kind(kind), actor(std::move(actor)) {}
    virtual ~CutSceneStep() = default;
    CutSceneStepKind kind;              // +0x04
    std::wstring actor;                 // +0x08: label of the character that carries it out
};
struct StepWalkToOther : CutSceneStep {
    StepWalkToOther(std::wstring actor, std::wstring other, int distance, bool faceForward, float speed)
        : CutSceneStep(CutSceneStepKind::WalkToOther, std::move(actor)), other(std::move(other)),
          distance(distance), faceForward(faceForward), speed(speed) {}
    std::wstring other;                 // +0x24
    int distance;                       // +0x40: where to stop, measured from the other character
    bool faceForward;                   // +0x44: false walks backwards
    float speed;                        // +0x48
};
struct StepFacingToOther : CutSceneStep {
    StepFacingToOther(std::wstring actor, std::wstring other, bool towards)
        : CutSceneStep(CutSceneStepKind::FacingToOther, std::move(actor)), other(std::move(other)), towards(towards) {}
    std::wstring other;                 // +0x24
    bool towards;                       // +0x40
};
struct StepAct : CutSceneStep {
    StepAct(std::wstring actor, std::wstring state)
        : CutSceneStep(CutSceneStepKind::Act, std::move(actor)), state(std::move(state)) {}
    std::wstring state;                 // +0x24
};
struct StepWait : CutSceneStep {
    explicit StepWait(float seconds) : CutSceneStep(CutSceneStepKind::Wait, L""), seconds(seconds) {}
    float seconds;                      // +0x24
};
struct StepFreeWalk : CutSceneStep {
    StepFreeWalk(std::wstring actor, float speed, bool faceForward)
        : CutSceneStep(CutSceneStepKind::FreeWalk, std::move(actor)), speed(speed), faceForward(faceForward) {}
    float speed;                        // +0x40: the sign gives the direction
    bool faceForward;                   // +0x44
};

struct CutScene {
    std::wstring name;                                              // +0x00
    bool repeatable = false;                                        // +0x2c
    std::vector<std::unique_ptr<CutSceneStep>> steps;               // +0x30
    std::list<std::unique_ptr<CutSceneCondition>> startConditions;  // +0x48: any one of them starts it
    std::list<std::unique_ptr<CutSceneAction>> startActions;        // +0x64
    std::list<std::unique_ptr<CutSceneAction>> endActions;          // +0x80
    std::list<std::wstring> disabledScenes;                         // +0x9c: may not start any more after this one
};

struct CutSceneZone { std::wstring name; bat::Rect area; };         // area at +0x1c

// Runs the scenes of one stage (Stage+0x178).
class CutScenePlayer {
public:
    explicit CutScenePlayer(CutSceneConsumer& stage) : stage(stage) {}
    void update(float dt);                                      // 0x4a3b20
    bool isStepRequested(CutSceneStepKind kind, const GameSubject& subject) const;  // 0x4a46d0
    bool isStepOf(const GameSubject& subject) const;            // inlined in 0x42b260
    void acceptStep(GameSubject& subject);                      // 0x4901b0
    void notifyStepEnd(const GameSubject& subject);             // inlined in 0x42c930
    const CutSceneZone* findZone(const std::wstring& name) const;   // 0x4a4800

    std::list<CutScene*> scenes;            // +0x04
    CutScene* current = nullptr;            // +0x20
    size_t stepIndex = 0;                   // +0x24
    GameSubject* stepActor = nullptr;       // +0x28: who accepted the step
    bool stepWaiting = false;               // +0x2c: nobody has accepted the step yet
    bool stepFinished = false;              // +0x2d
    bool timed = false;                     // +0x2e
    int walkDirection = 0;                  // +0x30
    float timeLeft = 0.0f;                  // +0x34
    bat::Vec2 targetPosition;               // +0x38
    std::wstring actState;                  // +0x40
    int facing = 0;                         // +0x5c
    float walkSpeed = 0.0f;                 // +0x60
    std::list<CutSceneZone> zones;          // original quirk: same list as the scenes; kept apart here

private:
    bool tryStart();                                    // 0x4a3c10
    void beginStep();                                   // 0x4a4070
    void disableScene(const std::wstring& name);        // 0x4a4620
    bool isCurrentActor(const GameSubject& subject) const;  // 0x4a4790

    CutSceneConsumer& stage;                // +0x00
};

// All scenes by name (vtable 0x577f8c). Always empty in the released game.
class CutSceneManager {
public:
    CutSceneManager() { current = this; }                       // 0x4a3700
    ~CutSceneManager() { current = nullptr; }                   // 0x4a37c0
    static bool exists() { return current != nullptr; }
    static CutSceneManager& instance() { return *current; }
    std::map<std::wstring, std::unique_ptr<CutScene>> scenes;   // +0x08

private:
    static inline CutSceneManager* current = nullptr;           // 0x5abf80
};
