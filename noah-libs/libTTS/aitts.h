/*
 * aitts.h: libTTS's glue between the TTS_* API and the engine (ivtts.h): the AiTTS
 * instance with its synthesis thread, the iTTS platform layer (threads, semaphores,
 * /dev/dsp) and the text helpers. The vendor library exports all of it; the function
 * names are the vendor's, the type, field and parameter names ours (layout from the
 * disassembly).
 */
#ifndef AITTS_H
#define AITTS_H

#include <stdio.h>
#include "ivtts.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Message to the synthesis thread (AiTTS_SendMessage blocks until it is handled). */
typedef struct AiTTSMsg {
    unsigned long type;         /* AITTS_MSG_* */
    unsigned long arg1;
    unsigned long arg2;
    unsigned long arg3;
    unsigned long value;        /* result value (GetAttr, GetState) */
} AiTTSMsg;

enum {
    AITTS_MSG_GETSTATE0 = 0,    /* (unused id, handled as a general message) */
    AITTS_MSG_SYNTHBLOCK = 1,   /* arg1 text, arg2 size */
    AITTS_MSG_SYNTHSTREAM = 2,  /* arg1 input callback */
    AITTS_MSG_PAUSE = 3,
    AITTS_MSG_RESUME = 4,
    AITTS_MSG_CANCEL = 5,
    AITTS_MSG_GETSTATE = 6,
    AITTS_MSG_GETATTR = 7,      /* arg1 id */
    AITTS_MSG_SETATTR = 8,      /* arg1 id, arg2 value */
    AITTS_MSG_QUIT = 9,
    AITTS_MSG_DICT = 10         /* arg1: 0x65..0x6a user dictionary / prompt commands */
};

/* Instance states (AiTTS_GetState). */
enum { AITTS_IDLE = 0, AITTS_SPEAKING = 1, AITTS_PAUSED = 2 };

/* Thread, semaphore and audio handles of the platform layer. Vendor quirk: integers
   (which decides gcc's branch layout where they are tested). */
typedef unsigned long iTTSHandle;

#define AITTS_HEAP_SIZE 0x1f400
#define AITTS_TEXT_SIZE 0x1000

/* The flags and the message slot are shared by the caller's thread and the synthesis
   thread (volatile in the vendor build: every test reloads them). */
typedef struct AiTTS {
    volatile int state;                 /* +0x00000 AITTS_* */
    volatile int cancelled;             /* +0x00004 */
    volatile int quit;                  /* +0x00008 */
    volatile int waiting;               /* +0x0000c in iTTS_AudioWait */
    ivHTTS tts;                         /* +0x00010 */
    unsigned char heap[AITTS_HEAP_SIZE]; /* +0x00014 */
    void *resData;                      /* +0x1f414 */
    ivResPack res;                      /* +0x1f418 */
    char text[AITTS_TEXT_SIZE];         /* +0x1f43c tagged text (AiTTS_SynthBlock) */
    int reserved;                       /* +0x2043c */
    void *user;                         /* +0x20440 */
    ivCBParamChange cbParamChange;      /* +0x20444 */
    ivCBProgress cbProgress;            /* +0x20448 */
    ivCBInput cbInput;                  /* +0x2044c */
    ivCBOutput cbOutput;                /* +0x20450 */
    ivLog log;                          /* +0x20454 */
    iTTSHandle audio;                   /* +0x2045c iTTS_AudioCreate */
    iTTSHandle semFree;                 /* +0x20460 message slot free */
    iTTSHandle semFull;                 /* +0x20464 message posted */
    iTTSHandle semRet;                  /* +0x20468 result posted */
    iTTSHandle semRetOk;                /* +0x2046c result taken */
    AiTTSMsg msg;                       /* +0x20470 */
    volatile int msgPending;            /* +0x20484 */
    volatile unsigned short result;     /* +0x20488 */
    iTTSHandle thread;                  /* +0x2048c */
    int threadId;                       /* +0x20490 */
} AiTTS;                                /* 0x20494 */

/* Audio format of the PCM the engine produces. */
typedef struct iTTSAudioFmt {
    int channels;
    int bits;
    int rate;
} iTTSAudioFmt;
extern const iTTSAudioFmt g_tAudioFmt;

/* Instance API (return 0 or a status). Vendor quirk: the instance is passed as an
   integer handle (which decides gcc's branch layout where it is tested). */
typedef unsigned long AiTTSHandle;
AiTTSHandle AiTTS_Create(void *user, void *res, unsigned int resSize);
ivStatus AiTTS_Release(AiTTSHandle handle);
ivStatus AiTTS_SynthBlock(AiTTSHandle handle, const char *text, unsigned int size, int tagMode);
ivStatus AiTTS_SynthStream(AiTTSHandle handle, ivCBInput input);
ivStatus AiTTS_SetUserParam(AiTTSHandle handle, unsigned int value);
int AiTTS_GetState(AiTTSHandle handle);
ivStatus AiTTS_Pause(AiTTSHandle handle);
ivStatus AiTTS_Resume(AiTTSHandle handle);
ivStatus AiTTS_Cancel(AiTTSHandle handle);
ivStatus AiTTS_LoadTextUserDict(AiTTSHandle handle, void *dict);
ivStatus AiTTS_UnloadTextUserDict(AiTTSHandle handle);
ivStatus AiTTS_LoadBinUserDict(AiTTSHandle handle, void *dict);
ivStatus AiTTS_UnloadBinUserDict(AiTTSHandle handle);
ivStatus AiTTS_LoadPrompt(AiTTSHandle handle, void *prompt, unsigned int size);
ivStatus AiTTS_UnloadPrompt(AiTTSHandle handle);
ivStatus AiTTS_SetAttr(AiTTSHandle handle, unsigned int id, unsigned int value);
ivStatus AiTTS_SetAttrs(AiTTSHandle handle, ivAttr *attrs, unsigned int count);
ivStatus AiTTS_GetAttr(AiTTSHandle handle, unsigned int id, unsigned int *value);
ivStatus AiTTS_GetAttrs(AiTTSHandle handle, ivAttr *attrs, unsigned int count);

/* Internals (exported by the vendor too). */
void AiTTS_Thread(AiTTS *h);
ivStatus AiTTS_SendMessage(AiTTS *h, AiTTSMsg *msg);
AiTTSMsg *AiTTS_GetMessage(AiTTS *h);
int AiTTS_TestMessage(AiTTS *h);
ivStatus AiTTS_SetResult(AiTTS *h, unsigned short result);
int AiTTS_DoMessage(AiTTS *h);
ivStatus AiTTS_DoGeneralMessage(AiTTS *h, AiTTSMsg *msg);
int AiTTS_SynthStart(AiTTS *h);
int AiTTS_cbfOutput(AiTTS *h, unsigned short code, const void *pcm, unsigned int size);
int AiTTS_cbfInput(AiTTS *h, void *buf, unsigned int *size);
int AiTTS_cbfProgress(AiTTS *h, unsigned int pos, unsigned int len);
int AiTTS_cbfAttrch(AiTTS *h, unsigned int id, unsigned int value);
int AiTTS_cbfReadRes(void *param, void *buf, unsigned int offset, unsigned int size);
int AiTTS_cbfLog(void *param, const void *data, unsigned int size);

/* Platform layer. */
void *iTTS_malloc(const char *name, unsigned int size);
void iTTS_free(void *p, unsigned int size);
iTTSHandle iTTS_ThreadCreate(const char *name, void *(*func)(void *), unsigned int stack,
                        int priority, void *arg, int *id);
void iTTS_ThreadRelease(iTTSHandle thread);
iTTSHandle iTTS_SemCreate(const char *name, int value);
int iTTS_SemRelease(iTTSHandle sem);
int iTTS_SemPost(iTTSHandle sem);
int iTTS_SemWait(iTTSHandle sem);
iTTSHandle iTTS_AudioCreate(void *user);
int iTTS_AudioRelease(iTTSHandle audio);
int iTTS_AudioOpen(iTTSHandle audio, void *user, const iTTSAudioFmt *fmt);
int iTTS_AudioClose(iTTSHandle audio);
int iTTS_AudioWrite(iTTSHandle audio, const void *pcm, unsigned int size);
int iTTS_AudioStop(iTTSHandle audio);
int iTTS_AudioWait(iTTSHandle audio);
int iTTS_AudioPause(iTTSHandle audio, void *arg);
int iTTS_AudioResume(iTTSHandle audio, void *arg);

/* Text helpers: InsertTag/InsertTagAdd copy text into buf with engine tags ([s<speed>],
   voice and language switches); size is buf's size; return the bytes written. */
extern short iTTS_Range_ary[11];
int covert_range(int value);
int InsertTag(const char *text, char *buf, int size, int volume, int speed, int pitch,
              int role);
int InsertTagAdd(const char *text, char *buf, int size, int volume, int speed, int pitch,
                 int role);
int IsLangRoute(const char *text, char *buf, int size);

/* Character classes (the vendor names "DBC" the single-byte and "SBC" the GBK
   double-byte ones). Return non-zero (1 or -1) for a match. */
int IsEnter(const char *p);
int IsReturn(const char *p);
int IsCarriage(const char *p);
int IsDBCComma(char c);
int IsDBCOtherSymbol(char c);
int IsDBCOtherSymbolAdd(char c);
int IsDBCAlpha(char c);
int IsDBCNumeral(char c);
int IsSBCComma(const char *p);
int IsSBCOtherSymbol(const char *p);
int IsSBCAlpha(const char *p);
int IsSBCHz(const char *p);
int IsSBCNumeral(const char *p);

#ifdef __cplusplus
}
#endif

#endif
