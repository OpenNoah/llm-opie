#!/usr/bin/env python3
"""cgorder.py DUMP.cgraph [SECTION]: replay gcc 4.1's cgraph_postorder (ipa.c) and
cgraph_expand_all_functions on a -fdump-ipa-cgraph dump (default section "Optimized
callgraph", the last one before expansion) and print the predicted emission order of the
functions that are output (linkonce ones included; they go to their own sections).
Example: g++ ... -fdump-ipa-cgraph -c foo.cpp; cgorder.py foo.cpp.i00.cgraph"""
import sys, re
lines = open(sys.argv[1], encoding='latin1').read().split('\n')
sec = sys.argv[2] if len(sys.argv) > 2 else 'Optimized callgraph'
i = lines.index(sec + ':') + 1
nodes = []          # in cgraph_nodes order
hdr = re.compile(r'^(\S.*)/(\d+):(.*)$')
while i < len(lines):
    l = lines[i]
    if re.match(r'^[A-Z][a-z]+ callgraph:', l): break
    m = hdr.match(l)
    if m and i + 1 < len(lines) and lines[i + 1].startswith('  called by:'):
        name, uid, flags = m.group(1), int(m.group(2)), m.group(3)
        callers = re.findall(r'/(\d+)', lines[i + 1])
        nodes.append({'name': name, 'uid': uid, 'flags': flags, 'callers': [int(c) for c in callers]})
        i += 2
        continue
    i += 1
# The dump prints each caller edge; the "/uid" after a name. Edge flags like "(inlined)"
# follow the name; keep the edge list order (node->callers order).
byuid = {}
for n in nodes: byuid.setdefault(n['uid'], n)
aux = {}
LAST = object()
order = []
for n in nodes:
    if n['uid'] in aux: continue
    node2 = n
    aux[n['uid']] = [0] if n['callers'] else LAST
    stack = []
    while node2 is not None:
        while aux[node2['uid']] is not LAST:
            st = aux[node2['uid']]
            k = st[0]
            if k + 1 < len(node2['callers']): st[0] = k + 1
            else: aux[node2['uid']] = LAST
            c = byuid.get(node2['callers'][k])
            if c is None: continue
            if c['uid'] not in aux:
                aux[c['uid']] = [0] if c['callers'] else LAST
                stack.append(node2)
                node2 = c
                break
        if aux[node2['uid']] is LAST:
            order.append(node2)
            node2 = stack.pop() if stack else None
# the functions that are output: bodies of this file (not inline copies) that are needed
for n in reversed(order):
    f = n['flags']
    if 'availability:available' in f and 'inline copy' not in f and ' needed' in f:
        print(n['name'])
