/*
 * studydata.h: what the windows of libStudyEngine share: the entry read from
 * the 诺亚词霸 engine (CB*, libDictEngine/cb.c) and the word looked up. The
 * names of the globals are the vendor's, all others ours.
 */
#ifndef STUDYDATA_H
#define STUDYDATA_H

/* The library returns a narrower type than declared here for the apps, which
 * the o32 calls do not show (the callee extends the value); x86-64's leave
 * the upper bits undefined. */
#ifndef NOAH_NARROW
#if defined(__LP64__) || defined(_WIN64)
#define NOAH_NARROW(narrow, vendor) narrow
#else
#define NOAH_NARROW(narrow, vendor) vendor
#endif
#endif

#include <qstring.h>

#define CB_MAX_ATTRS    64
#define CB_MAX_TEXTS    128
#define CB_TEXT_SIZE    0x5000

/* An attribute's texts are explanations or exam questions. */
enum { CB_KIND_TEXT = 0, CB_KIND_EXAM = 1 };

/* What CBGetAttrNameByIndex fills, one for each attribute (34 bytes). */
struct CBAttrName {
    unsigned short kind;                /* +0x00 CB_KIND_* */
    char name[32];                      /* +0x02 GBK */
} __attribute__((packed));

/* The array stands in a struct (as CBEntry's do): with a plain CBAttrName
   pointer gcc sees attr * 34 before its loop and redundancy passes and
   compiles displayWordList and displayWordContent differently. */
struct CBAttrNames {
    CBAttrName attr[CB_MAX_ATTRS];
} __attribute__((packed));

/* What CBGetWordContentByIndex fills (0x83c8 bytes). */
struct CBAttr {
    int count;
    unsigned int addr[CB_MAX_TEXTS];    /* for CBGetDirAttrContentByIndex */
} __attribute__((packed));

struct CBEntry {
    int hasAttr[CB_MAX_ATTRS];          /* +0x000 */
    char unused[200];                   /* +0x100 */
    unsigned int offset[CB_MAX_ATTRS];  /* +0x1c8 */
    CBAttr attr[CB_MAX_ATTRS];          /* +0x2c8 */
} __attribute__((packed));

extern "C" {
int CBGetAttrNameByIndex(CBAttrName *names);
NOAH_NARROW(unsigned char, int) CBGetWordContentByIndex(unsigned int index, CBEntry *entry);
int CBGetDirAttrContentByIndex(unsigned int addr, char *out);
}

/* The word looked up (12 bytes on the target). */
struct StudyGlobalVar {
    QString word;
    unsigned int index;
    bool english;                       /* starts with an ASCII character */
};

extern CBEntry *g_CB_ptWord;
extern CBAttrNames *g_CB_pttAttr;
extern StudyGlobalVar *g_Study_ptGlobalVar;

#endif
