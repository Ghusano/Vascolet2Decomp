#include "engine/Entity.h"
#include <algorithm>

namespace bat {

// 0x4b7ba0
Entity::Entity() {}

// 0x4b7cb0
Entity::~Entity() {
    for (EntityEvent* event : events) delete event;
    delete incoming;
}

// 0x4b21a0
void Entity::onAdded(DisplayObject* parentDisplay) { parentDisplay->addChild(&display); }

// 0x4b7d60
void Entity::onRemoved() {
    removed = true;
    if (incoming) {
        for (EntityEvent* event : *incoming) {
            event->onTargetRemoved();
            event->target = nullptr;
        }
        delete incoming;
        incoming = nullptr;
    }
    cancelEvents();
    removeAllChildren();
}

// 0x4b7e20
void Entity::update(float dt) {
    for (childCursor = children.begin(); childCursor != children.end(); ++childCursor) (*childCursor)->update(dt);
}

// 0x4b8380
void Entity::lateUpdate(float dt) {
    for (childCursor = children.begin(); childCursor != children.end(); ++childCursor) (*childCursor)->lateUpdate(dt);
}

// 0x4b86a0
void Entity::reset() {
    for (childCursor = children.begin(); childCursor != children.end(); ++childCursor) (*childCursor)->reset();
}

void Entity::markForRemoval() { markedForRemoval = true; }              // 0x4b87e0
bool Entity::isMarkedForRemoval() const { return markedForRemoval; }    // 0x4b87f0

// 0x4b8800
bool Entity::onEvent(const EntityEvent& e) {
    if (e.name != "die") return false;
    markForRemoval();
    return true;
}

// 0x4b8ba0
Entity* Entity::findAt(float px, float py) {
    for (auto it = children.rbegin(); it != children.rend(); ++it)
        if (Entity* found = (*it)->findAt(px, py)) return found;
    return nullptr;
}

// 0x4b8720
void Entity::addChildTo(Entity* child, const std::string& childName, DisplayObject* parentDisplay) {
    child->parent = this;
    if (!childName.empty()) child->name = childName;
    children.push_back(child);
    if (parentDisplay) child->onAdded(parentDisplay);
}

// 0x4b8450
void Entity::removeMarked() {
    removing.clear();
    for (childCursor = children.begin(); childCursor != children.end(); ++childCursor) {
        if ((*childCursor)->isMarkedForRemoval()) removing.push_back(*childCursor);
        else (*childCursor)->removeMarked();
    }
    for (Entity* child : removing) {
        children.remove(child);
        child->onRemoved();
        delete child;
    }
    removing.clear();
}

// 0x4b8a50
void Entity::removeAllChildren() {
    for (childCursor = children.begin(); childCursor != children.end(); ++childCursor) {
        (*childCursor)->onRemoved();
        delete *childCursor;
    }
    children.clear();
}

void Entity::queueEvent(EntityEvent* event) {
    events.push_back(event);
    if (!event->target) return;
    if (!event->target->incoming) event->target->incoming = new std::list<EntityEvent*>;
    event->target->incoming->push_back(event);
}

// 0x4b7ef0
void Entity::processEvents(float dt) {
    for (childCursor = children.begin(); childCursor != children.end(); ++childCursor)
        (*childCursor)->processEvents(dt);

    processingEvents = true;
    if (!events.empty()) {
        dueEvents.clear();
        for (EntityEvent* event : events) {
            event->delay -= dt;
            if (event->delay <= 0.0f) dueEvents.push_back(event);
        }
        while (!dueEvents.empty()) {
            currentEvent = dueEvents.front();
            dueEvents.pop_front();
            if (currentEvent->broadcast) {
                deliverToTree(*currentEvent);
            } else {
                for (Entity* to = currentEvent->receiver; to && !to->onEvent(*currentEvent);) to = to->parent;
            }
            EntityEvent* finished = currentEvent;
            currentEvent = nullptr;
            dropEvent(finished);
        }
        while (!droppedEvents.empty()) {
            EntityEvent* event = droppedEvents.front();
            droppedEvents.pop_front();
            deleteEvent(event);
        }
    }
    processingEvents = false;
}

// 0x4b82f0
bool Entity::deliverToTree(const EntityEvent& e) {
    if (onEvent(e)) return true;
    for (Entity* child : children) child->deliverToTree(e);
    return false;
}

// 0x4b8830
void Entity::dropEvent(EntityEvent* event) {
    if (event != currentEvent && std::find(droppedEvents.begin(), droppedEvents.end(), event) == droppedEvents.end())
        droppedEvents.push_back(event);
}

void Entity::deleteEvent(EntityEvent* event) {
    events.remove(event);
    if (event->target && event->target->incoming) event->target->incoming->remove(event);
    delete event;
}

// 0x4b88c0
void Entity::cancelEvents() {
    if (processingEvents) {
        // Called from a message handler: processEvents still uses the lists and frees the messages afterwards.
        for (EntityEvent* event : events)
            if (std::find(dueEvents.begin(), dueEvents.end(), event) == dueEvents.end()) dropEvent(event);
        return;
    }
    while (!events.empty()) deleteEvent(events.front());
}

}  // namespace bat
