#!/usr/bin/env python3
"""refseq.py MIPSDIS ELF FUNC|START:STOP [DATAMAP]

Print the reference sequence of a function: one token per reference, in address order.
  G:<name>      global GOT entry (function or data symbol)
  S:"<str>"     string literal (addiu off a GOT page)
  D:<name>      data off a GOT page, named by our .symtab (ours) or by DATAMAP (vendor:
                tools/datamap.py output, vendor address -> our symbol)
  L:<name>      local function address (addiu off a GOT page into .text), named by
                .symtab/.dynsym
Used to diff a vendor function against the upstream one it was derived from:
  diff <(refseq.py ... VENDOR PlayMp4MediaFile_ datamap.txt) <(refseq.py ... OURS main)
"""
import bisect
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elfinfo import Elf  # noqa: E402

MIPSDIS, ELF, FN = sys.argv[1:4]
DMAP = sys.argv[4] if len(sys.argv) > 4 else None
e = Elf(ELF)
names = {}
if DMAP:
    for l in open(DMAP):
        p = l.split()
        names[int(p[0], 16)] = re.sub(r'\.\d+(\+|$)', r'\1', p[2]).replace('+0', '')
# vendor static functions: sweep-static.txt (vendor addr -> our static name), env STATICS
if os.environ.get('STATICS'):
    for l in open(os.environ['STATICS']):
        p = l.split()
        if p[0] in ('identical', 'addr-only'):
            names[int(p[4], 16)] = p[3]
syms = sorted((a, s, n) for a, s, b, n in e.objs + e.funcs if s)
starts = [x[0] for x in syms]


def dname(a):
    if a in names:
        return names[a]
    i = bisect.bisect_right(starts, a) - 1
    if i >= 0 and syms[i][0] <= a < syms[i][0] + syms[i][1]:
        n = re.sub(r'\.\d+$', '', syms[i][2])
        return n if a == syms[i][0] else '%s+%d' % (n, a - syms[i][0])
    return None


if ':' in FN:
    a, b = FN.split(':')
    args = [a, b]
else:
    args = [FN]
out = subprocess.run(['python3', MIPSDIS, ELF] + args, capture_output=True, text=True).stdout
page = {}
LINE = re.compile(r'([0-9a-f]+): (\S+)\s+(\S*)\s*(;.*)?$')
for l in out.splitlines():
    m = LINE.match(l)
    if not m:
        continue
    op, args_, note = m.group(2), m.group(3), m.group(4) or ''
    a = args_.split(',')
    g = re.match(r'; G (\S+)', note)
    if g:
        print('G:' + g.group(1).split('@')[0])
        continue
    pl = re.match(r'; L (0x[0-9a-f]+)', note)
    if op == 'lw' and pl:
        page[a[0]] = int(pl.group(1), 16)
        continue
    mm = re.match(r'(-?\d+)\((\w+)\)$', a[-1]) if a else None
    addr = None
    if mm and mm.group(2) in page:
        addr = (page[mm.group(2)] + int(mm.group(1))) & 0xffffffff
    elif op == 'addiu' and len(a) == 3 and a[1] in page:
        addr = (page[a[1]] + int(a[2], 0)) & 0xffffffff
    if addr is not None:
        s = e.sec(addr)
        st = e.cstr(addr) if s and s[0] == '.rodata' else None
        if s and s[0] == '.text':
            print('L:' + (dname(addr) or '%x' % addr))
        elif op == 'addiu' and st and len(st) > 1 and all(32 <= c < 127 or c in (9, 10) for c in st):
            print('S:"%s"' % st.decode()[:60].replace('\n', '\\n'))
        else:
            n = dname(addr)
            print('D:' + (n if n else '%s?' % (s[0] if s else '')))
    if a and a[0] in page and not (mm and op.startswith('s')):
        del page[a[0]]
    if op in ('jalr', 'jal', 'bal'):
        for r in ('v0', 'v1', 'a0', 'a1', 'a2', 'a3') + tuple('t%d' % k for k in range(10)):
            page.pop(r, None)
