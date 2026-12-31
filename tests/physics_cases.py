"""Makes random physics cases and runs the ORIGINAL physics code on them in the isolated emulator.
Usage (with the emulator's python): physics_cases.py OUTPUT_FOLDER   writes physics_cases.txt and physics_original.txt
Then: physics_test OUTPUT_FOLDER/physics_cases.txt > rebuilt.txt   and compare rebuilt.txt with physics_original.txt."""
import os, random, struct, sys
sys.path.insert(0, os.environ.get('RE_SCRIPTS', '.'))
from emu import *

random.seed(2011)
e = Emu(fill=0); e.static_init(False); u = e.u
R = e.r32
def W(a, *v): u.mem_write(a, b''.join(struct.pack('<I', x & 0xffffffff) for x in v))
def bits(f): return struct.unpack('<I', struct.pack('<f', f))[0]
def number(b): return struct.unpack('<f', struct.pack('<I', b))[0]
def signed(v): return v - (1 << 32) if v >> 31 else v
EAX, EBX, EDX, ESI, EDI = UC_X86_REG_EAX, UC_X86_REG_EBX, UC_X86_REG_EDX, UC_X86_REG_ESI, UC_X86_REG_EDI
u.reg_write(UC_X86_REG_FPCW, 0x007f)        # 24-bit precision, as Direct3D 9 sets it

def call(f, args=(), **regs):
    r = e.call(f, args, ecx=regs.get('ecx', 0), regs={k: v for k, v in regs.get('regs', {}).items()})
    assert not e.err, e.err
    return r

cases, results = [], []
for number_of_case in range(int(sys.argv[2]) if len(sys.argv) > 2 else 250):
    rows, columns = random.randint(5, 14), random.randint(5, 16)
    solid = random.choice([.05, .15, .3])
    tiles = ''.join(random.choices('.#^~x', [1 - solid, solid, .08, .06, .03])[0] for _ in range(rows * columns))
    if number_of_case % 3 == 0:             # an ordinary room: floor and walls around empty space
        tiles = ''.join('#' if r in (0, rows - 1) or c in (0, columns - 1) else tiles[r * columns + c]
                        for r in range(rows) for c in range(columns))
    m = e.alloc(0x40)
    call(0x49b790, (m, rows), ecx=columns, regs={EDX: 32})
    first = R(m + 0x1c)
    for i, t in enumerate(tiles):
        u.mem_write(first + i * 0x1c + 0x10, bytes([t == '#', t == '^']))
        W(first + i * 0x1c + 0x14, 1 if t == 'x' else 0)
        u.mem_write(first + i * 0x1c + 0x18, bytes([t == '~', 0, 0]))
    b = e.alloc(0x80); W(b, 0x577f44); W(b + 8, 0x57966c)
    call(0x4c5420, ecx=b + 8)
    half, feet, height = random.choice([(16, 12, 32), (10, 6, 56), (30, 26, 60), (8, 8, 16), (13, 9, 45)])
    gravity = random.choice([0, 600, 1200.5, 2000]); friction = random.choice([0, 300, 1500.25])
    limits = random.choice([(200, 500), (150.5, 900), (3e38, 3e38)])
    bounce = random.choice([(0, 0), (-.5, -.5), (-1, -.3)]); fall = random.choice([0, 0, 50])
    W(b + 4, m); u.mem_write(b + 0x5c, b'\1'); W(b + 0x60, half, feet, height)
    W(b + 0x6c, *map(bits, (*bounce, fall))); W(b + 0x14, bits(0)); W(b + 0x30, bits(gravity))
    W(b + 0x24, bits(friction)); W(b + 0x20, bits(limits[0])); W(b + 0x3c, bits(limits[1]))
    line = [rows, columns, tiles, half, feet, height] + ['%08x' % bits(v) for v in (gravity, friction, *limits, *bounce, fall)]
    ops = []
    subject = e.alloc(0x740); W(subject + 0x234, b)     # 0x483a10 takes the character, not the body
    dt = bits(random.choice([1 / 60, 1 / 30, .0101]))
    def add(op, *a): ops.append([op] + list(a))
    add('S', random.randint(40, columns * 32 - 40), random.randint(70, rows * 32 - 40))
    for _ in range(70):
        k = random.random()
        if k < .55: add('U', '%08x' % dt)
        elif k < .60: add('U', '%08x' % bits(random.uniform(0, .034)))
        elif k < .72: add('V', '%08x' % bits(random.uniform(-450, 450)), '%08x' % bits(random.uniform(-700, 700)))
        elif k < .77: add('F', '%08x' % bits(random.uniform(-9000, 9000)), '%08x' % bits(random.uniform(-9000, 9000)))
        elif k < .82: add('J', '%08x' % bits(random.uniform(-900, -100)))
        elif k < .87: add('M', random.randint(-60, 60), random.randint(-60, 60))
        elif k < .89: add('S', random.randint(-20, columns * 32 + 20), random.randint(-20, rows * 32 + 20))
        elif k < .92: add('D')
        elif k < .94: add('L')
        elif k < .97: add('B')
        else: add('N')
    for op in ops:
        k = op[0]
        if k == 'U': call(0x47ebd0, (int(op[1], 16),), regs={ESI: b})
        elif k == 'S': call(0x47ec90, op[1:], regs={EAX: b})
        elif k == 'M': call(0x487260, (int(number(R(b + 0xc))) + op[1], int(number(R(b + 0x28))) + op[2]), regs={EAX: b})
        elif k == 'D': call(0x4871b0, regs={EBX: b})
        elif k == 'L': call(0x483a10, regs={EAX: subject})
        elif k == 'B': call(0x487a60, regs={EDI: b})
        elif k == 'N': call(0x487bd0, regs={EDI: b})
        elif k == 'V': W(b + 0x10, int(op[1], 16)); W(b + 0x2c, int(op[2], 16))
        elif k == 'F': W(b + 0x18, int(op[1], 16)); W(b + 0x34, int(op[2], 16))
        elif k == 'J': u.mem_write(b + 0x78, b'\0\0'); W(b + 0x2c, int(op[1], 16))
        flags = u.mem_read(b + 0x78, 5)
        asks = [call(f, regs={r: b}) & 1 for f, r in ((0x487580, EAX), (0x487720, EAX), (0x4878c0, EAX), (0x4872d0, ESI),
                                                     (0x487360, EAX), (0x4873c0, EDI), (0x487420, EDI))]
        results.append('%s %08x %08x %08x %08x %s %s' % (k, R(b + 0xc), R(b + 0x28), R(b + 0x10), R(b + 0x2c),
                       ''.join(str(int(f != 0)) for i, f in enumerate(flags) if i != 2), ''.join(map(str, asks))))
    line += [len(ops)] + [x for op in ops for x in op]
    cases.append(' '.join(map(str, line)))
open(sys.argv[1] + '/physics_cases.txt', 'w', newline='\n').write('\n'.join(cases) + '\n')
open(sys.argv[1] + '/physics_original.txt', 'w', newline='\n').write('\n'.join(results) + '\n')
print(len(cases), 'cases,', len(results), 'steps')
