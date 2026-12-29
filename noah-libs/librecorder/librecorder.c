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

#include "librecorder.h"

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
static unsigned char g_play_state;   /* STATE_STOP, STATE_PAUSE, 0 */
static char  g_play_name[256];
static int   g_bits;                 /* bits per sample */
static int   g_rate = 16000;         /* sample rate */
static float g_seek_factor = 1.0f;   /* wav_seek() fraction */
static unsigned int g_remaining;     /* bytes left to play */
static unsigned int g_total;         /* bytes in the file */
static int   g_play_fd;              /* /dev/dsp for playback; starts at 0, not -1 */
static int   g_rec_fd = -1;          /* /dev/dsp for recording */
static unsigned char g_rec_state;    /* STATE_STOP, STATE_PAUSE, 0 */
static unsigned int g_rec_bytes;
static char  g_rec_name[256];
static pthread_t g_play_tid;          /* also of wav_set_filestream() */
static pthread_t g_rec_tid;

/* wav_set_filestream() argument block: the worker reads buf, then len. */
struct wav_arg {
    const unsigned char *buf;
    int len;
};
static struct wav_arg g_wav_arg;

/* The two WAV headers the library knows: 'data' right after 'fmt ', or behind a 'fact' chunk. */
struct wav_header {
    unsigned int   riff;             /* 'RIFF' */
    unsigned int   length;
    unsigned int   wave;             /* 'WAVE' */
    unsigned int   fmt;              /* 'fmt ' */
    unsigned int   fmt_len;
    unsigned short format;           /* 1 = PCM */
    unsigned short channels;
    unsigned int   rate;
    unsigned int   bytes_per_sec;
    unsigned short block_align;
    unsigned short bits;
    unsigned int   data;             /* 'data' */
    unsigned int   data_len;
};

struct wav_header_fact {
    unsigned int   riff;
    unsigned int   length;
    unsigned int   wave;
    unsigned int   fmt;
    unsigned int   fmt_len;
    unsigned short format;
    unsigned short channels;
    unsigned int   rate;
    unsigned int   bytes_per_sec;
    unsigned short block_align;
    unsigned short bits;
    unsigned int   fact;             /* 'fact' */
    unsigned int   fact_len;
    unsigned int   samples;
    unsigned int   data;
    unsigned int   data_len;
};

#define ID_RIFF 0x46464952
#define ID_WAVE 0x45564157
#define ID_FMT  0x20746d66
#define ID_DATA 0x61746164
#define ID_FACT 0x74636166

/* ---- Prototypes -------------------------------------------------------------------- */

int open_dsp(const char *dev, int flags);
int StopPlayWAV(void);
int StopRecordWAV(void);

static void *wav_thread(void *arg);
static void *playfile_thread(void *arg);
static void *recfile_thread(void *arg);
static void playbuffer(const unsigned char *buf, int len);
static void play_loop(int fd);
static void write_header_start(int fd, unsigned int data_len);
static void write_header_final(int fd, unsigned int data_len);
int test_wavefile(int fd, char *hdr);
static int convert(unsigned char *buf, unsigned int len, char to_mono, char to_8bit);

/* ---- Mixer ------------------------------------------------------------------------- */

void setVolume(int vol)
{
    int fd = open("/dev/mixer", O_RDWR);
    if (fd >= 0) {
        vol = (vol << 8) | vol;
        ioctl(fd, MIXER_WRITE_VOLUME, &vol);
        close(fd);
    }
}

int getVolume(void)
{
    int vol, fd;

    fd = 0;
    vol = 0;
    fd = open("/dev/mixer", O_RDWR);
    if (fd >= 0) {
        ioctl(fd, MIXER_READ_VOLUME, &vol);
        close(fd);
        return (vol >> 8) & 0xff;
    }
    return 0;
}

/* ---- Playback from memory ---------------------------------------------------------------- */

/* Write buf to /dev/dsp in WAV_CHUNK pieces, honouring stop and pause.
 *
 * Vendor bug, kept: `n` is never set. The write() count and the step of `len` come from it, so
 * what is played depends on the stack (with 0 the loop never ends). This is the function of
 * play_loop() without its read(), which set n there. Only wav_set_filestream() gets here, and
 * no program of the firmware calls that. */
static void playbuffer(const unsigned char *buf, int len)
{
    unsigned char tmp[WAV_CHUNK];
    int n;
    int out;
    unsigned int chunk;
    char to_mono = 0;                /* never changed, so convert() is not called */
    char to_8bit = 0;
    int rest = 0;
    unsigned int bufsize = WAV_CHUNK;

    while (len) {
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
        chunk = len;
        if (bufsize < chunk)
            chunk = bufsize;
        if (len > 0) {
            memcpy(tmp, buf, chunk);
            buf += chunk;
#ifndef __mips__
            n = chunk;
#endif
            out = (to_mono || to_8bit) ? convert(tmp, n, to_mono, to_8bit) : n;
            if (write(g_play_fd, (char *)tmp, out) != out) {
                puts("++++++++-------- ");
                return;
            }
            len -= n;
        } else {
            if (n == -1)
                puts("+++++++ -1   ------- ");
            len = 0;
        }
    }
    len = 0;
    puts("*******###### playbuffer(int play_fd) end");
}

/* Vendor bug, kept: test_wavefile() is called with the header as its only argument, without a
 * prototype. So the pointer is the file descriptor, and hdr is what the last memcpy() left in
 * a1: the source's end, buf + 44. The check then looks at the sound data, fails, and nothing is
 * played. No program of the firmware calls wav_set_filestream(). */
static void *wav_thread(void *arg)
{
    unsigned char hdr[1024];
    int v;
    struct wav_arg *a = (struct wav_arg *)arg;

    g_playing = 1;
    if (arg == NULL) {
        perror(arg);
        g_playing = 0;
        return NULL;
    }
    puts("************* play_callback  *********");
    memcpy((char *)hdr, a->buf, 24);
    puts("*******###### playbuffer(int play_fd) end");
    memcpy(hdr + 24, a->buf + 24, 2);
    memcpy(hdr + 26, a->buf + 26, 18);
    g_remaining = 0;
    if (((int (*)())test_wavefile)(hdr) < 0)
        goto done;

    if (ioctl(g_play_fd, DSP_SAMPLESIZE, &g_bits) < 0) {
        perror("/dev/dsp");
        close(g_play_fd);
        g_play_fd = -1;
        printf("===set  SNDCTL_DSP_SAMPLESIZE %d error!!!! \n", g_bits);
        return (void *)-1;                /* RE: vendor returns without clearing g_playing */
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
    pthread_create(&g_play_tid, NULL, wav_thread, &g_wav_arg);
    pthread_detach(g_play_tid);
    return 0;
}

/* ---- Position and length ----------------------------------------------------------------- */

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
    return g_total * 10 / WAV_BYTES_PER_SEC - g_remaining * 10 / WAV_BYTES_PER_SEC;
}

/* Total playback time in 0.1 s units; waits up to ~110 ms for the header to be parsed. */
unsigned int wav_getTotalTime(void)
{
    int i;

    i = 0;
    while (g_remaining == 0) {
        usleep(10000);
        i++;
        if (i > 10)
            break;
    }
    return g_total * 10 / WAV_BYTES_PER_SEC;
}

/* Duration of a WAV file in whole seconds, or 0 when it is not a usable PCM file. */
unsigned int getWavFileTime(const char *path)
{
    char hdr[1024] = { 0 };
    int fd;
    unsigned int len;
    int bps;
    struct wav_header *h;
    struct wav_header_fact *f;

    fd = open(path, O_RDONLY, 0);
    if (fd == -1) {
        perror(path);
        return 0;
    }
    read(fd, hdr, sizeof(struct wav_header));
    h = (struct wav_header *)hdr;
    if (h->data == ID_DATA) {
        close(fd);
        if (h->riff == ID_RIFF && h->wave == ID_WAVE && h->fmt == ID_FMT
            && h->data == ID_DATA) {
            if (h->format != 1)
                return 0;
            if (h->channels > 2)
                return 0;
            if (h->bytes_per_sec != h->rate * h->block_align)
                return 0;
            g_stereo = (h->channels == 2);
            g_bits = h->bits;
            g_rate = h->rate;
            bps = h->bytes_per_sec;
            len = h->data_len;
            if (bps <= 0)
                return 0;
            return len / bps;
        }
        return 0;
    }

    lseek(fd, 0, 0);
    read(fd, hdr, sizeof(struct wav_header_fact));
    f = (struct wav_header_fact *)hdr;
    close(fd);
    if (f->riff == ID_RIFF && f->wave == ID_WAVE && f->fmt == ID_FMT && f->fact == ID_FACT
        && f->data == ID_DATA) {
        if (f->format != 1)
            return 0;
        if (f->channels > 2)
            return 0;
        if (f->bytes_per_sec != f->rate * f->block_align)
            return 0;
        g_stereo = (f->channels == 2);
        g_bits = f->bits;
        g_rate = f->rate;
        bps = f->bytes_per_sec;
        len = f->data_len;
        if (bps <= 0)
            return 0;
        return len / bps;
    }
    return 0;
}

/* ---- Playback from a file ---------------------------------------------------------------- */

/* Copy the remaining bytes from fd to /dev/dsp, honouring stop, pause and seek requests. */
static void play_loop(int fd)
{
    unsigned char buf[WAV_CHUNK];
    int n;
    int out;
    unsigned int chunk;
    char to_mono = 0;                /* never changed, so convert() is not called */
    char to_8bit = 0;
    int rest = 0;
    unsigned int bufsize = WAV_CHUNK;

    g_total = g_remaining;
    while (g_remaining) {
        if (g_play_state == STATE_STOP) {
            g_play_state = 0;
            break;
        }
        if (g_play_state == STATE_PAUSE) {
            while (g_play_state == STATE_PAUSE)
                usleep(100000);
        }
        chunk = g_remaining;
        if (bufsize < chunk)
            chunk = bufsize;
        n = read(fd, (char *)buf + rest, chunk - rest);
        if (n <= 0)
            break;
        n += rest;
        rest = 0;
        out = (to_mono || to_8bit) ? convert(buf, n, to_mono, to_8bit) : n;
        if (write(g_play_fd, (char *)buf, out) != out) {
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
            lseek(fd, (int)((float)g_total * g_seek_factor), 0);
            g_remaining = (float)g_total - (float)g_total * g_seek_factor;
            g_seek_req = 0;
        }
    }
    g_remaining = 0;
}

/* Parse the WAV header. A canonical 44-byte header ('data' at 36) is checked in hdr as it
 * stands; otherwise a 56-byte header with a 'fact' chunk (data at 48) is read from fd.
 * On success sets g_stereo, g_bits, g_rate and g_remaining and returns 0; else -1. */
int test_wavefile(int fd, char *hdr)
{
    struct wav_header *h;
    struct wav_header_fact *f;

    read(fd, hdr, sizeof(struct wav_header));
    h = (struct wav_header *)hdr;
    if (h->data == ID_DATA) {
        if (h->riff == ID_RIFF && h->wave == ID_WAVE && h->fmt == ID_FMT
            && h->data == ID_DATA) {
            if (h->format != 1)
                return -1;
            if (h->channels > 2)
                return -1;
            if (h->bytes_per_sec != h->rate * h->block_align)
                return -1;
            g_stereo = (h->channels == 2);
            g_bits = h->bits;
            g_rate = h->rate;
            g_remaining = h->data_len;
            return 0;
        }
        return -1;
    }

    lseek(fd, 0, 0);
    read(fd, hdr, sizeof(struct wav_header_fact));
    f = (struct wav_header_fact *)hdr;
    if (f->riff == ID_RIFF && f->wave == ID_WAVE && f->fmt == ID_FMT && f->fact == ID_FACT
        && f->data == ID_DATA) {
        if (f->format != 1)
            return -1;
        if (f->channels > 2)
            return -1;
        if (f->bytes_per_sec != f->rate * f->block_align)
            return -1;
        g_stereo = (f->channels == 2);
        g_bits = f->bits;
        g_rate = f->rate;
        g_remaining = f->data_len;
        return 0;
    }
    return -1;
}

/* Halve the samples in place: one channel of two and/or the high byte of 16 bits (as unsigned
 * 8-bit). Returns the new length. Its two flags are always 0 in the callers. */
static int convert(unsigned char *buf, unsigned int len, char to_mono, char to_8bit)
{
    unsigned char *to = buf;
    unsigned char *from = buf;
    unsigned char bias = 0;
    unsigned int shift = 0;
    int i, ret;

    if (to_mono)
        shift++;
    if (to_8bit) {
        shift++;
        from++;
        bias = 128;
    }
    i = len >> shift;
    ret = i;
    shift *= 2;
    while (i--) {
        *to++ = *from + bias;
        from += shift;
    }
    return ret;
}

static void *playfile_thread(void *arg)
{
    int v;
    char hdr[1024];
    const char *name = (const char *)arg;
    int fd = 0;

    g_playing = 1;
    fd = open(name, O_RDONLY, 0);
    if (fd == -1) {
        perror(name);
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
            fd = 0;
            return (void *)-1;      /* RE: vendor returns without clearing g_playing */
        }
        v = 0x10;
        if (ioctl(g_play_fd, DSP_SAMPLESIZE, &v) < 0) {
            perror("/dev/dsp");
            close(g_play_fd);
            g_play_fd = -1;
            printf("======wav=====set  SNDCTL_DSP_SETFMT %d error!!!! \n", g_bits);
            if (fd != 0)
                close(fd);
            fd = 0;
            return NULL;
        }
        if (ioctl(g_play_fd, DSP_STEREO, &g_stereo) < 0) {
            perror("/dev/dsp");
            close(g_play_fd);
            g_play_fd = -1;
            printf("======wav=====set SNDCTL_DSP_STEREO %d error!!!! \n", g_stereo);
            if (fd != 0)
                close(fd);
            fd = 0;
            return NULL;
        }
        if (ioctl(g_play_fd, DSP_SPEED, &g_rate) < 0) {
            perror("/dev/dsp");
            close(g_play_fd);
            g_play_fd = -1;
            printf("=====wav======set SNDCTL_DSP_SPEED  %d error!!!! \n", g_rate);
            /* Vendor bug, kept: fd is not closed here, unlike on the other error paths. */
            return NULL;
        }
        play_loop(fd);
    }
    if (fd != 0) {
        close(fd);
        fd = 0;
    }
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

/* ---- Recording --------------------------------------------------------------------- */

/* 44-byte header for 16 kHz mono 16-bit PCM. data_len is the data size. */
static void write_header_start(int fd, unsigned int data_len)
{
    struct wav_header hdr;

    hdr.riff = ID_RIFF;
    hdr.length = data_len + 36;
    hdr.wave = ID_WAVE;
    hdr.fmt = ID_FMT;
    hdr.fmt_len = 16;
    hdr.format = 1;
    hdr.channels = 1;
    hdr.rate = 16000;
    hdr.block_align = 2;
    hdr.bytes_per_sec = 32000;
    hdr.bits = 16;
    hdr.data = ID_DATA;
    hdr.data_len = data_len;
    write(fd, &hdr, sizeof(hdr));
}

/* Same header as write_header_start(); the vendor has two copies, used at open and close. */
static void write_header_final(int fd, unsigned int data_len)
{
    struct wav_header hdr;

    hdr.riff = ID_RIFF;
    hdr.length = data_len + 36;
    hdr.wave = ID_WAVE;
    hdr.fmt = ID_FMT;
    hdr.fmt_len = 16;
    hdr.format = 1;
    hdr.channels = 1;
    hdr.rate = 16000;
    hdr.block_align = 2;
    hdr.bytes_per_sec = 32000;
    hdr.bits = 16;
    hdr.data = ID_DATA;
    hdr.data_len = data_len;
    write(fd, &hdr, sizeof(hdr));
}

static void *recfile_thread(void *arg)
{
    char buf[WAV_CHUNK];
    const char *name = (const char *)arg;
    int fd;
    unsigned int left;
    int n;
    unsigned int chunk;
    unsigned int bufsize = WAV_CHUNK;

    g_rec_bytes = 0;
    fd = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd == -1) {
        perror(name);
        return NULL;
    }
    left = -2;                       /* RE: placeholder data length until finalised */
    write_header_start(fd, left);
    puts("================== start record ==================");
    while (left) {
        if (g_rec_state == STATE_STOP) {
            g_rec_state = 0;
            break;
        }
        if (g_rec_state == STATE_PAUSE) {
            puts("===========paused==========");
            while (g_rec_state == STATE_PAUSE)
                usleep(100000);
            puts("===========continue==========");
        }
        chunk = left;
        if (bufsize < chunk)
            chunk = bufsize;
        n = read(g_rec_fd, buf, chunk);
        if (n > 0) {
            if (write(fd, buf, n) != n) {
                perror(name);
                close(fd);
                close(g_rec_fd);
                g_rec_fd = -1;
                return NULL;
            }
            left -= n;
            g_rec_bytes += n;
        }
        if (n == -1) {
            perror("/dev/dsp");
            close(fd);
            close(g_rec_fd);
            g_rec_fd = -1;
            return NULL;
        }
    }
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
    int v, rate, stereo;

    g_rec_state = 0;
    rate = 16000;
    stereo = 0;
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
    stereo = 0;
    if (ioctl(g_rec_fd, DSP_STEREO, &stereo) < 0) {
        perror("/dev/dsp");
        close(g_rec_fd);
        g_rec_fd = -1;
        return -1;
    }
    printf("*** SNDCTL_DSP_STEREO %d success! \n", stereo);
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
    return g_rec_bytes * 10 / WAV_BYTES_PER_SEC;
}

/* Free space on the filesystem at path, as seconds of recording at 32000 B/s. */
int getRecordMaxTime(const char *path)
{
    struct statfs st;
    int bsize, blocks, bavail, secs;

    if (statfs(path, &st) == 0) {
        bsize = st.f_bsize;
        blocks = st.f_blocks;
        bavail = st.f_bavail;
    } else {
        bsize = 0;
        blocks = 0;
        bavail = 0;
    }
    secs = bavail * bsize / WAV_BYTES_PER_SEC;
    return secs;
}

/* ---- Device open ------------------------------------------------------------------- */

/* Open dev with flags, or return the fd that already has the same device open. */
int open_dsp(const char *dev, int flags)
{
    struct stat st;
    int fd = -1;
#ifdef __mips__
    ino_t ino;
    int i = -1;
#else
    ino_t ino = 0;
    int i = -1;
#endif

    if (dev == NULL)
        return -1;
    /* Vendor bugs, kept: only the inode numbers are compared, not the devices they are on, and
     * `ino` stays unset when stat() fails. */
    if (stat(dev, &st) == 0)
        ino = st.st_ino;
    for (i = 255; i >= 0; i--) {
        if (fstat(i, &st) == 0 && st.st_ino == ino) {
            printf(" ================== dsp  is alreadyed  open!!!!!============ %d \n", i);
            return i;
        }
    }
    printf(" =======open_dsp=================== %d\n", i);
    if (i == -1) {
        fd = open(dev, flags, 0);
        printf("=====================  ???  %d\n", fd);
        if (fd == -1) {
            perror(dev);
            return -1;
        }
        return fd;
    }
    return -1;
}
