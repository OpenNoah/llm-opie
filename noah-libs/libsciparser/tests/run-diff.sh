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
# Audit 2026-12-15 (tool defect): the script cd's into $W below, so a RELATIVE
# cases path resolved against $W and numh read nothing -> a vacuous
# "IDENTICAL (0 lines)". Resolve CASES to an absolute path first, and fail if
# the vendor side produced no output at all (the vacuous-pass signature). (Not
# every case line emits a line -- 'm' state-setters etc. -- so the output count
# is not compared against the case count.)
case "$CASES" in
  /*) : ;;
  *)  CASES=$(pwd)/"$CASES" ;;
esac
[ -f "$CASES" ] || { echo "ERROR: cases file not found: $CASES"; exit 1; }
mkdir -p "$W/vendor" "$W/ours"
$TC/bin/mipsel-linux-gcc -O1 -w -o "$W/numh" "$HERE/numh.c" -ldl || exit 1
cp "$VENDOR" "$W/vendor/libsciparser.so"
cp "$OURS" "$W/ours/libsciparser.so"
for side in vendor ours; do
  (cd "$W" && qemu-mipsel -L "$TC" -E LD_LIBRARY_PATH="$QTL:$FT:$TC/lib:$TC/mipsel-linux/lib" \
     ./numh "./$side/libsciparser.so" "$CASES" > "$W/$side.out" 2>/dev/null)
done
NL=$(wc -l < "$W/vendor.out")
if [ "$NL" -eq 0 ]; then
  echo "ERROR: vendor.out is empty (vacuous run? bad cases path: $CASES)"
  exit 1
fi
if diff "$W/vendor.out" "$W/ours.out" > "$W/diff.txt"; then
  echo "IDENTICAL ($NL lines)"
else
  echo "DIFFERENT: see $W/diff.txt"; exit 1
fi
