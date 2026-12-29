#!/bin/bash
# prepare.sh DIR KDENOX KDELIBS KJS QTDIR : lays the public sources and overlay/ together in DIR (see README)
set -e
top=$(cd "$(dirname "$0")"; pwd)
dir=$1; kdenox=$(cd "$2"; pwd); kdelibs=$(cd "$3"; pwd); kjs=$(cd "$4"; pwd); export QTDIR=$(cd "$5"; pwd)
rm -rf "$dir"; mkdir "$dir"; cd "$dir"
# 1. Konqueror/Embedded; 2. its own script takes khtml, kio, kssl, ... from kdelibs and patches them
cp -r "$kdenox"/. .
chmod -R u+w .
mkdir -p admin; touch admin/acinclude.m4.in     # KDE's admin module, not needed here, but the script copies this file
cd konq-embed
bash ./prepare_kde_src "$kdelibs" ./kdesrc > ../prepare.log 2>&1 || { tail -5 ../prepare.log; exit 1; }
# 3. the newer kjs, with the first of the two patches only; keywords.table stays that of kdelibs 3.5.1, as in the vendor's program
cp "$kjs"/*.cpp "$kjs"/*.h "$kjs"/global.h.in "$kjs"/create_hash_table kdesrc/kjs/
patch -s -N -d kdesrc/kjs -p0 -i patches/kjs_qt2.3.patch
# 4. what configure makes
sed 's|^#undef .*|/* & */|' kdesrc/kjs/global.h.in > kdesrc/kjs/global.h
sed 's|^#undef .*|/* & */|' kdesrc/kdecore/kdemacros.h.in > kdesrc/kdecore/kdemacros.h
sed 's|^#undef KSSL_HAVE_SSL.*|#define KSSL_HAVE_SSL 1|' kdesrc/kssl/ksslconfig.h.in > kdesrc/kssl/ksslconfig.h
for i in ksimplesound kplaintextpart kflashpart; do echo "KONQE_INIT(konqe_register_lib$i);"; done > src/init.inc
# 5. the vendor's files over them
cp -r "$top"/overlay/. ..
# 6. what the Makefiles of KDE make
(cd kdesrc/kjs; perl create_hash_table keywords.table -i > lexer.lut.h
 for i in array_object math_object date_object number_object string_object; do perl create_hash_table $i.cpp -i > $i.lut.h; done)
(cd kdesrc/khtml/ecma; for i in $(grep -l '^@begin' *.cpp); do perl ../../kjs/create_hash_table $i -i > ${i%.cpp}.lut.h; done)
python3 "$top"/dcopidl.py kdesrc/khtml/khtml_iface.h kdesrc/khtml/khtml_iface_skel.cpp
python3 "$top"/dcopidl.py kdesrc/kio/http/kcookiejar/kcookieserver.h kdesrc/kio/http/kcookiejar/kcookieserver_skel.cpp
if find .. -name '*.rej' | grep .; then echo "a patch did not fit"; exit 1; fi
python3 "$top"/gen.py .. > ../rules.mk
