#!/usr/bin/env python3
"""pdrsweep.py VENDOR OURS FDIFF: strict fdiff of the unexported functions.

The vendor library is stripped, so its local functions (static helpers, the static
initialisers and destructors, out-of-line template code) have no names. Every function
has a .pdr entry, though (MIPS procedure descriptors, 32 bytes, the first word the
function's address), in output order. Both libraries list the same functions in the same
order, so entry i of the vendor's .pdr is entry i of ours: the range from its address to
the next entry's is diffed with fdiff.sh's address mode (FD_ADDR1/FD_ADDR2), for every
entry whose vendor address is not an exported function (those are in `make sweep`).
The label is our symbol at that address. Prints one line per differing function and a
summary; exit status 0 only if all are identical.
"""
import os, struct, subprocess, sys

def elf(path):
    d = open(path, 'rb').read()
    shoff, = struct.unpack_from('<I', d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x2e)
    secs = [struct.unpack_from('<10I', d, shoff + i * shentsize) for i in range(shnum)]
    stro = secs[shstrndx][4]
    def name(off, base):
        return d[base + off:d.index(b'\0', base + off)].decode()
    sec = {name(s[0], stro): s for s in secs}
    p = sec['.pdr']
    pdr = [struct.unpack_from('<I', d, p[4] + i)[0] for i in range(0, p[5], 32)]
    t = sec['.text']
    def syms(tab, strtab):
        r = {}
        if tab not in sec:
            return r
        s, st = sec[tab], sec[strtab]
        for i in range(0, s[5], 16):
            nm, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', d, s[4] + i)
            if shndx and (info & 0xf) == 2:          # defined STT_FUNC
                r.setdefault(val, name(nm, st[4]))
        return r
    return pdr, t[3] + t[5], syms('.dynsym', '.dynstr'), syms('.symtab', '.strtab')

def main():
    vendor, ours, fdiff = sys.argv[1:4]
    vp, vend, vdyn, _ = elf(vendor)
    op, oend, _, osym = elf(ours)
    if len(vp) != len(op):
        print('pdr: %d vendor entries, %d ours: the function lists differ' % (len(vp), len(op)))
        return 1
    env = dict(os.environ, FD_STRICT='1', FD_DATA='1')
    n = t = 0
    for i, (va, oa) in enumerate(zip(vp, op)):
        if va in vdyn:
            continue
        vstop = vp[i + 1] if i + 1 < len(vp) else vend
        ostop = op[i + 1] if i + 1 < len(op) else oend
        label = osym.get(oa, 'pdr%d' % i)
        env['FD_ADDR1'] = '%x %x' % (va, vstop)
        env['FD_ADDR2'] = '%x %x' % (oa, ostop)
        r = subprocess.run(['bash', fdiff, vendor, ours, label], env=env,
                           capture_output=True, text=True).stdout
        t += 1
        d = sum(1 for l in r.splitlines() if l[:1] in '<>')
        if 'IDENTICAL' in r and d == 0:
            n += 1
        else:
            print('%d %s (vendor %x, ours %x)' % (d, label, va, oa))
    print('identical (unexported): %d / %d' % (n, t))
    return 0 if n == t else 1

if __name__ == '__main__':
    sys.exit(main())
