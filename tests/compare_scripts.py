"""Checks the output of tests/script_test.cpp against the behaviour data dumped from the original.

    py tests/compare_scripts.py out.json scripts_raw.json [exact.json]

scripts_raw.json has floats rounded to six digits; exact.json (optional) is a second dump with all 32 bits.
Prints every difference and ends with exit code 1 if there is one. Lists what is left out of the comparison.
"""
import json, struct, sys

ours = json.load(open(sys.argv[1], encoding='utf-8'))
count = {'values': 0, 'triggers': 0, 'objects': 0}
problems, skipped = [], set()


def fail(path, a, b): problems.append('%s: ours %s, original %s' % ('/'.join(map(str, path)), str(a)[:90], str(b)[:90]))


def check(path, ok, a, b):
    count['values'] += 1
    if not ok: fail(path, a, b)


def index(o, table, key):
    if isinstance(o, dict):
        if key in o and 'cls' in o: table.setdefault(o[key], o)
        for v in o.values(): index(v, table, key)
    elif isinstance(o, list):
        for v in o: index(v, table, key)
    return table


class Dump:
    def __init__(self, path, exact):
        self.data = json.load(open(path, encoding='utf-8')); self.exact = exact
        self.objects = index(self.data['states'], {}, 'id' if exact else 'at')

    def value(self, path, a, b):
        """a: our value; b: the original's"""
        if isinstance(a, str): return check(path, a == b, a, b)
        if a[0] == 'b':
            if self.exact: theirs = [(b[1] >> 8 * i) & 255 for i in range(len(a) - 1)]
            else: theirs = [int(x) if x.isdigit() else x for x in b[2:].split('.')[:len(a) - 1]]
            return check(path, a[1:] == theirs, a, b)
        if self.exact: return check(path, a == b, a, b)
        signed = struct.unpack('<i', struct.pack('<I', a[1]))[0]
        real = struct.unpack('<f', struct.pack('<I', a[1]))[0]
        ok = signed == b or (isinstance(b, float) and round(real, 6) == b) or (real == b == 0)
        check(path, ok, (signed, real), b)

    def items(self, v):
        out = []
        for x in v['list']:
            if isinstance(x, dict) and 'node' in x: x = x['node']
            out.append(x[0][1] if isinstance(x, list) and len(x) == 1 else x)
        return out

    def object(self, path, a, b):
        if b == 'b:0.?.4.16':       # misread by the dump tool: only the exact dump can check it
            skipped.add('/'.join(map(str, path)) + ' (condition misread in this dump: ours is %s %s)' % (a['cls'], a['f'])); return
        if 'ref' in b: b = self.objects[b['ref']]
        count['objects'] += 1
        cls = b['cls'].split('<')[0]
        path = path + [cls]
        check(path, a['cls'] == cls, a['cls'], cls)
        if a['cls'] != cls: return
        if cls.endswith('PlayRandomSound'):
            buffer = [v for _, v in b['f'] if isinstance(v, dict)][-1]
            theirs = [x[1] for x in buffer['f']] if 'f' in buffer else self.items(buffer)
            theirs = [x for x in theirs if isinstance(x, str)]
            check(path, a['f'][0][1]['vector'] == theirs, a['f'], theirs); return
        fa, fb = a['f'], b['f']
        check(path, [x[0] for x in fa] == [x[0] for x in fb], [x[0] for x in fa], [x[0] for x in fb])
        for (offset, va), (_, vb) in zip(fa, fb): self.any(path + [offset], va, vb)

    def any(self, path, a, b):
        if isinstance(a, dict) and 'list' in a: self.list(path, a['list'], self.items(b), self.object)
        elif isinstance(a, dict): self.object(path, a, b)
        else: self.value(path, a, b)

    def list(self, path, a, b, each):
        check(path, len(a) == len(b), len(a), len(b))
        for i, (x, y) in enumerate(zip(a, b)): each(path + [i], x, y)

    def trigger(self, path, a, b):
        trigger, remaining = b[0][1], b[1][1]
        if 'ref' in trigger: trigger = self.objects[trigger['ref']]
        f = dict(map(tuple, trigger['f']))
        count['triggers'] += 1
        self.object(path + ['condition'], a[0], f[0])
        self.object(path + ['action'], a[1], f[4])
        number = lambda v: v[1] if isinstance(v, list) else v
        check(path + ['times'], (a[2], a[3]) == (number(f[8]), number(remaining)), a[2:], (f[8], remaining))

    def compare(self):
        for key in ('states', 'dicts'):
            check([key], sorted(ours[key]) == sorted(self.data[key]), len(ours[key]), len(self.data[key]))
        for name, a in ours['states'].items():
            b = self.data['states'].get(name)
            if b is None: continue
            fa, fb = dict(map(tuple, a)), dict(map(tuple, b['f']))
            check([name], list(fa) == list(fb), list(fa), list(fb))
            for offset, va in fa.items():
                path, vb = [name, offset], fb[offset]
                if name == 'NOT_DEFINED' and offset in (0, 4, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72):
                    skipped.add('NOT_DEFINED: numbers never set by the original, in no dictionary'); continue
                if offset == 76:
                    nodes = [x['node'] if isinstance(x, dict) else x for x in vb['list']]
                    self.list(path, va, nodes, self.trigger)
                elif offset == 160: self.list(path, va, self.items(vb), self.value)
                else: self.any(path, va, vb)
        for name, a in ours['dicts'].items(): check([name], a == self.data['dicts'].get(name), a, self.data['dicts'].get(name))


for number, path in enumerate(sys.argv[2:4]):
    count.update(dict.fromkeys(count, 0)); problems.clear(); skipped.clear()
    Dump(path, number == 1).compare()
    print('%s: %d states, %d dictionaries, %d triggers, %d objects, %d values compared: %d differences'
          % (['rounded dump', 'exact dump'][number], len(ours['states']), len(ours['dicts']), count['triggers'],
             count['objects'], count['values'], len(problems)))
    for s in sorted(skipped): print('  not compared:', s)
    for p in problems[:40]: print('  ', p)
    if problems: sys.exit(1)
