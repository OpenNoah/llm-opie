#!/usr/bin/env python3
"""configure-cross.py CONFIGURE: change CLucene 0.9.20's configure so that it can be used for another machine.

The public script stops with "cannot run test program while cross compiling". This replaces, in the tests that have
no answer for that case, the run of the test program by "true": the program is compiled and linked, but not started."""
import re, sys

name = sys.argv[1]
s = open(name, encoding='latin1').read()
test = re.compile(r"if test \"\$cross_compiling\" = yes; then\n(?!  # Depending)"
                  r"(?:  \{ \{ echo[^\n]*cannot run(?:(?!\nelse\n).)*?|  dps_static_const_type=0)\nelse(?=\n  cat >conftest)", re.S)
run = "ac_try='./conftest$ac_exeext'"
out, i, n = [], 0, 0
while True:
    m = test.search(s, i)
    if not m:
        break
    j = s.index(run, m.end())
    out += [s[i:m.start()], 'if false; then\n  :\nelse', s[m.end():j], "ac_try='true'"]
    i = j + len(run)
    n += 1
open(name, 'w', encoding='latin1').write(''.join(out) + s[i:])
print(n, 'tests changed')
