// Animations: data (`animData/*.xml`), the player that advances frames, and the drawable that shows them.
#pragma once
#include <list>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "engine/DisplayObject.h"
#include "engine/Entity.h"
#include "engine/Sprite.h"
#include "engine/Types.h"

class ImageLibrary;

// One picture inside a frame (0x4c bytes, 0x41efb0).
struct AnimSprite {
    std::wstring image;                     // +0x00: name in the sprite sheet
    std::wstring type;                      // +0x1c: which sheet, always "Character" in the game's files
    bat::Vec2 offset;                       // +0x38
    bat::Vec2 scale;                        // +0x40
    float rotation = 0.0f;                  // +0x48: radians
};

// One frame (0x48 bytes, 0x41cbb0).
struct AnimFrame {
    int priority = 0;                       // +0x00
    int duration = 0;                       // +0x04: in animation ticks (1 / fps seconds each)
    bat::Vec2 displacement;                 // +0x08
    std::list<std::wstring> flags;          // +0x10: event names, for example "attack"
    std::list<AnimSprite> sprites;          // +0x2c
};

// One animation (0x3c bytes, 0x41ce60).
struct AnimFrames {
    unsigned fps = 0;                       // +0x00
    int loopIndex = 0;                      // +0x04: frame to go back to after the last one, -1 = stop at the end
    std::wstring name;                      // +0x08
    std::vector<AnimFrame> frames;          // +0x24
};

// All animations of one character type (vtable 0x56aecc).
class AnimLibrary {
public:
    AnimLibrary() = default;
    AnimLibrary(const std::wstring& directory, const std::wstring& name) { load(directory, name); }
    void load(const std::wstring& directory, const std::wstring& name);          // 0x41d3e0
    const AnimFrames* animation(const std::wstring& name) const;                 // nullptr if unknown
    const std::map<std::wstring, std::unique_ptr<AnimFrames>>& animations() const { return animations_; }

private:
    std::map<std::wstring, std::unique_ptr<AnimFrames>> animations_;             // +0x04
};

// Advances one animation. Embedded in GameSubject at +0x238 (0x1c0 bytes, vtable 0x56ae7c).
class AnimationPlayer : public bat::Entity {
public:
    AnimationPlayer();                                          // 0x41c320
    ~AnimationPlayer() override;                                // 0x41c3b0
    void update(float dt) override;                             // 0x41c430

    void setAnimation(const AnimFrames* animation);             // 0x41c6a0: always starts from the first frame
    // Keeps the current frame when both animations have the same length and loop point.
    void changeAnimation(const AnimFrames* animation);          // 0x41c6f0
    void updateFrameTime();                                     // 0x41c650

    const AnimFrame* currentFrame() const;                      // nullptr if there is no animation
    bool isFlagEnabled(const std::wstring& flag) const;         // 0x41c770: the current frame has the flag
    bool isFlagFirstEnabled(const std::wstring& flag) const;    // 0x41c7e0: ... and the frame before did not

    const AnimFrames* animation = nullptr;                      // +0x16c
    int frameCount = 0;                                         // +0x170
    int frameIndex = 0;                                         // +0x174
    int previousFrameIndex = -1;                                // +0x178: index before the last update
    std::list<std::wstring> previousFlags;                      // +0x17c
    std::list<std::wstring> flags;                              // +0x198
    bool playing = false;                                       // +0x1b4
    bool finished = false;                                      // +0x1b5: the last frame of a non-looping one ended
    float frameTime = 0.0f;                                     // +0x1b8: seconds spent in this frame
    float frameDuration = 0.0f;                                 // +0x1bc: seconds this frame lasts

private:
    void advance(float dt);                                     // 0x41c4a0
};

// Shows the current frame of a player (0x16c bytes, vtable 0x56afa4).
class SpriteAnim : public bat::DisplayObject {
public:
    SpriteAnim();                                               // 0x41e5f0
    ~SpriteAnim() override;                                     // 0x41e6b0
    // 0x41e850, slot 1: copies the current frame into the sprites; they are drawn right after it.
    void draw(const bat::Transform& world, const bat::Transform& inverse, float alpha) override;

    void setPlayer(const AnimationPlayer* player);              // 0x41eb20: also makes room for its largest frame
    void setLibrary(const std::wstring& type, const ImageLibrary* library);      // 0x41ebd0
    void setSpriteCount(size_t count);                          // 0x41ec60

    const AnimationPlayer* player = nullptr;                    // +0x94

private:
    bat::DisplayObject container_;                              // +0x9c: parent of the sprites
    std::list<std::unique_ptr<bat::Sprite>> sprites_;           // +0x130
    std::map<std::wstring, const ImageLibrary*> libraries_;     // +0x14c
};
