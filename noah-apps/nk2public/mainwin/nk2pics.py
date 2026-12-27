#!/usr/bin/env python3
"""nk2pics.py PROGRAM HEADER: writes HEADER with the six title-bar pictures that nk2window.cpp has built in.

The pictures (BMP files, put into the source with Qt's qembed) are the vendor's and are not in this
repository. They are read from PROGRAM, a vendor program of the user's own firmware with this state of
NK2Window (bin/WDJK), found by the table of their names. HEADER is generated; do not commit it.
"""
import os
import re
import struct
import sys

NAMES = ['fullscreen.bmp', 'fullscreen_clk.bmp', 'titlebar_bg.bmp', 'up.bmp', 'up_clk.bmp', 'up_gry.bmp']


def main():
    elf = open(sys.argv[1], 'rb').read()
    if elf[:6] != b'\x7fELF\x01\x01':
        sys.exit(sys.argv[1] + ': not a little endian ELF32 file')
    shoff, = struct.unpack_from('<I', elf, 32)
    entsize, count = struct.unpack_from('<2H', elf, 46)
    heads = [struct.unpack_from('<6I', elf, shoff + i * entsize) for i in range(count)]
    heads = [h for h in heads if h[3] and h[1] != 8]        # in memory and in the file

    def at(address):
        for h in heads:
            if h[3] <= address < h[3] + h[5]:
                return h[4] + address - h[3]
        return None

    def name(address):
        o = at(address)
        return elf[o:elf.index(b'\0', o)] if o is not None else None

    want = [n.encode() for n in NAMES]
    for h in heads:                                         # the table: size, data, name
        for o in range(h[4], h[4] + h[5] - 12 * len(want) + 1, 4):
            rows = [struct.unpack_from('<3I', elf, o + 12 * i) for i in range(len(want))]
            if all(0 < r[0] < 0x10000 and name(r[2]) == w for r, w in zip(rows, want)):
                break
        else:
            continue
        break
    else:
        sys.exit(sys.argv[1] + ': the table of the title-bar pictures is not there')
    out = ['// Written by nk2pics.py from the firmware; do not commit.']
    for (size, data, _), n in zip(rows, NAMES):
        ident = re.sub(r'\W', '_', n)
        body = elf[at(data):at(data) + size]
        out.append('static const unsigned int  %s_len = %d;' % (ident, size))
        out.append('static const unsigned char %s_data[] = {' % ident)
        out += ['    ' + ''.join('0x%02x,' % b for b in body[i:i + 16]) for i in range(0, size, 16)]
        out.append('};')
    text = '\n'.join(out) + '\n'
    if not os.path.exists(sys.argv[2]) or open(sys.argv[2]).read() != text:
        open(sys.argv[2], 'w').write(text)


main()
