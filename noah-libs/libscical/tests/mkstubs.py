#!/usr/bin/env python3
"""mkstubs.py OBJ OUT.c: stubs for the symbols that OBJ (scical_calc.o) references and that
belong to libsciparser/libm/Qt. Only the formatter and the base parsers are exercised by
basetest.c, so the stubs return 0. Usage: mkstubs.py scical_calc.o mkstubs.c"""
import subprocess, sys
obj, out = sys.argv[1], sys.argv[2]
nm = subprocess.run(['mipsel-linux-nm', '-u', obj], capture_output=True, text=True).stdout
names = sorted({l.split()[-1] for l in nm.splitlines() if l.strip()})
skip = {'memset', 'memcmp', 'strlen', 'strcpy', 'strcat', 'fmod', 'modf', 'CalcStr2Double2',
        'CalcStr2Double8', 'CalcStr2Double16', 'CalcDouble2Str2', 'CalcDouble2Str8',
        'CalcDouble2Str16', '_CalcErr', 'pCalDspBuf', 'pCalBufTmp', 'sCalOp', 'sCalCurOp'}
lines = ['char _CalcErr;', 'char *pCalDspBuf, *pCalBufTmp;', 'int iCalOpIndex, iCalSort, iCalState,'
         ' iCalType, iCalHyp, iCalInv, iCalCurKey, iCalTm, iShift;', 'char iCalMState;',
         'double fCalMNum, fCalEquOpd, iResult;', 'int IsResult;']
for n in names:
    if n in skip or n.startswith('_') or n.startswith('i') or n.startswith('f') and n[1:2].isupper():
        continue
    if n.startswith('CalcSet') or n in ('CalcDouble2Str',):
        if n == 'CalcDouble2Str':
            lines.append('void CalcDouble2Str(double x, char *o) { (void)x; o[0] = 0; }')
        else:
            lines.append('void %s(unsigned char p) { (void)p; }' % n)
    elif n.startswith('CalcGet') or n == 'CalcParser' or n == 'CalcStr2Double':
        lines.append('%s %s(%s) { return 0; }' % ('char' if n == 'CalcGet' else ('double' if n != 'CalcGetLastError' else 'int'), n, 'const char *s' if n in ('CalcParser', 'CalcStr2Double') else 'void'))
    elif n.startswith('Calc'):
        lines.append('double %s(double a, double b) { (void)b; return a; }' % n)
open(out, 'w').write('\n'.join(lines) + '\n')
print('stubs for %d symbols' % len(lines))
