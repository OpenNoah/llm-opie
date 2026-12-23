#!/usr/bin/env python3
"""glyphs.py VENDOR.so OUT.inc: writes the three glyph tables of the vendor library
(pinyin, phonetic, phonetic symbols) as C initialisers. They are the vendor's data and
not kept in the source."""
import struct
import sys

d = open(sys.argv[1], 'rb').read()
shoff, = struct.unpack_from('<I', d, 32)
entsize, num, _ = struct.unpack_from('<HHH', d, 46)
sections = [struct.unpack_from('<10I', d, shoff + i * entsize) for i in range(num)]
dynsym = next(s for s in sections if s[1] == 11)
strtab = sections[dynsym[6]][4]
tables = {}
for off in range(dynsym[4], dynsym[4] + dynsym[5], 16):
    name, value, size = struct.unpack_from('<III', d, off)
    name = d[strtab + name:d.index(b'\0', strtab + name)].decode()
    if name.startswith('CUSTOM_CHAR_'):
        sec = next(s for s in sections if s[3] <= value < s[3] + s[5] and s[1] == 1)
        tables[name] = d[value - sec[3] + sec[4]:][:size]
with open(sys.argv[2], 'w') as f:
    for name in ('CUSTOM_CHAR_PY', 'CUSTOM_CHAR_YB', 'CUSTOM_CHAR_TS'):
        t = tables[name]
        f.write('unsigned char %s[%d] = {\n' % (name, len(t)))
        for i in range(0, len(t), 16):
            f.write('    ' + ' '.join('0x%02x,' % b for b in t[i:i + 16]) + '\n')
        f.write('};\n')
