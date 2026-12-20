/*
 * prov_u33to39.h: declarations from other units / vendor libraries needed by
 * the u33..u39 sources (same style as provisional.h: vendor sizes as
 * padding, exact signatures from the vendor's dynamic symbols).
 */
#ifndef PROV_U33TO39_H
#define PROV_U33TO39_H

#include <qstring.h>

/* libDictEngine / libspeakword (C) */
struct NkbEntry;
extern "C" {
int Nkb_DictInit(const char *file);
void Nkb_DictFinal();
int Nkb_GetEntryIndexByHeadword(const char *word, int flags);
int Nkb_GetEntryByIndex(int index, NkbEntry *e);
int Speakword_Init(const char *dir);
void Speakword_Final();
void SpeakwordSetMode(int mode);
int SpeakwordIsPlaying();
void SpeakwordStop();
void SpeakwordByMp3Name(const char *name);
int SpeakwordExistsByMp3Name(const char *name);
}

/* libdictDataParser */
class ParserBase
{
public:
    static QString ParsePhonetic(const char *s);
};

/* libDictEngine (C++) */
struct DataPackInfo;
int DictInit(const char *path, DataPackInfo *info);
void DictUnload();
int DictIsType(const char *path, DataPackInfo *info);

/* the CWJL dictionary (cwjldict.h) */
char *GetPathNameByID(int id);
int GetMainLibIndexLen();
unsigned int GetAZIndexByID(int index);
int FindFirstIDOfWord(char *word);
int FindWord(char *word, int *ids);
char *GetMainWordById(int id);
/* one flag per kind of related word (same as cwjldict.h) */
struct CWJLWordFlags
{
    bool flags[8];
};
CWJLWordFlags *GetWordFlagsById(int id);
char *GetLiJu(int id);
unsigned char *GetPicContent(int id, int index, int *len);

/* the balance game (balancewnd.h) */
class QWidget;
class WordQueue;
QWidget *exeBalance(WordQueue &queue);

#endif
