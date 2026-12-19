#!/usr/bin/env python3
"""Writes the CalcStr2Double case file used by run-diff.sh to stdout.
All strings of length 1..3 over an alphabet of 15 characters (incl. the digit-group
separator ' and the exponent marker /, both handled by the vendor), the edge cases of the grammar
(spaces, ',', exponent forms, overflow, underflow), and 4000 seeded random strings."""
import itertools
import random

ALPHA = ['0', '1', '.', '-', '+', 'e', 'E', 'a', ' ', 'x', 'd', '9', '5', "'", '/']
EDGE = ['1e5x', '12e3e', '1.5e-3', '1e+400', '1e-400', '0x1A', '1 2', '12 ', ' 12',
        'inf', 'nan', '-.5', '+7', '3.14159265358979323846264338327950288', '1 9',
        '1 . 5', '1e 5', '1e5 ', '1e5.', '1e5e', '1e--5', '1e+-5', '1e3 4', '1,000', '1,5',
        '1.5E+30', '1.5E-30', '123456789012345678', '1e308', '1e309', '1e-320', '4.9e-324',
        '-e', '+e', '-e5', '-ea', '.e5', 'e.5', '1ee', '-0', '-00', '-.0e21',
        "1'234'567", "1'234.5", "'1", "1'", '1/5', '1/-5', '2.5/3', '/5', '1/', '1e5/2',
        "1'2'3e1'0", '1/+3', '12/05', '-1/2']
out = []
for n in (1, 2, 3):
    for t in itertools.product(ALPHA, repeat=n):
        out.append('s CalcStr2Double ' + ''.join(t))
out += ['s CalcStr2Double ' + e for e in EDGE]
rnd = random.Random(4242)
A = "0123456789.,+-eE x a'/"
for _ in range(4000):
    n = rnd.randint(1, 7)
    s = ''.join(rnd.choice(A) for _ in range(n))
    # an exponent of 65536 or more never ends in the vendor (16-bit loop counter)
    if sum(ch.isdigit() for ch in s) > 4 and ('e' in s.lower() or '/' in s):
        s = s[:-2]
    out.append('s CalcStr2Double ' + s)
for n in range(0, 46):
    out.append('s CalcStr2Double 1e%d' % n)
    out.append('s CalcStr2Double 2.5e%d' % n)
    out.append('s CalcStr2Double 1e-%d' % n)
    out.append('s CalcStr2Double 7.1e-%d' % n)
print('\n'.join(out))
