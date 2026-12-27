/*
 * libmplayer is opened with the first call of one of its functions and closed by
 * DestroyMp4Media().
 */
#include "mplayer.h"

#include <dlfcn.h>
#include <stdio.h>


struct INTERFACE_PLAY
{
    bool (*InitMp4Media)(void *);
    int (*PlayMp4MediaFile)(char *, int, int, mp4_rect_t *, unsigned char);
    int (*PlayMp4MediaFileA)(char *, mp4_rect_t *, int);
    bool (*StopMp4Media)();
    int (*DestroyMp4Media)();
    void (*Mp4_QuickForword)();
    void (*Mp4_QuickBackword)();
    int (*PlayerGetPosition)();
    int (*PlayerGetTimeLen)();
    int (*PlayerSetPlayPos)(int);
    bool (*PauseMp4Media)();
    bool (*ContinueMp4MediaPlay)();
    bool (*IsMp4OnIdle)();
    bool (*SetVolume)(int);
    int (*PlayerSetPlayPosA)(int, int, int);
    bool (*ChangePlayMode)(mp4_rect_t *, int);
    bool (*ChangeValidRect)(mp4_rect_t *);
};

INTERFACE_PLAY interface_play;
void *P_LIBPLAY_HANDEL = 0;

void *load_mplayer_lib()
{
    void *handle = dlopen("libmplayer.so", RTLD_LAZY);
    if (handle) {
        if (dlerror()) {
            dlclose(handle);
            return 0;
        }
    }
    return handle;
}

/* The library and the function in it; leaves the caller with result if there is none */
#define LOAD(function, result) \
    if (!P_LIBPLAY_HANDEL) \
        P_LIBPLAY_HANDEL = load_mplayer_lib(); \
    if (!P_LIBPLAY_HANDEL) \
        return result; \
    if (interface_play.function == 0) { \
        interface_play.function = (__typeof__(interface_play.function))dlsym(P_LIBPLAY_HANDEL, #function); \
        if (dlerror()) { \
            interface_play.function = 0; \
            return result; \
        } \
    }

#define NOTHING

extern "C" {

bool InitMp4Media(void *p)
{
    LOAD(InitMp4Media, 0)
    return interface_play.InitMp4Media(p);
}

int PlayMp4MediaFile(char *name, int start, int size, mp4_rect_t *rect, unsigned char key)
{
    LOAD(PlayMp4MediaFile, 0)
    return interface_play.PlayMp4MediaFile(name, start, size, rect, key);
}

int PlayMp4MediaFileA(char *name, mp4_rect_t *rect, int mode)
{
    LOAD(PlayMp4MediaFileA, 0)
    return interface_play.PlayMp4MediaFileA(name, rect, mode);
}

bool StopMp4Media()
{
    LOAD(StopMp4Media, 0)
    return interface_play.StopMp4Media();
}

bool DestroyMp4Media()
{
    LOAD(DestroyMp4Media, 0)
    bool done = interface_play.DestroyMp4Media();
    interface_play.InitMp4Media = 0;
    interface_play.PlayMp4MediaFile = 0;
    interface_play.PlayMp4MediaFileA = 0;
    interface_play.StopMp4Media = 0;
    interface_play.DestroyMp4Media = 0;
    interface_play.Mp4_QuickForword = 0;
    interface_play.Mp4_QuickBackword = 0;
    interface_play.PlayerGetPosition = 0;
    interface_play.PlayerGetTimeLen = 0;
    interface_play.PlayerSetPlayPos = 0;
    interface_play.PauseMp4Media = 0;
    interface_play.ContinueMp4MediaPlay = 0;
    interface_play.IsMp4OnIdle = 0;
    interface_play.SetVolume = 0;
    interface_play.PlayerSetPlayPosA = 0;
    interface_play.ChangePlayMode = 0;
#ifndef __mips__
    interface_play.ChangeValidRect = 0;         // Vendor bug: left out
#endif
    dlclose(P_LIBPLAY_HANDEL);
    P_LIBPLAY_HANDEL = 0;
    return done;
}

void Mp4_QuickForword()
{
    LOAD(Mp4_QuickForword, NOTHING)
    interface_play.Mp4_QuickForword();
}

void Mp4_QuickBackword()
{
    LOAD(Mp4_QuickBackword, NOTHING)
    interface_play.Mp4_QuickBackword();
}

int PlayerGetPosition()
{
    LOAD(PlayerGetPosition, 0)
    return interface_play.PlayerGetPosition();
}

int PlayerGetTimeLen()
{
    LOAD(PlayerGetTimeLen, 0)
    return interface_play.PlayerGetTimeLen();
}

int PlayerSetPlayPos(int pos)
{
    LOAD(PlayerSetPlayPos, 0)
    return interface_play.PlayerSetPlayPos(pos);
}

bool PauseMp4Media()
{
    LOAD(PauseMp4Media, 0)
    return interface_play.PauseMp4Media();
}

bool ContinueMp4MediaPlay()
{
    LOAD(ContinueMp4MediaPlay, 0)
    return interface_play.ContinueMp4MediaPlay();
}

bool IsMp4OnIdle()
{
    LOAD(IsMp4OnIdle, 0)
    return interface_play.IsMp4OnIdle();
}

bool SetVolume(int vol)
{
    LOAD(SetVolume, 0)
    return interface_play.SetVolume(vol);
}

int PlayerSetPlayPosA(int mode, int pos, int maxtime)
{
    LOAD(PlayerSetPlayPosA, 0)
    return interface_play.PlayerSetPlayPosA(mode, pos, maxtime);
}

bool ChangePlayMode(mp4_rect_t *rect, int mode)
{
    LOAD(ChangePlayMode, 0)
    return interface_play.ChangePlayMode(rect, mode);
}

bool ChangeValidRect(mp4_rect_t *r)
{
    LOAD(ChangeValidRect, 0)
    return interface_play.ChangeValidRect(r);
}

}
