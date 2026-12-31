// Entity: node of the update tree. Every screen, character, menu and HUD is one.
#pragma once
#include <list>
#include <string>
#include "engine/DisplayObject.h"
#include "engine/Events.h"

namespace bat {

// Virtual methods are in the original's vtable order (0x5790fc). Its slots 10-18 are empty, and no class overrides or
// calls them, so they are left out; classes that add methods of their own start at slot 19.
class Entity {
public:
    Entity();                                   // 0x4b7ba0
    virtual ~Entity();                          // slot 0, 0x4b7cb0: does NOT delete children, see onRemoved
    virtual void onAdded(DisplayObject* parent);// slot 1, 0x4b21a0: puts `display` under the given node
    virtual void onRemoved();                   // slot 2, 0x4b7d60: cancels events, removes and deletes all children
    virtual void update(float dt);              // slot 3, 0x4b7e20: forwards to children
    virtual void lateUpdate(float dt);          // slot 4, 0x4b8380: forwards to children
    // Slot 5, 0x4b86a0: forwards to children. In spite of the name it runs before EVERY drawn frame: this is where
    // screens copy their state into sprites.
    virtual void reset();
    virtual void markForRemoval();              // slot 6, 0x4b87e0
    virtual bool isMarkedForRemoval() const;    // slot 7, 0x4b87f0
    virtual bool onEvent(const EntityEvent& e); // slot 8, 0x4b8800: "die" marks for removal; true = handled
    virtual Entity* findAt(float px, float py); // slot 9, 0x4b8ba0: last child first; nullptr. Not used by the game
    Entity(const Entity&) = delete;
    Entity& operator=(const Entity&) = delete;

    // 0x4b8720. Adds at the end of the list and, only if a display node is given, calls child->onAdded(node).
    template <class T> T* addChild(T* child) { addChildTo(child, std::string(), nullptr); return child; }
    template <class T> T* addChild(T* child, DisplayObject* parentDisplay) {
        addChildTo(child, std::string(), parentDisplay);
        return child;
    }
    // Same with this entity's own `display` as the node (the original's "true" argument).
    template <class T> T* addChildAndShow(T* child) { addChildTo(child, std::string(), &display); return child; }
    void addChildTo(Entity* child, const std::string& childName, DisplayObject* parentDisplay);

    // One frame, called by AppState::step (0x4b7b30) in the order update, processEvents, lateUpdate, removeMarked.
    void processEvents(float dt);               // 0x4b7ef0
    void removeMarked();                        // 0x4b8450: children that are marked get onRemoved() and are deleted

    void queueEvent(EntityEvent* event);        // takes ownership; no counterpart left in the released game

    std::list<Entity*> children;                // +0x04
    DisplayObject display;                      // +0x40: drawing node
    bool markedForRemoval = false;              // +0xd4
    bool removed = false;                       // +0xd5
    std::string name;                           // +0xd8
    Entity* parent = nullptr;                   // +0xf4
    bool unknownF8 = false;                     // +0xf8

private:
    bool deliverToTree(const EntityEvent& e);   // 0x4b82f0
    void dropEvent(EntityEvent* event);         // 0x4b8830
    void deleteEvent(EntityEvent* event);
    void cancelEvents();                        // 0x4b88c0
    void removeAllChildren();                   // 0x4b8a50

    // Position of the loop over the children. The original keeps it in the object (+0x150), so children that are
    // added during update() are still visited in the same frame.
    std::list<Entity*>::iterator childCursor;
    std::list<EntityEvent*> events;             // +0x20
    std::list<EntityEvent*>* incoming = nullptr;// +0x3c: events of others that point to this entity
    bool processingEvents = false;              // +0xd6
    std::list<Entity*> removing;                // +0xfc
    std::list<EntityEvent*> dueEvents;          // +0x118
    std::list<EntityEvent*> droppedEvents;      // +0x134
    EntityEvent* currentEvent = nullptr;        // +0x168
};

}  // namespace bat
