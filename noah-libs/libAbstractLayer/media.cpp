/*
 * media.cpp: media functions of libAbstractLayer (see nmal.h). Each one passes its
 * arguments on to a function of libmplayer.so (3GP, MP4) or libmadplayer.so (MP3).
 *
 * vendor: a function that finds its library not loaded only loads it and returns 0, so
 * the first call does nothing. Init3GPMedia() and InitMp3() load the libraries properly.
 */
#include <dlfcn.h>

#include <qlist.h>
#include <qpe/config.h>
#include <qstring.h>

#include "nmal.h"
#include <qpe/noahrootfs.h>  /* NOAH_PATH_C: host builds */

#define LIB_MP4 "libmplayer.so"
#define LIB_MP3 "libmadplayer.so"

static int (*changeValidRect)(NM_RECT *);
static void *mp4Lib;
static int (*setPlayPos)(int);
static void (*quickBackword)();
static void (*quickForword)();
static int (*getTimeLen)();
static int (*getPosition)();
static int (*setVolume)(int);
static int (*isMp4OnIdle)();
static int (*continueMp4)();
static int (*pauseMp4)();
static int (*stopMp4)();
static int (*playMp4File)(const char *, unsigned int, unsigned int, NM_RECT *, unsigned char);
static int (*initMp4)(void (*)());
static int (*destroyMp4)();
static int (*playMp3)(char *);
static void *mp3Lib;
static int (*totalTime)();
static void (*registerCallback)(void (*)(void *), void *);
static int (*playMp3File)(const char *, unsigned int, unsigned int, unsigned char);
static int (*curTime)();
static int (*playMp3Range)(const char *, NM_DWORD, NM_LONG, NM_DWORD, NM_DWORD, unsigned char);
static int (*playAB)(char *, int, int);
static int (*playBuf)(unsigned char *, unsigned int, int, int, unsigned char);
static int (*isMp3OnIdle)();
static int (*continueMp3)();
static int (*stopMp3)();
static int (*pauseMp3)();
static int (*initMp3)();
static int (*destroyMp3)();

/* The common start of the functions below. `test` is the pointer that is looked at, in
 * most of them the same as `func`. */
#ifdef NOAH_HOST_PORT
/* host builds: each call does its work the first time too, and looks at its own
 * pointer; without the library (no FFmpeg) the calls do nothing */
#define LOAD(test, func, type, lib, file, name, ret) \
    if (!func) { \
        if (!lib) \
            lib = dlopen(file, RTLD_LAZY); \
        if (lib) \
            func = (type)dlsym(lib, name); \
        if (!func) \
            return ret; \
    }
#else
#define LOAD(test, func, type, lib, file, name, ret) \
    if (!test) { \
        if (!lib) { \
            lib = dlopen(file, RTLD_LAZY); \
            return ret; \
        } \
        func = (type)dlsym(lib, name); \
    }
#endif

int mp3_set_volume(int volume)
{
    Config cfg("qpe");
    int percent;
    cfg.setGroup("Volume");
    percent = cfg.readNumEntry("VolumePercent", 50);
    return percent;
}

int InitMp3()
{
    mp3Lib = dlopen(LIB_MP3, RTLD_LAZY);
    if (!mp3Lib)
        return 0;
    initMp3 = (int (*)())dlsym(mp3Lib, "InitMp3");
    destroyMp3 = (int (*)())dlsym(mp3Lib, "DestroyMp3");
    return initMp3();
}

int DestroyMp3()
{
    int ret = 0;
    LOAD(destroyMp3, destroyMp3, int (*)(), mp3Lib, LIB_MP3, "DestroyMp3", 0)
    ret = destroyMp3();
    initMp3 = 0;
    isMp3OnIdle = 0;
    stopMp3 = 0;
    destroyMp3 = 0;
    pauseMp3 = 0;
    continueMp3 = 0;
    playBuf = 0;
    playAB = 0;
    playMp3Range = 0;
    playMp3File = 0;
    curTime = 0;
    registerCallback = 0;
    totalTime = 0;
    playMp3 = 0;
    dlclose(mp3Lib);
    mp3Lib = 0;
    return ret;
}

int StopMp3()
{
    LOAD(stopMp3, stopMp3, int (*)(), mp3Lib, LIB_MP3, "StopMp3", 0)
    return stopMp3();
}

/* vendor: tests the pointer of StopMp3() instead of its own: if
 * that one was used before, this is a call through a null pointer */
int PauseMp3Play()
{
#ifdef __mips__
    LOAD(stopMp3, pauseMp3, int (*)(), mp3Lib, LIB_MP3, "PauseMp3Play", 0)
#else
    LOAD(pauseMp3, pauseMp3, int (*)(), mp3Lib, LIB_MP3, "PauseMp3Play", 0)
#endif
    return pauseMp3();
}

int ContinueMp3Play()
{
    LOAD(continueMp3, continueMp3, int (*)(), mp3Lib, LIB_MP3, "ContinueMp3Play", 0)
    return continueMp3();
}

int IsMp3OnIdle()
{
#ifdef NOAH_HOST_PORT
    LOAD(isMp3OnIdle, isMp3OnIdle, int (*)(), mp3Lib, LIB_MP3, "IsMp3OnIdle", 1)
#else
    LOAD(isMp3OnIdle, isMp3OnIdle, int (*)(), mp3Lib, LIB_MP3, "IsMp3OnIdle", 0)
#endif
    return isMp3OnIdle();
}

int PlayMP3_Buf(unsigned char *data, unsigned int len, int start, int end, unsigned char key)
{
    LOAD(playBuf, playBuf, int (*)(unsigned char *, unsigned int, int, int, unsigned char), mp3Lib, LIB_MP3, "PlayMP3_Buf", 0)
    return playBuf(data, len, start, end, key);
}

int playABmp3(char *file, int start, int end)
{
    LOAD(playAB, playAB, int (*)(char *, int, int), mp3Lib, LIB_MP3, "playABmp3", 0)
    return playAB((char *)NOAH_PATH_C(file), start, end);
}

int PlayMP3_File(const char *file, NM_DWORD offset, NM_LONG len, NM_DWORD start, NM_DWORD end, unsigned char key)
{
    LOAD(playMp3Range, playMp3Range, int (*)(const char *, NM_DWORD, NM_LONG, NM_DWORD, NM_DWORD, unsigned char), mp3Lib, LIB_MP3, "PlayMP3_File", 0)
    return playMp3Range(NOAH_PATH_C(file), offset, len, start, end, key);
}

int PlayMp3File(const char *file, unsigned int start, unsigned int end, unsigned char key)
{
    LOAD(playMp3File, playMp3File, int (*)(const char *, unsigned int, unsigned int, unsigned char), mp3Lib, LIB_MP3, "PlayMp3File", 0)
    return playMp3File(NOAH_PATH_C(file), start, end, key);
}

/* vendor: tests the pointer of PlayMp3File() instead of its own: if
 * that one was used before, this is a call through a null pointer */
int getCurTime()
{
#ifdef __mips__
    LOAD(playMp3File, curTime, int (*)(), mp3Lib, LIB_MP3, "getCurTime", 0)
#else
    LOAD(curTime, curTime, int (*)(), mp3Lib, LIB_MP3, "getCurTime", 0)
#endif
    return curTime();
}

void register_callback(void (*callback)(void *), void *arg)
{
    LOAD(registerCallback, registerCallback, void (*)(void (*)(void *), void *), mp3Lib, LIB_MP3, "register_callback", )
    registerCallback(callback, arg);
}

int getTotalTime()
{
    LOAD(totalTime, totalTime, int (*)(), mp3Lib, LIB_MP3, "getTotalTime", 0)
    return totalTime();
}

int playmp3(char *file)
{
    LOAD(playMp3, playMp3, int (*)(char *), mp3Lib, LIB_MP3, "playmp3", 0)
    return playMp3((char *)NOAH_PATH_C(file));
}

int Init3GPMedia(void (*callback)(int, int, char *))
{
    if (initMp4)
        return 1;
    mp4Lib = dlopen(LIB_MP4, RTLD_LAZY);
    if (!mp4Lib)
        return 0;
#ifdef NOAH_HOST_PORT
    if (!dlsym(mp4Lib, "InitMp4Media"))         /* the vendor's, not for this host */
        return 0;
#endif
    initMp4 = (int (*)(void (*)()))dlsym(mp4Lib, "InitMp4Media");
    destroyMp4 = (int (*)())dlsym(mp4Lib, "DestroyMp4Media");
    return initMp4((void (*)())callback);
}

int Destroy3GPMedia()
{
    int ret = 1;
    LOAD(destroyMp4, destroyMp4, int (*)(), mp4Lib, LIB_MP4, "DestroyMp4Media", 0)
    ret = destroyMp4();
    initMp4 = 0;
    destroyMp4 = 0;
    playMp4File = 0;
    stopMp4 = 0;
    pauseMp4 = 0;
    continueMp4 = 0;
    isMp4OnIdle = 0;
    setVolume = 0;
    getPosition = 0;
    getTimeLen = 0;
    quickForword = 0;
    quickBackword = 0;
    setPlayPos = 0;
    changeValidRect = 0;
    dlclose(mp4Lib);
    mp4Lib = 0;
    return ret;
}

int Play3GPMediaFile(const char *file, unsigned int start, unsigned int end, NM_RECT *r, unsigned char key)
{
    LOAD(playMp4File, playMp4File, int (*)(const char *, unsigned int, unsigned int, NM_RECT *, unsigned char), mp4Lib, LIB_MP4, "PlayMp4MediaFile", 0)
    return playMp4File(file, start, end, r, key);
}

int Stop3GPMedia()
{
    LOAD(stopMp4, stopMp4, int (*)(), mp4Lib, LIB_MP4, "StopMp4Media", 0)
    NM_RECT r = { 0, 0, 0, 0 };
    Change3GPValidRect(&r);
    return stopMp4();
}

int Pause3GPMedia()
{
    LOAD(pauseMp4, pauseMp4, int (*)(), mp4Lib, LIB_MP4, "PauseMp4Media", 0)
    return pauseMp4();
}

int Continue3GPMediaPlay()
{
    LOAD(continueMp4, continueMp4, int (*)(), mp4Lib, LIB_MP4, "ContinueMp4MediaPlay", 0)
    return continueMp4();
}

int Is3GPOnIdle()
{
#ifdef NOAH_HOST_PORT
    LOAD(isMp4OnIdle, isMp4OnIdle, int (*)(), mp4Lib, LIB_MP4, "IsMp4OnIdle", 1)
#else
    LOAD(isMp4OnIdle, isMp4OnIdle, int (*)(), mp4Lib, LIB_MP4, "IsMp4OnIdle", 0)
#endif
    return isMp4OnIdle();
}

int Set3GPVolume(int volume)
{
    LOAD(setVolume, setVolume, int (*)(int), mp4Lib, LIB_MP4, "SetVolume", 0)
    return setVolume(volume);
}

int Get3GPPosition()
{
    LOAD(getPosition, getPosition, int (*)(), mp4Lib, LIB_MP4, "PlayerGetPosition", 0)
    return getPosition();
}

int Get3GPTimeLen()
{
    LOAD(getTimeLen, getTimeLen, int (*)(), mp4Lib, LIB_MP4, "PlayerGetTimeLen", 0)
    return getTimeLen();
}

void QuickForword3GP()
{
    LOAD(quickForword, quickForword, void (*)(), mp4Lib, LIB_MP4, "Mp4_QuickForword", )
    quickForword();
}

void QuickBackword3GP()
{
    LOAD(quickBackword, quickBackword, void (*)(), mp4Lib, LIB_MP4, "Mp4_QuickBackword", )
    quickBackword();
}

int Set3GPPos(int pos)
{
    LOAD(setPlayPos, setPlayPos, int (*)(int), mp4Lib, LIB_MP4, "PlayerSetPlayPos", 0)
    return setPlayPos(pos);
}

int Change3GPValidRect(NM_RECT *r)
{
    LOAD(changeValidRect, changeValidRect, int (*)(NM_RECT *), mp4Lib, LIB_MP4, "ChangeValidRect", 0)
    return changeValidRect(r);
}

#ifdef NOAH_HOST_PORT
void noahRepaint3GP()
{
    void (*repaint)() = mp4Lib ? (void (*)())dlsym(mp4Lib, "noahMp4Repaint") : 0;
    if (repaint)
        repaint();
}
#endif
