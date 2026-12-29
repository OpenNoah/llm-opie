// Loads the libraries for speech, formula pictures and Giac when they are needed first.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <dlfcn.h>

#include "dmsloadlib.h"

void *DMSLoadLib::m_pMitexLibHandle;
void *DMSLoadLib::m_pTTSLibHandle;

bool DMSLoadLib::loadsoTTS()
{
    bool ok = true;
    if (m_pTTSLibHandle == 0) {
        m_pTTSLibHandle = dlopen("libTTS.so", RTLD_LAZY);
        ok = m_pTTSLibHandle != 0;
    }
    return ok;
}

int DMSLoadLib::dmsTTS_PlayResume()
{
    if (loadsoTTS()) {
        int (*func)() = (int (*)())dlsym(m_pTTSLibHandle, "TTS_PlayResume");
        if (func)
            return func();
    }
    return 10;
}

int DMSLoadLib::dmsTTS_PlayPause()
{
    if (loadsoTTS()) {
        int (*func)() = (int (*)())dlsym(m_pTTSLibHandle, "TTS_PlayPause");
        if (func)
            return func();
    }
    return 10;
}

int DMSLoadLib::dmsTTS_PlayStop()
{
    if (loadsoTTS()) {
        int (*func)() = (int (*)())dlsym(m_pTTSLibHandle, "TTS_PlayStop");
        if (func)
            return func();
    }
    return 10;
}

int DMSLoadLib::dmsTTS_PlaySoundAdd(tagPlayMode *mode, const signed char *text)
{
    if (loadsoTTS()) {
        int (*func)(tagPlayMode *, const signed char *) = (int (*)(tagPlayMode *, const signed char *))dlsym(m_pTTSLibHandle, "TTS_PlaySoundAdd");
        if (func)
            return func(mode, text);
    }
    return 10;
}

int DMSLoadLib::dmsTTS_PlaySound(tagPlayMode *mode, const signed char *text)
{
    if (loadsoTTS()) {
        int (*func)(tagPlayMode *, const signed char *) = (int (*)(tagPlayMode *, const signed char *))dlsym(m_pTTSLibHandle, "TTS_PlaySound");
        if (func)
            return func(mode, text);
    }
    return 10;
}

int DMSLoadLib::dmsTTS_Init(signed char *name)
{
    if (loadsoTTS()) {
        int (*func)(signed char *) = (int (*)(signed char *))dlsym(m_pTTSLibHandle, "TTS_Init");
        if (func)
            return func(name);
    }
    return 10;
}

int DMSLoadLib::dmsTTS_GetCurrentState()
{
    if (loadsoTTS()) {
        int (*func)() = (int (*)())dlsym(m_pTTSLibHandle, "TTS_GetCurrentState");
        if (func)
            return func();
    }
    return -1;
}

bool DMSLoadLib::loadsoMitex()
{
    bool ok = true;
    if (m_pMitexLibHandle == 0) {
        m_pMitexLibHandle = dlopen("libmimetex.so", RTLD_LAZY);
        ok = m_pMitexLibHandle != 0;
    }
    return ok;
}

char *DMSLoadLib::dmsCreateGifFromEq(char *eq)
{
    if (loadsoMitex()) {
        char *(*func)(char *) = (char *(*)(char *))dlsym(m_pMitexLibHandle, "CreateGifFromEq");
        if (func)
            return func(eq);
    }
    return 0;
}

void DMSLoadLib::unloadso()
{
    if (m_pMitexLibHandle)
        dlclose(m_pMitexLibHandle);
    m_pMitexLibHandle = 0;
    if (m_pTTSLibHandle)
        dlclose(m_pTTSLibHandle);
    m_pTTSLibHandle = 0;
}
