#!/usr/bin/env python3
"""Writes parser cases (CalcParser and FormulationCalcParser) for run-diff.sh to stdout.

Seeded random expressions over every operator name strtoop knows, numbers in several
forms, nesting, unary minus, spaces, the GBK pi and 'e' constants (FormulationCalcParser
replaces them), and malformed input (unknown names, missing operands, unclosed '(').
Two input classes make the vendor loop until malloc fails, and each such case costs
numh's 10 s alarm, so the random part leaves them out (a few hand-written ones are kept):
an unmatched ')' (intopost pops an empty stack forever) and a '-' in sign position that
strtod cannot read, e.g. "-(1)" or "2x-sin(1)", or a '.' starting a token that is not
a number, e.g. "./6" (strtoin pushes a 0 without advancing, forever)."""
import random
import sys

BIN = ['+', '-', '*', 'x', '/', 'mod', '^', 'or', 'and', 'xor', 'lsh', '\xa1\xcc']
FUN = ['acos', 'acosh', 'cos', 'cosh', 'asin', 'asinh', 'sin', 'sinh', 'atan', 'atanh',
       'tan', 'tanh', 'deg', 'exp', 'abs', 'ceil', 'floor', 'ln', 'log', 'sqrt', 'inv',
       'neg', 'int', 'not', 'round']
POST = ['!', '%']
PI = '\xa6\xd0'


def num(r):
    k = r.randint(0, 9)
    if k == 0:
        return str(r.randint(0, 9))
    if k == 1:
        return str(r.randint(10, 99999))
    if k == 2:
        return '%d.%d' % (r.randint(0, 99), r.randint(0, 999))
    if k == 3:
        return '.%d' % r.randint(0, 99)
    if k == 4:
        return '%de%d' % (r.randint(1, 9), r.randint(-20, 20))
    if k == 5:
        return '0.5'
    if k == 6:
        return '1'
    if k == 7:
        return '%d' % r.choice([0, 2, 3, 10, 20, 21, 45, 90, 180, 360])
    if k == 8:
        return '%d.%d' % (r.randint(0, 3), r.randint(0, 99999))
    return str(r.randint(100, 9999999999))


def expr(r, d):
    k = r.randint(0, 9 if d > 0 else 1)
    if k <= 1:
        return num(r)
    if k <= 4:
        return expr(r, d - 1) + r.choice(BIN) + expr(r, d - 1)
    if k <= 6:
        return r.choice(FUN) + '(' + expr(r, d - 1) + ')'
    if k == 7:
        return '(' + expr(r, d - 1) + ')'
    if k == 8:
        return expr(r, d - 1) + r.choice(POST)
    return '-' + expr(r, d - 1)


def formula(r, d):
    s = expr(r, d)
    out = []
    for ch in s:
        if ch.isdigit() and r.random() < 0.08:
            out.append(r.choice([PI, 'e']))
        else:
            out.append(ch)
    return ''.join(out)


def mangle(r, s):
    k = r.randint(0, 5)
    i = r.randint(0, len(s))
    if k == 0:
        return s[:i] + ' ' + s[i:]
    if k == 1:
        return s[:i] + r.choice(['q', 'zz', 'co', 'si', 'a']) + s[i:]
    if k == 2:
        return s[:i] + '(' + s[i:]
    if k == 3:
        return s[:i] + r.choice(BIN) + s[i:]
    if k == 4:
        return s[:i] + s[i + 1:]
    return s + r.choice(BIN)


def sign_hang(s):
    """True if strtoin would loop: a '-' not after a digit, ')' or '!' (the byte before
    the text is the space numh leaves there) that is not followed by a number."""
    for i, ch in enumerate(s):
        if ch != '-':
            continue
        prev = s[i - 1] if i else ' '
        if prev.isdigit() or prev in ')!':
            continue
        rest = s[i + 1:]
        if not (rest[:1].isdigit() or (rest[:1] == '.' and rest[1:2].isdigit())):
            return True
    # a '.' that starts a token (not after a digit) and is not followed by a digit:
    # strtod reads nothing there either
    for i, ch in enumerate(s):
        if ch == '.' and not (i and s[i - 1].isdigit()) and not s[i + 1:i + 2].isdigit():
            return True
    return False


def balanced(s):
    n = 0
    for ch in s:
        n += (ch == '(') - (ch == ')')
        if n < 0:
            return False
    return True


r = random.Random(1501)
out = []
seen = set()
fixed = ['', '-', '0', '1', '-1', '--1', '1-', '(', '()', '1+', '+1', '2(3)', '(2)3', '3!',
         '0!', '20!', '21!', '170!', '171!', '2^0.5', '0^0', '-8\xa1\xcc3', '8\xa1\xcc0',
         'sin(90)', 'cos(90)', 'tan(90)', 'tan(45)', 'asin(2)', 'acos(-2)', 'ln(0)',
         'log(-1)', 'sqrt(-1)', 'inv(0)', '1/0', '5mod0', '1e308*10', '1lsh31', '1lsh32',
         'not(0)', '7and3', '7or8', '7xor2', '50%', 'round(2.5)', 'round(-2.5)',
         'int(-2.7)', 'abs(-3)', 'ceil(1.2)', 'floor(-1.2)', 'deg(3.1415926535898)',
         ' 1 + 2 ', '1 2', '1..2', '1.2.3', 'sinh(1000)', 'exp(1000)', 'exp(-1000)',
         PI, 'e', 'exp(1)', '2' + PI, PI + '2', 'ee', 'ex', 'eg', '2e', 'e2', 'xor', 'x',
         '12345678901234567890', '0.000000000000001+1', '1-0.000000000000001']
for s in fixed:
    if not sign_hang(s):
        out.append(s)
while len(out) < 3000:
    s = expr(r, r.randint(1, 5))
    if r.random() < 0.2:
        s = mangle(r, s)
    if len(s) > 200 or not balanced(s) or sign_hang(s):
        continue
    out.append(s)
lines = []
for s in out:
    if s in seen:
        continue
    seen.add(s)
    lines.append('s CalcParser ' + s)
fr = random.Random(4740)
k = 0
while k < 800:
    s = formula(fr, fr.randint(1, 4))
    if len(s) > 200 or not balanced(s) or sign_hang(s):
        continue
    lines.append('s FormulationCalcParser ' + s)
    k += 1
for s in fixed:
    if not sign_hang(s):
        lines.append('s FormulationCalcParser ' + s)
# the vendor hangs (numh reports signal 14) -- kept as a check that we hang too
for s in ['-(1)', '--1', '2x-sin(1)', './6', '1+2)']:
    lines.append('s CalcParser ' + s)
sys.stdout.buffer.write(('\n'.join(lines) + '\n').encode('latin-1'))
