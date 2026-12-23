#!/bin/bash
# hdrcheck.sh: does a change to the dictionary libraries' headers change the dictionary apps?
#
#   hdrcheck.sh [-r REV] [-d SCRATCH] [-k] [-j N] [APP...]
#
# Builds every dictionary app (each noah-apps/<app> whose Makefile includes
# dictcommon/dictinc.mk, or the APPs given) from a clean copy of its working-tree
# sources twice: once against the noah-libs headers of git revision REV (default HEAD)
# and once against the working-tree headers. It compares the two builds and prints
# one line per app:
#   <app>: identical (<n> files)
#   <app>: DIFFERS: <binary and/or objects>
#   <app>: build failed with the REV|working-tree headers: <first error line>
# The exit status is 0 only if every app is identical. If not, the scratch
# directory (build logs, both builds) is kept and its path printed.
#
# Why: gcc 4.1's code for a function can depend on how many declarations precede
# it (notes 21, "Declaration-count effect"), so even an unrelated header addition
# can change an app. Run this on every header change.
#
#   -r REV      the reference header revision (default HEAD)
#   -d SCRATCH  scratch directory (default: a new mktemp -d, removed afterwards)
#   -k          keep the scratch directory (its path is printed)
#   -j N        make jobs (default 8)
#
# The toolchain (mipsel-linux-*) must be on PATH, as for the app Makefiles.
# The header sets are the noah-libs directories named in dictinc.mk and in the
# dictionary apps' Makefiles, plus every
# noah-libs directory their headers include by relative path (../libX/...).
# The apps' build uses its own Makefile with DICTLIBS pointing at the header set,
# so the include order is the apps' own.

set -u
REV=HEAD; SCR=; KEEP=0; JOBS=8; TMPSCR=0
while getopts r:d:kj: o; do
    case $o in
    r) REV=$OPTARG ;;
    d) SCR=$OPTARG ;;
    k) KEEP=1 ;;
    j) JOBS=$OPTARG ;;
    *) sed -n '2,30p' "$0"; exit 2 ;;
    esac
done
shift $((OPTIND - 1))

HERE=$(cd "$(dirname "$0")" && pwd)
REPO=$(cd "$HERE/../.." && pwd)            # opie-vendor
TOP=$(cd "$REPO/.." && pwd)                # its parent (np1501, qt-2.3.10, ...)
REPONAME=$(basename "$REPO")
git -C "$REPO" rev-parse --verify -q "$REV^{commit}" > /dev/null || { echo "no such revision: $REV"; exit 2; }

if [ -z "$SCR" ]; then
    SCR=$(mktemp -d); TMPSCR=1
else
    mkdir -p "$SCR"
fi

# The scratch tree mirrors the paths the app Makefiles use (../../include,
# ../../library, ../../../np1501, ../../../qt-2.3.10, ...): links to the real ones.
mkdir -p "$SCR/top/$REPONAME/noah-apps"
for e in "$TOP"/*; do
    [ "$(basename "$e")" = "$REPONAME" ] || ln -sfn "$e" "$SCR/top/$(basename "$e")"
done
for e in "$REPO"/*; do
    case $(basename "$e") in noah-apps|noah-libs) ;; *) ln -sfn "$e" "$SCR/top/$REPONAME/$(basename "$e")" ;; esac
done
APPDIR=$SCR/top/$REPONAME/noah-apps

# The header directories: those named in dictinc.mk and in the dictionary apps'
# Makefiles (an app can add a library of its own, e.g. HandBookcase's libnmui).
LIBS=$({ cat "$HERE/dictinc.mk"; grep -l 'dictinc\.mk' "$REPO"/noah-apps/*/Makefile | xargs cat; } |
       grep -o '\$(DICTLIBS)/lib[A-Za-z0-9_]*' | sed 's/.*\///' | sort -u | tr '\n' ' ')
changed=1
while [ $changed = 1 ]; do
    changed=0
    for l in $LIBS; do
        for r in $(cat "$REPO/noah-libs/$l"/*.h 2>/dev/null | sed -n 's/^#include "\.\.\/\(lib[A-Za-z0-9_]*\)\/.*/\1/p'); do
            case " $LIBS " in *" $r "*) ;; *) LIBS="$LIBS $r"; changed=1 ;; esac
        done
    done
done

# hdrset NAME: the headers (and .cpp files: searchall compiles some of
# libStudyEngine's) of revision REV (rev) or of the working tree (work)
hdrset() {
    local d=$SCR/hdr/$1 l f
    rm -rf "$d"
    for l in $LIBS; do
        mkdir -p "$d/$l"
        if [ "$1" = rev ]; then
            for f in $(git -C "$REPO" ls-tree --name-only "$REV" "noah-libs/$l/" | grep -E '\.(h|cpp)$'); do
                git -C "$REPO" show "$REV:$f" > "$d/$l/$(basename "$f")"
            done
        else
            for f in "$REPO/noah-libs/$l"/*.h "$REPO/noah-libs/$l"/*.cpp; do [ -e "$f" ] && cp "$f" "$d/$l/"; done
        fi
    done
}
hdrset rev
hdrset work

if [ $# = 0 ]; then
    set -- $(cd "$REPO/noah-apps" && grep -l 'dictcommon/dictinc.mk' */Makefile 2>/dev/null | sed 's,/Makefile,,' | sort)
fi

# firsterr LOG: the first error line of a build log
firsterr() { grep -m1 -E 'error|Error|No such file' "$1" | cut -c1-160; }

# build APP SET: clean build of APP against header set SET into $SCR/out/SET/APP
build() {
    local a=$1 s=$2
    rm -rf "$APPDIR/$a" "$APPDIR/dictcommon"
    cp -r "$REPO/noah-apps/dictcommon" "$REPO/noah-apps/$a" "$APPDIR/"
    # sources shared between apps (built from ../<dir>/src by the apps that use them)
    for d in nk2public WikiHandPublic; do
        rm -rf "$APPDIR/$d"
        [ -d "$REPO/noah-apps/$d" ] && cp -r "$REPO/noah-apps/$d" "$APPDIR/"
    done
    (cd "$APPDIR/$a" && make clean > /dev/null 2>&1; rm -f *.o *.d moc_*.cpp "$a")
    (cd "$APPDIR/$a" && make -j"$JOBS" DICTLIBS="$SCR/hdr/$s" > "$SCR/build-$a-$s.log" 2>&1) || return 1
    rm -rf "$SCR/out/$s/$a"; mkdir -p "$SCR/out/$s/$a"
    cp "$APPDIR/$a"/*.o "$APPDIR/$a/$a" "$SCR/out/$s/$a/"
}

status=0
for a in "$@"; do
    if ! build "$a" rev; then
        echo "$a: build failed with the $REV headers: $(firsterr "$SCR/build-$a-rev.log")"; status=1; continue
    fi
    if ! build "$a" work; then
        echo "$a: build failed with the working-tree headers: $(firsterr "$SCR/build-$a-work.log")"; status=1; continue
    fi
    diffs=
    for f in $(cd "$SCR/out/rev/$a" && ls); do
        cmp -s "$SCR/out/rev/$a/$f" "$SCR/out/work/$a/$f" || diffs="$diffs $f"
    done
    if [ -z "$diffs" ]; then
        echo "$a: identical ($(ls "$SCR/out/work/$a" | wc -l) files)"
    else
        echo "$a: DIFFERS:$diffs"; status=1
    fi
done
if [ $KEEP = 1 ] || [ $status != 0 ]; then
    echo "scratch: $SCR"
elif [ $TMPSCR = 1 ]; then
    rm -rf "$SCR"
fi
exit $status
