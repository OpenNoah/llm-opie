/*
 * ittsplat.c: libTTS's platform layer: memory, threads, semaphores and the OSS audio
 * output (/dev/dsp, 16-bit stereo: the engine's mono samples are doubled).
 */
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <sys/ioctl.h>
#include <sys/soundcard.h>
#include "aitts.h"

typedef struct iTTSAudio {
    void *user;
    int fd;                             /* /dev/dsp, -1 when closed */
    short buf[4096];                    /* stereo copy of up to 2048 samples */
} iTTSAudio;                            /* 8200 bytes */

void iTTS_ThreadRelease(iTTSHandle thread)
{
    if (!thread)
        return;
    pthread_join(*(pthread_t *)thread, 0);
    free((void *)thread);
}

void iTTS_free(void *p, unsigned int size)
{
    if (p)
        free(p);
}

void *iTTS_malloc(const char *name, unsigned int size)
{
    return malloc(size);
}

iTTSHandle iTTS_ThreadCreate(const char *name, void *(*func)(void *), unsigned int stack,
                        int priority, void *arg, int *id)
{
    pthread_t *t = malloc(sizeof(pthread_t));

    if (!t)
        return 0;
    if (pthread_create(t, 0, func, arg) != 0) {
        free(t);
        t = 0;
    }
    return (iTTSHandle)t;
}

int iTTS_SemPost(iTTSHandle handle)
{
    sem_t *sem = (sem_t *)handle;

    if (!sem)
        return 0;
    return sem_post(sem) == 0;
}

int iTTS_SemWait(iTTSHandle handle)
{
    sem_t *sem = (sem_t *)handle;

    if (!sem)
        return 0;
    return sem_wait(sem) == 0;
}

int iTTS_SemRelease(iTTSHandle sem)
{
    if (!sem)
        return 0;
    /* Vendor quirk: frees the semaphore only when sem_destroy fails. */
    if (sem_destroy((sem_t *)sem) == 0)
        return 1;
    free((void *)sem);
    return 0;
}

iTTSHandle iTTS_SemCreate(const char *name, int value)
{
    sem_t *sem = malloc(sizeof(sem_t));

    if (!sem)
        return 0;
    if (sem_init(sem, 0, 0) != 0) {
        free(sem);
        sem = 0;
    }
    return (iTTSHandle)sem;
}

int iTTS_AudioPause(iTTSHandle audio, void *arg)
{
    if (!audio)
        return 0;
    return ((iTTSAudio *)audio)->fd != -1;
}

int iTTS_AudioResume(iTTSHandle audio, void *arg)
{
    if (!audio)
        return 0;
    return ((iTTSAudio *)audio)->fd != -1;
}

int iTTS_AudioWait(iTTSHandle audio)
{
    if (!audio)
        return 0;
    return ((iTTSAudio *)audio)->fd != -1;
}

int iTTS_AudioStop(iTTSHandle audio)
{
    iTTSAudio *a = (iTTSAudio *)audio;
    int arg = 1;

    if (!a || a->fd == -1)
        return 0;
    ioctl(a->fd, SNDCTL_DSP_POST, 0);
    return ioctl(a->fd, SNDCTL_DSP_RESET, &arg) != -1;
}

int iTTS_AudioWrite(iTTSHandle audio, const void *pcm, unsigned int size)
{
    iTTSAudio *a = (iTTSAudio *)audio;
    const short *src = pcm;
    unsigned int n, count, i;
    short *d;

    if (!a || a->fd == -1)
        return 0;
    n = size >> 1;
    while (n) {
        if (n > 2048) {
            count = 2048;
            n -= 2048;
        } else {
            count = n;
            n = 0;
        }
        /* Mono to stereo: each sample twice. */
        d = a->buf;
        for (i = 0; i != count; i++) {
            *d++ = src[i];
            *d++ = src[i];
        }
        src += count;
        write(a->fd, a->buf, count * 4);
    }
    return size;
}

int iTTS_AudioClose(iTTSHandle audio)
{
    iTTSAudio *a = (iTTSAudio *)audio;

    if (!a)
        return 0;
    if (a->fd != -1) {
        close(a->fd);
        a->fd = -1;
    }
    return 1;
}

int iTTS_AudioOpen(iTTSHandle audio, void *user, const iTTSAudioFmt *fmt)
{
    iTTSAudio *a = (iTTSAudio *)audio;
    int arg, ret;

    if (!a)
        return 0;
    if (a->fd == -1) {
        a->fd = open("/dev/dsp", O_WRONLY, 0);
        if (a->fd == -1)
            return 0;
    }
    arg = 16;
    if (ioctl(a->fd, SNDCTL_DSP_SETFMT, &arg) == -1) {
        close(a->fd);
        a->fd = -1;
        return 0;
    }
    arg = fmt->rate;
    if (ioctl(a->fd, SNDCTL_DSP_SPEED, &arg) == -1) {
        close(a->fd);
        a->fd = -1;
        return 0;
    }
    arg = 2;
    ret = ioctl(a->fd, SNDCTL_DSP_CHANNELS, &arg);
    if (ret == -1) {
        close(a->fd);
        a->fd = ret;
        return 0;
    }
    return 1;
}

int iTTS_AudioRelease(iTTSHandle audio)
{
    iTTSAudio *a = (iTTSAudio *)audio;

    if (!a)
        return 0;
    if (a->fd != -1) {
        close(a->fd);
        a->fd = -1;
    }
    iTTS_free(a, sizeof(iTTSAudio));
    return 1;
}

iTTSHandle iTTS_AudioCreate(void *user)
{
    iTTSAudio *a = iTTS_malloc("AudioH", sizeof(iTTSAudio));

    if (!a)
        return 0;
    memset(a, 0, sizeof(iTTSAudio));
    a->user = user;
    a->fd = -1;
    return (iTTSHandle)a;
}
