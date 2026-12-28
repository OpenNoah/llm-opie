#!/usr/bin/env python3
"""adhockey.py VENDOR HEADER: writes the key of the game's ad-hoc network, read from the vendor's program.

The key is not in our sources. Without the program it is empty (an open network).
"""
import os
import sys

NAME = b'\0noah_popo_game\0'

vendor, header = sys.argv[1:]
key = b''
if os.path.exists(vendor):
    data = open(vendor, 'rb').read()
    at = data.find(NAME)
    if at >= 0:
        key = data[at + len(NAME):].lstrip(b'\0').split(b'\0')[0]
text = '#define ADHOC_KEY "%s"\n' % ''.join('\\%03o' % c for c in key)
with open(header, 'w') as f:
    f.write(text)
