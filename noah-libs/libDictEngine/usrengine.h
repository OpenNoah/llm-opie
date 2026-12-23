/*
 * usrengine.h: the user dictionary part of libDictEngine (Usr_*,
 * userdict.bin) as userdic uses it. Signatures from the library's code (usr.c,
 * which also describes the file); the names of the fields are ours. Words are
 * numbered from 0 on, in alphabetical order; at most 1000.
 */
#ifndef USRENGINE_H
#define USRENGINE_H

struct UsrWord {
    char word[128];             /* GBK */
    char phonetics[90];         /* +0x80 one byte per sign, 33..78 */
    char text[256];             /* +0xda GBK */
};

/* An element of the lists. */
struct UsrListWord {
    unsigned char index[2];     /* little-endian */
    char word[128];
};

extern "C" {
/* Creates the file if there is none. */
int Usr_EngineInit(const char *path);
int Usr_EngineUninit(void);
unsigned short Usr_GetWordCount(void);
/* These return 0 if all went well. */
int Usr_GetContent(unsigned short index, struct UsrWord *word);
/* 2: the word exists, 7: the dictionary is full. *index: its new number. */
int Usr_AddWord(const struct UsrWord *word, unsigned short *index);
int Usr_ModifyWord(unsigned short index, const struct UsrWord *word, unsigned short *newIndex);
int Usr_DelWord(unsigned short index, unsigned short *newIndex);
/* 5: no file. *index: the word or where it would be. */
int Usr_GetIndexByHeadword(const char *word, int *index);
/* Up to num words from index on; returns their number. */
unsigned short Usr_GetDataNextByIndex(unsigned short index, unsigned short num, struct UsrListWord *list);
}

#endif
