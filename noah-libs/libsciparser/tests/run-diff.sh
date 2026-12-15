#!/bin/sh
# Differential run of the numeric and string cases: vendor vs reconstruction, under qemu-mipsel.
# Usage: run-diff.sh <vendor-libsciparser.so> <reconstructed-libsciparser.so> <workdir> <cases-file>
# Builds numh (dlopen harness) into <workdir>, runs both libraries, prints the diff.
set -u
VENDOR=$1; OURS=$2; W=$3; CASES=$4
HERE=$(cd "$(dirname "$0")" && pwd)
TC=${TC:-$HERE/../../../../mipseltools-gcc412-lnx26}
QTL=${QTL:-$HERE/../../../../np1501/fullrootfs/mnt/ProgFS/qt-2.3.10/lib}
FT=${FT:-$HERE/../../../../np1501/fullrootfs/usr/lib}
mkdir -p "$W/vendor" "$W/ours"
$TC/bin/mipsel-linux-gcc -O1 -w -o "$W/numh" "$HERE/numh.c" -ldl || exit 1
cp "$VENDOR" "$W/vendor/libsciparser.so"
cp "$OURS" "$W/ours/libsciparser.so"
for side in vendor ours; do
  (cd "$W" && qemu-mipsel -L "$TC" -E LD_LIBRARY_PATH="$QTL:$FT:$TC/lib:$TC/mipsel-linux/lib" \
     ./numh "./$side/libsciparser.so" "$CASES" > "$W/$side.out" 2>/dev/null)
done
if diff "$W/vendor.out" "$W/ours.out" > "$W/diff.txt"; then
  echo "IDENTICAL ($(wc -l < "$W/vendor.out") lines)"
else
  echo "DIFFERENT: see $W/diff.txt"; exit 1
fi
