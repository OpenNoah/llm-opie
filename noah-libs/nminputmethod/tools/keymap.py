#!/usr/bin/env python3
"""keymap.py ELF START END TABLE NBYTES ENTSZ KEYOFF BOOLOFF  (needs mipsel-linux-objdump in PATH)
Emulate the constant stores of a static initialiser (straight line, the a0==1 path) and
print the T_NMSoftKeymap table: QRect(x, y, w, h), bools at BOOLOFF.., ushort key at KEYOFF."""
import sys, subprocess, re, os
elf, start, end, table, nbytes, entsz, keyoff, booloff = sys.argv[1:9]
start, end, table, nbytes, entsz, keyoff, booloff = [int(x, 0) for x in (start, end, table, nbytes, entsz, keyoff, booloff)]
out = subprocess.run(['python3', os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../../../np1501/scripts/mipsdis.py'), elf, hex(start), hex(end)],
                     capture_output=True, text=True).stdout
R = {'zero': 0, 'a0': 1, 's8': 1}
mem = {}
def val(r): return R.get(r)
for line in out.splitlines():
    m = re.match(r'\s*([0-9a-f]+):\s+(\S+)\s*([^;]*)(;.*)?', line)
    if not m: continue
    op, args, cmt = m.group(2), [a.strip() for a in m.group(3).split(',') if a.strip()], m.group(4) or ''
    def imm(s): return int(s, 0)
    try:
        if op == 'li': R[args[0]] = imm(args[1]) & 0xffffffff
        elif op == 'lui': R[args[0]] = (imm(args[1]) << 16) & 0xffffffff
        elif op == 'ori' and val(args[1]) is not None: R[args[0]] = val(args[1]) | imm(args[2])
        elif op == 'addiu' and val(args[1]) is not None: R[args[0]] = (val(args[1]) + imm(args[2])) & 0xffffffff
        elif op == 'move': R[args[0]] = val(args[1])
        elif op == 'lw' and 'L 0x' in cmt: R[args[0]] = int(re.search(r'L (0x[0-9a-f]+)', cmt).group(1), 16)
        elif op in ('sw', 'sh', 'sb'):
            mm = re.match(r'(-?\w+)\((\w+)\)', args[1]); off, base = imm(mm.group(1)), mm.group(2)
            if val(base) is None or val(args[0]) is None: continue
            a = (val(base) + off) & 0xffffffff; n = {'sw': 4, 'sh': 2, 'sb': 1}[op]
            v = val(args[0])
            for i in range(n): mem[a + i] = (v >> (8 * i)) & 0xff
        elif op == 'lw' and args[1].endswith('(sp)'): pass
        elif op in ('lw', 'lhu', 'lh', 'lbu', 'lb', 'jalr', 'addu', 'subu', 'sll', 'andi'):
            if args and op != 'jalr': R[args[0]] = None
    except Exception as e:
        pass
def rd(a, n, signed=False):
    v = sum(mem.get(a + i, 0) << (8 * i) for i in range(n))
    if signed and v >> (8 * n - 1): v -= 1 << (8 * n)
    return v
for e in range(nbytes // entsz):
    b = table + e * entsz
    x1, y1, x2, y2 = (rd(b + 4 * i, 4, True) for i in range(4))
    bools = [rd(b + booloff + i, 1) for i in range(3)]
    print('%2d QRect( %d, %d, %d, %d ) bools=%s key=0x%04x' % (e, x1, y1, x2 - x1 + 1, y2 - y1 + 1, bools, rd(b + keyoff, 2)))
