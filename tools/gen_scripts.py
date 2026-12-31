"""Writes the behaviour data (src/script/data/*.cpp, src/script/Builder.h) as readable C++.

    py tools/gen_scripts.py [scripts_raw.json]

The input is the dump of the objects that the game's start-up code (0x42d170, 0x450810, 0x420b20, 0x426980) builds.
The field order of every condition and action comes from src/script/Conditions.h and Actions.h.
The files it writes are part of the source; run it again only if the dump or the builder style changes.
"""
import json, os, re, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
SCRIPT = os.path.join(ROOT, 'src', 'script')
RAW = sys.argv[1] if len(sys.argv) > 1 else 'scripts_raw.json'

# The dump shows one condition as 'b:0.?.4.16': it took the address of the object for four single bytes.
# The object itself is IsStateTimeLargerThan with 2.0 (third trigger of PIRANHA_NORMAL).
MISREAD = {'b:0.?.4.16': {'cls': 'conditions::State::IsStateTimeLargerThan', 'f': [[0, 2.0]]}}
# Never used by any dictionary; its numbers were never set by the original, so ours are the defaults.
UNSET_STATE = 'NOT_DEFINED'
FRACTIONS = {0.033333: '1.0f / 30.0f', 0.016667: '1.0f / 60.0f', 0.066667: '1.0f / 15.0f'}

DIRECTIONS = ['Up', 'Down', 'Backward', 'Forward', 'Any']
WITH = ['SameTeam', 'OtherTeams', 'Everyone']
FROM = ['Below', 'Above', 'Sides', 'SidesToo', 'Any']
ENUMS = {'Direction': DIRECTIONS, 'InteractionCommunication': WITH, 'InteractionDirection': FROM}


def lower_first(s): return s[0].lower() + s[1:]


def read_classes(header):
    """original class name -> (our name, [(type, field name, offset)])"""
    text = open(os.path.join(SCRIPT, header), encoding='utf-8').read()
    found = {}
    for m in re.finditer(r'struct (\w+) : (?:Condition|Action) \{(.*?)\n\};', text, re.S):
        fields = [(t, n, int(o, 16)) for t, n, o in
                  re.findall(r'^    ([\w:<>]+) (\w+);\s*// \+0x([0-9a-f]+)', m[2], re.M)]
        found[re.search(r'out\.begin\("(.+?)"\)', m[2])[1]] = (m[1], fields)
    return found


CONDITIONS, ACTIONS = read_classes('Conditions.h'), read_classes('Actions.h')
CLASSES = {**CONDITIONS, **ACTIONS}


def text(s): return 'L"%s"' % s.replace('\\', '\\\\').replace('"', '\\"')


def number(v):
    if v in FRACTIONS: return FRACTIONS[v]
    if v == 0: return '0.0f'
    # The dump keeps six digits: 19.799999 is the float nearest to 19.8.
    for digits in range(1, 5):
        if abs(round(v, digits) - v) < 2e-6: v = round(v, digits); break
    return repr(float(v)) + 'f'


def items(v): return [x[0][1] if isinstance(x, list) else x for x in v['list']]


def flag(v, index): return v[2:].split('.')[index] == '1'


class Code:
    """A call with arguments, laid out on one line if it fits."""
    def __init__(self, head, args=(), open_='(', close=')'):
        self.head, self.args, self.open, self.close = head, list(args), open_, close

    def lines(self, indent, width=116, tail=0):
        one = self.flat()
        if len(one) + indent + tail <= width or not self.args: return [one]
        out = [self.head + self.open]
        row = ''
        for i, a in enumerate(self.args):
            last = i == len(self.args) - 1
            t = self.close if last else ','
            flat = a.flat() if isinstance(a, Code) else a
            if row and len(row) + 1 + len(flat) + len(t) + indent + 4 <= width:
                row += ' ' + flat + t
                continue
            if row: out.append('    ' + row); row = ''
            if isinstance(a, Code) and len(flat) + len(t) + indent + 4 > width:
                sub = a.lines(indent + 4, width, len(t))
                out += ['    ' + q for q in sub[:-1]]; out.append('    ' + sub[-1] + t)
            else: row = flat + t
        if row: out.append('    ' + row)
        return out

    def flat(self):
        return self.head + self.open + ', '.join(a.flat() if isinstance(a, Code) else a for a in self.args) + self.close


def unwrap(v): return MISREAD.get(v, v) if isinstance(v, str) else v


def build(o, objects):
    o = unwrap(o)
    if 'ref' in o: o = objects[o['ref']]
    cls, f = o['cls'], dict(map(tuple, o['f'])) if o['f'] else {}
    base = cls.split('<')[0]
    if base in ('AndCondition', 'OrCondition'):
        return Code({'AndCondition': 'all', 'OrCondition': 'any'}[base], [build(x, objects) for x in items(f[0])])
    if base == 'NotCondition': return Code('no', [build(f[0], objects)])
    if base == 'ActionGroup': return Code('group', [build(x, objects) for x in items(f[0])])
    name, fields = CLASSES[cls]
    args, actions = [], []
    for ftype, fname, offset in fields:
        offset -= 4                         # the dump leaves out the vtable
        if ftype == 'bool':
            byte = offset % 4
            args.append('true' if flag(f[offset - byte], byte) else 'false')
        elif ftype == 'ActionList': actions = [build(x, objects) for x in items(f[offset])]
        elif ftype == 'std::vector<std::wstring>': args += [text(x[1]) for x in f[12]['f']]
        elif ftype == 'std::wstring': args.append(text(f[offset]))
        elif ftype == 'float': args.append(number(f[offset]))
        elif ftype in ENUMS: args.append(ftype + '::' + ENUMS[ftype][f[offset]])
        elif fname == 'color': args.append('0x%06x' % f[offset])
        else: args.append(str(int(f[offset])))
    return Code(lower_first(name), args + actions)


def state(name, o, objects):
    f = dict(map(tuple, o['f']))
    calls = []
    def call(method, *args): calls.append(Code('.' + method, args))
    if name == UNSET_STATE:
        return Code('state', [text(name), 'L""']).lines(4), []
    if f[132]: call('group', text(f[132]))
    if items(f[160]): calls.append(Code('.permits', [text(x) for x in items(f[160])]))
    if not flag(f[4], 0): call('passesThroughTiles')
    if not flag(f[4], 1): call('notMovedByAnimation')
    if f[36]: call('friction', number(f[36]))
    if (f[40], f[44]) != (32000.0, 500.0): call('maxSpeed', number(f[40]), number(f[44]))
    if f[48] or f[52]: call('bounce', number(f[48]), number(f[52]))
    if flag(f[56], 0): call('ignoresInteractions')
    if flag(f[56], 1): call('usesGlobalAnimation')
    if f[60] or f[64] != 0.033333: call('globalFrames', number(f[60]), number(f[64]))
    if (f[68], f[72]) != (0.5, 1.0): call('cameraAnchor', number(f[68]), number(f[72]))
    enter = [build(x, objects) for x in items(f[104])]
    if enter: calls.append(Code('.enter', enter))
    for node in f[76]['list']:
        trigger = node[0][1]
        if 'ref' in trigger: trigger = objects[trigger['ref']]
        t = dict(map(tuple, trigger['f']))
        assert t[8] == node[1][1] and t[8] in (0, 1), name
        action = build(t[4], objects)
        actions = action.args if action.head == 'group' and len(action.args) != 1 else [action]
        calls.append(Code('.once' if t[8] else '.on', [build(t[0], objects)] + actions))
    return Code('state', [text(name), text(f[8])]).lines(4), calls


GROUPS = [      # first match wins
    ('Cutscenes06', r'_SCENE_STATE_\w*06$', 'Cutscene actors: the last cutscene.'),
    ('Cutscenes05', r'_SCENE_STATE_\w*05$', 'Cutscene actors: cutscene 5.'),
    ('Cutscenes01', r'_SCENE_STATE_\w*(_01|LEVEL_1)$', 'Cutscene actors: the first cutscene.'),
    ('CutscenesVascolet', r'^(VASCOLET_SCENE|GENERIC_VASCOLET_SCENE|SKIP_SCENE)', 'Vascolet in the other cutscenes.'),
    ('CutscenesOthers', r'_SCENE_STATE_', 'Everybody else in the other cutscenes.'),
    ('Vascolet', r'^(VASCOLET_|VW_|BOOMERANG_|FIREBALL_)', 'The player, the player riding Willy, and what they throw.'),
    ('Bosses', r'^(GOLEM|DRAGON|IGUANA|MALMARK|HEAD_|BODY_|FEETBALL|FIREBALL2|AXE)', 'The bosses and their weapons.'),
    ('Items', r'^(COIN|ENERGY|KEY|LIFE|POWER_UP|SAVEPOINT|SIGN|FALLITEM)', 'Things to collect, save points and signs.'),
    ('Doors', r'DOOR', 'Doors and the keys they need.'),
    ('Effects', r'^(EFFECT|SPYKE|ROCK)', 'Short effects, falling rocks and spikes.'),
    ('Base', r'^(ACTING|BASE_|CONTROL|JUMP|NOT_DEFINED|STAND|STATE_VOID|STATIC_BASE|WALK|ENEMY_DEAD)',
     'General states, shared by many characters or left over from tests.'),
    ('Enemies', r'', 'The enemies of the levels.'),
]
NOTE = '// Written by tools/gen_scripts.py from the data the original builds at start-up.\n'


def write(path, content):
    with open(path, 'w', encoding='utf-8', newline='\n') as f: f.write(content)


def write_builder():
    out = ['''// Short names to write behaviour data with; see script/data. "all(a, b)" = both, "any(a, b)" = one of them, "no(a)".
'''.rstrip() + '\n' + NOTE + '''#pragma once
#include "script/Actions.h"
#include "script/Conditions.h"

namespace script::build {

template <class... C> ConditionPtr all(C... parts) {
    return std::make_shared<AndCondition>(std::list<ConditionPtr>{parts...});
}
template <class... C> ConditionPtr any(C... parts) {
    return std::make_shared<OrCondition>(std::list<ConditionPtr>{parts...});
}
inline ConditionPtr no(ConditionPtr inner) { return std::make_shared<NotCondition>(std::move(inner)); }
template <class... A> ActionPtr group(A... parts) { return std::make_shared<ActionGroup>(ActionList{parts...}); }

// Describes one state; the calls fill in what differs from the defaults of StateDescriptor.
class StateBuilder {
public:
    explicit StateBuilder(const wchar_t* animation) { state.animation = animation; }

    StateBuilder& group(const wchar_t* name) { state.group = name; return *this; }
    template <class... N> StateBuilder& permits(N... groups) { state.permittedGroups = {groups...}; return *this; }
    StateBuilder& passesThroughTiles() { state.collidesWithStage = false; return *this; }
    StateBuilder& notMovedByAnimation() { state.movedByAnimation = false; return *this; }
    StateBuilder& friction(float v) { state.friction = v; return *this; }
    StateBuilder& maxSpeed(float x, float y) { state.maxSpeedX = x; state.maxSpeedY = y; return *this; }
    StateBuilder& bounce(float x, float y) { state.bounceX = x; state.bounceY = y; return *this; }
    StateBuilder& ignoresInteractions() { state.ignoresInteractions = true; return *this; }
    StateBuilder& usesGlobalAnimation() { state.usesGlobalAnimation = true; return *this; }
    StateBuilder& globalFrames(float offset, float frameTime) {
        state.globalAnimationOffset = offset;
        state.globalAnimationFrameTime = frameTime;
        return *this;
    }
    StateBuilder& cameraAnchor(float place, float speed) {
        state.cameraAnchor = place;
        state.cameraAnchorSpeed = speed;
        return *this;
    }
    template <class... A> StateBuilder& enter(A... actions) { state.enterActions = {actions...}; return *this; }
    // Every step in which the condition is true. Several actions run in the order given.
    template <class... A> StateBuilder& on(ConditionPtr when, A... actions) { return trigger(0, when, actions...); }
    // Only the first time after entering the state.
    template <class... A> StateBuilder& once(ConditionPtr when, A... actions) { return trigger(1, when, actions...); }

    StateDescriptor state;

private:
    template <class... A> StateBuilder& trigger(int times, ConditionPtr when, A... actions) {
        ActionPtr action;
        if constexpr (sizeof...(A) == 1) action = (actions, ...);
        else action = script::build::group(actions...);
        state.triggers.push_back({std::make_shared<Trigger>(Trigger{std::move(when), std::move(action), times}), times});
        return *this;
    }
};
''']
    for title, namespace, classes, pointer in (('Conditions', 'conditions', CONDITIONS, 'ConditionPtr'),
                                               ('Actions', 'actions', ACTIONS, 'ActionPtr')):
        out.append('// --- %s ---\n' % title)
        for name, fields in classes.values():
            function, plain = lower_first(name), [f for f in fields if f[0] != 'ActionList']
            has_list = len(plain) != len(fields)
            make = 'std::make_shared<%s::%s>' % (namespace, name)
            if name == 'PlayRandomSound':
                out.append('template <class... N> ActionPtr playRandomSound(N... sounds) {\n'
                           '    return %s(std::vector<std::wstring>{sounds...});\n}' % make); continue
            kinds = {'std::wstring': 'const wchar_t*'}
            params = ['%s %s' % (kinds.get(t, t), n) for t, n, _ in plain] + (['A... actions'] if has_list else [])
            args = ['ActionList{actions...}' if t == 'ActionList' else n for t, n, _ in fields]
            head = ('template <class... A> ' if has_list else 'inline ') + '%s %s(%s) {' % (pointer, function, ', '.join(params))
            body = 'return %s(%s);' % (make, ', '.join(args))
            one = '%s %s }' % (head, body)
            out.append(one if len(one) <= 118 else '%s\n    %s\n}' % (head, body))
        out.append('')
    write(os.path.join(SCRIPT, 'Builder.h'), '\n'.join(out) + '\n}  // namespace script::build\n')


def main():
    data = json.load(open(RAW, encoding='utf-8'))
    objects = {}
    def index(o):
        if isinstance(o, dict):
            if 'at' in o: objects.setdefault(o['at'], o)
            for v in o.values(): index(v)
        elif isinstance(o, list):
            for v in o: index(v)
    index(data['states'])

    folder = os.path.join(SCRIPT, 'data'); os.makedirs(folder, exist_ok=True)
    write_builder()
    files = {g[0]: [] for g in GROUPS}
    for name, o in data['states'].items():
        files[next(g for g, pattern, _ in GROUPS if re.search(pattern, name))].append((name, o))
    for group, _, title in GROUPS:
        out = ['// ' + title, NOTE + '#include "script/data/Data.h"', '', 'namespace script::data {',
               'using namespace script::build;', '', 'void add%s(GameScripts& scripts) {' % group,
               '    const StateAdder state{scripts};', '']
        for name, o in files[group]:
            head, calls = state(name, o, objects)
            if not calls: out += ['    ' + head[0] + ';', '']; continue
            out.append('    ' + head[0])
            row = ''
            settings = [c for c in calls if not c.head in ('.enter', '.on', '.once')]
            for c in settings:
                flat = c.flat()
                if row and len(row) + len(flat) + 8 > 116: out.append('        ' + row); row = ''
                row += flat
            if row: out.append('        ' + row)
            for c in calls:
                if c in settings: continue
                out += ['        ' + q for q in c.lines(8, 116, 1)]
            out[-1] += ';'
            out.append('')
        out[-1] = '}'
        out += ['', '}  // namespace script::data', '']
        write(os.path.join(folder, group + '.cpp'), '\n'.join(out))

    out = ['// Which states each type of character has, under the names its own scripts use.', NOTE + '#include "script/data/Data.h"',
           '', 'namespace script::data {', '', '// 0x420b20, 0x426980', 'void addAllDictionaries(GameScripts& scripts) {']
    for name, states in data['dicts'].items():
        out.append('    scripts.addDictionary(%s, {' % text(name))
        out += ['        {%s, %s},' % (text(k), text(v)) for k, v in states.items()]
        out += ['    });', '']
    out[-1] = '}'
    write(os.path.join(folder, 'Dictionaries.cpp'), '\n'.join(out + ['', '}  // namespace script::data', '']))

    names = [g[0] for g in GROUPS]
    write(os.path.join(folder, 'Data.h'), '''// The behaviour of every character. Each function adds the states of one group.
''' + NOTE + '''#pragma once
#include "script/Builder.h"

namespace script::data {

''' + ''.join('void add%s(GameScripts& scripts);\n' % n for n in names) + '''
void addAllStates(GameScripts& scripts);        // 0x42d170, 0x450810
void addAllDictionaries(GameScripts& scripts);  // 0x420b20, 0x426980

// state(L"NAME", L"animation").group(...)... : the finished state is added at the end of the statement.
class PendingState : public build::StateBuilder {
public:
    PendingState(GameScripts& scripts, const wchar_t* name, const wchar_t* animation)
        : StateBuilder(animation), scripts(scripts), name(name) {}
    ~PendingState() { scripts.add(name, std::move(state)); }
    PendingState(const PendingState&) = delete;
    PendingState& operator=(const PendingState&) = delete;

private:
    GameScripts& scripts;
    const wchar_t* name;
};

struct StateAdder {
    GameScripts& scripts;
    PendingState operator()(const wchar_t* name, const wchar_t* animation) const { return {scripts, name, animation}; }
};

}  // namespace script::data
''')
    write(os.path.join(folder, 'Data.cpp'), NOTE + '''#include "script/data/Data.h"

namespace script::data {

void addAllStates(GameScripts& scripts) {
''' + ''.join('    add%s(scripts);\n' % n for n in names) + '''}

}  // namespace script::data
''')
    print(', '.join('%s %d' % (g, len(v)) for g, v in files.items()), '| dictionaries', len(data['dicts']))


if __name__ == '__main__': main()
