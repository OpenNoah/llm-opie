/*
 * nsrfile.h: NsrFile, the list of the dictionary packs (word libraries) the
 * player has used (/Settings/pe/engspirit.nsr), the active pack and its
 * learning record; ReviewReport, the words due for review in all packs.
 * One static NsrFile, returned by get_nsrhandle(). Vendor TU
 * 0x646720..0x6492c0 (the QValueList<LibReviewInfo> instances that follow
 * at 0x6492c0..0x64a4e0 are emitted by this TU too).
 *
 * File layout: NsrHead (56 bytes), then head.lib_count - 1 paths of 256
 * bytes (library ids start at 1).
 */
#ifndef NSRFILE_H
#define NSRFILE_H

#include <stdio.h>
#include <qvaluelist.h>
#include <qdatetime.h>

#include "lsrfile.h"

/* The dictionary pack's description (DictInit(); same layout as cwjldict.h's). */
struct DataPackInfo
{
    char rootName[0x100];   /* +0x000 */
    char pathName[0x100];   /* +0x100 */
    int fileId;             /* +0x200 */
    int version;            /* +0x204 */
    int createTime;         /* +0x208 */
    int fileSize;           /* +0x20c */
    int wordCount;          /* +0x210 */
};

/* The file header (56 bytes). */
struct NsrHead
{
    char magic[4];          /* +0x00 "NSR" */
    int version;            /* +0x04 10 */
    int lib_count;          /* +0x08 number of paths + 1 */
    int path_offset;        /* +0x0c 56 */
    int reserved[7];        /* +0x10 */
    int contest_words;      /* +0x2c words answered in contests */
    int school_words;       /* +0x30 words answered at school */
    int default_lib;        /* +0x34 library id, 0 = none */
};

/* The words due for review, by review level (0..3), library by library
 * (16 bytes). */
class ReviewReport
{
public:
    ReviewReport();
    void appendLib(int level, LibReviewInfo &info);
    int getIdCount(int level);
    int getTotalIdCount();
    LibReviewInfo &getLibReviewInfo(int level, int i);
    void removeLibReviewInfo(int level, int i);    /* name ours */
    ReviewReport(const ReviewReport &o);            /* not exported */
    ~ReviewReport();

private:
    QValueList<LibReviewInfo> libs[4];
};

/* size 0x2b0 (the static instance is at .bss 0x73ad50) */
class NsrFile
{
public:
    void increaseDayRecord(int a, int b, int c);
    static int cal_best_score(int right, int total);
    int checkDayRecord(int a, int b, bool c);       /* name ours */
    DataPackInfo *getDictPackInfo();
    DataPackInfo *getActiveDictPackInfo();          /* name ours */
    /* the vendor's callers test it as an int */
    int isValid();
    int getCupNum();
    int getMedalNum();
    void incContestWordNum();
    void incSchoolWordNum();
    LsrFile *GetActiveLsrInfo();
    int getDefaultLibId();                          /* name ours */
    int checkRecord(int a, int b);                  /* name ours */
    void UnLoadLib();
    bool id2path(int id, char *path);
    ReviewReport *generateReviewReport();
    bool haveReviewWord();
    bool activeLib(int id);
    int path2id(const char *path);
    int activeLib(const char *path);
    bool changeDefaultLib(char *path, bool active);
    bool selectDefaultLib(bool active);
    bool activeDefaultLib(bool select);
    void save();
    ~NsrFile();
    bool createNullNsrFile();
    int checkNsrFileFormat();
    void reset();
    NsrFile();

private:
    bool valid;             /* +0x000 */
    FILE *fp;               /* +0x004 */
    NsrHead saved_head;     /* +0x008 the header as read */
    NsrHead head;           /* +0x040 */
    bool lib_loaded;        /* +0x078 */
    int active_lib;         /* +0x07c */
    DataPackInfo pack_info; /* +0x080 */
    LsrFile *lsr;           /* +0x294 the active library's record */
    QDate day0;             /* +0x298 day records (never used; QDate is 8
                               bytes: it has virtual functions) */
    QDate day1;             /* +0x2a0 */
    QDate day2;             /* +0x2a8 */
};

NsrFile *get_nsrhandle();

#endif
