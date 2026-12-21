# qemu-user playback harness for libmplayer.so

Plays a movie through the library's API with the vendor `libmplayer.so` and with ours, under
qemu-user and the device's own root file system, and compares what comes out: every
picture written to the frame buffer (hashed, with its virtual time), every byte of PCM
written to the sound device, the device calls and stdout. Runs are deterministic, so
"identical" means byte for byte.

## Requirements

- `qemu-mipsel` (qemu-user, little-endian MIPS o32); `QEMU=` to use another binary.
- The MIPS toolchain on `PATH` (as for building the library), for the shim and driver.
- The device root file system (glibc 2.3.6 with LinuxThreads, the Qt libraries):
  `ROOTFS=`, default `../../../np1501/fullrootfs`. The vendor library defaults to
  `VENDOR=` as in the main Makefile.
- `python3`, `bash`, coreutils.
- A test clip (`CLIP=`), see below.

## Test clip

Not part of the repository. Use an AVI like the ones the vendor applications play: XviD
video 320x240 at 25 fps and MP3 audio (the results quoted in notes 25 used 22050 Hz
stereo). About 10 seconds is enough: the scenarios assume the clip is at least 7 s long,
and longer clips only make the runs slower. Cut one with a stream copy, without
re-encoding, e.g. from one of the movies on the device's user disk:

    ffmpeg -i movie.avi -t 10 -c copy clip.avi

The `xor` and `seekxor` scenarios use a container that `mkpack.py` makes from the clip:
the clip XOR-ed with 0x5a at offset 4096, as `PlayMp4MediaFile` reads embedded movies.

## Use

    make harness-run CLIP=/path/to/clip.avi               # all scenarios
    make harness-run CLIP=/path/to/clip.avi SCEN="plain seek"

One line per scenario: the vendor run's summary (changed frames, PCM bytes, PCM hash) and
`IDENTICAL`, or what differed (`STDOUT-DIFF`, `LOG-DIFF`, `PCM-DIFF`, `NO-END(...)` when a
run did not finish). In the logs, code addresses (`libmplayer.so+0x...`) are masked before
comparing. Results go to `objs/harness/r/`: `v-NAME/` (vendor) and `o-NAME/` (ours), each with
`log`, `pcm` (raw S16LE at the rate in the log) and `frameNNNN.rgb565` (every 25th changed
frame, 320x240 RGB565; `DUMP=N` in the environment changes the interval), plus `v-NAME.out` and
`o-NAME.out` (stdout and stderr). A whole run takes about 25 s. Scenarios that hit glibc's
abort take longer, because they end on the stall timeout (20 s).

`run.sh` runs a single case by hand, and `drv.c` lists the scenario steps. For example:

    ROOTFS=... HBIN=objs/harness bash tools/harness/run.sh libmplayer.so out clip.avi -1 0 0 s 2000 pos

## Scenarios

| name | calls |
|------|-------|
| plain | `PlayMp4MediaFileA(clip, {0,0,320,240}, 0)` to the end |
| xor | `PlayMp4MediaFile(pack, 4096, length, rect, 0x5a)` |
| seek | `PlayerGetPosition`, `PlayerGetTimeLen`, `PlayerSetPlayPos` forward and back |
| pause | `PauseMp4Media`/`ContinueMp4MediaPlay`, then the `A` variants |
| quick | `Mp4_QuickForword`, `Mp4_QuickBackword` |
| ab | `PlayerSetPlayPosA` modes 1, 3, 0 (A-B repeat) |
| mode | `ChangePlayMode` 1, 4, 0 (restart through `mplayer_again_play`) |
| rect | `ChangeValidRect`, then `ChangeValidRect(NULL)` |
| stop | `StopMp4Media` |
| seekxor | seeks in the embedded movie |
| missing | `PlayMp4MediaFileA` on a file that does not exist (both libraries crash in `mplayer_syncstream_open`) |
| disp0..disp4, disp1b | `PlayMp4MediaFileA` display modes 0-4 with various rectangles (`CalcAutoScale`, swscale) |

## How it works

`drv` loads the library with `dlopen` and calls it as the applications do. `shim.so`
(`LD_PRELOAD`) emulates the devices and controls time:

- `/dev/fb0`: a 320x240 RGB565 frame buffer in a temp file in the run directory. It is
  hashed at every sleep, and each change is logged as `F <virtual µs> <hash>`.
- `/dev/sound/dsp`: OSS emulation with a 32 KiB buffer that drains at the configured rate
  in virtual time; the accepted PCM is saved. Mixer writes (the vendor volume ramp) are logged.
- Virtual clock: `gettimeofday`/`time` return it, and sleeps advance it without sleeping.
  Each `gettimeofday` call advances it by 10 µs, because the vendor playback loop polls the
  timer instead of sleeping.
- Threads: LinuxThreads hangs under qemu-user, and the device glibc's ucontext functions
  are stubs. The application and the playback thread therefore run as two coroutines. The
  second stack is made with `sigaltstack` and a signal handler that calls `setjmp`, and the
  two sides switch deterministically in virtual time.
- Diagnostics: crash signals, `exit()`, and frees that glibc would reject are logged with the
  caller as library+offset. For a rejected free, the shim also logs the most recent large
  block that contains the pointer, where it was allocated, and whether (and from where) it was
  already freed. If virtual time stops for `MPH_STALL` seconds (default 20), the shim logs the
  PC and ends the run. This is needed because glibc's abort hangs in LinuxThreads under qemu.
  `MPH_WATCH=N` logs a PC sample every second after N seconds. `MPH_FBGUARD=1` puts an
  inaccessible page after the frame buffer, so a write past its end faults and the writer is
  logged (this changes the memory layout, so use it for diagnosis only, not for comparisons).
- libpng, libjpeg and libz are preloaded: libmplayer.so does not list them in NEEDED.

Note: the library's signal handler returns (as the vendor's does), so SIGTERM does not end a
run; `run.sh` enforces its time limit (`TMO`, default 600 s) with SIGKILL.
