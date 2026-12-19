/*
 * prov_u36to37.h: declarations from other units needed by lsrfile.cpp and
 * wordqueue.cpp (same style as provisional.h: vendor sizes as padding,
 * exact signatures from the vendor's dynamic symbols).
 */
#ifndef PROV_U36TO37_H
#define PROV_U36TO37_H

#include <qwidget.h>
#include <qdialog.h>
#include <qstring.h>

class LsrFile;
class LibReviewInfo;
class WordQueue;
class GraphListViewItem;
struct IdGroupInfo;

/* The dictionary pack's description (libDictEngine); only these fields are
 * used here. */
struct DictPackInfo
{
    char name[0x210];       /* +0x000 */
    int word_count;         /* +0x210 */
};

/* One entry of a dictionary directory (libdictDataParser). */
struct DirItem
{
    int type;               /* +0x00 1 = directory */
    char *name;             /* +0x04 */
    int reserved[2];        /* +0x08 */
    int gold[5];            /* +0x10 copied into IdGroupInfo::gold */
};

struct DirContent
{
    int reserved;           /* +0x00 */
    int count;              /* +0x04 */
    DirItem **items;        /* +0x08 */
};

/* GetWordFlagsById(): one flag byte per kind of related word. */
struct WordFlags
{
    unsigned char reserved[2];
    unsigned char jinyi;    /* +2 synonyms */
    unsigned char fanyi;    /* +3 antonyms */
    unsigned char xingjin;  /* +4 similar spelling */
    unsigned char tongyin;  /* +5 homophones */
};

struct WordRelate
{
    int id;                 /* > 0: a dictionary word id */
    char *word;             /* the word itself when id <= 0 */
};

struct WordContent
{
    char reserved[0x18];
    char *explanation;      /* +0x18 */
};

int GetDirContent(const char *path, DirContent *dc);
void FreeDirContent(DirContent *dc);
int GetFileFirstWordId(char *path);
int GetWordCountInFile(char *path);
char *GetMainWordById(int id);
WordFlags *GetWordFlagsById(int id);
int GetXiJinCi(int id, int *n, WordRelate ***rel);
int GetFanYiCi(int id, int *n, WordRelate ***rel);
int GetJinYiCi(int id, int *n, WordRelate ***rel);
int GetTongYinCi(int id, int *n, WordRelate ***rel);
void FreeWordRelate(int n, WordRelate **rel);
char *GetLiJu(int id);
int GetPicCount(int id);
unsigned char *GetPicContent(int id, int index, int *len);
WordContent *GetWordContentById(int id);
void FreeWordContent(WordContent *c);

/* nsrfile.cpp (u35) */
class ReviewReport
{
public:
    ReviewReport();
    ~ReviewReport();
    int getTotalIdCount();
private:
    char pad_[16];
};

class NsrFile
{
public:
    /* The vendor's call sites test it with sltiu (an int-returning
     * function); see the report. */
    int isValid();
    int activeLib(const char *path);
    DictPackInfo *getDictPackInfo();
    LsrFile *GetActiveLsrInfo();
    ReviewReport *generateReviewReport();
};

NsrFile *get_nsrhandle();

/* The system dictionary (sound and phonetics). */
class SysDict
{
public:
    void stopPlay();
    void playSound(const char *word);
    bool canSound(const char *word);
    QString getPhon(const char *word);
};

SysDict *get_sysDictHandle();

/* The pet's data; only the pet kind is used here. */
struct PetData
{
    char reserved[0x30];
    int id;                 /* +0x30 pet kind 1..3 */
};
extern PetData *pet;

/* The games started by WordQueue::getFunc(). */
QWidget *exeBalance(WordQueue &q);
QWidget *exe_shotgame(WordQueue &q);
QWidget *exe_swimgame(WordQueue &q);
QWidget *exe_erasergame(WordQueue &q);
QWidget *exe_linegame(WordQueue &q);
QWidget *exe_drumgame(WordQueue &q);
QWidget *exe_pianogame(WordQueue &q);
QWidget *exe_basegame(WordQueue &q);
QWidget *exe_basketgame(WordQueue &q);

/* The word-queue windows (u38). */
/* size 224 */
class WordQueueContestRecordWnd : public QDialog
{
public:
    WordQueueContestRecordWnd(WordQueue *q, QWidget *parent, const char *name, WFlags f);
private:
    char pad_[224 - sizeof(QDialog)];
};

/* size 212 */
class WordQueueSchoolRecordWnd : public QDialog
{
public:
    WordQueueSchoolRecordWnd(WordQueue *q, QWidget *parent, const char *name, WFlags f);
private:
    char pad_[212 - sizeof(QDialog)];
};

/* size 172 */
class ExciseResultWnd : public QDialog
{
public:
    ExciseResultWnd(WordQueue *q, int i, int status, QWidget *parent, const char *name,
                    WFlags f);
private:
    char pad_[172 - sizeof(QDialog)];
};

/* size 228 */
class WordCardWnd : public QDialog
{
public:
    WordCardWnd(WordQueue *q, int i, QWidget *parent, const char *name, WFlags f);
private:
    char pad_[228 - sizeof(QDialog)];
};

/* size 208 */
class StudySelectGradeWnd : public QWidget
{
public:
    StudySelectGradeWnd(WordQueue *q, QWidget *parent, const char *name, WFlags f);
private:
    char pad_[208 - sizeof(QWidget)];
};

/* size 608 */
class ReviewSelectPnumWnd : public QWidget
{
public:
    ReviewSelectPnumWnd(WordQueue *q, QWidget *parent, const char *name, WFlags f);
private:
    char pad_[608 - sizeof(QWidget)];
};

/* size 200 */
class ContestSelectLessonWnd : public QWidget
{
public:
    ContestSelectLessonWnd(WordQueue *q, QWidget *parent, const char *name, WFlags f);
    void setDifficulty(int d);
    void setSubmode(int m);
private:
    char pad_[200 - sizeof(QWidget)];
};

#endif
