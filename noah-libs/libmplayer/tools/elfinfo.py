"""Minimal ELF access for the libmplayer compare tools (via binutils' readelf).

Elf(path): sections, dynamic relocations, dynamic symbols, .symtab FUNC/OBJECT symbols,
and helpers to read memory by virtual address.
"""
import re
import struct
import subprocess


def _readelf(*args):
    return subprocess.run(['readelf', '-W'] + list(args), capture_output=True,
                          text=True, check=True).stdout


class Elf:
    def __init__(self, path):
        self.path = path
        self.b = open(path, 'rb').read()
        self.secs = []          # (name, type, addr, offset, size)
        for l in _readelf('-S', path).splitlines():
            m = re.match(r'\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+'
                         r'([0-9a-f]+)', l)
            if m:
                self.secs.append((m.group(1), m.group(2), int(m.group(3), 16),
                                  int(m.group(4), 16), int(m.group(5), 16)))
        self.rel = {}           # offset -> symbol name, or None for a local relocation
        for l in _readelf('-r', path).splitlines():
            q = l.split()
            if len(q) >= 3 and re.fullmatch(r'[0-9a-f]{8}', q[0]) and q[2].startswith('R_MIPS'):
                self.rel[int(q[0], 16)] = q[4] if len(q) > 4 else None
        self.dyn = {}           # name -> (addr, size, type), defined dynamic symbols
        self.dynaddr = {}       # addr -> first name
        for l in _readelf('--dyn-syms', path).splitlines():
            q = l.split()
            if len(q) >= 8 and q[6] != 'UND' and re.fullmatch(r'[0-9a-f]{8}', q[1]):
                n = q[7].split('@')[0]
                self.dyn[n] = (int(q[1], 16), int(q[2], 0), q[3])
                self.dynaddr.setdefault(int(q[1], 16), q[7])
        self.funcs = []         # (addr, size, bind, name) from .symtab (or .dynsym)
        self.objs = []
        for l in _readelf('-s', path).splitlines():
            q = l.split()
            if len(q) >= 8 and q[6] != 'UND' and re.fullmatch(r'[0-9a-f]{8}', q[1]):
                e = (int(q[1], 16), int(q[2], 0), q[4], q[7])
                if q[3] == 'FUNC':
                    self.funcs.append(e)
                elif q[3] == 'OBJECT':
                    self.objs.append(e)
        self.funcs = sorted(set(self.funcs))
        self.objs = sorted(set(self.objs))

    def sec(self, a):
        for s in self.secs:
            if s[2] and s[2] <= a < s[2] + s[4]:
                return s
        return None

    def secdata(self, name):
        s = [x for x in self.secs if x[0] == name][0]
        return s[2], self.b[s[3]:s[3] + s[4]]

    def read(self, a, n):
        s = self.sec(a)
        if not s:
            return None
        if s[1] == 'NOBITS':
            return b'\0' * n
        o = s[3] + a - s[2]
        return self.b[o:o + n]

    def word(self, a):
        return struct.unpack('<I', self.read(a, 4))[0]

    def cstr(self, a):
        s = self.sec(a)
        if not s or s[1] == 'NOBITS':
            return None
        o = s[3] + a - s[2]
        e = self.b.find(b'\0', o, o + 4096)
        return self.b[o:e] if e >= 0 else None

    def ptrdesc(self, a):
        """Describe the relocated pointer stored at a, independent of the layout: the symbol
        (with addend), a named dynamic symbol, the string it points to in .rodata, or just
        the section."""
        w = self.word(a)
        r = self.rel.get(a, 'x')
        if r not in (None, 'x'):
            return 'S:%s+%d' % (r.split('@')[0], w)
        n = self.dynaddr.get(w)
        if n:
            return 'D:' + n
        s = self.sec(w)
        if s and s[0] == '.rodata':
            st = self.cstr(w)
            if st and all(32 <= c < 127 or c in (9, 10, 13) for c in st):
                return 'STR:' + st.decode()
        return 'P:' + (s[0] if s else '?')
