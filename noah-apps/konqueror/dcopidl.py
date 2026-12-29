#!/usr/bin/env python3
"""dcopidl.py HEADER OUT : the dispatcher of a DCOP interface (functions after "k_dcop:"), as dcopidl and dcopidl2cpp of
kdelibs 3.5.1 write it. Neither can be built with Qt 2; this makes the same text for the two interfaces that need it."""
import os
import re
import sys

PRIMES = (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97)


def plain(t):
    """The type without const and reference: that is how it is named in the call"""
    t = re.sub(r'^\s*const\s+', '', t).replace('&', ' ')
    t = re.sub(r'\s*([<>,])\s*', r'\1', ' '.join(t.split()))
    return re.sub(r'\blong\b(?! int)', 'long int', t)


def split(args):
    out, depth = [''], 0
    for c in args:
        depth += (c == '<') - (c == '>')
        if c == ',' and depth == 0:
            out.append('')
        else:
            out[-1] += c
    return [a.strip() for a in out if a.strip()]


def functions(body):
    f = []
    for part in re.findall(r'k_dcop:(.*?)(?=\n\s*(?:public|protected|private|signals)\b[^\n]*:|\Z)', body, re.S):
        for m in re.finditer(r'([\w:<>,&\s]+?)\b(\w+)\s*\(([^)]*)\)\s*(const)?\s*;', part):
            args = []
            for a in split(m[3]):
                n = re.match(r'(.*[\s&>])(\w+)$', a)
                named = n and plain(n[1]) and n[2] not in ('int', 'long', 'bool')
                args.append((plain(n[1]), n[2]) if named else (plain(a), ''))
            f.append((plain(m[1]), m[2], args))
    return f


def main():
    header, out = sys.argv[1:3]
    text = open(header, encoding='latin1').read()
    text = re.sub(r'/\*.*?\*/|//[^\n]*', '', text, flags=re.S)
    m = re.search(r'class\s+(\w+)\s*:\s*([^{]*)\{\s*(?:Q_OBJECT\s*)?K_DCOP(.*?)\n\};', text, re.S)
    name, parent = m[1], split(m[2])[-1].split()[-1]
    fs = functions(m[3])
    sig = [(t, '%s(%s)' % (n, ','.join(a for a, _ in args)),
            '%s(%s)' % (n, ','.join((a + ' ' + b).strip() for a, b in args))) for t, n, args in fs]
    hashed = len(fs) > 7
    w = ['// made by dcopidl.py from %s' % os.path.basename(header), '#include "%s"' % os.path.basename(header), '',
         '#include <kdatastream.h>']
    if hashed:
        w += ['#include <qasciidict.h>', '',
              'static const int %s_fhash = %d;' % (name, next(p for p in PRIMES if p > len(fs)))]
    w.append('static const char* const %s_ftable[%d][3] = {' % (name, len(fs) + 1))
    w += ['    { "%s", "%s", "%s" },' % s for s in sig] + ['    { 0, 0, 0 }', '};']
    w.append('static const int %s_ftable_hiddens[%d] = {' % (name, len(fs)))
    w += ['    0,'] * len(fs) + ['};', '']
    w += ['bool %s::process(const QCString &fun, const QByteArray &data, QCString& replyType, QByteArray &replyData)' % name, '{']
    if hashed:
        w += ['    static QAsciiDict<int>* fdict = 0;', '    if ( !fdict ) {',
              '\tfdict = new QAsciiDict<int>( %s_fhash, true, false );' % name,
              '\tfor ( int i = 0; %s_ftable[i][1]; i++ )' % name,
              '\t    fdict->insert( %s_ftable[i][1],  new int( i ) );' % name, '    }',
              '    int* fp = fdict->find( fun );', '    switch ( fp?*fp:-1) {']
    for i, (t, n, args) in enumerate(fs):
        if hashed:
            w.append('    case %d: { // %s %s' % (i, t, sig[i][1]))
        else:
            w.append('    %sif ( fun == %s_ftable[%d][1] ) { // %s %s' % ('else ' if i else '', name, i, t, sig[i][1]))
        w += ['\t%s arg%d;' % (a, k) for k, (a, _) in enumerate(args)]
        if args:
            w.append('\tQDataStream arg( data, IO_ReadOnly );')
        for k in range(len(args)):
            w += ['\tif (arg.atEnd()) return false;', '\targ >> arg%d;' % k]
        w.append('\treplyType = %s_ftable[%d][0]; ' % (name, i))
        call = '%s(%s )' % (n, ', '.join('arg%d' % k for k in range(len(args))))
        if t in ('void', 'ASYNC'):
            w.append('\t%s;' % call)
        else:
            w += ['\tQDataStream _replyStream( replyData, IO_WriteOnly );', '\t_replyStream << %s;' % call]
        w.append('    } break;' if hashed else '    }')
    w += ['    default: ' if hashed else '    else {', '\treturn %s::process( fun, data, replyType, replyData );' % parent,
          '    }', '    return true;', '}', '',
          'QCStringList %s::interfaces()' % name, '{', '    QCStringList ifaces = %s::interfaces();' % parent,
          '    ifaces += "%s";' % name, '    return ifaces;', '}', '',
          'QCStringList %s::functions()' % name, '{', '    QCStringList funcs = %s::functions();' % parent,
          '    for ( int i = 0; %s_ftable[i][2]; i++ ) {' % name, '\tif (%s_ftable_hiddens[i])' % name, '\t    continue;',
          '\tQCString func = %s_ftable[i][0];' % name, "\tfunc += ' ';", '\tfunc += %s_ftable[i][2];' % name,
          '\tfuncs << func;', '    }', '    return funcs;', '}', '']
    open(out, 'w', encoding='latin1').write('\n'.join(w))


main()
