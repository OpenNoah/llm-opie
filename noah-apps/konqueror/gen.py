#!/usr/bin/env python3
"""gen.py DIR : rules for make from KDE's Makefile.am files, on stdout (stands in for automake and am_edit).
As with "configure --enable-final" all .cpp files of a directory are compiled as one, and all .cc files."""
import os
import re
import sys

T = sys.argv[1]
K = T + '/konq-embed'
R = '$(SRC)/konq-embed'                          # the same in the rules
# directory, program or library
DIRS = [('src', 'konqueror'), ('add-ons/ksimplesound', 'libksimplesound_e_la'), ('add-ons/kplaintext', 'libkplaintext_e_la'),
        ('add-ons/kflashpart', 'libkflash_e_la'), ('add-ons/kflashpart/flashlib', 'libflash_la'),
        ('dropin/kio', 'libkiodropin_la'), ('kdesrc/khtml/ecma', 'libkjs_html_i_la'), ('kdesrc/kjs', 'libkjs_la'),
        ('kdesrc/kparts', 'libkparts_la'), ('dropin', 'libdropin_la'), ('dropin/kparts', 'libkpartsdropin_la'),
        ('kdesrc/khtml', 'libkhtml_i_la'), ('dropin/khtml', 'libkhtmldropin_la'), ('kdesrc/khtml/xml', 'libkhtmlxml_la'),
        ('kdesrc/khtml/html', 'libkhtmlhtml_la'), ('kdesrc/khtml/rendering', 'libkhtmlrender_la'),
        ('kdesrc/khtml/misc', 'libkhtmlmisc_la'), ('kdesrc/khtml/dom', 'libkhtmldom_la'), ('kdesrc/khtml/css', 'libkhtmlcss_la'),
        ('dropin/kio/kded', 'libkdeddropin_la'), ('kdesrc/kio/http', 'libkiohttp_la'),
        ('kdesrc/kio/http/kcookiejar', 'libkcookiejar_la'), ('kdesrc/kssl', 'libkssl_la'), ('dropin/kssl', 'libkssldropin_la'),
        ('kdesrc/kdecore', 'libkdecore_la'), ('kdesrc/kdecore/network', 'libkdecorenetwork_la'), ('kdesrc/kio', 'libkio_la'),
        ('kdesrc/kio', 'libkio_ftp_la')]
# Headers without a source file here. am_edit puts their .moc into the merged file of the suffix it saw last, and in kio
# that is .cc (ftp.cc), so libkio_la.all_cc.cc has nothing but this one; it comes before all_cpp in the vendor's library.
MOREMOC = {'libkio_la': ['slaveconfig']}
CXX = ('.cpp', '.cc')


def read(f):
    return open(f, encoding='latin1').read()


def variables(d):
    """The variables of a Makefile.am, for an embedded build"""
    v, state = {}, []
    for l in read(K + '/' + d + '/Makefile.am').replace('\\\n', ' ').split('\n'):
        m = re.match(r'if (\w+)', l)
        if m:
            state.append(m[1] == 'KONQ_EMBEDDED')
        elif l.strip() == 'else' and state:
            state[-1] = not state[-1]
        elif l.strip() == 'endif' and state:
            state.pop()
        elif all(state):
            m = re.match(r'([A-Za-z_]\w*)\s*(\+?=)\s*(.*)', l)
            if m:
                v[m[1]] = v.get(m[1], '') + ' ' + m[3] if m[2] == '+=' else m[3]
    return v


def expand(s, v, d):
    up = '/'.join(['..'] * len(('konq-embed/' + d).split('/')))
    b = {'srcdir': '.', 'top_srcdir': up, 'top_builddir': up, 'kjs_debug_mem': '', 'USE_EXCEPTIONS': '-fexceptions',
         'all_includes': '$(QTINCS)', 'QT_INCLUDES': '$(QTINCS)', 'QTOPIA_INCLUDES': ''}
    for _ in range(9):
        s = re.sub(r'\$\((?!QTINCS)(\w+)\)', lambda m: b.get(m[1], v.get(m[1], '')), s)
    return s


def uniq(l):
    return list(dict.fromkeys(l))


def has_moc(f):
    return os.path.exists(f) and re.search(r'^\s*Q_OBJECT\b', read(f), re.M)


def main():
    objs, mocs = {}, []
    print('# made by gen.py')
    for d, p in DIRS:
        D, E = K + '/' + d, R + '/' + d
        v = variables(d)
        src = [re.sub(r'\.skel$', '_skel.cpp', s) for s in expand(v[p + '_SOURCES'], v, d).split()]
        text = ''.join(read(D + '/' + s) for s in src)
        need = []
        # headers and sources whose .moc is included, then the headers with no such line
        included = uniq(re.findall(r'^\s*#\s*include\s+["<](\w+)\.moc[">]', text, re.M))
        for b in included:
            for e in ('.h',) + CXX:
                if has_moc(D + '/' + b + e):
                    need.append(b + '.moc')
                    mocs.append((E, b + e, b + '.moc'))
                    break
        extra = []
        for b in sorted(uniq([s.rsplit('.', 1)[0] for s in src])):
            if b not in included and has_moc(D + '/' + b + '.h'):
                extra.append(b + '.moc.cpp')
                need.append(b + '.moc.cpp')
                mocs.append((E, b + '.h', b + '.moc.cpp'))
        inc = [x for x in expand(v.get('INCLUDES', ''), v, d).split()]
        flags = [x for x in expand(' '.join(v.get(x, '') for x in ('AM_CPPFLAGS', 'AM_CXXFLAGS', 'KDE_CXXFLAGS')), v, d).split()
                 if '@' not in x and not x.startswith('-W')]
        first = next((s.rsplit('.', 1)[1] for s in src if s.endswith(CXX)), 'cpp')
        alone = [b + '.moc.cc' for b in MOREMOC.get(p, [])]
        for b in MOREMOC.get(p, []):
            need.append(b + '.moc.cc')
            mocs.append((E, b + '.h', b + '.moc.cc'))
        for suf in ('cc', 'cpp', 'c') if alone else ('cpp', 'cc', 'c'):
            l = [s for s in src if s.endswith('.' + suf)] + (extra if suf == first else [])
            if suf == 'cc':
                l += alone
            if not l:
                continue
            if suf != 'c' and (len(l) > 1 or l == alone):
                a = '%s.all_%s.%s' % (p, suf, suf)
                open(D + '/' + a, 'w').write('#define KDE_USE_FINAL 1\n' + ''.join('#include "%s"\n' % s for s in l))
                l = [a]
            for s in l:
                o = '%s__%s.o' % (p, s.rsplit('.', 1)[0])
                objs.setdefault(p, []).append(o)
                print('$(OBJ)/%s: %s | $(OBJ)' % (o, ' '.join(['%s/%s' % (E, s)] + ['%s/%s' % (E, n) for n in need])))
                cc = '$(TC)gcc $(KCFLAGS)' if suf == 'c' else '$(TC)g++ $(KCXXFLAGS)'
                print('\tcd %s && %s -MMD -MP -MF $(abspath $@).d -I%s -I. %s %s -c %s -o $(abspath $@)' % (
                    E, cc, expand('$(top_srcdir)', v, d), ' '.join(inc), ' '.join(flags), s))
                # the names in the .d file are relative to that directory, the object's is absolute
                print("\t" r"@sed -i -E 's,(^| )([^/ \\][^ ]*),\1%s/\2,g; s,^ ?$(abspath $@):,$@:,' $@.d" % E)
    for D, i, o in uniq(mocs):
        print('%s/%s: %s/%s\n\tcd %s && $(MOCABS) %s -o %s' % (D, o, D, i, D, i, o))
    for p, l in objs.items():
        print('%s = %s' % (p, ' '.join('$(OBJ)/' + o for o in l)))
    print('-include $(wildcard $(OBJ)/*.d)')


main()
