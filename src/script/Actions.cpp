#include "script/Actions.h"
#include "assets/AudioLibrary.h"
#include "engine/Random.h"
#include "game/Stage.h"
#include "script/GameSubject.h"
#include "ui/Game.h"

namespace script::actions {

// ---------------------------------------------------------------- General

void SetFlag::perform(GameSubject& s) const { s.states.setFlag(flag, on); }

void Die::perform(GameSubject& s) const {
    if (s.removalRequested) return;
    s.stage->remove(s);
    s.removalRequested = true;
}

void RequestStateWithActions::perform(GameSubject& s) const { s.requestStateWithActions(state, actions); }
void SetSpeedScale::perform(GameSubject& s) const { s.speedScale = scale; }
void SetTimer::perform(GameSubject& s) const { s.timers[timer] = seconds; }
void RemTimer::perform(GameSubject& s) const { s.timers.erase(timer); }
void AddAlias::perform(GameSubject& s) const { s.addAlias(alias); }

void RemAlias::perform(GameSubject& s) const {
    s.labels.remove_if([this](const std::wstring& label) { return label == alias; });
}

void SetDepthRelative::perform(GameSubject& s) const { s.def.depth += change; }

// ---------------------------------------------------------------- Physic

void Jump::perform(GameSubject& s) const { s.jump(speed); }
void SetVelX::perform(GameSubject& s) const { s.physics.x.velocity = static_cast<float>(s.facing) * speed; }
void SetVelY::perform(GameSubject& s) const { s.physics.y.velocity = speed; }

void SetVel::perform(GameSubject& s) const {
    s.physics.x.velocity = static_cast<float>(s.facing) * x;
    s.physics.y.velocity = y;
}

void AddForce::perform(GameSubject& s) const {
    s.physics.x.force += static_cast<float>(s.facing) * x;
    s.physics.y.force += y;
}

void TryForcePosToCamera::perform(GameSubject& s) const { if (s.stage) s.stage->keepInsideCamera(s); }
void Descend::perform(GameSubject& s) const { s.descend(speed); }

void SetMaxSpeedX::perform(GameSubject& s) const {
    s.physics.x.maxSpeed = speed;
    s.physics.x.setVelocity(s.physics.x.velocity);
}

void TurnFacing::perform(GameSubject& s) const { s.facing = direction == 0 ? -s.facing : direction; }

void SetFacingToVel::perform(GameSubject& s) const {
    const float velocity = s.physics.x.velocity;
    if (velocity > 0.0f) s.facing = 1;
    else if (velocity < 0.0f) s.facing = -1;
}

void SetGravity::perform(GameSubject& s) const { s.physics.y.acceleration = gravity; }
void SetFriction::perform(GameSubject& s) const { s.physics.x.friction = friction; }

void SeekObject::perform(GameSubject& s) const {
    if (s.stage) s.stage->steerTowards(s, alias, x, y, asForce, offsetX, offsetY);
}

void FaceToObject::perform(GameSubject& s) const { if (s.stage) s.stage->turnTowards(s, alias, towards); }
void SetSpecificFacing::perform(GameSubject& s) const { s.facing = right ? 1 : -1; }

// ---------------------------------------------------------------- Item

void SetConsumeItemsMode::perform(GameSubject& s) const { s.consumeItemsMode = mode; }

void ConsumeAnItem::perform(GameSubject& s) const {
    Game::instance().conditions.consumeItem(item, count, s.interaction->team, s.def.name);
}

void SetInstantActionsForItem::perform(GameSubject& s) const {
    s.setInstantActionsForItem(item, actions, count, consume);
}

// ---------------------------------------------------------------- Animation

void SetAnim::perform(GameSubject& s) const { s.setAnimation(animation); }
void ChangeAnim::perform(GameSubject& s) const { s.changeAnimation(animation); }

void SetGlobalAnimFrameOffsetByPos::perform(GameSubject& s) const {
    s.setGlobalAnimationOffsetByPosition(scale, cellSize, useX, useY);
}

// ---------------------------------------------------------------- Playability

void SetInteractionPriority::perform(GameSubject& s) const { if (s.interacts) s.interaction->priority = priority; }
void SetInteractionCommunication::perform(GameSubject& s) const { if (s.interacts) s.interaction->communication = with; }
void SetInteractionType::perform(GameSubject& s) const { if (s.interacts) s.interaction->type = type; }
void SetInteractionDirection::perform(GameSubject& s) const { if (s.interacts) s.interaction->direction = direction; }

void SetActionsForInteraction::perform(GameSubject& s) const {
    if (s.interacts) Interaction::setActions(s.interaction->otherActions, type, actions);
}
void SetActionsForWinInteraction::perform(GameSubject& s) const {
    if (s.interacts) Interaction::setActions(s.interaction->winActions, type, actions);
}
void SetActionsForLoseInteraction::perform(GameSubject& s) const {
    if (s.interacts) Interaction::setActions(s.interaction->loseActions, type, actions);
}
void SetActionsForDrawInteraction::perform(GameSubject& s) const {
    if (s.interacts) Interaction::setActions(s.interaction->drawActions, type, actions);
}

void ApplyDamage::perform(GameSubject& s) const { s.applyDamage(damage); }
void AddLife::perform(GameSubject& s) const { s.addLife(life); }

void ThrowCharacter::perform(GameSubject& s) const {
    s.stage->spawnCharacter(s, character, alias, state, x, y, facing, team);
}
void ThrowAsEffect::perform(GameSubject& s) const { s.stage->spawnEffect(s, character, state, x, y, facing); }
void ThrowAsItem::perform(GameSubject& s) const { s.stage->spawnItem(s, character, state, x, y, facing); }

void SetInvTime::perform(GameSubject& s) const { s.giveInvincibility(seconds); }
void SetActionsForTakenAsItem::perform(GameSubject& s) const { s.takenActions = &actions; }
void AddExtraLife::perform(GameSubject& s) const { s.addExtraLife(); }

// ---------------------------------------------------------------- Stage

void Lose::perform(GameSubject& s) const { s.stage->lose(); }
void SaveCheckPoint::perform(GameSubject& s) const { s.saveCheckPoint(); }
void BlockCurrentTiles::perform(GameSubject& s) const { s.physics.blockTiles(); }
void UnblockCurrentTiles::perform(GameSubject& s) const { s.physics.unblockTiles(); }
void ShakeScreen::perform(GameSubject& s) const { s.shakeScreen(seconds, strength); }

void ShowBossBar::perform(GameSubject& s) const {
    s.stage->showBossBar(picture, static_cast<float>(s.life) / static_cast<float>(s.def.maxEnergy));
}

// ---------------------------------------------------------------- Scene

void AcceptStep::perform(GameSubject& s) const { if (s.stage && s.stage->cutScene) s.stage->cutScene->acceptStep(s); }
void NotifyEndStep::perform(GameSubject& s) const { if (s.stage && s.stage->cutScene) s.stage->cutScene->notifyStepEnd(s); }
void MoveToRequestedPos::perform(GameSubject& s) const { s.moveToRequested(moveX, moveY, defaultSpeed); }

// ---------------------------------------------------------------- Other, Effects

void TraceCurrentStateName::perform(GameSubject&) const {}
void RequestState::perform(GameSubject& s) const { s.requestState(state); }
void SetVisible::perform(GameSubject& s) const { s.visible = visible; }

void Shake::perform(GameSubject& s) const {
    s.shakeTime = seconds;
    s.shakeStrength = strength;
}

void Blink::perform(GameSubject& s) const {
    s.blinkTime = seconds;
    s.blinkPeriod = period;
    s.stateTint = static_cast<unsigned>(color);
    s.stateBlend = bat::BlendMode::Silhouette;
}

void ShowQuickInfo::perform(GameSubject& s) const { s.showQuickInfo(message, seconds, portrait, onRight, panel); }
void ShowQuickInfoFromString::perform(GameSubject& s) const { s.showQuickInfoFromString(key); }

// ---------------------------------------------------------------- Sound

void PlaySound::perform(GameSubject&) const { AudioLibrary::instance().playSound(sound); }

void ChangeMusic::perform(GameSubject& s) const {
    if (s.stage->state != Stage::State::Playing) return;
    AudioLibrary& audio = AudioLibrary::instance();
    audio.stopMusic();
    audio.setMusic(music);
    audio.playMusic(true);
}

void PlayRandomSound::perform(GameSubject&) const {
    const int pick = bat::Random::next() % static_cast<int>(sounds.size());
    AudioLibrary::instance().playSound(sounds[static_cast<size_t>(pick)]);
}

}  // namespace script::actions
