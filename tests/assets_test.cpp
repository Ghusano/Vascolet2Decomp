// Loads every picture, animation, font, text, sound and character entry of src/assets from the installed game and
// reports what is missing. Runs in a console: Direct3D, OpenAL and the window are replaced by the small stand-ins
// below (pictures are decoded with GDI+ to know their real size and transparent pixels).
//   assets_test [--dump FILE] [--player FILE]
#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <set>
#include <sstream>

#include "assets/Animation.h"
#include "assets/AssetSets.h"
#include "assets/AudioLibrary.h"
#include "assets/CharacterDefs.h"
#include "assets/Controller.h"
#include "assets/Fonts.h"
#include "assets/StringTable.h"
#include "assets/Xml.h"
#include "engine/App.h"
#include "engine/Audio.h"
#include "engine/FileSystem.h"
#include "engine/Log.h"
#include "engine/MathUtil.h"

// ------------------------------------------------------------------ stand-ins for the engine

namespace {
const std::wstring kGame = L"C:/Program Files (x86)/Vascolet2/";
std::set<std::wstring> warnings;
std::vector<std::wstring> audioCalls;
int filesMissing = 0, rectsOutside = 0;
std::set<int> keysDown, keysPressed;
int checks = 0, failures = 0;

std::string narrow(const std::wstring& text) {
    std::string out;
    for (wchar_t c : text) {
        if (c < 0x80) out += static_cast<char>(c);
        else { char b[8]; std::snprintf(b, sizeof b, "\\u%04x", c); out += b; }
    }
    return out;
}
void check(bool ok, const std::string& what) {
    ++checks;
    if (!ok) { ++failures; std::printf("FAIL %s\n", what.c_str()); }
}
}  // namespace

namespace bat {
bool FileSystem::readFile(const std::wstring& path, std::string& bytes) {
    std::ifstream in(narrow(kGame + path), std::ios::binary);
    if (!in) { ++filesMissing; warnings.insert(L"missing file " + path); return false; }
    std::ostringstream all;
    all << in.rdbuf();
    bytes = all.str();
    return true;
}
bool FileSystem::exists(const std::wstring& path) {
    return GetFileAttributesW((kGame + path).c_str()) != INVALID_FILE_ATTRIBUTES;
}
void logWarning(const std::wstring& message) { warnings.insert(message); }

// Textures: the decoded picture is kept only for the tile test.
Texture::Texture(const std::wstring& file) : path(file) {
    Gdiplus::Bitmap bitmap((kGame + file).c_str());
    if (bitmap.GetLastStatus() != Gdiplus::Ok) { ++filesMissing; warnings.insert(L"missing picture " + file); return; }
    width = bitmap.GetWidth();
    height = bitmap.GetHeight();
}
Texture::~Texture() {}
int Texture::countTransparentPixels(const Rect& area) const {
    static std::wstring loadedPath;
    static std::vector<unsigned char> alpha;
    if (loadedPath != path) {
        Gdiplus::Bitmap bitmap((kGame + path).c_str());
        Gdiplus::Rect all(0, 0, width, height);
        Gdiplus::BitmapData data;
        bitmap.LockBits(&all, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &data);
        alpha.assign(width * height, 0);
        for (unsigned y = 0; y < height; ++y)
            for (unsigned x = 0; x < width; ++x)
                alpha[y * width + x] = static_cast<unsigned char*>(data.Scan0)[y * data.Stride + x * 4 + 3];
        bitmap.UnlockBits(&data);
        loadedPath = path;
    }
    int count = 0;
    for (int y = 0; y < static_cast<int>(area.h); ++y)
        for (int x = 0; x < static_cast<int>(area.w); ++x)
            if (alpha[(y + static_cast<int>(area.y)) * width + x + static_cast<int>(area.x)] == 0) ++count;
    return count;
}

namespace {
std::map<std::wstring, std::unique_ptr<Texture>> textures;
Texture* textureFor(const std::wstring& path) {
    auto& slot = textures[path];
    if (!slot) slot = std::make_unique<Texture>(path);
    return slot.get();
}
}  // namespace
ImageMap::ImageMap(const ImageMapDesc& desc) {
    Texture* texture = textureFor(desc.fileName);
    const float w = static_cast<float>(texture->width), h = static_cast<float>(texture->height);
    std::vector<Rect> rects(desc.rects.begin(), desc.rects.end());
    if (desc.mode == ImageMapDesc::Single) rects = {desc.rect};
    if (desc.mode == ImageMapDesc::Full) rects = {Rect{0, 0, w, h}};
    for (const Rect& r : rects) {
        images.push_back({texture, r, desc.regPoint});
        if (texture->width && (r.x < 0 || r.y < 0 || r.x + r.w > w || r.y + r.h > h)) {
            ++rectsOutside;
            std::wostringstream text;
            text << L"rectangle " << r.x << L"," << r.y << L"," << r.w << L"," << r.h << L" outside " << desc.fileName
                 << L" (" << w << L"x" << h << L")";
            warnings.insert(text.str());
        }
    }
}
ImageMap::~ImageMap() {}

int DisplayObject::currentMouseScope = 0;
DisplayObject::DisplayObject() : mouseScope(0) {}
DisplayObject::~DisplayObject() {
    removeFromParent();
    for (DisplayObject* child : childNodes) child->parentNode = nullptr;
}
void DisplayObject::addChild(DisplayObject* child) {
    child->removeFromParent();
    childNodes.push_back(child);
    child->parentNode = this;
}
void DisplayObject::removeFromParent() {
    if (parentNode) parentNode->childNodes.remove(this);
    parentNode = nullptr;
}
void DisplayObject::draw(const Transform&, const Transform&, float) {}
bool DisplayObject::hitTest(const Transform&, const Vec2&) { return false; }
void Sprite::draw(const Transform&, const Transform&, float) {}
void Sprite::onMousePress() {}
bool Sprite::hitTest(const Transform&, const Vec2&) { return false; }
void Sprite::drag(Transform&) {}

Entity::Entity() {}
Entity::~Entity() {}
void Entity::onAdded(DisplayObject*) {}
void Entity::onRemoved() {}
void Entity::update(float) {}
void Entity::lateUpdate(float) {}
void Entity::reset() {}
void Entity::markForRemoval() {}
bool Entity::isMarkedForRemoval() const { return false; }
bool Entity::onEvent(const EntityEvent&) { return false; }
Entity* Entity::findAt(float, float) { return nullptr; }

float math::wrapAngle(float a) {
    while (a < -kPi) a += kTwoPi;
    while (a > kPi) a -= kTwoPi;
    return a;
}
void math::normalize(Vec2& v) {
    const float scale = 1.0f / __builtin_sqrtf(v.x * v.x + v.y * v.y);
    v.x *= scale;
    v.y *= scale;
}

AudioBuffer::AudioBuffer(const AudioBufferDesc& d) : desc(d) {}
AudioBuffer::~AudioBuffer() {}
Sound::~Sound() {}
void Sound::play(bool again) { audioCalls.push_back(L"play " + buffer->desc.fileName + (again ? L" loop" : L"")); }
void Sound::stop() { audioCalls.push_back(L"stop " + buffer->desc.fileName); }
Audio* Audio::current = nullptr;
SoundManager* SoundManager::current = nullptr;
AudioBuffer* Audio::createBuffer(const AudioBufferDesc& d) {
    std::string bytes;
    if (FileSystem::readFile(d.fileName, bytes)) check(bytes.compare(0, 4, "OggS") == 0, narrow(d.fileName) + " is Ogg");
    return new AudioBuffer(d);
}
Sound* Audio::createSound(AudioBuffer* buffer) { return new Sound(buffer); }
void SoundManager::destroy(Sound*& sound) { delete sound; sound = nullptr; }

Keyboard* Keyboard::current = nullptr;
Keyboard::Keyboard() { current = this; }
Keyboard::~Keyboard() { current = nullptr; }
bool Keyboard::isDown(Key key) const { return keysDown.count(int(key)) != 0; }
bool Keyboard::wasPressed(Key key) const { return keysPressed.count(int(key)) != 0; }

// The controllers only ask App::transition(); a zeroed App has no fade running.
alignas(App) static char appStorage[sizeof(App)];
App* App::current = reinterpret_cast<App*>(appStorage);
}  // namespace bat


// ------------------------------------------------------------------ the tests

namespace {

// Every value of the data files, one per line, to compare with an independent reader.
void dump(const char* path, const ImageLibraryAssets& sheets, const AnimLibraryAssets& anims) {
    std::ofstream out(path, std::ios::binary);
    char line[256];
    for (const auto& sheet : sheets.libraries())
        for (const auto& entry : sheet.second->images()) {
            const bat::Image& i = entry.second->image(0);
            std::snprintf(line, sizeof line, "|%g|%g|%g|%g|%g|%g\n", i.rect.x, i.rect.y, i.rect.w, i.rect.h,
                          i.registration.x, i.registration.y);
            out << "I|" << narrow(sheet.first) << '|' << narrow(entry.first) << line;
        }
    for (const auto& library : anims.libraries())
        for (const auto& entry : library.second->animations()) {
            const AnimFrames& a = *entry.second;
            out << "A|" << narrow(library.first) << '|' << narrow(a.name) << '|' << a.fps << '|' << a.loopIndex << '\n';
            for (const AnimFrame& f : a.frames) {
                std::snprintf(line, sizeof line, "F|%d|%d|%g|%g", f.priority, f.duration, f.displacement.x, f.displacement.y);
                out << line;
                for (const std::wstring& flag : f.flags) out << '|' << narrow(flag);
                out << '\n';
                for (const AnimSprite& s : f.sprites) {
                    std::snprintf(line, sizeof line, "|%.9g|%.9g|%.9g|%.9g|%.9g\n", s.offset.x, s.offset.y, s.scale.x,
                                  s.scale.y, s.rotation);
                    out << "S|" << narrow(s.image) << '|' << narrow(s.type) << line;
                }
            }
        }
}

// Reads "fps loop count d1 d2 ... steps dt1 dt2 ..." lines (dt as hexadecimal float bits), prints the state after
// every step. The same steps were run in the original code to compare.
void playerTrace(const char* path) {
    std::ifstream in(path);
    int fps, loop, count, steps;
    while (in >> fps >> loop >> count) {
        AnimFrames a;
        a.fps = fps;
        a.loopIndex = loop;
        a.frames.resize(count);
        for (AnimFrame& f : a.frames) in >> f.duration;
        AnimationPlayer player;
        player.setAnimation(&a);
        in >> steps;
        for (int i = 0; i < steps; ++i) {
            std::string bits;
            in >> bits;
            const unsigned value = std::stoul(bits, nullptr, 16);
            float dt;
            std::memcpy(&dt, &value, 4);
            player.update(dt);
            unsigned time, length;
            std::memcpy(&time, &player.frameTime, 4);
            std::memcpy(&length, &player.frameDuration, 4);
            std::printf("P %d %d %d %d %08x %08x\n", player.frameIndex, player.previousFrameIndex, player.playing,
                        player.finished, time, length);
        }
    }
}

void testXml() {
    assets::XmlDocument d;
    check(d.parse("\xEF\xBB\xBF<?xml version=\"1.0\"?><!-- <a> --><a k='1.5' t=\"x &amp; &#65;\"><b>hi<c/> there</b><b/></a>"),
          "xml parses");
    check(d.root() && d.root()->name == L"a" && d.root()->intAttribute(L"k") == 1 &&
              d.root()->floatAttribute(L"k") == 1.5f && d.root()->attribute(L"t") == L"x & A", "xml attributes");
    check(d.document.select(L"a/b").size() == 2 && d.document.select(L"a/b")[0]->text == L"hi there", "xml text");
    check(assets::decodeText("\xC3\xB3") == L"\u00f3" && assets::decodeText("\xF3g") == L"\u00f3g", "UTF-8 and Latin-1");
    check(assets::toInt(L"x") == 0 && assets::toInt(L" 12abc") == 12 && assets::toFloat(L"-3.25") == -3.25f, "numbers");
}

void testSpriteAnim() {
    const AnimLibrary& library = *AnimLibraryAssets::instance().library(L"Vascolet");
    const ImageLibrary& sheet = *ImageLibraryAssets::instance().library(L"av");
    AnimationPlayer player;
    SpriteAnim shown;
    shown.setLibrary(L"Character", &sheet);
    const bat::Transform t;
    shown.draw(t, t, 1.0f);
    const bat::DisplayObject* container = shown.children().front();
    check(!container->visible, "no player hides the sprites");
    int frames = 0;
    for (const auto& entry : library.animations()) {
        player.setAnimation(entry.second.get());
        shown.setPlayer(&player);
        for (size_t i = 0; i < entry.second->frames.size(); ++i) {
            player.frameIndex = static_cast<int>(i);
            shown.draw(t, t, 1.0f);
            size_t visible = 0;
            for (const bat::DisplayObject* child : container->children()) visible += child->visible;
            check(visible == entry.second->frames[i].sprites.size(), "sprites of " + narrow(entry.first));
            ++frames;
        }
    }
    std::printf("Vascolet: %u animations, %d frames shown\n", unsigned(library.animations().size()), frames);
}

void testAudio() {
    alignas(bat::SoundManager) static char soundStorage[sizeof(bat::SoundManager)];
    new (soundStorage) bat::SoundManager;
    AudioLibrary audio;
    audio.loadGameSounds();
    int effects = 0;
    for (const wchar_t* name : {L"boomerang", L"coin4", L"v_death2", L"cs_3B", L"enemy_hit"}) effects += audio.hasSound(name);
    check(effects == 5, "sound names");
    audioCalls.clear();
    audio.playSound(L"coin");
    check(audioCalls.size() == 2 && audioCalls[0].rfind(L"stop", 0) == 0 && audioCalls[1].rfind(L"play", 0) == 0,
          "an effect restarts");
    audio.playSound(L"nothing");
    check(warnings.erase(L"Warning!! The Sound that you try to play: nothing is not loaded.") == 1, "unknown effect");
    audio.playMusic(true);
    check(warnings.erase(L"Warning!! The current music is not set") == 1, "no music selected");
    audio.setMusic(L"nothing");
    check(warnings.erase(L"Warning!! The music nothing is not loaded.") == 1, "unknown music");
    check(audioCalls.size() == 2, "wrong names play nothing");
}

void testControllers() {
    bat::Keyboard keyboard;
    VirtualControllerManager manager;
    manager.createGameControllers();
    VirtualController& player = *manager.controller(L"player");
    using bat::Key;
    keysDown = {int(Key::Right), int(Key::Up)};
    manager.update(0.01f);
    check(player.direction.x > 0.7071f && player.direction.x < 0.7072f && player.direction.y == -player.direction.x, "diagonal");
    keysDown = {int(Key::Right), int(Key::Left)};
    manager.update(0.01f);
    check(!player.isMoving() && player.isAnyDown(), "left and right cancel out");
    keysDown = {int(Key::X)};
    keysPressed = {int(Key::X)};
    manager.update(0.01f);
    check(player.isDown(L"attack") && player.isPressed(L"attack") && !player.isDown(L"jump"), "attack on X");
    check(!manager.controller(L"menu")->isAnyDown(), "X does nothing in menus");
    keysDown = {int(Key::Z)};
    check(player.isDown(L"jump") && player.isDown(L"accept") && manager.controller(L"menu")->isDown(L"accept"), "Z");
    check(!manager.controller(L"debug")->isAnyDown(), "debug controller is a decoy");
    check(!player.isDown(L"nothing") && warnings.erase(L"Key not found nothing") == 1, "unknown button");
    keysDown.clear();
    keysPressed.clear();
}

void testCharacters() {
    int pictures = 0, animations = 0, without = 0;
    std::set<std::wstring> names;
    for (const CharacterDef& def : characterDefs()) {
        check(names.insert(def.name).second, "repeated character " + narrow(def.name));
        const auto& sheets = ImageLibraryAssets::instance().libraries();
        const auto& anims = AnimLibraryAssets::instance().libraries();
        const auto sheet = sheets.find(def.imageLibrary);
        const auto anim = anims.find(def.animLibrary);
        pictures += sheet != sheets.end();
        animations += anim != anims.end();
        if (sheet == sheets.end() || anim == anims.end()) {
            ++without;
            std::printf("  character %s: pictures \"%s\"%s, animations \"%s\"%s\n", narrow(def.name).c_str(),
                        narrow(def.imageLibrary).c_str(), sheet == sheets.end() ? " NOT FOUND" : "",
                        narrow(def.animLibrary).c_str(), anim == anims.end() ? " NOT FOUND" : "");
            continue;
        }
        std::set<std::wstring> missing;
        for (const auto& entry : anim->second->animations())
            for (const AnimFrame& frame : entry.second->frames)
                for (const AnimSprite& sprite : frame.sprites)
                    if (!sheet->second->image(sprite.image)) missing.insert(sprite.image);
        if (!missing.empty())
            std::printf("  character %s: %u pictures used by animations are not in sheet \"%s\", first \"%s\"\n",
                        narrow(def.name).c_str(), unsigned(missing.size()), narrow(def.imageLibrary).c_str(),
                        narrow(*missing.begin()).c_str());
    }
    std::printf("characters: %u (%d with pictures, %d with animations, %d without one of them)\n",
                unsigned(characterDefs().size()), pictures, animations, without);
}

void testTiles() {
    // Every tile set named by the maps' .tsx files.
    WIN32_FIND_DATAW found;
    const HANDLE search = FindFirstFileW((kGame + L"assets/data/maps/tilesets/*.tsx").c_str(), &found);
    if (search == INVALID_HANDLE_VALUE) { std::printf("no .tsx files in assets/data/maps/tilesets\n"); return; }
    do {
        assets::XmlDocument file;
        file.load(std::wstring(L"assets/data/maps/tilesets/") + found.cFileName);
        const assets::XmlNode* image = file.root() ? file.root()->child(L"image") : nullptr;
        if (!image) continue;
        std::wstring path = image->attribute(L"source");
        const std::wstring full = L"assets/data/maps/tilesets/" + path;
        if (!bat::FileSystem::exists(full)) { std::printf("  %s: picture not found\n", narrow(full).c_str()); continue; }
        LevelAssets level;
        level.loadTileSet(full);
        const auto count = [&](TileOpacity o) { return int(std::count(level.tileOpacity.begin(), level.tileOpacity.end(), o)); };
        std::printf("  tiles %s: %u tiles, %d empty, %d partly transparent, %d opaque\n", narrow(found.cFileName).c_str(),
                    unsigned(level.tiles.size()), count(TileOpacity::Empty), count(TileOpacity::PartlyTransparent),
                    count(TileOpacity::Opaque));
        check(level.tiles.size() == level.tileOpacity.size(), "tile count");
        check(!level.contains(L"tiles_full"), "whole picture removed");
    } while (FindNextFileW(search, &found));
    FindClose(search);
}

}  // namespace

int main(int argc, char** argv) {
    for (int i = 1; i + 1 < argc; ++i)
        if (!std::strcmp(argv[i], "--player")) { playerTrace(argv[i + 1]); return 0; }

    ULONG_PTR token;
    Gdiplus::GdiplusStartupInput input;
    Gdiplus::GdiplusStartup(&token, &input, nullptr);
    testXml();

    ImageLibraryAssets sheets;
    size_t pictures = 0;
    for (const auto& entry : sheets.libraries()) {
        pictures += entry.second->images().size();
        check(!entry.second->images().empty(), "sheet " + narrow(entry.first) + " has pictures");
    }
    std::printf("character sheets: %u, pictures: %u\n", unsigned(sheets.libraries().size()), unsigned(pictures));

    AnimLibraryAssets anims;
    size_t animations = 0, frames = 0, sprites = 0;
    std::set<std::wstring> flags;
    for (const auto& entry : anims.libraries()) {
        animations += entry.second->animations().size();
        check(!entry.second->animations().empty(), "library " + narrow(entry.first) + " has animations");
        for (const auto& a : entry.second->animations()) {
            frames += a.second->frames.size();
            int total = 0;
            for (const AnimFrame& f : a.second->frames) {
                sprites += f.sprites.size();
                total += f.duration;
                flags.insert(f.flags.begin(), f.flags.end());
            }
            check(a.second->fps > 0 && total > 0, narrow(entry.first + L"/" + a.first) + " has a duration");
            check(a.second->loopIndex >= -1 && a.second->loopIndex < int(a.second->frames.size()),
                  narrow(entry.first + L"/" + a.first) + " loop point");
        }
    }
    std::printf("animation libraries: %u, animations: %u, frames: %u, sprites: %u, flags:", unsigned(anims.libraries().size()),
                unsigned(animations), unsigned(frames), unsigned(sprites));
    for (const std::wstring& flag : flags) std::printf(" %s", narrow(flag).c_str());
    std::printf("\n");

    GeneralAssets general(L"assets/data/generalAssets.xml");
    std::printf("general pictures: %u\n", unsigned(general.names().size()));
    check(general.names().size() == 4 && general.image(L"transition")->rect.w == 512.0f, "general pictures");
    MenuAssets menu;
    LoadingAssets loading;
    for (const auto& entry : menu.libraries())
        std::printf("  menu sheet %s: %u pictures\n", narrow(entry.first).c_str(), unsigned(entry.second->images().size()));
    check(menu.library(L"menu") && menu.image(L"background_menu") && loading.library(L"loading"), "menu and loading");

    FontLibrary fonts(L"assets/lang/fonts/");
    for (int id = 0; id < 5; ++id) {
        const BatFont& font = *fonts.font(static_cast<GameFont>(id));
        std::printf("  font %d %s: %u letters, line %g, tracking %g, width of 'A' %g\n", id, narrow(font.metrics().name).c_str(),
                    unsigned(font.metrics().glyphs.size()), font.lineHeight(), font.tracking(), font.width(L'A'));
        check(font.metrics().glyphs.size() > 5 && font.image(L'0').texture && font.image(L'0').texture->width, "font picture");
        check(&font.image(0xfffe) == &font.image(font.contains(L'.') ? L'.' : font.metrics().glyphs[0].character), "fallback letter");
    }

    BatStringTable texts(L"assets/data/texts.xml");
    std::printf("texts: %u, any_key_start = \"%s\"\n", unsigned(texts.size()), narrow(texts.text(L"any_key_start")).c_str());
    check(!texts.text(L"any_key_start").empty() && texts.text(L"no such text").empty(), "texts");

    testCharacters();
    testSpriteAnim();
    testAudio();
    testControllers();
    testTiles();

    for (int i = 1; i + 1 < argc; ++i)
        if (!std::strcmp(argv[i], "--dump")) dump(argv[i + 1], sheets, anims);

    std::printf("files missing: %d, rectangles outside their picture: %d, warnings: %u\n", filesMissing, rectsOutside,
                unsigned(warnings.size()));
    int shown = 0;
    for (const std::wstring& w : warnings)
        if (shown++ < 25) std::printf("  %s\n", narrow(w).c_str());
    std::printf("%d checks, %d failed\n", checks, failures);
    bat::textures.clear();
    return failures ? 1 : 0;
}
