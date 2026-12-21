#!/bin/bash
# all.sh [NAME...]: run each scenario with the vendor library and ours (in parallel) and
# compare stdout, the shim log (frame hashes with virtual times, device calls; code
# addresses masked) and the PCM. Prints one line per scenario; exit status 1 if any differ.
# Environment (set by the Makefile, see README.md):
#   CLIP     test clip (AVI, XviD + MP3, 320x240), not part of the repository
#   VENDOR   vendor libmplayer.so      OURS  our libmplayer.so
#   OUT      result directory (OUT/v-NAME, OUT/o-NAME, OUT/*.out)
#   ROOTFS, HBIN, QEMU, TMO           see run.sh
set -e
: "${CLIP:?set CLIP to a test clip, see README.md}" "${VENDOR:?}" "${OURS:?}" "${OUT:?}"
here=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$OUT"
clip=$(cd "$(dirname "$CLIP")" && pwd)/$(basename "$CLIP")
# the clip XOR-ed with 0x5a at offset 4096 of a container, for PlayMp4MediaFile
pack=$OUT/pack.bin
python3 "$here/mkpack.py" "$clip" "$pack" 4096 90
L=$(stat -c %s "$clip")
declare -A S=(
  [plain]="C -1 0 0"
  [xor]="P 4096 $L 90"
  [seek]="C -1 0 0 s 2000 pos len seek 70 s 1000 pos seek 20 s 1500 pos"
  [pause]="C -1 0 0 s 1500 pause s 2000 pos cont s 1000 pauseA s 500 contA s 1000 pos"
  [quick]="C -1 0 0 s 1000 qf s 1500 pos qb s 1000 pos"
  [ab]="C -1 0 0 s 1500 posA 1 30 50 s 3000 pos posA 3 0 0 s 1000 posA 0 0 0 s 500"
  [mode]="C -1 0 0 s 1500 mode 1 s 1500 mode 4 s 1000 mode 0 s 1000"
  [rect]="C -1 0 0 s 1000 rect 40 30 279 209 s 1500 norect s 1000"
  [stop]="C -1 0 0 s 2500 pos stop s 500"
  [seekxor]="P 4096 $L 90 s 1500 seek 60 s 1000 pos seek 10 s 800 pos"
  [disp0]="C -1 0 10,20,200,150 s 3000"
  [disp1]="C -1 1 20,30,250,200 s 3000"
  [disp1b]="C -1 1 0,0,300,120 s 3000"
  [disp2]="C -1 2 20,30,250,200 s 3000"
  [disp3]="C -1 3 20,30,250,200 s 3000"
  [disp4]="C -1 4 0 s 3000"
  [missing]="N -1 0 0"
)
names=${*:-plain xor seek pause quick ab mode rect stop seekxor disp0 disp1 disp1b disp2 disp3 disp4 missing}
for n in $names; do
  [ -n "${S[$n]}" ] || { echo "unknown scenario $n"; exit 2; }
done
set +e
for n in $names; do
  set -- ${S[$n]}
  case $1 in C) f=$clip ;; P) f=$pack ;; N) f=$OUT/no-such-file.avi ;; esac
  shift
  bash "$here/run.sh" "$VENDOR" "$OUT/v-$n" "$f" "$@" > "$OUT/v-$n.out" 2>&1 &
  bash "$here/run.sh" "$OURS" "$OUT/o-$n" "$f" "$@" > "$OUT/o-$n.out" 2>&1 &
done
wait
rc=0
mask() { sed 's/libmplayer\.so+0x[0-9a-f]*/libmplayer.so+X/' "$1"; }
for n in $names; do
  v=$OUT/v-$n; o=$OUT/o-$n
  res=
  grep -q ' END ' "$v/log" 2>/dev/null || res="NO-END(vendor)"
  grep -q ' END ' "$o/log" 2>/dev/null || res="$res NO-END(ours)"
  diff -q "$v.out" "$o.out" > /dev/null || res="$res STDOUT-DIFF"
  # code addresses differ between the libraries: compare logs without them
  diff -q <(mask "$v/log") <(mask "$o/log") > /dev/null || res="$res LOG-DIFF"
  cmp -s "$v/pcm" "$o/pcm" || res="$res PCM-DIFF"
  [ -z "$res" ] || rc=1
  printf '%-8s %-50s %s\n' "$n" "$(grep -a ' END ' "$v/log" | cut -d' ' -f3-)" "${res:-IDENTICAL}"
done
exit $rc
