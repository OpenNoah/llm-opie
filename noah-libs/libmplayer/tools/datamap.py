#!/usr/bin/env python3
"""datamap.py VENDOR OURS MIPSDIS SWEEP SWEEP_STATIC [OUT]

Build a vendor -> ours data address map from the functions that match (sweep.txt: 0 lines;
sweep-static.txt: identical/addr-only). The two disassemblies of such a pair have the same
instructions, so every memory operand off a GOT page register (and every `addiu r,page,off`)
names the same object in both: pair the effective addresses. Each vendor address is then
described by our symbol + offset.

Output lines: <vendor addr> <our addr> <our symbol>+<off> <count of uses>
"""
import bisect
import collections
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elfinfo import Elf  # noqa: E402

V, O, MIPSDIS, SWEEP, SWEEPS = sys.argv[1:6]
OUT = sys.argv[6] if len(sys.argv) > 6 else 'datamap.txt'
JOBS = int(os.environ.get('P', '8'))

o = Elf(O)
v = Elf(V)
pairs = []          # (vendor start, vendor stop, our start, our stop)
for l in open(SWEEP):
    n, name = l.split()
    if n == '0' and name in v.dyn and name in o.dyn:
        va, vs, _ = v.dyn[name]
        oa, os_, _ = o.dyn[name]
        pairs.append((va, va + vs, oa, oa + os_))
osz = {a: s for a, s, b, n in o.funcs}
for l in open(SWEEPS):
    p = l.split()
    if p[0] in ('identical', 'addr-only'):
        va, oa = int(p[4], 16), int(p[5], 16)
        pairs.append((va, va + osz[oa], oa, oa + osz[oa]))

LINE = re.compile(r'([0-9a-f]+): (\S+)\s+(\S*)\s*(;.*)?$')


def dis(elf, a, b):
    out = subprocess.run(['python3', MIPSDIS, elf, '%x' % a, '%x' % b], capture_output=True,
                         text=True).stdout
    r = []
    for l in out.splitlines():
        m = LINE.match(l)
        if m:
            r.append((m.group(2), m.group(3), m.group(4) or ''))
    return r


def addrs(ins):
    """effective data addresses, per instruction index"""
    page = {}
    res = {}
    for i, (op, args, note) in enumerate(ins):
        a = args.split(',')
        m = re.match(r'; L (0x[0-9a-f]+)', note)
        if op == 'lw' and m:
            page[a[0]] = int(m.group(1), 16)
            continue
        mm = re.match(r'(-?\d+)\((\w+)\)$', a[-1]) if a else None
        if mm and mm.group(2) in page:
            res[i] = (page[mm.group(2)] + int(mm.group(1))) & 0xffffffff
        elif op == 'addiu' and len(a) == 3 and a[1] in page:
            res[i] = (page[a[1]] + int(a[2], 0)) & 0xffffffff
        if a and a[0] in page and not (mm and op.startswith('s')):
            del page[a[0]]
        if op in ('jalr', 'jal', 'bal'):
            for r in ('v0', 'v1', 'a0', 'a1', 'a2', 'a3') + tuple('t%d' % k for k in range(10)):
                page.pop(r, None)
    return res


def one(p):
    vi, oi = dis(V, p[0], p[1]), dis(O, p[2], p[3])
    if len(vi) != len(oi):
        return []
    av, ao = addrs(vi), addrs(oi)
    return [(av[i], ao[i]) for i in av if i in ao]


cnt = collections.Counter()
with ThreadPoolExecutor(JOBS) as ex:
    for r in ex.map(one, pairs):
        cnt.update(r)

syms = sorted((a, s, n) for a, s, b, n in o.objs if s)
starts = [s[0] for s in syms]


def desc(a):
    i = bisect.bisect_right(starts, a) - 1
    if i >= 0 and syms[i][0] <= a < syms[i][0] + max(syms[i][1], 1):
        return '%s+%d' % (syms[i][2], a - syms[i][0])
    s = o.sec(a)
    return '?%s' % (s[0] if s else '')


best = {}
for (va, oa), c in cnt.items():
    if va not in best or c > best[va][1]:
        best[va] = (oa, c)
with open(OUT, 'w') as f:
    for va in sorted(best):
        oa, c = best[va]
        f.write('%x %x %s %d\n' % (va, oa, desc(oa), c))
print('%d vendor data addresses mapped from %d function pairs (%s)' % (len(best), len(pairs),
                                                                       OUT))
