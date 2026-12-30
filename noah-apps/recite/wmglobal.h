/*
 * wmglobal.h: what the windows of recite share, and the functions of libDictEngine for the word trainer (znbdc.c)
 * and the word book (wordbook.c) that dictengine.h does not declare.
 *
 * Reconstructed from the vendor binary. Names of members and of the constants are ours.
 */
#ifndef WMGLOBAL_H
#define WMGLOBAL_H

#include <qstring.h>
#include <qcstring.h>
#include <qmap.h>
#include <dictengine.h>

/* The words of a group. */
#define WM_GROUPWORDS 30

/* What the user set last (Settings/ZNBDCMemory.ini, 5 bytes). */
struct WMSetting {
    unsigned char grade;            /* 1 to 31, 32: the word book */
    unsigned short group;           /* from 1 on */
    unsigned char method;           /* WM_SCAN, WM_WORD, WM_EXPLAIN */
    unsigned char speed;            /* seconds for a word, 0: by hand */
} __attribute__((packed));

/* The ways to study a group. */
enum { WM_SCAN = 0, WM_WORD = 1, WM_EXPLAIN = 2 };

/* A group of words. */
struct WMTeam {
    unsigned char grade;
    unsigned short group;
} __attribute__((packed));

/* An entry of the history or the review list. */
struct WMItem {
    unsigned char grade;
    unsigned short group;
    unsigned short year;
    unsigned char month;
    unsigned char day;
    unsigned char times;            /* how often the group was studied */
} __attribute__((packed));

/* A word (the name is the vendor's). */
struct T_ZNBDC_Entry {
    char word[0xff];
    char phonetic[0xff];
    char text[0x200];
    char mp3[0x80];                 /* its record in the sound file; grades 25 to 31 and the word book only */
};

/* Where the words come from. */
enum { WM_STUDY = 0, WM_LIST = 1, WM_WORDLIB = 2 };

struct WMGlobalVar {
    char opieDir[0x100];            /* +0x000 $OPIEDIR */
    QMap<unsigned short, QString> *dictName;    /* +0x100 the names of the grades, from 0 on */
    unsigned short mode;            /* +0x104 WM_STUDY, WM_LIST, WM_WORDLIB */
    unsigned short groupWords;      /* +0x106 words of the group that is studied */
    WMSetting *setting;             /* +0x108 */
    int unused;                     /* +0x10c */
    unsigned char canSpeak;             /* +0x110 the word can be read aloud */
};
extern WMGlobalVar *g_WM_ptGlobalVar;

#define WM_PRINT(s) printf("Rainleaf****************%s\n", s)

int WM_Init();                      /* 1: success */
void WM_UnInit();
/* The path of file in the folder dir below $OPIEDIR; returns buf. */
char *WM_GetFileFullName(const char *dir, const char *file, char *buf);

const QByteArray &WMqembed_findData(const char *name);

extern "C" {
int ZNBDC_DictInit(const char *grade, int unused, const char *fjxx, const char *config);
int ZNBDC_DictFinal(void);
int WMReadUserSetting(WMSetting *setting);
int WMModifyUserSetting(WMSetting *setting);
int WMModifySleightHistory(WMTeam *team);
unsigned int znbdc_GetFenzuCountIndex(unsigned int grade, unsigned short *last);
int GetEntryByGradTeamIndex(WMTeam *which, int index, T_ZNBDC_Entry *entry);
unsigned short GetHistoryCount(void);
int GetHistory(WMItem *items, unsigned short count);
int userRemoveHistory(WMTeam *which);
int userRemoveAllHistory(void);
unsigned short GetReviewCount(void);
int GetReview(WMItem *items, unsigned short count);
int userRemoveReview(WMTeam *team);
int userRemoveAllReview(void);
#ifdef NOAH_HOST_PORT
int removeReview(WMTeam *which);
#endif
int WBGetWordNum(E_WB_Dict dict, unsigned short *num);
int WBGetWordByIndex(E_WB_Dict dict, unsigned short index, tagWord *word);
}

#endif
