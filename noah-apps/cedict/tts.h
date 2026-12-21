/*
 * tts.h: libTTS, the text-to-speech engine (resource file Data/tts/
 * Resource.dat). The library ships without a header: the signatures follow
 * the calls in the vendor binary, the parameter names are ours.
 */
#ifndef CEDICT_TTS_H
#define CEDICT_TTS_H

extern "C" {
int TTS_Init(const char *resource);         /* 0: success */
void TTS_Uninit();
/* The settings cedict reads from the "tts" Config. libTTS ignores this block
   (it reads its own settings file) and speaks text. */
struct TTSParam {
    int volume, speed, tone, language, role;
};
int TTS_PlaySound(TTSParam *param, const char *text);
int TTS_PlayStop();                          /* returns 5 (libTTS); never used */
int TTS_GetCurrentState();
}

#endif
