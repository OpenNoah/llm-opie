/*
 * tts.c: libTTS's API for the applications (tts.h): one engine instance over the mapped
 * Data/tts/Resource.dat; speed and voice come from /opt/QtPalmtop/Settings/tts.conf,
 * read again before each sentence.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tts.h"
#include "aitts.h"
#include "dictmmap.h"

#define TTS_CONF "/opt/QtPalmtop/Settings/tts.conf"

typedef struct TTSConfig {
    int volume;                 /* set, never used (the volume sent is always 32767) */
    int speed;                  /* VoiceSpeed = 0..10 */
    int pitch;
    int language;
    int role;                   /* Role = 0 or 1 (engine role 3 or 4) */
} TTSConfig;

/* Uninitialised globals: common symbols, as in the vendor library. */
DictMap *pMap;
AiTTSHandle hiTTS;

static TTSConfig s_config = { 32767, 5, 0, 1, 0 };
static char s_modeChanged;      /* set by TTS_TtsModeChanged, never read */

/* Reads VoiceSpeed and Role from tts.conf (defaults when it is missing). */
static inline void ReadConfig(void)
{
    char line[128];
    FILE *fp;
    char *p;
    int v;

    memset(line, 0, sizeof(line));
    fp = fopen(TTS_CONF, "rb");
    if (!fp) {
        s_config.volume = 32767;
        s_config.speed = 5;
        s_config.language = 1;
        s_config.pitch = 0;
        s_config.role = 0;
    } else {
        while (fgets(line, 128, fp)) {
            if ((p = strstr(line, "VoiceSpeed ="))) {
                v = atoi(p + 12);
                v = v < 0 ? 0 : v;
                v = v > 10 ? 10 : v;
                s_config.speed = v;
            } else if ((p = strstr(line, "Role ="))) {
                v = atoi(p + 6);
                v = v < 0 ? 0 : v;
                v = v > 0 ? 1 : v;
                s_config.role = v;
            }
        }
        fclose(fp);
    }
}

void TTS_TtsModeChanged(void)
{
    s_modeChanged = 1;
}

int TTS_GetCurrentState(void)
{
    if (!hiTTS)
        return -1;
    return AiTTS_GetState(hiTTS);
}

int TTS_PlayResume(void)
{
    if (!hiTTS)
        return 8;
    AiTTS_Resume(hiTTS);
    return 9;
}

int TTS_PlayPause(void)
{
    if (!hiTTS)
        return 6;
    AiTTS_Pause(hiTTS);
    return 7;
}

int TTS_PlayStop(void)
{
    if (!hiTTS || !AiTTS_GetState(hiTTS))
        return 4;
    AiTTS_Cancel(hiTTS);
    return 5;
}

int TTS_Uninit(void)
{
    if (pMap) {
        _UnmapDict(pMap);
        /* Vendor quirk: the DictMap itself is not freed. */
        pMap = 0;
    }
    if (hiTTS) {
        AiTTS_Release(hiTTS);
        hiTTS = 0;
    }
    s_modeChanged = 0;
    return 0;
}

int TTS_Init(const char *resource)
{
    char path[256];

    memset(path, 0, sizeof(path));
    strcpy(path, resource);
    /* Vendor quirk: allocated again (and the old one leaked) on every call. */
    pMap = malloc(sizeof(DictMap));
    pMap->data = 0;
    pMap->length = 0;
    pMap->base = 0;
    if (hiTTS)
        return 0;
    _DictMMap(path, pMap);
    s_modeChanged = 0;
    if (!pMap->base) {
        _UnmapDict(pMap);
        return 10;
    }
    hiTTS = AiTTS_Create(0, pMap->data, pMap->length);
    ReadConfig();
    return 0;
}

/* param is ignored. Returns 0, 1 (not initialised) or 3 (busy or failed). */
int TTS_PlaySound(TTSParam *param, const char *text)
{
    int language, role, speed, pitch, ret;

#ifdef NOAH_HOST_PORT       /* no speech engine */
    noahCNotSupported();
    return 3;
#endif
    if (!hiTTS)
        return 1;
    if (AiTTS_GetState(hiTTS) == AITTS_SPEAKING)
        return 3;
    s_modeChanged = 0;
    ReadConfig();
    language = s_config.language;
    role = s_config.role;
    speed = s_config.speed;
    pitch = s_config.pitch;
    AiTTS_SetAttr(hiTTS, IVTTS_ATTR_LANGUAGE, language);
    AiTTS_SetAttr(hiTTS, IVTTS_ATTR_ROLE, role + 3);
    AiTTS_SetAttr(hiTTS, IVTTS_ATTR_SPEED, speed);
    AiTTS_SetAttr(hiTTS, IVTTS_ATTR_PITCH, pitch);
    AiTTS_SetAttr(hiTTS, IVTTS_ATTR_VOLUME, 32767);
    ret = AiTTS_SynthBlock(hiTTS, text, strlen(text), 1);
    if (ret)
        return 3;
    return ret;
}

/* As TTS_PlaySound, with InsertTagAdd's tagging. */
int TTS_PlaySoundAdd(TTSParam *param, const char *text)
{
    int language, role, speed, pitch, ret;

#ifdef NOAH_HOST_PORT       /* no speech engine */
    noahCNotSupported();
    return 3;
#endif
    if (!hiTTS)
        return 1;
    if (AiTTS_GetState(hiTTS) == AITTS_SPEAKING)
        return 3;
    s_modeChanged = 0;
    ReadConfig();
    language = s_config.language;
    role = s_config.role;
    speed = s_config.speed;
    pitch = s_config.pitch;
    AiTTS_SetAttr(hiTTS, IVTTS_ATTR_LANGUAGE, language);
    AiTTS_SetAttr(hiTTS, IVTTS_ATTR_ROLE, role + 3);
    AiTTS_SetAttr(hiTTS, IVTTS_ATTR_SPEED, speed);
    AiTTS_SetAttr(hiTTS, IVTTS_ATTR_PITCH, pitch);
    AiTTS_SetAttr(hiTTS, IVTTS_ATTR_VOLUME, 32767);
    ret = AiTTS_SynthBlock(hiTTS, text, strlen(text), 0);
    if (ret)
        return 3;
    return ret;
}
