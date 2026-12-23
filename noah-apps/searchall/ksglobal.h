/*
 * ksglobal.h: what searchall's windows share: the search state, the two
 * helpers of main.cpp, and the entry read from the 诺亚词霸 dictionary
 * (studydata.h). The names of the functions, the globals and the structs with
 * the prefix tag are the vendor's (from the mangled names), all others ours.
 */
#ifndef KSGLOBAL_H
#define KSGLOBAL_H

#include <qstring.h>
#include "dictquery.h"
#include "metaengine.h"
#include "studydata.h"

/* The word's language (KS_NMwcLan). */
enum KSLanguage {
    KS_ENGLISH = 0,             /* and everything not listed */
    KS_CHINESE = 1,
    KS_JAPANESE = 2,
    KS_KOREAN = 3,
    KS_RUSSIAN = 4
};

/* What to search, in the order of the start window's buttons. */
enum KSKind {
    KS_WORD = 0, KS_SENTENCE = 1, KS_PHRASE = 2, KS_SAME = 3, KS_REVERSE = 4,
    KS_KIND_COUNT = 5
};

/* Which dictionaries to search. */
enum { KS_MODE_SELECTED = 0, KS_MODE_ALL = 1, KS_MODE_DEFAULT = 2 };

#define KS_DICT_COUNT   13      /* dictionaries in the settings window */
#define KS_MAX_WORDS    58      /* matches of Meta_SearchWord */

/* A dictionary of the settings window. */
struct KSDictInfo {
    E_NM_DICTNAME id;
    unsigned char on;
} __attribute__((packed));

/* 0x24 bytes on the target (0x22 used). */
struct KSGlobalVar {
    QString word;                   /* +0x00 GBK bytes, one per QChar */
    QString text;                   /* +0x04 the word as typed */
    QString dir;                    /* +0x08 $OPIEDIR */
    unsigned int count;             /* +0x0c matches in words */
    tagMetaHeadword *words;         /* +0x10 KS_MAX_WORDS */
    unsigned char mode;             /* +0x14 KS_MODE_* */
    unsigned int kind;              /* +0x15 KSKind */
    unsigned int language;          /* +0x19 KSLanguage */
    KSDictInfo *dicts;              /* +0x1d KS_DICT_COUNT */
    unsigned char ttsReady;         /* +0x21 */
} __attribute__((packed));

/* An entry of a dictionary, for KSAttributeWnd. */
struct tagIndexMode {
    unsigned int index;
    int dict;                   /* E_NM_DICTNAME */
};

extern KSGlobalVar *g_KS_ptGlobalVar;
extern bool g_isMainWndFlag;
extern unsigned short g_inputmethod;    /* of the start window's input line */
extern bool gs_bHideflag;              /* keep the input method hidden once */

void KSSetDictInfo(unsigned short i, unsigned char on);
/* The dictionary of match i is switched on. */
bool KSFindSelected(unsigned short i, tagMetaHeadword *words);
/* The dictionary is to be searched. */
bool KSFindSelected(E_NM_DICTNAME dict);
KSLanguage KS_NMwcLan(unsigned short c);
QString KS_Loadbmp(const char *dir, const char *file);
/* Speaks text (GBK) with the "tts" settings. */
void KS_TTSSetMode(const char *text);
QString getDictNameByID(E_NM_DICTNAME id);

#endif
