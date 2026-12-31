// Stage: the level being played: all subjects in it, the rules between them, winning and losing.
#pragma once
#include <functional>
#include <list>
#include <memory>
#include <string>
#include "engine/Entity.h"
#include "engine/Sprite.h"
#include "engine/TextSprite.h"
#include "game/CutScene.h"

class GameSubject;
class GameTileMap;
class Interaction;

struct IntRect { int x = 0, y = 0, w = 0, h = 0; };

class Stage : public bat::Entity, public CutSceneConsumer {
public:
    static constexpr int kViewWidth = 512;
    static constexpr int kViewHeight = 384;
    enum class State { Lost = 0, Won = 1, Playing = 2 };
    using Condition = std::function<bool(Stage&)>;

    Stage();                                                // 0x48da20
    ~Stage() override;                                      // 0x48e6b0
    void update(float dt) override;                         // 0x48ec90
    void attachInterface(bat::DisplayObject& layer);        // 0x4932b0: dialog and boss bar go into this layer

    // --- Adding and removing ---
    void addCharacter(GameSubject& subject);                // 0x490540
    void addPlatform(GameSubject& subject);                 // 0x490600
    void addEffect(GameSubject& subject);                   // 0x490660
    void addItem(GameSubject& subject);                     // 0x4906c0
    void remove(GameSubject& subject);                      // 0x491ad0: subjects of the map only fall asleep

    // --- Finding ---
    GameSubject* findActor(const std::wstring& label) override;     // 0x4903d0: any character of the level
    GameSubject* findActive(const std::wstring& label) const;       // 0x4920a0: only those near the screen
    GameSubject* findPlatform(int id) const;                        // 0x490ec0
    bool hasMoreThan(const std::wstring& label, int count) const;   // 0x4911c0

    // --- Questions asked by the scripts ---
    bool isInActiveArea(const GameSubject& subject) const;          // 0x491bc0: near enough to keep going
    bool isInsideCamera(const GameSubject& subject) const;          // 0x4912f0: at least a part is visible
    bool isTotallyInsideCamera(const GameSubject& subject) const;   // 0x4913d0
    bool isAbove(const GameSubject& subject, const std::wstring& other) const;  // 0x4914b0
    bool isBelow(const GameSubject& subject, const std::wstring& other) const;  // 0x491510
    // 0x491570: strictly nearer than distance; horizontal: sideways only (else up/down only), unless straightLine.
    bool isNear(const GameSubject& subject, const std::wstring& other, float distance,
                bool horizontal, bool straightLine) const;
    static bool boxesOverlap(const GameSubject& a, const GameSubject& b);       // 0x4921e0: touching counts
    bool isAtStepTarget(const GameSubject& subject) const;          // 0x490040: only for CutScene

    // --- Things done by the scripts ---
    void turnTowards(GameSubject& subject, const std::wstring& other, bool towards);    // 0x491610
    // 0x490220: heads for a point next to another subject, by setting the speed or by a force.
    void steerTowards(GameSubject& subject, const std::wstring& other, float speedX, float speedY,
                      bool useForce, int offsetX, int offsetY);
    void keepInsideCamera(GameSubject& subject);                    // 0x493300
    // Offsets are mirrored when the creator looks left. facing: 1 the same way as the creator, -1 the other way.
    void spawnEffect(const GameSubject& creator, const std::wstring& name, const std::wstring& state,
                     int offsetX, int offsetY, int facing);         // 0x491800
    void spawnItem(const GameSubject& creator, const std::wstring& name, const std::wstring& state,
                   int offsetX, int offsetY, int facing);           // 0x4918d0
    // alias: a second name to find it by.
    void spawnCharacter(const GameSubject& creator, const std::wstring& name, const std::wstring& alias,
                        const std::wstring& state, int offsetX, int offsetY, int facing, int team);    // 0x4919c0: team -1 = the creator's
    // 0x492f00. background and speaker: pictures of the "hud" sheet (no speaker = empty); text: key of texts.xml.
    void showDialog(const std::wstring& background, const std::wstring& speaker, const std::wstring& text,
                    float seconds, bool speakerOnRight);
    void showBossBar(const std::wstring& icon, float energy);       // 0x493490: energy 0..1
    void shakeCamera(float seconds, int pixels);                    // inlined in 0x485130
    void lose();                                                    // 0x492c30: one life less

    // --- Automatic camera path ---
    void addPathPoint(float x, float y, float speed);               // 0x492540
    void setPathIndex(int index);                                   // 0x492a40: continue from a checkpoint
    bool followsPath() const { return hasPath; }

    // --- CutSceneConsumer ---
    bool isActorInZone(const std::wstring& label, const std::wstring& zone) override;       // 0x490100
    void requestActorState(const std::wstring& label, const std::wstring& state) override;  // 0x490170

    float time = 0.0f;                                      // +0x170: seconds played; moves the platforms
    GameTileMap* tileMap = nullptr;                         // +0x174
    std::unique_ptr<CutScenePlayer> cutScene;               // +0x178: always null in the released game
    std::list<Interaction*> interactions;                   // +0x17c: of the characters that are active
    IntRect view{0, 0, kViewWidth, kViewHeight};            // +0x1b8: part of the level on the screen
    std::list<GameSubject*> allSubjects;                    // +0x1c8
    std::list<GameSubject*> activeSubjects;                 // +0x1e4: updated and drawn in this frame
    std::list<GameSubject*> characters;                     // +0x200
    std::list<GameSubject*> platforms;                      // +0x21c
    std::list<GameSubject*> items;                          // +0x238
    std::list<GameSubject*> effects;                        // +0x254
    GameSubject* cameraSubject = nullptr;                   // +0x2ac: what an automatic camera path moves
    std::list<Condition> winConditions;                     // +0x2f4: all must be true
    State state = State::Playing;                           // +0x310
    bool toEnding = false;                                  // +0x314: winning shows the ending
    std::wstring nextLevel;                                 // +0x318
    std::wstring winMusic;                                  // +0x334
    float winTime = 0.0f;                                   // +0x350: seconds between winning and leaving
    std::wstring loseMusic;                                 // +0x358
    float loseTime = 0.0f;                                  // +0x374
    bool shakeRequested = false;                            // +0x4f8
    float shakeTime = 0.0f;                                 // +0x4fc
    int shakePixels = 0;                                    // +0x500

private:
    struct PathPoint { float x = 0.0f, y = 0.0f, speed = 0.0f; };

    bool pictureOverlaps(const GameSubject& subject, int marginX, int marginTop, int marginBottom) const;
    void spawned(GameSubject* subject, const GameSubject& creator, int offsetX, int offsetY);
    void playMusicOnce(const std::wstring& music, bool loop);
    void updateBossBar(float dt);
    void updateDialog(float dt);
    void updatePath(float dt);
    void updateResult(float dt);
    void beginPathSegment();             // 0x492760
    void requestAdd(GameSubject& subject);                  // 0x490750
    void enter(GameSubject& subject);
    void processRemovals();
    PathPoint pathPoint(unsigned number) const;
    void aimPath();
    void placeCameraSubject(float x, float y);
    void refreshActivity();                                 // 0x491e50
    bool isStillInView(const GameSubject& subject) const;   // 0x491d10
    void landOnPlatforms();                                 // 0x490850
    void checkPlatformBelow(GameSubject& subject);          // 0x490f50
    void carryOnPlatforms();                                // 0x490b50
    void collectItems();                                    // 0x492250
    bool allConditionsMet();                                // 0x492b80
    void showBossBarParts(bool visible);

    std::list<GameSubject*> toRemove;                       // +0x270
    std::list<GameSubject*> toAdd;                          // +0x28c

    bool hasPath = false;                                   // +0x2a8
    std::list<PathPoint> pathPoints;                        // +0x2b0
    PathPoint pathFrom, pathTo;                             // +0x2cc, +0x2d8
    unsigned pathIndex = 1;                                 // +0x2e4: number of the point being left, from 1
    float segmentLength = 0.0f;                             // +0x2e8
    float segmentTime = 0.0f;                               // +0x2ec
    float segmentDuration = 0.0f;                           // +0x2f0
    float winTimer = 0.0f;                                  // +0x354
    float loseTimer = 0.0f;                                 // +0x378

    std::unique_ptr<bat::TextSprite> dialogText;            // +0x380
    bat::Sprite dialogBoard;                                // +0x384
    float dialogTime = 0.0f;                                // +0x43c
    bat::Sprite speakerPicture;                             // +0x440
    bat::Sprite bossBarFrame;                               // +0x504
    bat::Sprite bossIcon;                                   // +0x5bc
    bat::Sprite bossBarFill;                                // +0x674
    float bossBarTime = 0.0f;                               // +0x72c
    float bossEnergy = 0.0f;                                // +0x730
    float shownBossEnergy = 0.0f;                           // +0x734: moves smoothly to bossEnergy
    float bossBarFullWidth = 0.0f;                          // +0x738
};
