/*
 * ivtts.h: the TTS engine interface the libTTS glue uses (the vendor libTTS links in the
 * iFlytek AiSound 5.0.4 engine; its entry points are ivTTS_*). Written from the vendor
 * binary's disassembly: the entry-point names are the vendor's exports, all type,
 * field and constant names are ours. Only what the glue calls or passes is described.
 *
 * Status codes: 0 is success; the glue's own errors are 0x8003 (some attribute in a
 * list failed), 0x8005 (message not valid in this state), 0x8006 (attribute not
 * readable/writable) and 0xffff (generic failure).
 */
#ifndef IVTTS_H
#define IVTTS_H

#ifdef __cplusplus
extern "C" {
#endif

typedef void *ivHTTS;                   /* engine instance */
typedef unsigned short ivStatus;        /* 0: success */

/* A value that can also be a pointer (callback, text, dictionary, handle): 32 bits on the
   device. long there, not int: gcc keeps the two apart, and only this is the vendor's code. */
#ifdef _WIN64
typedef unsigned long long ivParam;
#else
typedef unsigned long ivParam;
#endif

/* Engine callbacks. The engine passes back the user pointer given to ivTTS_CreateG
   (the AiTTS instance); a non-zero return value stops synthesis. */
typedef ivStatus (*ivCBOutput)(void *user, unsigned short code, const void *pcm, unsigned int size);
typedef ivStatus (*ivCBInput)(void *user, void *buf, unsigned int *size);
typedef ivStatus (*ivCBProgress)(void *user, unsigned int pos, unsigned int len);
typedef ivStatus (*ivCBParamChange)(void *user, unsigned int id, ivParam value);
/* Reads size bytes at offset of the resource into buf; returns non-zero on success. */
typedef int (*ivCBReadRes)(void *param, void *buf, unsigned int offset, unsigned int size);
typedef int (*ivCBLog)(void *param, const void *data, unsigned int size);

/* One resource pack (the glue passes one: Data/tts/Resource.dat, mapped in memory). */
typedef struct ivResPack {
    void *param;                        /* passed to read: the mapped resource */
    ivCBReadRes read;
    void *map;                          /* 0 */
    unsigned int size;                  /* resource size in bytes */
    unsigned int reserved[5];
} ivResPack;                            /* 36 bytes */

/* Log sink (the glue passes a FILE * and a callback that discards). */
typedef struct ivLog {
    void *param;
    ivCBLog write;
} ivLog;

/* One attribute in an ivTTS_SetAttrs/GetAttrs list; result receives the status. */
typedef struct ivAttr {
    unsigned long id;
    ivParam value;
    unsigned short result;
} ivAttr;

/* Attribute ids (values from the glue's calls; names ours). */
#define IVTTS_ATTR_PARAMCH_CB   0x000   /* ivCBParamChange; id 0xff in it: state change */
#define IVTTS_ATTR_LANGUAGE     0x100   /* tts.conf default 1 */
#define IVTTS_ATTR_CODEPAGE     0x101   /* the glue sets 936 (GBK) */
#define IVTTS_ATTR_TEXT_MARK    0x102   /* the glue sets 1: inline [..] tags are parsed */
#define IVTTS_ATTR_INPUT_MODE   0x200   /* 0: text buffer, 1: input callback */
#define IVTTS_ATTR_TEXT_BUFFER  0x201
#define IVTTS_ATTR_TEXT_SIZE    0x202
#define IVTTS_ATTR_INPUT_CB     0x203   /* ivCBInput */
#define IVTTS_ATTR_PROGRESS_CB  0x206   /* ivCBProgress */
#define IVTTS_ATTR_OUTPUT_CB    0x401   /* ivCBOutput */
#define IVTTS_ATTR_ROLE         0x500   /* libTTS: 3 or 4 (tts.conf Role + 3) */
#define IVTTS_ATTR_STYLE        0x501   /* the glue sets 1 */
#define IVTTS_ATTR_SPEED        0x502   /* tts.conf VoiceSpeed 0..10 */
#define IVTTS_ATTR_PITCH        0x503
#define IVTTS_ATTR_VOLUME       0x504   /* libTTS sets 32767 before each sentence */
#define IVTTS_ATTR_EFFECT       0x600   /* the glue sets 0 */

/* Creates an instance in the caller's heap (heapSize bytes; the glue gives 0x1f400) over
   resCount resource packs. key is the licence string. */
ivStatus ivTTS_CreateG(ivHTTS *tts, void *heap, unsigned int heapSize, void *user,
                  ivResPack *res, unsigned int resCount, ivLog *log, const char *key);
ivStatus ivTTS_Destroy(ivHTTS tts);
ivStatus ivTTS_SetParam(ivHTTS tts, unsigned int id, ivParam value);
ivStatus ivTTS_GetParam(ivHTTS tts, unsigned int id, ivParam *value);
/* Synthesises the configured input, calling the output callback with PCM (16-bit mono,
   16 kHz) until the input is used up or a callback stops it. */
ivStatus ivTTS_Run(ivHTTS tts);
/* Stops a running ivTTS_Run (called from inside callbacks and after a run). */
ivStatus ivTTS_Exit(ivHTTS tts);

/* Part of the glue (they only loop over ivTTS_SetParam/GetParam): sets or reads count
   attributes; returns 0x8003 when any failed. */
ivStatus ivTTS_SetAttrs(ivHTTS tts, ivAttr *attrs, unsigned int count);
ivStatus ivTTS_GetAttrs(ivHTTS tts, ivAttr *attrs, unsigned int count);

#ifdef __cplusplus
}
#endif

#endif
