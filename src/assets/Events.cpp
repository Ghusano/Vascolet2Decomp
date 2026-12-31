#include "assets/Events.h"

#include "assets/AssetSets.h"
#include "assets/AudioLibrary.h"
#include "assets/Controller.h"
#include "assets/Fonts.h"
#include "assets/StringTable.h"
#include "game/CharacterFactory.h"
#include "script/Script.h"
#include "ui/Game.h"
#include "ui/GameOptions.h"

namespace {
template <class T>
void destroyIfCreated() {
    if (T::exists()) delete &T::instance();
}
}  // namespace

// 0x401b50
// The original also creates its debug overlay here; it does nothing in the released game and is left out.
void Events::onStart() {
    auto* controllers = new VirtualControllerManager;       // freed in onExit
    controllers->createGameControllers();
}

// 0x401c70
void Events::onExit() {
    // Same order as the original. The loading screen creates most of these.
    destroyIfCreated<GeneralAssets>();
    destroyIfCreated<GameOptions>();
    destroyIfCreated<Game>();
    destroyIfCreated<MenuAssets>();
    destroyIfCreated<CharacterFactory>();
    destroyIfCreated<AnimLibraryAssets>();
    destroyIfCreated<ImageLibraryAssets>();
    destroyIfCreated<script::GameScripts>();
    destroyIfCreated<FontLibrary>();
    destroyIfCreated<BatStringTable>();
    destroyIfCreated<VirtualControllerManager>();
    destroyIfCreated<AudioLibrary>();
}

// 0x401db0
void Events::onUpdate(float dt) { VirtualControllerManager::instance().update(dt); }

// 0x402080
void Events::onFullscreenChanged(bool fullscreen) { GameOptions::instance().setFullscreen(fullscreen); }
