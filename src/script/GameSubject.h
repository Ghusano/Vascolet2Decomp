// GameSubject: everything that lives in a level: the player, enemies, items, effects, doors, moving platforms.
// It joins a physics body, an animation, an Interaction (hits and touches) and the state machine that drives them.
#pragma once
#include <list>
#include <map>
#include <memory>
#include <string>
#include "assets/Animation.h"
#include "engine/DisplayObject.h"
#include "engine/Entity.h"
#include "engine/Types.h"
#include "game/Physics.h"
#include "script/CharacterDef.h"
#include "script/Interaction.h"
#include "script/PathMotion.h"
#include "script/Script.h"

class ImageLibrary;
class VirtualController;
class Stage;
struct IntRect;                                             // game/Stage.h
enum class SubjectKind : int;                               // game/CharacterFactory.h

class GameSubject : public bat::Entity, public script::StateListener {   // vtable 0x5772d4, 0x740 bytes
public:
    GameSubject();                                          // 0x481bc0
    ~GameSubject() override;                                // 0x482090

    void onRemoved() override;                              // slot 2, 0x4821d0
    void update(float dt) override;                         // slot 3, 0x482a90

    // --- Life cycle (called by CharacterFactory and Stage) ---
    // 0x482570. isCharacter: takes part in interactions. facing 0 = leave as it is.
    // The number of items (`amount`) is the one of the table; set it afterwards for items that give more.
    void prepare(const std::wstring& label, bool isCharacter, int facing, const AnimLibrary* animations,
                 const ImageLibrary* images, SubjectKind kind, bool persistent, const CharacterDef& definition,
                 bool newId = true);
    void clean();                                           // 0x482250: forget everything before reuse
    void resetBasics();                                     // 0x4823f0
    void respawn();                                         // 0x482860: back to the place in spawn, keeps its stage
    void startState(const std::wstring& firstState);        // 0x483550: with the dictionary of its type
    void setSpawnInfo(const SpawnInfo& info) { spawn = info; }  // 0x484a30

    // --- Position ---
    bat::Vec2 position() const;                             // 0x483500: middle of the feet
    bat::Vec2 previousPosition() const;                     // before the last movement
    IntRect box() const;                                    // 0x483d90
    int shakeOffsetX() const;                               // 0x4849b0: pixels to add to x when drawing

    // --- Names ---
    void addAlias(const std::wstring& alias);               // 0x4835b0
    bool hasAlias(const std::wstring& alias) const;         // 0x4835f0
    bool hasStartingCommand(const std::wstring& command) const;  // 0x483a90

    // --- States ---
    void requestState(const std::wstring& name);            // 0x483660
    void requestStateWithActions(const std::wstring& name, const script::ActionList& actions);  // 0x483780

    // --- Services for the actions ---
    void setAnimation(const std::wstring& name);            // 0x483440
    void changeAnimation(const std::wstring& name);         // 0x4834a0
    void jump(float speed);                                 // inlined
    void descend(float speed);                              // 0x483800
    void moveToRequested(bool alongX, bool alongY, float defaultSpeed);  // 0x483860
    void setGlobalAnimationOffsetByPosition(float scale, int cellSize, bool useX, bool useY);  // 0x484570
    void applyDamage(int damage);
    void addLife(int amount);
    void giveInvincibility(float seconds);
    void addExtraLife();                                    // 0x484220: at most 99
    void saveCheckPoint();                                  // 0x4850c0
    void shakeScreen(float seconds, int strength);          // 0x485130
    // Shows "text" or "text#panel" in the balloon.
    void showQuickInfo(const std::wstring& message, float seconds, const std::wstring& portrait, bool onRight,
                       const std::wstring& panel);          // 0x484ae0
    void showQuickInfoFromString(const std::wstring& key);  // 0x484e40

    // --- Items ---
    void receiveItem(const std::wstring& item, int count);  // 0x483eb0
    void onItemReceived(const std::wstring& item);          // 0x483fc0: runs what SetInstantActionsForItem prepared
    void performCollectedActions();                         // 0x483f30: on the item itself
    void setInstantActionsForItem(const std::wstring& item, const script::ActionList& actions, int count,
                                  bool consume);            // 0x484120

    // StateListener
    void onStateEntering() override;                        // 0x4836b0
    void onStateEntered() override;                         // 0x483770

    // --- Parts ---
    VirtualController* controller = nullptr;                // +0x170: "player"
    VirtualController* debugController = nullptr;           // +0x174: "debug"
    script::StateMachine states;                            // +0x178
    float stateTime = 0.0f;                                 // +0x230: seconds in the current state
    CharacterPhysicsEntity physics;                         // +0x234 (a pointer in the original)
    AnimationPlayer player;                                 // +0x238
    Stage* stage = nullptr;                                 // +0x3f8
    Interaction* interaction = nullptr;                     // +0x3fc: owned, never null
    const ImageLibrary* images = nullptr;                   // +0x400
    const AnimLibrary* animations = nullptr;                // +0x404
    int id = -1;                                            // +0x408: -1 = free
    std::list<std::wstring> labels;                         // +0x40c: the names others find it by
    bool skipNextTimeStep = false;                          // +0x428: a new state starts at time 0 in the next step
    bool firstStepOfState = true;                           // +0x429
    float animationPause = 0.0f;                            // +0x42c
    PathMotion path;                                        // +0x430
    int life = 0;                                           // +0x460
    bool removalRequested = false;                          // +0x470
    bool wasInWater = false;                                // +0x471
    bool inWater = false;                                   // +0x472

    // Movement asked for by a cutscene, only for the next step.
    bool moveX = false, moveY = false;                      // +0x473, +0x474
    float moveSpeed = 0.0f;                                 // +0x478
    bat::Vec2 moveTarget;                                   // +0x47c
    int moveDirection = 0;                                  // +0x484

    bool followsPath = false;                               // +0x488: a moving platform; has no physics
    bool wasOnFloor = false;                                // +0x489
    int facing = 1;                                         // +0x48c: 1 right, -1 left
    int platformId = -1;                                    // +0x490: id of the platform stood on
    int lastPlatformId = -1;                                // +0x494
    float invincibleTime = 0.0f;                            // +0x498
    bool interacts = false;                                 // +0x49c: takes part in interactions and water/damage tiles
    int consumeItemsMode = 3;                               // +0x4a0: 0 = picks up items
    SubjectKind kind{};                                     // +0x4a4
    int amount = 1;                                         // +0x4a8
    bool usesGlobalAnimation = false;                       // +0x4ac
    float globalAnimationOffset = 0.0f;                     // +0x4b0
    float globalAnimationFrameTime = 1.0f;                  // +0x4b4
    float speedScale = 1.0f;                                // +0x4b8
    const script::ActionList* pendingEnterActions = nullptr;  // +0x4bc: from RequestStateWithActions
    const script::ActionList* takenActions = nullptr;       // +0x4c0
    std::list<std::wstring> creationParameters;             // +0x4c4: commands from the level
    std::map<std::wstring, int> itemNeeded;                 // +0x4e0
    std::map<std::wstring, int> itemConsumed;               // +0x500: 0 or 1
    std::map<std::wstring, const script::ActionList*> itemActions;  // +0x520
    CharacterDef def;                                       // +0x540
    bool alwaysActive = false;                              // +0x640
    bool visible = true;                                    // +0x641
    std::map<std::wstring, float> timers;                   // +0x644

    // Drawing effects
    float shakeTime = 0.0f;                                 // +0x664
    int shakeStrength = 1;                                  // +0x668
    bat::BlendMode blend = bat::BlendMode::Alpha;           // +0x66c: never changed
    unsigned tint = 0xffffff;                               // +0x670: never changed
    float blinkTime = 0.0f;                                 // +0x674
    float blinkPeriod = 0.0f;                               // +0x678
    unsigned stateTint = 0;                                 // +0x67c: colour of the blinking
    bat::BlendMode stateBlend = bat::BlendMode::Alpha;      // +0x680: Silhouette = show stateTint now

    // Where the camera wants this character: 0 .. 1 of the screen height.
    float cameraJumpShareSpeed = 1.0f;                      // +0x684
    float cameraJumpShare = 0.5f;                           // +0x688
    float cameraJumpShareTarget = 0.5f;                     // +0x68c
    bool cameraKeepsFloor = false;                          // +0x690: the wanted place changed in this step

    SpawnInfo spawn;                                        // +0x694
    bool asleep = false;                                    // +0x6f8: far from the camera: not updated
    bool wasActive = true;                                  // +0x6f9
    bool persistent = false;                                // +0x6fa: part of the level: sleeps and comes back
    std::map<std::wstring, std::wstring> properties;        // +0x6fc: properties of the level object
    std::map<std::wstring, std::wstring> initialProperties; // +0x71c
    int spawnNumber = -1;                                   // +0x73c: position in the level file

private:
    void applyStateSettings();                              // 0x4838e0
    void moveTowardsTarget(float dt);                       // 0x483260
    int globalAnimationFrame() const;                       // 0x4843c0
    void updateEffects(float dt);
    static int nextId;                                      // 0x5a49a8
};
