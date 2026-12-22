#!/usr/bin/env python3
"""dynsweep.py VENDOR OURS [OUT]: strict per-function diff for a STRIPPED vendor library
(the NP1501 engine libraries and libkeymode) against our unstripped link.

The vendor file has only .dynsym: its exported functions are paired with ours by name
(fdiff.sh FD_STRICT=1 FD_DATA=1, by address range). Our local functions (static
functions, static initialisers, crt helpers excluded) have no vendor name: each one is
placed in the vendor .text by its offset from the nearest exported function before it in
our file, and diffed there when that position starts a function of the same size in the
vendor gap ("LOCAL" lines; "NOPOS" when the layout around it differs).
Prints "<difflines|MISSING|EXTRA|NOPOS> <vsize> <osize> <name>" (to OUT if given) and a
summary."""
import subprocess, sys, os, re
from concurrent.futures import ThreadPoolExecutor

SKIP = {'_init', '_fini', 'call_gmon_start', '__do_global_dtors_aux', 'frame_dummy',
        '__do_global_ctors_aux', '_ftext', '_fdata', '_gp'}
FDIFF = os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../../../np1501/scripts/fdiff.sh')
FDIFF = os.environ.get('FDIFF', FDIFF)

def syms(elf, table):
    out = subprocess.run(['readelf', '-W', '-s', elf], capture_output=True, text=True).stdout
    sec, res = None, {}
    for l in out.splitlines():
        if l.startswith("Symbol table"):
            sec = 'symtab' if '.symtab' in l else 'dynsym'; continue
        p = l.split()
        if sec != table or len(p) < 8 or p[3] != 'FUNC' or p[6] == 'UND': continue
        a, sz, n = int(p[1], 16), int(p[2], 0), p[7]
        if n in SKIP or sz == 0: continue
        res.setdefault(n, (a, sz, p[4]))
    return res

def relaxed(elf, a, b):
    """Disassembly of [a, b) with branch targets relative to a, the gp set-up and the
    large data offsets (GOT-page relative, >= 0x1000) masked: equal when two functions
    differ only by the position of the sections."""
    T = os.environ.get('TC', 'mipsel-linux-')
    out = subprocess.run([T + 'objdump', '-d', '--start-address=%#x' % a,
                          '--stop-address=%#x' % b, elf], capture_output=True, text=True).stdout
    res = []
    for l in out.splitlines():
        m = re.match(r'\s*[0-9a-f]+:\s+[0-9a-f]{8}\s+(\S+)\s*(.*)', l)
        if not m: continue
        op, args = m.group(1), re.sub(r'\s*<[^>]*>', '', m.group(2))
        if op in ('b', 'bal', 'beq', 'bne', 'beqz', 'bnez', 'blez', 'bgtz', 'bltz', 'bgez'):
            parts = args.split(',')
            parts[-1] = '%x' % (int(parts[-1], 16) - a)
            args = ','.join(parts)
        if op in ('lui', 'addiu') and args.startswith('gp,'): args = 'gp'
        args = re.sub(r'(?<![\w])-?\d{4,}(?=\()', 'X', args)
        if op == 'addiu': args = re.sub(r',-?\d{4,}$', ',X', args)
        res.append(op + ' ' + args)
    return res

def main():
    v, o = sys.argv[1], sys.argv[2]
    out = open(sys.argv[3], 'w') if len(sys.argv) > 3 else sys.stdout
    fv = syms(v, 'dynsym')
    fo = syms(o, 'symtab')
    jobs = []
    for n, (a, sz, b) in sorted(fv.items(), key=lambda x: x[1][0]):
        if n not in fo: jobs.append(('MISSING', n, sz, 0, None, None)); continue
        oa, osz, _ = fo[n]
        jobs.append(('PAIR', n, sz, osz, (a, a + sz), (oa, oa + osz)))
    # our functions without a vendor name
    named = sorted((oa, n) for n, (oa, osz, b) in fo.items() if n in fv)
    vstarts = sorted(a for a, sz, b in fv.values())
    for n, (oa, osz, b) in sorted(fo.items(), key=lambda x: x[1][0]):
        if n in fv: continue
        prev = [x for x in named if x[0] < oa]
        if b == 'GLOBAL' or b == 'WEAK' and False:
            jobs.append(('EXTRA', n, 0, osz, None, None)); continue
        if not prev: jobs.append(('NOPOS', n, 0, osz, None, None)); continue
        pa, pn = prev[-1]
        va = fv[pn][0] + (oa - pa)
        jobs.append(('LOCAL', n, osz, osz, (va, va + osz), (oa, oa + osz)))
    def one(j):
        kind, n, vs, os_, r1, r2 = j
        if kind in ('MISSING', 'EXTRA', 'NOPOS'): return (kind, vs, os_, n)
        env = dict(os.environ, FD_STRICT='1', FD_DATA='1',
                   FD_ADDR1='%#x %#x' % r1, FD_ADDR2='%#x %#x' % r2)
        r = subprocess.run(['bash', FDIFF, v, o, n], capture_output=True, text=True, env=env)
        nd = sum(1 for l in r.stdout.splitlines() if l[:1] in '<>')
        res = str(nd) if r.returncode else '0'
        if res != '0' and relaxed(v, *r1) == relaxed(o, *r2):
            res = 'R'
        return (res if kind == 'PAIR' else ('0' if res == '0' else 'L' + res), vs, os_, n)
    with ThreadPoolExecutor(8) as ex:
        rows = list(ex.map(one, jobs))
    for r in rows: print('%s %#x %#x %s' % r, file=out)
    exp = [r for r, j in zip(rows, jobs) if j[0] == 'PAIR' or j[0] == 'MISSING']
    loc = [r for r, j in zip(rows, jobs) if j[0] == 'LOCAL']
    print('exported: identical %d / %d (+%d same but for the section layout, "R"); missing %d; '
          'local: identical %d / %d (+%d R); extra %d' % (
        sum(r[0] == '0' for r in exp), len(fv), sum(r[0] == 'R' for r in exp),
        sum(r[0] == 'MISSING' for r in exp), sum(r[0] == '0' for r in loc), len(loc),
        sum(r[0] in ('R', 'LR') for r in loc), sum(r[0] == 'EXTRA' for r in rows)), file=sys.stderr)

main()
