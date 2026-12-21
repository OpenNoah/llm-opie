#!/bin/bash
# run.sh LIB OUTDIR FILE OFFSET LENGTH XOR [STEP...]
# One harness run: copies LIB to OUTDIR/libmplayer.so and runs the driver on it under
# qemu-user; OUTDIR gets log, pcm, frame dumps; stdout/stderr of the run go to stdout.
# Environment (set by the Makefile, see README.md):
#   ROOTFS   device root file system (libc, libpthread, Qt libraries)
#   HBIN     directory with shim.so and drv
#   QEMU     qemu-user binary (qemu-mipsel)
#   TMO      real-time limit in seconds (SIGKILL; default 600)
#   DUMP     dump every Nth changed frame (default 25)
#   MPH_STALL, MPH_WATCH, MPH_FBGUARD  passed to the shim
set -e
: "${ROOTFS:?}" "${HBIN:?}"
QEMU=${QEMU:-qemu-mipsel}
lib=$1; out=$2; shift 2
mkdir -p "$out"
out=$(cd "$out" && pwd)
hbin=$(cd "$HBIN" && pwd)
rootfs=$(cd "$ROOTFS" && pwd)
case $1 in /*) ;; *) set -- "$(pwd)/$1" "${@:2}" ;; esac
cp -f "$lib" "$out/libmplayer.so"
rm -f "$out"/frame*.rgb565
cd "$out"
# libmplayer.so does not list libpng/libjpeg/libz in NEEDED (its users get them via Qt)
exec timeout -s KILL "${TMO:-600}" "$QEMU" -L "$rootfs" \
  -E LD_PRELOAD="$hbin/shim.so $rootfs/usr/lib/libpng12.so.0 $rootfs/usr/lib/libjpeg.so.62 $rootfs/lib/libz.so.1" \
  -E LD_LIBRARY_PATH="$rootfs/mnt/ProgFS/QtPalmtop/lib:$rootfs/usr/lib:$rootfs/lib" \
  -E MPH_LOG="$out/log" -E MPH_PCM="$out/pcm" -E MPH_DUMPEVERY="${DUMP:-25}" \
  ${MPH_STALL:+-E MPH_STALL=$MPH_STALL} ${MPH_WATCH:+-E MPH_WATCH=$MPH_WATCH} ${MPH_FBGUARD:+-E MPH_FBGUARD=1} \
  "$hbin/drv" "$out/libmplayer.so" "$@" < /dev/null
