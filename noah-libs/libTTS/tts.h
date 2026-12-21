/*
 * tts.h: libTTS, the text-to-speech engine (resource file Data/tts/
 * Resource.dat). The library ships without a header: the signatures follow
 * the calls in the vendor binaries and the library itself (noah-libs/libTTS),
 * the parameter names are ours.
 */
#ifndef TTS_H
#define TTS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Maps the resource and starts the engine. 0: success (also when already
   initialised), 10: the resource cannot be mapped. */
int TTS_Init(const char *resource);
int TTS_Uninit();                           /* 0 */
/* The settings cedict reads from the "tts" Config. libTTS ignores this block
   (it reads its own settings file, Settings/tts.conf) and speaks text. */
typedef struct TTSParam {
    int volume, speed, tone, language, role;
} TTSParam;
/* Starts speaking text (GBK) and returns at once. 0: started, 1: not
   initialised, 3: busy or failed. */
int TTS_PlaySound(TTSParam *param, const char *text);
/* As TTS_PlaySound, with a shorter list of symbols left out of the text. */
int TTS_PlaySoundAdd(TTSParam *param, const char *text);
int TTS_PlayStop();         /* 4: not initialised or idle, 5: stopped */
int TTS_PlayPause();        /* 6: not initialised, 7: paused */
int TTS_PlayResume();       /* 8: not initialised, 9: resumed */
/* -1: not initialised, 0: idle, 1: speaking, 2: paused. */
int TTS_GetCurrentState();
void TTS_TtsModeChanged();  /* sets a flag the library never reads */

#ifdef __cplusplus
}
#endif

#endif
