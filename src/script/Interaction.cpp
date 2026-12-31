#include "script/Interaction.h"
#include "engine/MathUtil.h"
#include "script/GameSubject.h"

int Interaction::nextId = 0;

// 0x488ef0
Interaction::Interaction(GameSubject* owner) : id(nextId++), owner(owner) {}

// 0x489010
void Interaction::reset() {
    id = nextId++;
    priority = 0;
    communication = InteractionCommunication::Everyone;
    direction = InteractionDirection::Any;
    type.clear();
    team = 0;
    overlapCounts = false;
    vulnerable = true;
    winActions.clear();
    loseActions.clear();
    drawActions.clear();
    otherActions.clear();
}

// 0x489240
void Interaction::updateBounds() {
    previousBounds = bounds;
    const float halfWidth = static_cast<float>(owner->physics.halfWidth);
    const float height = static_cast<float>(owner->physics.height);
    const bat::Vec2 feet = owner->position();
    bounds = {feet.x - halfWidth, feet.y - height, halfWidth + halfWidth, height};
}

// 0x489750
void Interaction::setActions(ActionTable& table, const std::wstring& type, const script::ActionList& actions) {
    table[type] = actions;
}

// 0x488d40: where was the other one before this step, seen from here?
bool Interaction::comesFromRightSide(const Interaction& other) const {
    const bat::Rect& mine = previousBounds;
    const bat::Rect& its = other.previousBounds;
    const bool below = mine.y + mine.h <= its.y;
    const bool above = its.y + its.h <= mine.y;
    const bool left = its.x + its.w <= mine.x;
    const bool right = mine.x + mine.w <= its.x;
    switch (direction) {
        case InteractionDirection::Below: return below;
        case InteractionDirection::Above: return above;
        case InteractionDirection::Sides:
        case InteractionDirection::SidesToo: return left || right;
        case InteractionDirection::Any: return below || above || left || right;
    }
    return false;
}

bool Interaction::interactsWith(const Interaction& other) const {
    if (communication == InteractionCommunication::SameTeam && team != other.team) return false;
    if (communication == InteractionCommunication::OtherTeams && team == other.team) return false;
    const bat::Rect &a = bounds, &b = other.bounds;
    const bool overlapping = b.x < a.x + a.w && a.x < b.x + b.w && b.y < a.y + a.h && a.y < b.y + b.h;
    if (!overlapping) return false;
    if (!overlapCounts && !other.overlapCounts && bat::math::overlaps(previousBounds, other.previousBounds)) return false;
    return comesFromRightSide(other);
}

// 0x4889e0
void Interaction::resolveAll(const std::list<Interaction*>& all) {
    for (auto i = all.begin(); i != all.end(); ++i) {
        Interaction& first = **i;
        if (first.enabled) {
            for (auto j = std::next(i); j != all.end(); ++j) {
                Interaction& second = **j;
                if (!second.enabled) continue;
                const bool firstHits = first.interactsWith(second);
                const bool secondHits = second.interactsWith(first);
                if (firstHits || secondHits) resolve(first, second, firstHits, secondHits);
            }
        }
        first.overlapCounts = false;
    }
}

// 0x488e70
void Interaction::resolve(Interaction& first, Interaction& second, bool firstHits, bool secondHits) {
    first.lastOther = second.id;
    second.lastOther = first.id;

    auto win = [](Interaction& winner, Interaction& loser) {
        winner.perform(winner.winActions, winner.type);                         // 0x489340
        if (loser.vulnerable) loser.perform(loser.loseActions, winner.type);    // 0x4893d0
    };
    if (!firstHits) {
        win(second, first);
    } else if (!secondHits || first.priority > second.priority) {
        win(first, second);
    } else if (second.priority > first.priority) {
        win(second, first);
    } else {
        first.perform(first.drawActions, first.type);                           // 0x489470
        second.perform(second.drawActions, second.type);
    }
    first.perform(first.otherActions, second.type);                             // 0x489500
    second.perform(second.otherActions, first.type);
}

// 0x489590
void Interaction::perform(const ActionTable& table, const std::wstring& key) {
    auto found = table.find(key);
    if (found != table.end()) script::performAll(found->second, *owner);
}
