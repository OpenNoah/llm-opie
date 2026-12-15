/*
 * librecorder.so.1 -- WAV playback and recording for the NP1501 (Noah, JZ4740).
 *
 * Reconstructed from the vendor binary (np1501 /mnt/ProgFS/QtPalmtop/lib/librecorder.so.1,
 * stripped, 26 exports). Export names, signatures and behaviour follow the vendor build;
 * helper names and the state layout are reconstructed. Vendor early-return paths are kept
 * on purpose and marked "RE:".
 *
 * Audio: OSS-style /dev/dsp with SNDCTL_DSP_* ioctls. Playback and recording each run in a
 * detached pthread that polls a one-byte state every 100 ms.
 */
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/statfs.h>
#include <sys/types.h>
#include <unistd.h>

/* RE: jz driver ioctls; the SNDCTL names are the OSS ones. */
#define DSP_PAUSE          0x20005000  /* pause playback */
#define DSP_SYNC           0x20005001
#define DSP_SPEED          0xc0045002
#define DSP_STEREO         0xc0045003
#define DSP_SAMPLESIZE     0xc0045005  /* == SNDCTL_DSP_SETFMT */
#define MIXER_READ_VOLUME  0x40044d00
#define MIXER_WRITE_VOLUME 0xc0044d00

#define WAV_CHUNK          0x400       /* bytes per read/write */
#define WAV_BYTES_PER_SEC  32000       /* 16 kHz, 16 bit, mono */
#define WAV_SEEK_UNIT      0xc80       /* 3200 bytes = 0.1 s */

#define STATE_STOP   0x71            /* 'q' */
#define STATE_PAUSE  0x70            /* 'p' */

/* ---- Shared state (vendor .data/.bss) --------------------------------------------- */

static int   g_stereo;               /* channels == 2 */
static int   g_playing;              /* 1 while a play thread runs (IsPlayWAVOnIdle) */
static int   g_loop;                 /* PlayWAVFile loop flag */
static int   g_stream;               /* wav_set_filestream was called */
static int   g_seek_req;             /* wav_seek() pending */
static int   g_pos_req;              /* set_playwav_position() pending */
static int   g_pos_val;              /* position in 0.1 s units */
static volatile signed char g_play_state;   /* STATE_STOP, STATE_PAUSE, 0 */
static char  g_play_name[256];
static int   g_bits;                 /* bits per sample */
static int   g_rate = 16000;         /* sample rate (audit D7: vendor .data initial 16000) */
static float g_seek_factor = 1.0f;   /* wav_seek() fraction (audit D7: vendor .data initial 1.0f) */
static int   g_remaining;            /* bytes left to play */
static int   g_total;                /* bytes in the file */
static int   g_play_fd;              /* /dev/dsp for playback (audit D7: vendor keeps this in
                                          .bss, so it starts at 0, not -1; observable only if
                                          Destroy/Pause/Continue run before InitPlayWAV) */
static int   g_rec_fd = -1;          /* /dev/dsp for recording */
static volatile signed char g_rec_state;    /* STATE_STOP, STATE_PAUSE, 0 */
static int   g_rec_bytes;
static char  g_rec_name[256];
static pthread_t g_play_tid;
static pthread_t g_rec_tid;

/* wav_set_filestream() argument block: the worker reads buf, then len. */
struct wav_arg {
    const unsigned char *buf;
    int len;
};
static struct wav_arg g_wav_arg;
static pthread_t g_wav_tid;

/* ---- Prototypes -------------------------------------------------------------------- */

int open_dsp(const char *dev, int flags);
int StopPlayWAV(void);
int StopRecordWAV(void);

static void *wav_thread(void *arg);
static void *playfile_thread(void *arg);
static void *recfile_thread(void *arg);
static int playbuffer(const unsigned char *buf, int len);
static void play_loop(int fd);
static void write_header_start(int fd, int data_len);
static void write_header_final(int fd, int data_len);
int test_wavefile(int fd, int *hdr);

/* ---- Mixer ------------------------------------------------------------------------- */

void setVolume(unsigned int vol)
{
    int fd;
    unsigned int v = vol;

    fd = open("/dev/mixer", O_RDWR);
    if (fd >= 0) {
        v = (v << 8) | v;
        ioctl(fd, MIXER_WRITE_VOLUME, &v);
        close(fd);
    }
}

unsigned int getVolume(void)
{
    int fd;
    int v = 0;

    fd = open("/dev/mixer", O_RDWR);
    if (fd < 0)
        return 0;
    ioctl(fd, MIXER_READ_VOLUME, &v);
    close(fd);
    return (v >> 8) & 0xff;
}

/* ---- WAV header -------------------------------------------------------------------- */

/* Parse the WAV header. A canonical 44-byte header ('data' at 36) is checked in hdr as it
 * stands; otherwise a 56-byte header with a 'fact' chunk (data at 48) is read from fd.
 * On success sets g_stereo, g_bits, g_rate and g_remaining and returns 0; else -1. */
int test_wavefile(int fd, int *hdr)
{
    int ret;

    read(fd, hdr, 0x2c);
    if (hdr[9] == 0x61746164) {
        if (hdr[0] == 0x46464952 && hdr[2] == 0x45564157 && hdr[3] == 0x20746d66
            && hdr[9] == 0x61746164) {
            if ((short)hdr[5] == 1) {
                if (*(unsigned short *)((char *)hdr + 0x16) < 3) {
                    if (hdr[7] == hdr[6] * (unsigned int)*(unsigned short *)(hdr + 8)) {
                        g_stereo = (*(short *)((char *)hdr + 0x16) == 2);
                        g_bits = *(unsigned short *)((char *)hdr + 0x22);
                        g_rate = hdr[6];
                        g_remaining = hdr[10];
                        ret = 0;
                    } else {
                        ret = -1;
                    }
                } else {
                    ret = -1;
                }
            } else {
                ret = -1;
            }
        } else {
            ret = -1;
        }
        return ret;
    }

    lseek(fd, 0, 0);
    read(fd, hdr, 0x38);
    if (hdr[0] == 0x46464952 && hdr[2] == 0x45564157 && hdr[3] == 0x20746d66
        && hdr[9] == 0x74636166 && hdr[12] == 0x61746164) {
        if ((short)hdr[5] == 1) {
            if (*(unsigned short *)((char *)hdr + 0x16) < 3) {
                if (hdr[7] == hdr[6] * (unsigned int)*(unsigned short *)(hdr + 8)) {
                    g_stereo = (*(short *)((char *)hdr + 0x16) == 2);
                    g_bits = *(unsigned short *)((char *)hdr + 0x22);
                    g_rate = hdr[6];
                    g_remaining = hdr[13];
                    ret = 0;
                } else {
                    ret = -1;
                }
            } else {
                ret = -1;
            }
        } else {
            ret = -1;
        }
    } else {
        ret = -1;
    }
    return ret;
}

/* Duration of a WAV file in whole seconds, or 0 when it is not a usable PCM file. */
unsigned int getWavFileTime(const char *path)
{
    int fd;
    int hdr[256 / 4];
    unsigned int secs = 0;

    memset(hdr, 0, sizeof(hdr));
    fd = open(path, O_RDONLY, 0);
    if (fd == -1) {
        perror(path);
        return 0;
    }
    read(fd, hdr, 0x2c);
    if (hdr[9] == 0x61746164) {
        close(fd);
        if (hdr[0] == 0x46464952 && hdr[2] == 0x45564157 && hdr[3] == 0x20746d66
            && hdr[9] == 0x61746164) {
            if ((short)hdr[5] == 1) {
                if (*(unsigned short *)((char *)hdr + 0x16) < 3) {
                    if (hdr[7] == hdr[6] * (unsigned int)*(unsigned short *)(hdr + 8)) {
                        g_stereo = (*(short *)((char *)hdr + 0x16) == 2);
                        g_bits = *(unsigned short *)((char *)hdr + 0x22);
                        g_rate = hdr[6];
                        if ((int)hdr[7] < 1)
                            secs = 0;
                        else
                            secs = (unsigned int)hdr[10] / (unsigned int)hdr[7];
                    }
                }
            }
        }
        return secs;
    }

    lseek(fd, 0, 0);
    read(fd, hdr, 0x38);
    close(fd);
    if (hdr[0] == 0x46464952 && hdr[2] == 0x45564157 && hdr[3] == 0x20746d66
        && hdr[9] == 0x74636166 && hdr[12] == 0x61746164) {
        if ((short)hdr[5] == 1) {
            if (*(unsigned short *)((char *)hdr + 0x16) < 3) {
                if (hdr[7] == hdr[6] * (unsigned int)*(unsigned short *)(hdr + 8)) {
                    g_stereo = (*(short *)((char *)hdr + 0x16) == 2);
                    g_bits = *(unsigned short *)((char *)hdr + 0x22);
                    g_rate = hdr[6];
                    if ((int)hdr[7] < 1)
                        secs = 0;
                    else
                        secs = (unsigned int)hdr[13] / (unsigned int)hdr[7];
                }
            }
        }
    }
    return secs;
}

/* ---- Playback from memory ---------------------------------------------------------- */

/* Write buf to /dev/dsp in WAV_CHUNK pieces, honouring stop and pause.
 *
 * Audit 2026-12-15 D3/D6 (deviation kept): the vendor passes an UNINITIALISED stack
 * slot (44(s8), never written) as both the write() count and the len decrement, and
 * uses the computed chunk (36(s8) = min(len,1024)) only for the memcpy; it also has a
 * "+++++++ -1   ------- " puts when len <= 0 and that slot happens to be -1. We use the
 * computed chunk throughout (deterministic, no uninitialised read) and omit the
 * diagnostic. The vendor's behaviour depends on stack garbage (if the slot is 0 it would
 * write 0 bytes forever), so it is not reproduced. */
static int playbuffer(const unsigned char *buf, int len)
{
    unsigned char tmp[WAV_CHUNK + 8];
    int chunk;
    int n;

    for (;;) {
        if (len == 0)
            break;
        if (g_play_state == STATE_STOP) {
            g_play_state = 0;
            puts("===========quit==========");
            break;
        }
        if (g_play_state == STATE_PAUSE) {
            puts("===========paused==========");
            while (g_play_state == STATE_PAUSE)
                usleep(100000);
            puts("===========continue==========");
        }
        chunk = (unsigned int)len > WAV_CHUNK ? WAV_CHUNK : len;
        if (len < 1) {
            len = 0;
            continue;
        }
        memcpy(tmp, buf, chunk);
        buf += chunk;
        n = write(g_play_fd, tmp, chunk);
        if (n != chunk) {
            puts("++++++++-------- ");
            return 0;
        }
        len -= chunk;
    }
    puts("*******###### playbuffer(int play_fd) end");
    return 0;
}

/* Audit 2026-12-15 D4 (deviation kept): the vendor calls test_wavefile() with the
 * header pointer as the first argument and a STALE second register -- the last
 * memcpy(hdr+26, buf+26, 18) at 0x1494 leaves a1 = a->buf+44 (glibc 2.3.6 memcpy
 * advances a1 by the bytes copied), so the vendor validates the PCM bytes AFTER the
 * header and a normal in-memory WAV fails (returns -1, g_playing cleared). We pass the
 * header for both, so we parse the real header and play. This is the wav_set_filestream
 * path; no firmware binary calls wav_set_filestream, so there is no in-firmware
 * consumer. The earlier claim that "behaviour is checked by the differential run" was
 * wrong: wav_thread never runs under the qemu harness (clone() -> EINVAL). */
static void *wav_thread(void *arg)
{
    struct wav_arg *a = (struct wav_arg *)arg;
    /* Audit 2026-12-15 D8: the vendor's header buffer is ~1 KB (s8+28..1052); test_wavefile's
     * fact path reads hdr[48..55]. Ours was 44 bytes, so that read ran past the end (UB).
     * Enlarged to 1024 to match the vendor and remove the out-of-bounds read (the bytes
     * past the 44-byte header are uninitialised here, as in the vendor). */
    unsigned char hdr[1024];
    int v;

    g_playing = 1;
    if (a == NULL) {
        perror(NULL);
        g_playing = 0;
        return NULL;
    }
    puts("************* play_callback  *********");
    memcpy(hdr, a->buf, 0x18);
    puts("*******###### playbuffer(int play_fd) end");
    memcpy(hdr + 0x18, a->buf + 0x18, 2);
    memcpy(hdr + 0x1a, a->buf + 0x1a, 0x12);
    g_remaining = 0;
    if (test_wavefile((int)(long)hdr, (int *)hdr) < 0)
        goto done;

    if (ioctl(g_play_fd, DSP_SAMPLESIZE, &g_bits) < 0) {
        perror("/dev/dsp");
        close(g_play_fd);
        g_play_fd = -1;
        printf("===set  SNDCTL_DSP_SAMPLESIZE %d error!!!! \n", g_bits);
        return NULL;                /* RE: vendor returns without clearing g_playing */
    }
    v = 0x10;
    if (ioctl(g_play_fd, DSP_SAMPLESIZE, &v) < 0) {
        perror("/dev/dsp");
        close(g_play_fd);
        g_play_fd = -1;
        printf("===set  SNDCTL_DSP_SETFMT %d error!!!! \n", g_bits);
    }
    if (ioctl(g_play_fd, DSP_STEREO, &g_stereo) < 0) {
        perror("/dev/dsp");
        close(g_play_fd);
        g_play_fd = -1;
        printf("===set SNDCTL_DSP_STEREO %d error!!!! \n", g_stereo);
    }
    if (ioctl(g_play_fd, DSP_SPEED, &g_rate) < 0) {
        perror("/dev/dsp");
        close(g_play_fd);
        g_play_fd = -1;
        printf("===set SNDCTL_DSP_SPEED  %d error!!!! \n", g_rate);
        return NULL;                /* RE: vendor returns without clearing g_playing */
    }
    playbuffer(a->buf, a->len);
done:
    g_playing = 0;
    return NULL;
}

int wav_set_filestream(const unsigned char *buf, int len)
{
    g_stream = 1;
    g_wav_arg.buf = buf;
    g_wav_arg.len = len;
    pthread_create(&g_wav_tid, NULL, wav_thread, &g_wav_arg);
    pthread_detach(g_wav_tid);
    return 0;
}

/* ---- Playback from a file ---------------------------------------------------------- */

/* Copy the remaining bytes from fd to /dev/dsp, honouring stop, pause and seek requests.
 *
 * Audit 2026-12-15 D5: the vendor has an extra static sample-converter helper at 0x2b3c
 * (344 bytes; called from playbuffer 0x11f8 and here 0x2284 only when two locals are
 * non-zero, which never happens -- they are set to 0 and not changed). It is dead code
 * with no behaviour impact, so it is not reproduced. */
static void play_loop(int fd)
{
    unsigned char buf[WAV_CHUNK + 8];
    unsigned int chunk;
    int n, w;
    float total_f, pos;

    g_total = g_remaining;
    for (;;) {
        if (g_remaining == 0)
            break;
        if (g_play_state == STATE_STOP) {
            g_play_state = 0;
            break;
        }
        if (g_play_state == STATE_PAUSE) {
            while (g_play_state == STATE_PAUSE)
                usleep(100000);
        }
        chunk = (unsigned int)g_remaining > WAV_CHUNK ? WAV_CHUNK : (unsigned int)g_remaining;
        n = read(fd, buf, chunk);
        if (n < 1)
            break;
        w = write(g_play_fd, buf, n);
        if (w != n) {
            puts("error write +--------------- ");
            break;
        }
        if (g_seek_req == 0) {
            if (g_pos_req == 0) {
                g_remaining -= n;
            } else {
                lseek(fd, g_pos_val * WAV_SEEK_UNIT, 0);
                g_remaining = g_total - g_pos_val * WAV_SEEK_UNIT;
                g_pos_req = 0;
            }
        } else {
            total_f = (float)(unsigned int)g_total;
            lseek(fd, (int)(total_f * g_seek_factor), 0);
            pos = total_f - total_f * g_seek_factor;
            g_remaining = (int)(unsigned int)pos;
            g_seek_req = 0;
        }
    }
    g_remaining = 0;
}

static void *playfile_thread(void *arg)
{
    int fd;
    int hdr[1024 / 4 + 1];
    int v;

    g_playing = 1;
    fd = open((const char *)arg, O_RDONLY, 0);
    if (fd == -1) {
        perror((const char *)arg);
        g_playing = 0;
        return NULL;
    }
    g_remaining = 0;
    if (test_wavefile(fd, hdr) >= 0) {
        if (ioctl(g_play_fd, DSP_SAMPLESIZE, &g_bits) < 0) {
            perror("/dev/dsp");
            close(g_play_fd);
            g_play_fd = -1;
            printf("======wav===set  SNDCTL_DSP_SAMPLESIZE %d error!!!! \n", g_bits);
            if (fd != 0)
                close(fd);
            return NULL;            /* RE: vendor returns without clearing g_playing */
        }
        v = 0x10;
        if (ioctl(g_play_fd, DSP_SAMPLESIZE, &v) < 0) {
            perror("/dev/dsp");
            close(g_play_fd);
            g_play_fd = -1;
            printf("======wav=====set  SNDCTL_DSP_SETFMT %d error!!!! \n", g_bits);
            if (fd != 0)
                close(fd);
            return NULL;
        }
        if (ioctl(g_play_fd, DSP_STEREO, &g_stereo) < 0) {
            perror("/dev/dsp");
            close(g_play_fd);
            g_play_fd = -1;
            printf("======wav=====set SNDCTL_DSP_STEREO %d error!!!! \n", g_stereo);
            if (fd != 0)
                close(fd);
            return NULL;
        }
        if (ioctl(g_play_fd, DSP_SPEED, &g_rate) < 0) {
            perror("/dev/dsp");
            close(g_play_fd);
            g_play_fd = -1;
            printf("=====wav======set SNDCTL_DSP_SPEED  %d error!!!! \n", g_rate);
            /* Audit 2026-12-15 D2: the vendor does NOT close the WAV file fd on
             * this (SPEED) error path -- it branches straight to the epilogue
             * (0x30c8..0x3160), leaking fd. The SAMPLESIZE/SETFMT/STEREO paths do
             * close it (0x2e48/0x2f54/0x305c), as ours does. Matched here: the fd
             * is intentionally left open, as in the vendor. */
            return NULL;
        }
        play_loop(fd);
    }
    if (fd != 0)
        close(fd);
    g_playing = 0;
    return NULL;
}

int InitPlayWAV(void)
{
    g_play_state = 0;
    g_playing = 0;
    g_play_fd = -1;
    g_play_fd = open_dsp("/dev/dsp", 1);
    if (g_play_fd == -1) {
        g_play_fd = open_dsp("/dev/dsp0", 1);
        if (g_play_fd == -1) {
            perror("/dev/dsp0");
            printf("==========*initplaywave error  %d", g_play_fd);
            return -1;
        }
    }
    return 0;
}

int PlayWAVFile(const char *name, int loop)
{
    strcpy(g_play_name, name);
    g_playing = 1;
    g_loop = 0;
    if (loop == 1)
        g_loop = 1;
    pthread_create(&g_play_tid, NULL, playfile_thread, g_play_name);
    pthread_detach(g_play_tid);
    return 0;
}

int DestroyPlayWAVfast(void)
{
    StopPlayWAV();
    if (g_play_fd != -1) {
        close(g_play_fd);
        puts("fast wav dsp close !!!!! ");
        g_play_fd = -1;
    }
    return 0;
}

int DestroyPlayWAV(void)
{
    puts("DestroyPlayWAV()");
    StopPlayWAV();
    usleep(100000);
    if (g_play_fd != -1) {
        close(g_play_fd);
        puts("normal wav  dsp close !!!!!!!! ");
        g_play_fd = -1;
    }
    return 0;
}

int StopPlayWAV(void)
{
    g_play_state = STATE_STOP;
    return 0;
}

int PausePlayWAV(void)
{
    g_play_state = STATE_PAUSE;
    if (ioctl(g_play_fd, DSP_PAUSE, 0) < 0) {
        perror("/dev/dsp");
        return -1;
    }
    puts("=== PausePlayWAV ====");
    return 0;
}

int ContinuePlayWAV(void)
{
    g_play_state = 0;
    puts("====== ContinuePlayWAV =====");
    return 0;
}

/* Nonzero when no play thread is active. */
int IsPlayWAVOnIdle(void)
{
    return g_playing == 0;
}

/* Request a seek to a fraction (0.0 .. 1.0) of the file. */
void wav_seek(float fraction)
{
    g_seek_req = 1;
    g_seek_factor = fraction;
}

/* Request a seek to a position in 0.1 s units. */
void set_playwav_position(int tenths)
{
    g_pos_req = 1;
    g_pos_val = tenths;
}

/* Elapsed playback time in 0.1 s units. */
int wav_getCurTime(void)
{
    return (int)((unsigned int)(g_total * 10) / WAV_BYTES_PER_SEC
               - (unsigned int)(g_remaining * 10) / WAV_BYTES_PER_SEC);
}

/* Total playback time in 0.1 s units; waits up to ~110 ms for the header to be parsed. */
unsigned int wav_getTotalTime(void)
{
    int i;

    for (i = 0; i < 11; i++) {
        if (g_remaining != 0)
            break;
        usleep(10000);
    }
    return (unsigned int)(g_total * 10) / WAV_BYTES_PER_SEC;
}

/* ---- Recording --------------------------------------------------------------------- */

/* 44-byte header for 16 kHz mono 16-bit PCM. data_len is the data size. */
static void write_header_start(int fd, int data_len)
{
    int hdr[11];

    hdr[0] = 0x46464952;                              /* 'RIFF' */
    hdr[1] = data_len + 0x24;
    hdr[2] = 0x45564157;                              /* 'WAVE' */
    hdr[3] = 0x20746d66;                              /* 'fmt ' */
    hdr[4] = 0x10;
    *(short *)&hdr[5] = 1;                            /* PCM */
    *(short *)((char *)hdr + 0x16) = 1;               /* mono */
    hdr[6] = 16000;
    hdr[7] = 32000;
    *(short *)((char *)hdr + 0x20) = 2;               /* block align */
    *(short *)((char *)hdr + 0x22) = 16;              /* bits */
    hdr[9] = 0x61746164;                              /* 'data' */
    hdr[10] = data_len;
    write(fd, hdr, 0x2c);
}

/* Same header as write_header_start(); the vendor has two copies, used at open and close. */
static void write_header_final(int fd, int data_len)
{
    int hdr[11];

    hdr[0] = 0x46464952;
    hdr[1] = data_len + 0x24;
    hdr[2] = 0x45564157;
    hdr[3] = 0x20746d66;
    hdr[4] = 0x10;
    *(short *)&hdr[5] = 1;
    *(short *)((char *)hdr + 0x16) = 1;
    hdr[6] = 16000;
    hdr[7] = 32000;
    *(short *)((char *)hdr + 0x20) = 2;
    *(short *)((char *)hdr + 0x22) = 16;
    hdr[9] = 0x61746164;
    hdr[10] = data_len;
    write(fd, hdr, 0x2c);
}

static void *recfile_thread(void *arg)
{
    const char *name = (const char *)arg;
    unsigned char buf[WAV_CHUNK + 8];
    unsigned int left = (unsigned int)-2;   /* RE: placeholder data length until finalised */
    unsigned int chunk;
    int fd;
    int n, w;

    g_rec_bytes = 0;
    fd = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd == -1) {
        perror(name);
        return NULL;
    }
    write_header_start(fd, (int)left);
    puts("================== start record ==================");
    for (;;) {
        if (left == 0)
            goto finish;
        if (g_rec_state == STATE_STOP) {
            g_rec_state = 0;
            goto finish;
        }
        if (g_rec_state == STATE_PAUSE) {
            puts("===========paused==========");
            while (g_rec_state == STATE_PAUSE)
                usleep(100000);
            puts("===========continue==========");
        }
        chunk = left > WAV_CHUNK ? WAV_CHUNK : left;
        n = read(g_rec_fd, buf, chunk);
        if (n > 0) {
            w = write(fd, buf, n);
            if (w != n) {
                perror(name);
                close(fd);
                close(g_rec_fd);
                g_rec_fd = -1;
                return NULL;
            }
            left -= n;
            g_rec_bytes += n;
        }
        if (n == -1)
            break;
    }
    perror("/dev/dsp");
    close(fd);
    close(g_rec_fd);
    g_rec_fd = -1;
    return NULL;

finish:
    printf("========================record data length  %d\n", g_rec_bytes);
    if (g_rec_bytes != 0) {
        lseek(fd, 0, 0);
        write_header_final(fd, g_rec_bytes);
    }
    close(fd);
    if (g_rec_fd != -1) {
        close(g_rec_fd);
        g_rec_fd = -1;
    }
    return NULL;
}

int InitRecordWAV(void)
{
    int rate = 16000;
    int v;

    g_rec_state = 0;
    g_rec_fd = -1;
    g_rec_fd = open_dsp("/dev/dsp", 0);
    if (g_rec_fd == -1) {
        g_rec_fd = open_dsp("/dev/dsp0", 0);
        if (g_rec_fd == -1) {
            perror("/dev/dsp0");
            printf("================================ InitRecordWAV error  %d\n", g_rec_fd);
            return -1;
        }
    }
    if (ioctl(g_rec_fd, DSP_SYNC, 0) < 0) {
        perror("/dev/dsp");
        close(g_rec_fd);
        g_rec_fd = -1;
        return -1;
    }
    puts("*** SNDCTL_DSP_SYNC success! ");
    if (ioctl(g_rec_fd, DSP_SPEED, &rate) < 0) {
        perror("/dev/dsp");
        close(g_rec_fd);
        g_rec_fd = -1;
        return -1;
    }
    printf("*** SNDCTL_DSP_SPEED %d success! \n", rate);
    v = 0x10;
    if (ioctl(g_rec_fd, DSP_SAMPLESIZE, &v) < 0) {
        perror("/dev/dsp");
        close(g_rec_fd);
        g_rec_fd = -1;
        return -1;
    }
    printf("*** SNDCTL_DSP_SAMPLESIZE %d success! \n", v);
    v = 0;
    if (ioctl(g_rec_fd, DSP_STEREO, &v) < 0) {
        perror("/dev/dsp");
        close(g_rec_fd);
        g_rec_fd = -1;
        return -1;
    }
    printf("*** SNDCTL_DSP_STEREO %d success! \n", v);
    printf("================================InitRecordWAV success   %d\n", g_rec_fd);
    return 0;
}

int RecordWAVFile(const char *name)
{
    strcpy(g_rec_name, name);
    g_rec_state = 0;
    pthread_create(&g_rec_tid, NULL, recfile_thread, g_rec_name);
    pthread_detach(g_rec_tid);
    return 0;
}

int StopRecordWAV(void)
{
    g_rec_state = STATE_STOP;
    return 0;
}

int PauseRecordWAV(void)
{
    g_rec_state = STATE_PAUSE;
    return 0;
}

int ContinueRecordWAV(void)
{
    g_rec_state = 0;
    return 0;
}

int DestroyRecordWAV(void)
{
    puts(" ===== DestroyRecordWAV ========  ");
    StopRecordWAV();
    usleep(100000);
    if (g_rec_fd != -1) {
        close(g_rec_fd);
        printf(" ===== dsp close %d  \n", g_rec_fd);
        g_rec_fd = -1;
    }
    return 0;
}

/* Recorded time in 0.1 s units. */
unsigned int RecordgetRecTime(void)
{
    return (unsigned int)(g_rec_bytes * 10) / WAV_BYTES_PER_SEC;
}

/* Free space on the filesystem at path, as seconds of recording at 32000 B/s. */
int getRecordMaxTime(const char *path)
{
    struct statfs st;
    int bsize = 0;
    int bavail = 0;

    if (statfs(path, &st) == 0) {
        bsize = st.f_bsize;
        bavail = st.f_bavail;
    }
    return (bavail * bsize) / WAV_BYTES_PER_SEC;
}

/* ---- Device open ------------------------------------------------------------------- */

/* Open dev with flags, or return the fd that already has the same device open. */
int open_dsp(const char *dev, int flags)
{
    struct stat st;
    ino_t ino = 0;
    int have_ino = 0;
    int i;
    int fd;

    if (dev == NULL)
        return -1;
    /* Audit 2026-12-15 D1: the vendor compares the inode number (struct stat
     * offset 16, st_ino), NOT st_rdev (offset 36) -- it saves stat(dev).st_ino
     * (0x47c0) and the loop compares fstat(i).st_ino against it (0x4804/0x4808),
     * without checking st_dev, so it can match an unrelated file on another
     * filesystem. On stat() failure the vendor compares against an UNINITIALISED
     * stack slot (28(s8) is never written); we keep the have_ino guard instead of
     * reproducing that uninitialised read (deviation). */
    if (stat(dev, &st) == 0) {
        ino = st.st_ino;
        have_ino = 1;
    }
    for (i = 255; i >= 0; i--) {
        if (fstat(i, &st) == 0 && have_ino && st.st_ino == ino) {
            printf(" ================== dsp  is alreadyed  open!!!!!============ %d \n", i);
            return i;
        }
    }
    printf(" =======open_dsp=================== %d\n", i);
    if (i != -1)
        return -1;
    fd = open(dev, flags, 0);
    printf("=====================  ???  %d\n", fd);
    if (fd == -1) {
        perror(dev);
        return -1;
    }
    return fd;
}
