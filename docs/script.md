# Script: character behaviour (src/script)

A character type has a *dictionary* of named *states*. A state has settings, enter actions and *triggers* (condition ->
actions). `GameSubject` is one character in a level; it joins a body, an animation, an `Interaction` and a state machine.

| File | Contents |
|---|---|
| Script.h/.cpp | conditions, actions, triggers, states, dictionaries, `GameScripts`, `StateMachine` |
| Conditions.h/.cpp, Actions.h/.cpp | 42 kinds of condition, 65 kinds of action (address next to each declaration) |
| Interaction.h/.cpp | who wins when two characters touch |
| GameSubject.h/.cpp, PathMotion.h/.cpp, CharacterDef.h | the character, platform routes, `SpawnInfo` |
| Builder.h, data/*.cpp | behaviour data, **written by tools/gen_scripts.py** (change the tool, not the files) |

## One step (0x482a90)
Timers, shake, blink, camera anchor -> children -> water -> body -> cutscene movement -> animation -> invincibility ->
triggers (persistent states first, then the current one) -> requested change of state -> push by the animation ->
interaction box -> state time. A state entered in this step starts counting its time one step later.
A request made in the same step replaces an earlier one only if the earlier one's state permits the new group.

## Functions done
- Script: 41f0e0 GameScripts, 42d170/450810 states, 420b20/426980 dictionaries (they do nothing else), 429840/429950
  addDictionary, 463fe0 And, 4640c0 Or, 463fc0 Not, 420850 ActionGroup, 46ea10/48bce0 find, 488440 permits,
  486b00 start, 486d00 clear, 486e10 addPersistentState, 486f00 setFlag, 486fc0 hasFlag, 487030 runTriggers, 488380 run,
  4870d0 applyRequestedState, 488580 enter, 487150 requestState, 42a2e0 currentPermits
- Interaction: 488ef0, 489010 reset, 489240 updateBounds, 4889e0 resolveAll, 488d40 direction test, 488e70 resolve,
  489590/489340/4893d0/489470/489500 perform, 489750 setActions
- GameSubject: 481bc0, 482090, 4821d0 onRemoved, 482250 clean, 4823f0 resetBasics, 482570 prepare, 482860 respawn,
  482a90 update, 483260 moveTowardsTarget, 483440/4834a0 set/changeAnimation, 483500 position, 483550 startState,
  4835b0/4835f0 labels, 483660/483780 requestState, 4836b0/483770 on entering/entered, 483800 descend, 483860,
  4838e0 applyStateSettings, 483a90, 483bf0 applyDamage, 483d90 box, 483eb0, 483f30, 483fc0, 484120 items, 484220 extra
  life, 4843c0 global animation frame, 484570, 484710/484860 timers, 4849b0 shake, 484a30, 484ae0/484e40 quick info,
  4850c0 checkpoint, 485130 screen shake
- PathMotion: 488700, 488870. (488920/488980, its set-up functions, are part of src/game.)
- 420160 (adds "trace state name" triggers) has no function here: its result is already in the data and does nothing.

## Tested
1. **Data** - tests/script_test.cpp + tests/compare_scripts.py: 239 states, 58 dictionaries (263 names) and 562 trigger
   uses (513 different ones, some shared) against dec/scripts_raw.json: 0 differences. Also 0 against a second dump that
   has the exact bits of all floats (a temporary file, not kept in the project). In 30 trials with one value changed on
   purpose the comparison noticed all 30.
   Left out: the numbers of state NOT_DEFINED (never set by the original, in no dictionary). One condition in
   scripts_raw.json (PIRANHA_NORMAL, third trigger) was misread by the dump tool; gen_scripts.py has its value
   (state time > 2.0) written in, and the exact dump confirms it.
2. **Player** - tests/subject_test.cpp: real scripts, physics, animations and key bindings on a flat floor at 60 steps per
   second; stage, sound, keyboard, items and save data are stand-ins. All 17 checks pass. Compared with docs/REFERENCE.md:
   idle does not move; Right for 1 s walks 153 units (observed: about 150) and stops; jump held 0.3 s is high in the air;
   lands; shooting shows the throwing pose and makes one boomerang. Also: longer press = higher jump, one enemy touch
   costs one life and none while invincible, respawn.
3. **Resting height** - the feet rest 2 units above the floor tile. The original's own physics code, run in the emulator on
   the same kind of floor, does the same. src/game/Physics.cpp is right.

## Not tested
- Conditions and actions were translated by reading the original; only those the player test uses have been run.
  Enemies, bosses, doors, items, cutscene actors, swimming, running, double jump and flying have not been run.
- Interaction: only one win/lose case was run; draws, "Below"/"Above"/"Sides" and team rules were not.
- PathMotion, global animation, blink, quick info, item effects and checkpoints were not run.
- Nothing was run with the real Stage, or beside the original game. The pictures of docs/REFERENCE.md were not looked at;
  only its text was used.

## Different from the original on purpose
- An unknown state, dictionary or animation name is reported or ignored; the original crashes. The data has no such name
  for the first and persistent states of the 81 character types, nor in any RequestState.
- MoveToRequestedPos does nothing without a cutscene (the original would crash; the released game never gets there).
- Quick-info texts stay wide; the original converts them to narrow text and back, which could change non-ASCII letters.
- Messages that the released game builds but never shows are left out.

## Quirks kept
- An empty And is false. A refused RequestStateWithActions still leaves its actions for the next state entered.
- respawn() adds the first label again each time, and adds the persistent state after starting, so its enter actions do
  not run. When a character is created the persistent state must be added BEFORE startState.
- IsPressedDir(Any) is true while any button is held.

## Unknown
StateDescriptor::unknown04 (always 0, never read). `Interaction::lastOther` and `previousFlags` are written, never read.

## Commands
    py tools/gen_scripts.py scripts_raw.json
    g++ <flags> -Isrc tests/script_test.cpp src/script/Script.cpp src/script/data/*.cpp -static -o script_test.exe
    script_test.exe out.json
    py tests/compare_scripts.py out.json scripts_raw.json
    subject_test: <flags> -DUNICODE -D_UNICODE -ffunction-sections -fdata-sections, link -Wl,--gc-sections -lole32 -lshell32 -luuid
      with src/script/**, game/{Physics,TileMap}, assets/{Animation,CharacterDefs,Controller,Xml},
      engine/{Entity,DisplayObject,MathUtil,Motion,Random,FileSystem,Log,Mouse,Sprite}
