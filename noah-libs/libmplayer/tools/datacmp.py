#!/usr/bin/env python3
"""datacmp.py VENDOR OURS [OUT]

Compare initialised data objects with the vendor library, word by word. A word that carries
a dynamic relocation (in either library) is compared by its target (Elf.ptrdesc: symbol,
named dynamic symbol, or the string for pointers into .rodata; pointers into .data are only
checked to be pointers). Other bytes must be equal.

- exported objects: by name; a size difference is reported as "size".
- static objects (no vendor symbols): placed by their offset from the nearest exported object
  before/after them in the same section; if neither position matches, searched within
  +-WINDOW bytes, and finally (no relocations involved) anywhere in the vendor section.
  .bss/.sbss objects are counted but cannot be compared.

Output lines: <class> <kind> <name> <section> <size> <vendor addr> <our addr> [<how>]
  class: identical, differ, size, missing; how: pred, near, moved
"""
import collections
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elfinfo import Elf  # noqa: E402

V, O = sys.argv[1:3]
OUT = sys.argv[3] if len(sys.argv) > 3 else 'sweep-data.txt'
WINDOW = int(os.environ.get('WINDOW', '0x400'), 0)
v, o = Elf(V), Elf(O)


def ndiff(va, oa, size):
    d = 0
    for i in range(0, size - size % 4, 4):
        rv, ro = (va + i) in v.rel, (oa + i) in o.rel
        if rv or ro:
            if rv != ro or v.ptrdesc(va + i) != o.ptrdesc(oa + i):
                d += 1
        elif v.read(va + i, 4) != o.read(oa + i, 4):
            d += 1
    t = size % 4
    if t and v.read(va + size - t, t) != o.read(oa + size - t, t):
        d += 1
    return d


out = []
stat = collections.Counter()

# exported objects
for n, (a, sz, t) in sorted(o.dyn.items()):
    if t != 'OBJECT' or n not in v.dyn:
        continue
    va, vs, _ = v.dyn[n]
    sec = o.sec(a)[0]
    if vs != sz:
        cls = 'size'
    else:
        cls = 'identical' if ndiff(va, a, sz) == 0 else 'differ'
    stat[('exported', cls)] += 1
    out.append('%s exported %s %s %d/%d %x %x' % (cls, n, sec, vs, sz, va, a))

# static objects
glob = [i for i, x in enumerate(o.objs)
        if x[2] != 'LOCAL' and x[3] in v.dyn and v.dyn[x[3]][1] == x[1]]
vsec = {}
for k in range(len(glob) - 1):
    i, j = glob[k], glob[k + 1]
    A, B = o.objs[i], o.objs[j]
    if o.sec(A[0])[0] != o.sec(B[0])[0]:
        continue
    for m in range(i + 1, j):
        a, s, b, n = o.objs[m]
        if b != 'LOCAL' or s == 0:
            continue
        sec = o.sec(a)[0]
        if sec in ('.bss', '.sbss'):
            stat[('static', 'bss (not comparable)')] += 1
            continue
        fw = v.dyn[A[3]][0] + (a - A[0])
        bw = v.dyn[B[3]][0] - (B[0] - a)
        best = min((ndiff(c, a, s), c, 'pred') for c in (fw, bw))
        if best[0]:
            for base in (fw, bw):
                for d in range(-WINDOW, WINDOW + 4, 4):
                    c = base + d
                    if not v.sec(c) or v.sec(c)[0] != sec:
                        continue
                    if ndiff(c, a, s) == 0:
                        best = (0, c, 'near')
                        break
                if best[0] == 0:
                    break
        if best[0] and not any((a + i) in o.rel for i in range(0, s, 4)):
            if sec not in vsec:
                vsec[sec] = v.secdata(sec)
            base, blob = vsec[sec]
            data = o.read(a, s)
            i = blob.find(data)
            while i >= 0 and (base + i) % 4 and s >= 4:
                i = blob.find(data, i + 1)
            if i >= 0:
                best = (0, base + i, 'moved')
        cls = 'identical' if best[0] == 0 else 'differ'
        stat[('static', cls)] += 1
        out.append('%s static %s %s %d %x %x %s' % (cls, n, sec, s, best[1], a, best[2]))

open(OUT, 'w').write('\n'.join(out) + '\n')
for k in sorted(stat):
    print('%s %s: %d' % (k[0], k[1], stat[k]))
print('(%s)' % OUT)
