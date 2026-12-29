#!/usr/bin/env python3
"""check.py VENDOR OURS: compares the functions of the option -noah word by word. A word that is different only in the low half of
an address (gp-relative, or the page of a constant or variable) counts as equal. Where the page was loaded before a jump this is
not seen: these words are listed as "other constant"; all of them are addresses of texts."""
import struct
import sys

# The vendor's file has no names for static functions
VENDOR = {'parse_noah_settings_list': 0x446d20, 'free_noah_settings_list': 0x4464c8, 'copy_noah_settings_list': 0x4467d4}
NAMES = list(VENDOR) + ['stream_Getstoppos', 'open_stream_full', 'stream_fill_buffer', 'read_avi_header']


class Elf:
    def __init__(self, path):
        d = self.d = open(path, 'rb').read()
        off, = struct.unpack_from('<I', d, 32)
        num, = struct.unpack_from('<H', d, 48)
        self.sec = [struct.unpack_from('<10I', d, off + 40 * i) for i in range(num)]
        self.sym = {}
        for s in self.sec:
            if s[1] in (2, 11):
                names = self.sec[s[6]][4]
                for o in range(s[4], s[4] + s[5], 16):
                    n, a, z, info = struct.unpack_from('<IIIB', d, o)
                    if info & 15 == 2 and z:
                        self.sym[d[names + n:].split(b'\0', 1)[0].decode()] = (a, z)

    def words(self, addr, size):
        for s in self.sec:
            if s[1] == 1 and s[3] <= addr < s[3] + s[5]:
                return struct.unpack_from('<%dI' % (size // 4), self.d, s[4] + addr - s[3])


def masked(words):
    page = set()        # registers with an address from the GOT
    out = []
    for i, x in enumerate(words):
        op, rs, rt = x >> 26, x >> 21 & 31, x >> 16 & 31
        if op == 15:                                    # lui; the first two words set gp
            out.append(x & 0xffff0000 if i < 2 else x)
            page.discard(rt)
        elif op >= 8:
            out.append(x & 0xffff0000 if rs == 28 or rs in page or i < 2 else x)
            if op == 35 and rs == 28:
                page.add(rt)
            elif op < 40:
                page.discard(rt)
        else:
            out.append(x)
            if op == 0:
                rd = x >> 11 & 31
                if x & 63 == 33 and (rs in page or rt in page):
                    page.add(rd)
                else:
                    page.discard(rd)
    return out


v, o = Elf(sys.argv[1]), Elf(sys.argv[2])
bad = 0
for n in NAMES:
    addr, size = o.sym[n]
    a, b = masked(v.words(VENDOR[n] if n in VENDOR else v.sym[n][0], size)), masked(o.words(addr, size))
    diff = [i for i, (p, q) in enumerate(zip(a, b)) if p != q]
    const = [i for i in diff if a[i] >> 16 == b[i] >> 16 and a[i] >> 26 == 9]
    diff = [i for i in diff if i not in const]
    note = '' if n in VENDOR or v.sym[n][1] == size else ', other size'
    bad += bool(diff or note)
    print('%-26s %5d words, %d different, %d with another constant%s' % (n, size // 4, len(diff), len(const), note))
    for i in diff + const:
        print('    %5x: vendor %08x, ours %08x' % (4 * i, a[i], b[i]))
sys.exit(bad != 0)
