// Builds all behaviour data and writes it as JSON, in the layout of the dump taken from the original
// (offset, value; floats as their 32 bits). tests/compare_scripts.py checks it against that dump.
//   g++ (flags of the Makefile) -Isrc tests/script_test.cpp src/script/Script.cpp src/script/data/*.cpp -o script_test.exe
//   script_test.exe out.json
// Only the data is tested here: conditions and actions get empty bodies, so nothing else of the game is needed.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "engine/Log.h"
#include "script/Builder.h"

void bat::logWarning(const std::wstring& message) { std::fprintf(stderr, "warning: %ls\n", message.c_str()); }

#define C(name) bool name::evaluate(GameSubject&) const { return false; }
namespace script::conditions {
    C(IsStateNameEquals) C(IsStatePermitted) C(Always) C(IsFlagEnabled) C(IsFlagDisabled)
    C(InstanceCountLargerThan) C(IsLifeLargerThan) C(HasStartingCommand) C(IsTimerEnd) C(IsTimerRunning)
    C(IsInActiveArea) C(IsInsideCameraBounds) C(IsTotallyInsideCameraBounds) C(IsAutoCameraMode)
    C(IsStateTimeLargerThan) C(IsSnapToFloor) C(CanDescend) C(IsBounceAgainstWall) C(IsBounceAgainstFloor)
    C(IsVelXLargerThan) C(IsVelYLargerThan) C(IsUpToObject) C(IsDownToObject) C(IsNearToObject)
    C(IsIntersectsWithObject) C(IsInSolidTile) C(IsInFrontOfACliff) C(IsPressed) C(IsDown) C(IsDownDir)
    C(IsPressedDir) C(IsAnimationFlagEnabled) C(IsAnimationFlagFirstEnabled) C(IsAnimEnd) C(IsUnderWaterTiles)
    C(IsEnterToWaterTile) C(IsGettingOutFromWaterTile) C(IsTouchDamageTile) C(IsRequestedStep)
    C(IsInRequestedPosH) C(IsMyStep) C(HasItem)
}
#undef C
#define A(name) void name::perform(GameSubject&) const {}
namespace script::actions {
    A(SetFlag) A(Die) A(RequestStateWithActions) A(SetSpeedScale) A(SetTimer) A(RemTimer) A(AddAlias)
    A(RemAlias) A(SetDepthRelative) A(Jump) A(SetVelX) A(SetVelY) A(SetVel) A(AddForce) A(TryForcePosToCamera)
    A(Descend) A(SetMaxSpeedX) A(TurnFacing) A(SetFacingToVel) A(SetGravity) A(SetFriction) A(SeekObject)
    A(FaceToObject) A(SetSpecificFacing) A(SetConsumeItemsMode) A(ConsumeAnItem) A(SetInstantActionsForItem)
    A(SetAnim) A(ChangeAnim) A(SetGlobalAnimFrameOffsetByPos) A(SetInteractionPriority)
    A(SetInteractionCommunication) A(SetInteractionType) A(SetInteractionDirection) A(SetActionsForInteraction)
    A(SetActionsForWinInteraction) A(SetActionsForLoseInteraction) A(SetActionsForDrawInteraction)
    A(ApplyDamage) A(AddLife) A(ThrowCharacter) A(ThrowAsEffect) A(ThrowAsItem) A(SetInvTime)
    A(SetActionsForTakenAsItem) A(AddExtraLife) A(Lose) A(SaveCheckPoint) A(BlockCurrentTiles)
    A(UnblockCurrentTiles) A(ShakeScreen) A(ShowBossBar) A(AcceptStep) A(NotifyEndStep) A(MoveToRequestedPos)
    A(TraceCurrentStateName) A(RequestState) A(SetVisible) A(Shake) A(Blink) A(ShowQuickInfo)
    A(ShowQuickInfoFromString) A(PlaySound) A(ChangeMusic) A(PlayRandomSound)
}
#undef A

namespace {

using namespace script;

std::string quoted(const std::wstring& text) {
    std::string out = "\"";
    char escape[8];
    for (wchar_t c : text) {
        if (c >= 32 && c < 127 && c != L'"' && c != L'\\') out += static_cast<char>(c);
        else { std::snprintf(escape, sizeof escape, "\\u%04x", static_cast<unsigned>(c)); out += escape; }
    }
    return out + "\"";
}

std::string word(std::uint32_t bits) { return "[\"w\", " + std::to_string(bits) + "]"; }
std::string word(int value) { return word(static_cast<std::uint32_t>(value)); }
std::string word(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, 4);
    return word(bits);
}

// Lists the fields of one object with their offsets behind the vtable.
class JsonWriter : public Describer {
public:
    template <class T> static std::string object(const T& item) {
        JsonWriter writer;
        item->describe(writer);
        return writer.result + "]}";
    }
    template <class T> static std::string list(const std::list<T>& items) {
        std::string out;
        for (const T& item : items) out += (out.empty() ? "" : ", ") + object(item);
        return "{\"list\": [" + out + "]}";
    }

    void begin(const char* name) override { result = std::string("{\"cls\": \"") + name + "\", \"f\": ["; }
    void text(const std::wstring& v) override { field(quoted(v), 28); }
    void number(float v) override { field(word(v), 4); }
    void integer(int v) override { field(word(v), 4); }
    void flag(bool v) override { field(std::string("[\"b\", ") + (v ? "1]" : "0]"), 4); }
    void flags(bool a, bool b) override {
        field(std::string("[\"b\", ") + (a ? "1, " : "0, ") + (b ? "1]" : "0]"), 4);
    }
    void condition(const ConditionPtr& v) override { field(object(v), 4); }
    void conditions(const std::list<ConditionPtr>& v) override { field(list(v), 28); }
    void action(const ActionPtr& v) override { field(object(v), 4); }
    void actions(const ActionList& v) override { field(list(v), 28); }
    void texts(const std::vector<std::wstring>& v) override {
        std::string out;
        for (const std::wstring& text : v) out += (out.empty() ? "" : ", ") + quoted(text);
        field("{\"vector\": [" + out + "]}", 24);
    }

private:
    void field(const std::string& value, int size) {
        result += (offset ? ", [" : "[") + std::to_string(offset) + ", " + value + "]";
        offset += size;
    }
    std::string result;
    int offset = 0;
};

std::string describe(const StateDescriptor& s) {
    auto pair = [](bool a, bool b) { return std::string("[\"b\", ") + (a ? "1, " : "0, ") + (b ? "1]" : "0]"); };
    std::string triggers, groups;
    for (const auto& entry : s.triggers) {
        triggers += (triggers.empty() ? "[" : ", [") + JsonWriter::object(entry.trigger->condition) + ", " +
                    JsonWriter::object(entry.trigger->action) + ", " + std::to_string(entry.trigger->times) + ", " +
                    std::to_string(entry.remaining) + "]";
    }
    for (const std::wstring& group : s.permittedGroups) groups += (groups.empty() ? "" : ", ") + quoted(group);
    return "[[0, " + word(s.unknown04) + "], [4, " + pair(s.collidesWithStage, s.movedByAnimation) + "], [8, " +
           quoted(s.animation) + "], [36, " + word(s.friction) + "], [40, " + word(s.maxSpeedX) + "], [44, " +
           word(s.maxSpeedY) + "], [48, " + word(s.bounceX) + "], [52, " + word(s.bounceY) + "], [56, " +
           pair(s.ignoresInteractions, s.usesGlobalAnimation) + "], [60, " + word(s.globalAnimationOffset) +
           "], [64, " + word(s.globalAnimationFrameTime) + "], [68, " + word(s.cameraAnchor) + "], [72, " +
           word(s.cameraAnchorSpeed) + "], [76, [" + triggers + "]], [104, " + JsonWriter::list(s.enterActions) +
           "], [132, " + quoted(s.group) + "], [160, [" + groups + "]]]";
}

}  // namespace

int main(int argc, char** argv) {
    const GameScripts scripts;
    std::FILE* out = argc > 1 ? std::fopen(argv[1], "wb") : stdout;
    if (!out) return 1;
    std::fputs("{\"states\": {", out);
    const char* separator = "\n";
    for (const auto& [name, state] : scripts.states) {
        std::fprintf(out, "%s%s: %s", separator, quoted(name).c_str(), describe(*state).c_str());
        separator = ",\n";
    }
    std::fputs("},\n\"dicts\": {", out);
    separator = "\n";
    for (const auto& [name, dictionary] : scripts.dictionaries) {
        std::fprintf(out, "%s%s: {", separator, quoted(name).c_str());
        separator = "";
        for (const auto& [localName, state] : dictionary->states) {
            std::wstring stateName;
            for (const auto& [candidate, pointer] : scripts.states)
                if (pointer.get() == state) stateName = candidate;
            std::fprintf(out, "%s%s: %s", separator, quoted(localName).c_str(), quoted(stateName).c_str());
            separator = ", ";
        }
        std::fputs("}", out);
        separator = ",\n";
    }
    std::fputs("}}\n", out);
    if (out != stdout) std::fclose(out);
    return 0;
}
