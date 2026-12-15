#!/bin/sh
# Differential test of CalcDouble2Str: vendor machine code vs ../sciparser.c, under qemu-mipsel,
# plus a check that qemu runs the reconstruction like a native (host) build of the same code.
# Usage: fmt-diff.sh <vendor-libsciparser.so> <workdir> [nrandom]
set -u
VENDOR=$1; W=$2; N=${3:-2000}
HERE=$(cd "$(dirname "$0")" && pwd)
TC=${TC:-$HERE/../../../../mipseltools-gcc412-lnx26}
mkdir -p "$W"
$TC/bin/mipsel-linux-gcc -O1 -w -I"$HERE/.." -o "$W/fmtdiff" "$HERE/fmtdiff.c" "$HERE/../sciparser.c" -ldl -lm || exit 1
${HOSTCC:-cc} -O1 -w -DHOST -I"$HERE/.." -o "$W/fmtdiff-host" "$HERE/fmtdiff.c" "$HERE/../sciparser.c" -lm || exit 1
RUN="qemu-mipsel -L $TC -E LD_LIBRARY_PATH=$TC/lib:$TC/mipsel-linux/lib"
$RUN "$W/fmtdiff" "$VENDOR" "$N"; r=$?
$RUN "$W/fmtdiff" -dump "$N" > "$W/dump-qemu.txt"
"$W/fmtdiff-host" -dump "$N" > "$W/dump-host.txt"
if cmp -s "$W/dump-qemu.txt" "$W/dump-host.txt"; then
  echo "qemu vs host (reconstruction): identical ($(wc -l < "$W/dump-host.txt") outputs)"
else
  echo "qemu vs host (reconstruction): DIFFERENT ($(diff "$W/dump-qemu.txt" "$W/dump-host.txt" | grep -c '^<') lines)"; r=1
fi
exit $r
