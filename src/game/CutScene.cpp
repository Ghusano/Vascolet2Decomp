#include "game/CutScene.h"
#include "engine/Log.h"
#include "engine/MathUtil.h"
#include "script/GameSubject.h"

// 0x4a3b20
void CutScenePlayer::update(float dt) {
    if (stepFinished) {
        stepFinished = false;
        if (stepIndex + 1 < current->steps.size()) {        // 0x4a4730
            ++stepIndex;
            stepWaiting = true;
            beginStep();
        } else {                                            // 0x4a3f50
            for (const auto& action : current->endActions) action->perform(stage);
            current = nullptr;
        }
    }
    if (!current) {
        if (!tryStart()) return;
        CutScene* const started = current;
        if (!started->repeatable) disableScene(started->name);
        for (const std::wstring& name : started->disabledScenes) disableScene(name);     // 0x4a4590
    } else if (timed) {
        timeLeft -= dt;
        if (timeLeft <= 0.0f) {
            timeLeft = 0.0f;
            timed = false;
            stepFinished = true;
            stepActor = nullptr;
        }
    }
}

// 0x4a3c10
bool CutScenePlayer::tryStart() {
    for (CutScene* scene : scenes)
        for (const auto& condition : scene->startConditions) {
            if (!condition->evaluate(stage)) continue;
            current = scene;
            for (const auto& action : scene->startActions) action->perform(stage);       // 0x4a3e30
            stepWaiting = true;
            stepIndex = 0;
            beginStep();
            return true;
        }
    return false;
}

// 0x4a4070
void CutScenePlayer::beginStep() {
    const CutSceneStep& base = *current->steps[stepIndex];
    switch (base.kind) {
        case CutSceneStepKind::WalkToOther: {
            const auto& step = static_cast<const StepWalkToOther&>(base);
            GameSubject* const actor = stage.findActor(step.actor);
            GameSubject* const other = stage.findActor(step.other);
            if (!other) bat::logWarning(L"[CutScene] NewPosition, Missing Other: " + step.other);
            else if (!actor) bat::logWarning(L"[CutScene] NewPosition, Missing Actor: " + step.actor);
            if (!other || !actor) return;
            targetPosition = other->position();
            targetPosition.x += static_cast<float>(step.distance);
            walkDirection = targetPosition.x <= actor->position().x ? -1 : 1;
            facing = step.faceForward ? walkDirection : -walkDirection;
            walkSpeed = step.speed;
            break;
        }
        case CutSceneStepKind::FacingToOther: {
            const auto& step = static_cast<const StepFacingToOther&>(base);
            GameSubject* const actor = stage.findActor(step.actor);
            GameSubject* const other = stage.findActor(step.other);
            if (!actor || !other) return;
            facing = other->position().x <= actor->position().x ? -1 : 1;
            if (!step.towards) facing = -facing;
            break;
        }
        case CutSceneStepKind::Act:
            actState = static_cast<const StepAct&>(base).state;
            break;
        case CutSceneStepKind::Wait:
            timeLeft = static_cast<const StepWait&>(base).seconds;
            timed = true;
            break;
        case CutSceneStepKind::FreeWalk: {
            const auto& step = static_cast<const StepFreeWalk&>(base);
            walkDirection = static_cast<int>(bat::math::sign(step.speed));
            walkSpeed = bat::math::abs(step.speed);
            facing = walkSpeed <= 0.0f ? -1 : 1;    // original quirk: always 1 unless the speed is 0
            if (!step.faceForward) facing = -facing;
            break;
        }
    }
}

// 0x4a4620
void CutScenePlayer::disableScene(const std::wstring& name) {
    const std::wstring wanted = name;       // may belong to a scene
    scenes.remove_if([&wanted](const CutScene* scene) { return scene->name == wanted; });
}

// 0x4a4790
bool CutScenePlayer::isCurrentActor(const GameSubject& subject) const {
    const std::wstring& actor = current->steps[stepIndex]->actor;
    return !actor.empty() && subject.hasAlias(actor);
}

// 0x4a46d0
bool CutScenePlayer::isStepRequested(CutSceneStepKind kind, const GameSubject& subject) const {
    return current && stepWaiting && current->steps[stepIndex]->kind == kind && isCurrentActor(subject);
}

bool CutScenePlayer::isStepOf(const GameSubject& subject) const { return current && !stepWaiting && stepActor == &subject; }

// 0x4901b0
void CutScenePlayer::acceptStep(GameSubject& subject) {
    if (!current || !isCurrentActor(subject)) return;
    stepActor = &subject;
    stepWaiting = false;
}

void CutScenePlayer::notifyStepEnd(const GameSubject& subject) {
    if (!current || stepWaiting || stepActor != &subject) return;
    stepFinished = true;
    stepActor = nullptr;
}

// 0x4a4800
const CutSceneZone* CutScenePlayer::findZone(const std::wstring& name) const {
    for (const CutSceneZone& zone : zones)
        if (zone.name == name) return &zone;
    return nullptr;
}
