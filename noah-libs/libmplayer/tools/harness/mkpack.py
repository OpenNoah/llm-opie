#!/usr/bin/env python3
"""mkpack.py CLIP OUT OFFSET XOR: write OUT = OFFSET filler bytes, CLIP XOR-ed with XOR,
4096 filler bytes; the layout PlayMp4MediaFile(name, offset, length, rect, xor) expects
for a movie embedded in a data file. The filler is deterministic."""
import sys

clip, out, off, key = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
data = open(clip, 'rb').read()
filler = lambda n: bytes((i * 7 + 3) & 0xff for i in range(n))
with open(out, 'wb') as f:
    f.write(filler(off))
    f.write(bytes(b ^ key for b in data))
    f.write(filler(4096))
