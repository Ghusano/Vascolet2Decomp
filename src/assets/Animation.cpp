#include "assets/Animation.h"

#include <algorithm>

#include "assets/ImageLibrary.h"
#include "assets/Xml.h"
#include "engine/MathUtil.h"

// ---------------------------------------------------------------- AnimLibrary

// 0x41d3e0, frames 0x41d860
void AnimLibrary::load(const std::wstring& directory, const std::wstring& name) {
    assets::XmlDocument file;
    file.load(directory + name + L".xml");
    for (const assets::XmlNode* node : file.document.select(L"ExportedData/Animations/Animation")) {
        auto animation = std::make_unique<AnimFrames>();
        animation->name = node->attribute(L"name");
        animation->fps = assets::toUnsigned(node->attribute(L"fps"));
        animation->loopIndex = node->intAttribute(L"loopIndex");
        for (const assets::XmlNode* frameNode : node->childrenNamed(L"Frame")) {
            AnimFrame frame;
            frame.priority = frameNode->intAttribute(L"priority");
            frame.duration = frameNode->intAttribute(L"duration");
            frame.displacement = {frameNode->floatAttribute(L"xDisplacement"), frameNode->floatAttribute(L"yDisplacement")};
            for (const assets::XmlNode* flag : frameNode->childrenNamed(L"Flag"))
                frame.flags.push_back(flag->attribute(L"type"));
            for (const assets::XmlNode* spriteNode : frameNode->childrenNamed(L"Sprite")) {
                AnimSprite sprite;
                sprite.image = spriteNode->attribute(L"image");
                sprite.type = spriteNode->attribute(L"type");
                sprite.offset = {spriteNode->floatAttribute(L"xOffset"), spriteNode->floatAttribute(L"yOffset")};
                sprite.scale = {spriteNode->floatAttribute(L"xScale"), spriteNode->floatAttribute(L"yScale")};
                sprite.rotation = spriteNode->floatAttribute(L"rotation");
                frame.sprites.push_back(sprite);
            }
            animation->frames.push_back(std::move(frame));
        }
        const std::wstring key = animation->name;
        animations_[key] = std::move(animation);
    }
}

const AnimFrames* AnimLibrary::animation(const std::wstring& name) const {
    const auto found = animations_.find(name);
    return found == animations_.end() ? nullptr : found->second.get();
}

// ------------------------------------------------------------ AnimationPlayer

// 0x41c320
AnimationPlayer::AnimationPlayer() = default;

// 0x41c3b0
AnimationPlayer::~AnimationPlayer() = default;

// 0x41c430
void AnimationPlayer::update(float dt) {
    if (!animation) return;
    advance(dt);
    if (const AnimFrame* frame = currentFrame()) flags = frame->flags;
}

// 0x41c4a0
void AnimationPlayer::advance(float dt) {
    previousFrameIndex = frameIndex;
    previousFlags = flags;
    while (playing && dt != 0.0f) {
        const float time = frameTime + dt;
        frameTime = time;
        if (dt > 0.0f) {
            if (frameDuration > time) return;
            ++frameIndex;
            if (frameIndex == frameCount) {
                if (animation->loopIndex == -1) {
                    --frameIndex;
                    frameTime = frameDuration;
                    playing = false;
                    finished = true;
                    return;
                }
                frameIndex = animation->loopIndex;
            }
            dt = time - frameDuration;
            updateFrameTime();
            frameTime = 0.0f;
        } else {
            if (time >= 0.0f) return;
            --frameIndex;
            const int first = animation->loopIndex == -1 ? 0 : animation->loopIndex;
            if (frameIndex < first) {
                if (animation->loopIndex == -1) {
                    frameTime = 0.0f;
                    ++frameIndex;
                    playing = false;
                    finished = true;
                    return;
                }
                frameIndex = frameCount - 1;
            }
            updateFrameTime();
            frameTime = frameDuration;
            dt = time;
        }
    }
}

// 0x41c6a0
void AnimationPlayer::setAnimation(const AnimFrames* newAnimation) {
    animation = newAnimation;
    frameTime = 0.0f;
    finished = false;
    frameIndex = 0;
    playing = true;
    previousFrameIndex = -1;
    frameCount = animation ? static_cast<int>(animation->frames.size()) : 0;
    updateFrameTime();
    // The flag lists keep the old animation's flags until the next update.  original quirk
}

// 0x41c6f0
void AnimationPlayer::changeAnimation(const AnimFrames* newAnimation) {
    if (animation && newAnimation && frameCount == static_cast<int>(newAnimation->frames.size()) &&
        animation->loopIndex == newAnimation->loopIndex) {
        animation = newAnimation;
        return;
    }
    setAnimation(newAnimation);
}

// 0x41c650
void AnimationPlayer::updateFrameTime() {
    if (const AnimFrame* frame = currentFrame())
        frameDuration = static_cast<float>(frame->duration) / static_cast<float>(animation->fps);
}

const AnimFrame* AnimationPlayer::currentFrame() const {
    if (!animation || frameIndex < 0 || frameIndex >= static_cast<int>(animation->frames.size())) return nullptr;
    return &animation->frames[frameIndex];
}

// 0x41c770
bool AnimationPlayer::isFlagEnabled(const std::wstring& flag) const {
    return std::find(flags.begin(), flags.end(), flag) != flags.end();
}

// 0x41c7e0
bool AnimationPlayer::isFlagFirstEnabled(const std::wstring& flag) const {
    return isFlagEnabled(flag) && std::find(previousFlags.begin(), previousFlags.end(), flag) == previousFlags.end();
}

// ----------------------------------------------------------------- SpriteAnim

// 0x41e5f0
SpriteAnim::SpriteAnim() { addChild(&container_); }

// 0x41e6b0
SpriteAnim::~SpriteAnim() = default;

// 0x41eb20
void SpriteAnim::setPlayer(const AnimationPlayer* newPlayer) {
    player = nullptr;
    if (!newPlayer || !newPlayer->animation) return;
    player = newPlayer;
    size_t most = 0;
    for (const AnimFrame& frame : player->animation->frames) most = std::max(most, frame.sprites.size());
    setSpriteCount(most);
}

// 0x41ebd0
void SpriteAnim::setLibrary(const std::wstring& type, const ImageLibrary* library) { libraries_[type] = library; }

// 0x41ec60
void SpriteAnim::setSpriteCount(size_t count) {
    while (sprites_.size() < count) {
        sprites_.push_back(std::make_unique<bat::Sprite>());
        container_.addChild(sprites_.back().get());
    }
    while (sprites_.size() > count) sprites_.pop_back();
}

// 0x41e850
void SpriteAnim::draw(const bat::Transform&, const bat::Transform&, float) {
    const AnimFrame* frame = player ? player->currentFrame() : nullptr;
    container_.visible = frame != nullptr;
    if (!frame) return;
    auto next = sprites_.begin();
    for (const AnimSprite& part : frame->sprites) {
        if (next == sprites_.end()) break;
        const auto library = libraries_.find(part.type);
        const bat::Image* image =
            library != libraries_.end() && library->second ? library->second->image(part.image) : nullptr;
        if (!image) continue;       // a missing picture does not use up a sprite
        bat::Sprite& sprite = **next++;
        sprite.image = *image;
        sprite.x = part.offset.x;
        sprite.y = part.offset.y;
        sprite.scaleX = part.scale.x;
        sprite.scaleY = part.scale.y;
        sprite.rotation = bat::math::wrapAngle(part.rotation);
        sprite.blendMode = blendMode;
        sprite.color = color;
        sprite.visible = true;
    }
    for (; next != sprites_.end(); ++next) (*next)->visible = false;
}
