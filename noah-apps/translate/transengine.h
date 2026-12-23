/*
 * transengine.h: the two translation engines of 双向翻译 (中软译星 Transtar by
 * CS&S, as the application's help says). Only one text at a time: both keep
 * their state in globals.
 *
 * Reconstructed from the vendor binary; parameter names are ours.
 */
#ifndef TRANSENGINE_H
#define TRANSENGINE_H

#ifdef __cplusplus
extern "C" {
#endif

/* Chinese to English. path: the data directory with a trailing slash.
   All return < 0 on error. */
int MulTranInit(int mode, char *path);
int MulTranStr(char *src, char *dst, short mode, short unused);
int MulTranExit(void);

/* English to Chinese. IniTTranstarEC: 0 is success. TranEtoCTextFlow: 0 is
   failure; size is the room in dst. */
int IniTTranstarEC(char *path);
int TranEtoCTextFlow(char *src, char *dst, unsigned int size, int key);
int FreeTTranstarEC(void);

#ifdef NOAH_HOST_PORT
/* Host builds have another engine (noah-qws, mt/) and use this instead of the
   six above.  Whole texts, GBK both ways.  Init loads the engine the first
   time; 0: there is none.  The caller frees the translation; 0 on failure. */
int noahTranslateInit(int toChinese);
char *noahTranslate(int toChinese, const char *text);
#endif

#ifdef __cplusplus
}
#endif

#endif
