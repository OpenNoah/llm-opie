#!/usr/bin/env python3
"""staticcmp.py VENDOR OURS FDIFF [OUT]

Compare our static (local) functions with the vendor library, which has no static symbols.

1. Each static function is placed in the vendor by its offset from the nearest exported
   function before it ("fw") and after it ("bw") that exist in both libraries.
2. It is compared there with fdiff.sh's strict normalised diff (tools/fdiffa.sh).
3. If neither position gives an identical result, the TOPK best positions within +-WINDOW
   bytes are found by comparing instruction words with their immediates masked, and each is
   checked with the strict diff; the smallest result is kept. This catches functions that
   moved because something between the anchors changed size.

Output lines: <class> <strict lines> <masked lines> <name> <vendor addr> <our addr> <object>
  identical   strict diff empty
  addr-only   differs only in string notes and memory offsets (layout)
  differ      everything else (vendor edits, or same-size siblings the search confused)
"""
import collections
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elfinfo import Elf  # noqa: E402

V, O, FDIFF = sys.argv[1:4]
OUT = sys.argv[4] if len(sys.argv) > 4 else 'sweep-static.txt'
WINDOW = int(os.environ.get('WINDOW', '0x6000'), 0)
TOPK = int(os.environ.get('TOPK', '6'))
JOBS = int(os.environ.get('P', '8'))
FDA = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fdiffa.sh')
MAP = os.environ.get('MAP')       # optional linker map of OURS, for the object column

v, o = Elf(V), Elf(O)


def diff_lines(va, oa, size):
    p = subprocess.run([FDA, FDIFF, V, '%x' % va, '%x' % (va + size), O, '%x' % oa,
                        '%x' % (oa + size)], capture_output=True, text=True).stdout
    return [l for l in p.splitlines() if l[:1] in '<>']


def masked(lines):
    """Diff size after dropping string notes and memory offsets (layout-only changes)."""
    k = collections.Counter()
    for l in lines:
        t = re.sub(r' ; =.*', '', l[2:].rstrip())
        t = re.sub(r'-?\d+\(', 'N(', t)
        k[t] += 1 if l[0] == '<' else -1
    return sum(abs(x) for x in k.values())


def mask(w):
    op = w >> 26
    if op in (0, 0x1c):
        return w
    if op in (2, 3):
        return w & 0xfc000000
    return w & 0xffff0000


vt, vb = v.secdata('.text')
ot, ob = o.secdata('.text')
vm = [mask(int.from_bytes(vb[i:i + 4], 'little')) for i in range(0, len(vb), 4)]
om = [mask(int.from_bytes(ob[i:i + 4], 'little')) for i in range(0, len(ob), 4)]

# candidates
cands = []
glob = [i for i, f in enumerate(o.funcs) if f[2] != 'LOCAL' and f[3] in v.dyn]
for k in range(len(glob) - 1):
    i, j = glob[k], glob[k + 1]
    A, B = o.funcs[i], o.funcs[j]
    for m in range(i + 1, j):
        a, s, b, n = o.funcs[m]
        if b != 'LOCAL' or s == 0:
            continue
        cands.append(dict(name=n, oa=a, size=s, fw=v.dyn[A[3]][0] + (a - A[0]),
                          bw=v.dyn[B[3]][0] - (B[0] - a)))


def search(r):
    n = r['size'] // 4
    o0 = (r['oa'] - ot) // 4
    sig = om[o0:o0 + n]
    sc = set()
    for base in {r['fw'], r['bw']}:
        b0 = (base - vt) // 4
        for d in range(-WINDOW // 4, WINDOW // 4 + 1):
            i = b0 + d
            if 0 <= i and i + n <= len(vm):
                sc.add((sum(1 for x, y in zip(sig, vm[i:i + n]) if x == y), vt + 4 * i))
    return [a for _, a in sorted(sc, reverse=True)[:TOPK]]


def one(r):
    best = None
    tried = []
    for va in [r['fw'], r['bw']]:
        if va in tried:
            continue
        tried.append(va)
        L = diff_lines(va, r['oa'], r['size'])
        key = (masked(L), len(L), va)
        best = key if best is None or key < best else best
        if not L:
            break
    if best[1]:
        for va in search(r):
            if va in tried:
                continue
            L = diff_lines(va, r['oa'], r['size'])
            key = (masked(L), len(L), va)
            best = min(best, key)
            if not L:
                break
    return r, best


objof = None
if MAP and os.path.exists(MAP):
    import bisect
    secs = []
    for l in open(MAP):
        m = re.match(r'\s*\.text\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+)', l)
        if m:
            secs.append((int(m.group(1), 16), m.group(3)))
    secs.sort()
    starts = [s[0] for s in secs]

    def objof(a):
        i = bisect.bisect_right(starts, a) - 1
        return secs[i][1] if i >= 0 else '?'

stat = collections.Counter()
with ThreadPoolExecutor(JOBS) as ex, open(OUT, 'w') as f:
    for r, (m, n, va) in ex.map(one, cands):
        cls = 'identical' if n == 0 else 'addr-only' if m == 0 else 'differ'
        stat[cls] += 1
        f.write('%s %d %d %s %x %x %s\n' % (cls, n, m, r['name'], va, r['oa'],
                                           objof(r['oa']) if objof else '-'))
print('static functions: %d; identical %d, addr-only %d, differ %d (%s)' % (
    len(cands), stat['identical'], stat['addr-only'], stat['differ'], OUT))
