#!/usr/bin/env python3
"""gamepics.py PROGRAM HEADER: writes HEADER with the eight icons that gamepics.cpp builds in.

They are the vendor's and are not in this repository: they are read from PROGRAM, gameplatform or
sfc_gameplatform of the user's own firmware, found by qembed's table. Do not commit HEADER.
"""
import os
import struct
import sys

NAMES = ['add_a', 'add_b', 'auto_add_a', 'auto_add_b', 'clear_a', 'clear_b', 'delete_a', 'delete_b']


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

    def table():
        for h in heads:         # rows of qembed's table: width, height, depth, data, colours (2), alpha, name
            for o in range(h[4], h[4] + h[5] - 32 * len(NAMES) + 1, 4):
                rows = [struct.unpack_from('<8I', elf, o + 32 * i) for i in range(len(NAMES))]
                if all(r[:3] == (20, 20, 32) and name(r[7]) == n.encode() for r, n in zip(rows, NAMES)):
                    return rows
        sys.exit(sys.argv[1] + ': the table of the icons is not there')

    out = ['// Written by gamepics.py from the firmware; do not commit.']
    for row, n in zip(table(), NAMES):
        pixels = struct.unpack_from('<400I', elf, at(row[3]))
        out.append('static const QRgb %s_data[] = {' % n)
        out += ['    ' + ''.join('0x%x,' % p for p in pixels[i:i + 10]) for i in range(0, 400, 10)]
        out.append('};')
    text = '\n'.join(out) + '\n'
    if not os.path.exists(sys.argv[2]) or open(sys.argv[2]).read() != text:
        open(sys.argv[2], 'w').write(text)


main()
