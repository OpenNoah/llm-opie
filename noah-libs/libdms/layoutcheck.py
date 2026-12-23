#!/usr/bin/env python3
"""layoutcheck.py OBJECT LIBRARY: compare the virtual tables of OBJECT (layoutcheck.o, 32-bit
MIPS) with those of the vendor's LIBRARY: same length, same function in every slot."""
import struct
import sys


def load(path):
    b = open(path, 'rb').read()
    f = '<16sHHIIIIIHHHHHH'
    h = struct.unpack_from(f, b, 0)
    secs = []
    for i in range(h[12]):
        secs.append(list(struct.unpack_from('<10I', b, h[6] + i * h[11])))
    syms = {}
    rels = {}
    words = {}
    for s in secs:
        if s[1] in (2, 11):  # SHT_SYMTAB, SHT_DYNSYM
            strs = secs[s[6]]
            t = []
            for o in range(s[4], s[4] + s[5], 16):
                n, v, z, info, _, x = struct.unpack_from('<IIIBBH', b, o)
                e = b.index(b'\0', strs[4] + n)
                t.append((b[strs[4] + n:e].decode('latin1'), v, z, info & 15, x))
            syms[secs.index(s)] = t
    return b, h[1], secs, syms


def tables(path):
    b, kind, secs, syms = load(path)
    k = next(i for i in syms if (secs[i][1] == 2) == (kind == 1))
    t = syms[k]
    byaddr = {}
    for n, v, z, ty, x in t:
        if ty == 2 and x and kind != 1:
            # one address, several names: keep the first of the complete-object ones
            old = byaddr.get(v)
            if old is None or 'C2E' in old or 'D2E' in old:
                byaddr[v] = n
    rel = {}
    for i, s in enumerate(secs):
        if s[1] == 9:  # SHT_REL
            for o in range(s[4], s[4] + s[5], 8):
                a, info = struct.unpack_from('<II', b, o)
                rel[(s[7] if kind == 1 else 0, a)] = info >> 8
    out = {}
    for n, v, z, ty, x in t:
        if not n.startswith('_ZTV') or not x or x >= 0xff00:
            continue
        s = secs[x]
        r = []
        for q in range(0, z, 4):
            a = v + q
            w = struct.unpack_from('<I', b, s[4] + (a if kind == 1 else a - s[3]))[0]
            y = rel.get((x if kind == 1 else 0, a))
            if y and t[y][0]:
                r.append(t[y][0])
            elif y and t[y][3] == 3:
                r.append('section+%x' % w)
            else:
                r.append(byaddr.get(w, w) if kind != 1 else w)
        out[n] = r
    return out


def main():
    ours, theirs = tables(sys.argv[1]), tables(sys.argv[2])
    bad = same = 0
    for n in sorted(ours):
        if n not in theirs:
            print('not in the library:', n)
            continue
        a, b = ours[n], theirs[n]
        d = [(i * 4, x, y) for i, (x, y) in enumerate(zip(a, b)) if x != y]
        if d or len(a) != len(b):
            bad += 1
            print('%s: %d slots, vendor %d, %d different' % (n, len(a), len(b), len(d)))
            for i, x, y in d[:6]:
                print('  %4d %s | %s' % (i, x, y))
        else:
            same += 1
    print('%d virtual tables identical, %d different' % (same, bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
