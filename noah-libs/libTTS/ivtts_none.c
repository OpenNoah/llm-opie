/*
 * ivtts_none.c: engine stand-in for ENGINE=none (no speech engine). Every engine entry
 * point the glue calls fails, except the ones the glue needs to come up:
 *
 *  - ivTTS_CreateG succeeds. When it fails, the glue's thread never posts its result
 *    and AiTTS_Create (and so TTS_Init) waits forever (vendor behaviour).
 *  - ivTTS_Destroy succeeds (it is only called on shutdown).
 *
 * ivTTS_SetParam failing makes every synthesis request fail before /dev/dsp is opened
 * (AiTTS_Thread: ivTTS_SetAttrs of the input attributes fails), so TTS_PlayString and
 * friends return an error at once and nothing is spoken.
 */
#include "ivtts.h"

#define IVTTS_NONE_ERROR 0xffff

ivStatus ivTTS_CreateG(ivHTTS *tts, void *heap, unsigned int heapSize, void *user,
                       ivResPack *res, unsigned int resCount, ivLog *log, const char *key)
{
    *tts = heap;
    return 0;
}

ivStatus ivTTS_Destroy(ivHTTS tts)
{
    return 0;
}

ivStatus ivTTS_SetParam(ivHTTS tts, unsigned int id, unsigned int value)
{
    return IVTTS_NONE_ERROR;
}

ivStatus ivTTS_GetParam(ivHTTS tts, unsigned int id, unsigned int *value)
{
    return IVTTS_NONE_ERROR;
}

ivStatus ivTTS_Run(ivHTTS tts)
{
    return IVTTS_NONE_ERROR;
}

ivStatus ivTTS_Exit(ivHTTS tts)
{
    return IVTTS_NONE_ERROR;
}
