#!/usr/bin/env python3
"""Model of the vendor CalcStr2Double (libsciparser.so), from its disassembly
(0x1cf8..0x204c). States: 0 start, 1 integer digits, 2 fraction digits (after '.' or ','),
3 after 'e', 4 exponent digits. The value is accumulated as the vendor does (Horner for the
integer digits, k-th fraction digit divided by 10 k times, sign for a nonzero value, then
repeated multiplication or division by 10 for the exponent). Used to check sciparser.c.

Usage: str2d_model.py <vendor-output-file>
  The file is the output of `numh` for "s CalcStr2Double ..." cases; prints the mismatches.
"""
import re
import struct
import sys


def parse(s):
    st = 0; neg = False; sseen = False; eneg = False; esseen = False
    ip = ''; fp = ''; ep = ''
    for c in s:
        if c == ' ':
            continue
        if c in '+-':
            if st == 0 and not sseen:
                sseen = True; neg = (c == '-'); continue
            if st == 3 and not esseen:
                esseen = True; eneg = (c == '-'); continue
            return None, -4
        if c in '0123456789':
            if st in (0, 1):
                st = 1; ip += c
            elif st == 2:
                fp += c
            else:
                st = 4; ep += c
            continue
        if c == '.' or c == ',':
            if st in (0, 1):
                st = 2; continue
            return None, -5
        if c in 'eE':
            if st in (1, 2) or (st == 0 and sseen):
                st = 3; continue
            return None, -6
        return None, -7
    return (neg, ip, fp, eneg, ep), 0


def value(p):
    neg, ip, fp, eneg, ep = p
    f = 0.0
    for c in ip:
        f = f * 10.0 + float(ord(c) - 48)
    for k, c in enumerate(fp, 1):
        t = float(ord(c) - 48)
        for _ in range(k):
            t = t / 10.0
        f = f + t
    n = int(ep) if ep else 0
    for _ in range(n):
        if f == 0.0 or f in (float('inf'), float('-inf')):
            break
        f = f / 10.0 if eneg else f * 10.0
    if neg and f != 0.0:
        f = -f
    if f != f or f in (float('inf'), float('-inf')):
        return 0.0, -3
    return f, 0


def str2d(s):
    if s == '':
        return 0.0, 0
    p, e = parse(s)
    if e:
        return 0.0, e
    return value(p)


def bits(x):
    return '%016x' % struct.unpack('<Q', struct.pack('<d', x))[0]


if __name__ == '__main__':
    bad = 0; tot = 0
    for line in open(sys.argv[1]):
        m = re.match(r'CalcStr2Double\("(.*)"\) = .* \[([0-9a-f]{16})\] err=(-?\d+)', line)
        if not m:
            continue
        s, hb, e = m.group(1), m.group(2), int(m.group(3))
        v, ee = str2d(s); tot += 1
        if ee != e or bits(v) != hb:
            bad += 1
            if bad <= 15:
                print('MISMATCH', repr(s), 'vendor', hb, e, 'model', bits(v), ee)
    print('total', tot, 'mismatch', bad)
