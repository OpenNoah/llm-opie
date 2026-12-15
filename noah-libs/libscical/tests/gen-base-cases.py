#!/usr/bin/env python3
"""Writes the base-formatter and base-parser case file for basetest.c to stdout: 1272 'f' lines
(values: edge values and seeded random ones, all three bases) and 5454 'e' lines (strings)."""
import itertools, random, struct
def b(d): return '%016x' % struct.unpack('<Q', struct.pack('<d', d))[0]
rnd = random.Random(5)
vals = [0.0, 1.0, -1.0, 2.5, -2.5, 0.5, 255.0, 256.0, 1e6, 1e15, 1e16, 2.0**53, 2.0**63,
        -2.0**31, 3.5e9, 123456.789, 0.1, 1/3.0, 1e-5, 1e20, 1e300, -1e300, float('inf'),
        float('nan')]
for _ in range(400):
    vals.append(rnd.uniform(-10, 10) * 10.0 ** rnd.randint(-6, 20))
for v in vals:
    for f in ('CalcDouble2Str2', 'CalcDouble2Str8', 'CalcDouble2Str16'):
        print('f %s %s' % (f, b(v)))
alph = '0123456789abcdefABCDEFxX-+ .gz'
for n in range(0, 6):
    for _ in range(300):
        s = ''.join(rnd.choice(alph) for _ in range(rnd.randint(0, n + 1)))
        for f in ('CalcStr2Double2', 'CalcStr2Double8', 'CalcStr2Double16'):
            print('s %s %s' % (f, s))
for s in ['1010', '-1010', '777', '-17', '7fff', '-FF', 'ff', '1f', '0', '-0', '',
          '10000000000000000000000000000000000000000000000000000000000000001', '-', '0x1F', '1 0', '9', '12']:
    for f in ('CalcStr2Double2', 'CalcStr2Double8', 'CalcStr2Double16'):
        print('s %s %s' % (f, s))
