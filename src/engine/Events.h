// Delayed messages between entities.
#pragma once
#include <string>

namespace bat {

class Entity;

// Nothing in the released game queues one (the only name the engine knows is "die"), but every entity supports them.
struct EntityEvent {
    virtual ~EntityEvent() {}
    virtual void onTargetRemoved() {}   // slot 1: the target left while the message was waiting

    std::string name;                   // +0x04
    float delay = 0.0f;                 // +0x20: seconds until it is delivered
    Entity* target = nullptr;           // +0x24: whose `incoming` list also holds it
    Entity* receiver = nullptr;         // +0x28: first to get it; goes up through the parents until handled
    bool broadcast = false;             // +0x30: instead goes down from the owner through all children
};

}  // namespace bat
