#!/usr/bin/env python3
"""vendorkeys.py FIRMWARE HEADER: writes HEADER with texts of the vendor's programs that name a person or are
a network's password.

The texts are not in this repository. They are read from the firmware of the user's own device
(FIRMWARE: the root of the unpacked file system, as in app.mk), found by their neighbours in .rodata and
never printed. HEADER is generated; do not commit it.
Today that is the About box of cnchess (it has an address), the name and the password of the network that
libipmsg makes, the networks of the factory in bin/test, and two addresses in libide.

For each value NAME the header has NAME and NAME_FOUND (1: from the firmware, 0: placeholder). A value that is
not found gets its placeholder, and one line says so. HEADER is only written if it changes.
"""
import os
import re
import struct
import sys

BIN = 'mnt/ProgFS/QtPalmtop/bin/'
LIB = 'mnt/ProgFS/QtPalmtop/lib/'


def rodata(firmware, name):
    """The .rodata section of a little endian ELF32 file."""
    with open(os.path.join(firmware, name), 'rb') as f:
        elf = f.read()
    if elf[:6] != b'\x7fELF\x01\x01':
        raise ValueError(name + ': not a little endian ELF32 file')
    shoff, = struct.unpack_from('<I', elf, 32)
    entsize, count, strndx = struct.unpack_from('<3H', elf, 46)
    heads = [struct.unpack_from('<6I', elf, shoff + i * entsize) for i in range(count)]
    names = heads[strndx][4]
    for h in heads:
        start = names + h[0]
        if elf[start:elf.index(b'\0', start)] == b'.rodata':
            return elf[h[4]:h[4] + h[5]]
    raise ValueError(name + ': no .rodata')


def symbol(firmware, name, wanted):
    """The bytes of a data symbol of a little endian ELF32 file."""
    with open(os.path.join(firmware, name), 'rb') as f:
        elf = f.read()
    if elf[:6] != b'\x7fELF\x01\x01':
        raise ValueError(name + ': not a little endian ELF32 file')
    shoff, = struct.unpack_from('<I', elf, 32)
    entsize, count = struct.unpack_from('<2H', elf, 46)
    heads = [struct.unpack_from('<10I', elf, shoff + i * entsize) for i in range(count)]
    for h in heads:
        if h[1] != 11:                          # SHT_DYNSYM
            continue
        names = heads[h[6]][4]
        for at in range(h[4], h[4] + h[5], 16):
            text, value, size, _, _, section = struct.unpack_from('<3I2BH', elf, at)
            start = names + text
            if elf[start:elf.index(b'\0', start)] == wanted and 0 < section < count:
                offset = heads[section][4] + value - heads[section][3]
                return elf[offset:offset + size]
    raise ValueError('%s: no %s' % (name, wanted.decode()))


def only(pattern, data, what):
    found = re.findall(pattern, data, re.S)
    if len(found) != 1:
        raise ValueError(what + ': the surrounding bytes are not the expected ones')
    return found[0]


def cnchess_about(firmware):
    """bin/cnchess: the text of the About box, after its caption; it names its author."""
    value = only(rb'\0\xb9\xd8\xd3\xda\0+([^\0]+)\0', rodata(firmware, BIN + 'cnchess'), 'cnchess')
    return '"' + ''.join('\\%03o' % c for c in value) + '"'


def text_array(wanted):
    """lib/libipmsg.so: a char array that holds a text."""
    def read(firmware):
        value = symbol(firmware, LIB + 'libipmsg.so', wanted).rstrip(b'\0')
        return '"' + ''.join('\\%03o' % c for c in value) + '"'
    return read


def octal(value):
    return '"' + ''.join('\\%03o' % c for c in value) + '"'


def ide_text(pattern):
    """lib/libide.so: the part of its About box and of its package text that names a person with an address."""
    def read(firmware):
        return octal(only(pattern, rodata(firmware, LIB + 'libide.so'), 'libide.so'))
    return read


def test_login(network, part):
    """bin/test: the networks of the throughput tests (0 to 3) and the ad-hoc network (4); part 0: key, 1: name."""
    def read(firmware):
        found = re.findall(rb'key s:"([^"\0]+)" key on essid "([^"\0]+)"\0', rodata(firmware, BIN + 'test'))
        if len(found) != 5 or len(set(f[0] for f in found[:4])) != 1:
            raise ValueError('test: the network commands are not the expected ones')
        return octal(found[network][part])
    return read


def test_set(line, network):
    """bin/test: the networks of the two production lines; eight names of 12 characters, one after the other."""
    def read(firmware):
        data = rodata(firmware, BIN + 'test')
        names = only(rb'Signal level=\0+((?:[^\0]{12}\0{4}){8})', data, 'test')
        return octal(names[(line * 4 + network) * 16:][:12])
    return read


VALUES = [
    ('CNCHESS_ABOUT', 'text of the About box, in GBK (cnchess)', cnchess_about, '"cnchess"'),
    ('IPMSG_ESSGROUP', 'name of the network (libipmsg)', text_array(b'g_essgroup'), '"noah"'),
    ('IPMSG_ESSPASSWORD', 'its password (libipmsg)', text_array(b'g_esspassword'), '""'),
    ('IDE_DEVELOPER', 'who made it, in the About box (libide)',
     ide_text(rb'(?:^|\0)<br><b>Developed By:</b><br>([^\0]+)<br><br>\0'), '""'),
    ('IDE_MAINTAINER', 'who looks after a package (libide)', ide_text(rb'\0Maintainer: \0+([^\0]+)\0'), '""'),
    ('TEST_WIFI_KEY', 'key of the four access points (test)', test_login(0, 0), '"0000000000000"'),
    ('TEST_WIFI_AP1', 'their names (test)', test_login(0, 1), '"test1"'),
    ('TEST_WIFI_AP2', 'their names (test)', test_login(1, 1), '"test2"'),
    ('TEST_WIFI_AP3', 'their names (test)', test_login(2, 1), '"test3"'),
    ('TEST_WIFI_AP4', 'their names (test)', test_login(3, 1), '"test4"'),
    ('TEST_ADHOC_KEY', 'key of the ad-hoc network (test)', test_login(4, 0), '"00000"'),
    ('TEST_ADHOC_NAME', 'its name (test)', test_login(4, 1), '"adhoc"'),
] + [
    ('TEST_WIFI_SET%d_%d' % (line + 1, network + 1), 'network of a production line (test)', test_set(line, network),
     '"line%d-%d"' % (line + 1, network + 1)) for line in range(2) for network in range(4)
]


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    firmware, header = sys.argv[1:]
    out = '// Generated by vendorkeys.py. Do not commit.\n#ifndef VENDORKEYS_H\n#define VENDORKEYS_H\n'
    missing = []
    for name, text, read, placeholder in VALUES:
        try:
            value, found = read(firmware), 1
        except (OSError, ValueError, IndexError, struct.error) as e:
            value, found = placeholder, 0
            missing.append(name + ('' if isinstance(e, OSError) else ' (%s)' % e))
        out += '\n// %s\n#define %s %s\n#define %s_FOUND %d\n' % (text, name, value, name, found)
    out += '\n#endif\n'
    if missing:
        print('vendorkeys: not read from the firmware, placeholders used: ' + ', '.join(missing))
    try:
        with open(header) as f:
            if f.read() == out:
                return
    except OSError:
        pass
    # Several programs may be built at the same time
    temp = '%s.%d' % (header, os.getpid())
    with open(temp, 'w') as f:
        f.write(out)
    os.replace(temp, header)


main()
