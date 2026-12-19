/*
 * lsrfile.h: a word library's learning record (.lsr file next to the
 * dictionary pack) and the review lists built from it (vendor TU
 * 0x6492c0..0x6510b0).
 *
 * File layout: LsrHead (44 bytes), then head.id_count IdTimeInfo records
 * (one per word id, from id 1), then head.group_count IdGroupInfo records
 * (the library's directory tree: group 0 is the root, lessons are the
 * leaves).
 */
#ifndef LSRFILE_H
#define LSRFILE_H

#include <stdio.h>
#include <qvaluelist.h>
#include <qdatetime.h>

/* One word's learning state (12 bytes). */
struct IdTimeInfo
{
    short year;             /* +0 first practice date */
    char month;             /* +2 */
    char day;               /* +3 */
    int secs;               /* +4 time of day of the first practice */
    char practice_num;      /* +8 times practised (0..5) */
    char review_level;      /* +9 reviews done (0..4) */
    char potential;         /* +10 potential points left */
    char pad;               /* +11 */
};

/* One node of the library tree (128 bytes). */
struct IdGroupInfo
{
    int type;               /* +0x00 1 = directory, 0 = lesson (word file) */
    char name[64];          /* +0x04 */
    int first_id;           /* +0x44 */
    int id_count;           /* +0x48 */
    int gold[5];            /* +0x4c by practice number */
    int practice[5];        /* +0x60 words practised n times */
    int parent;             /* +0x74 group index, -1 = none */
    int child;              /* +0x78 first child */
    int brother;            /* +0x7c next sibling */
};

/* The file header (44 bytes). */
struct LsrHead
{
    char magic[4];          /* +0x00 "LSR" */
    int version;            /* +0x04 9 */
    int head_size;          /* +0x08 44 */
    int id_count;           /* +0x0c */
    int lesson_count;       /* +0x10 */
    int first_lesson;       /* +0x14 group index of the first lesson */
    int id_offset;          /* +0x18 */
    int id_size;            /* +0x1c */
    int group_offset;       /* +0x20 */
    int group_count;        /* +0x24 */
    int group_size;         /* +0x28 */
};

/* size 60 */
class LsrFile
{
public:
    bool isValid();
    IdTimeInfo *getIdInfo(int id);
    int wordId2LessonId(int id);
    int takePotentialPoint(IdTimeInfo *info);
    IdGroupInfo *getLessonInfo(int lesson);
    IdGroupInfo *getRawRootInfo();
    IdGroupInfo *getRawChildInfo(IdGroupInfo *g);
    IdGroupInfo *getRawBrotherInfo(IdGroupInfo *g);
    int getLessonCount();
    int calIdGold(int lesson, IdTimeInfo *info);
    int calIdExp(int lesson, IdTimeInfo *info, bool review);
    void load_group_info();
    bool search(QDateTime now, class LibReviewInfo *r0, class LibReviewInfo *r1,
                class LibReviewInfo *r2, class LibReviewInfo *r3);
    void incPracticeNum(int id, bool review);
    int create_null_lsr_file(const char *lib, const char *path);
    int check_lsr_file_format(const char *lib);
    LsrFile(const char *lib);
    void save();
    ~LsrFile();

private:
    bool modified;          /* +0x00 */
    FILE *fp;               /* +0x04 */
    LsrHead head;           /* +0x08 */
    IdTimeInfo *ids;        /* +0x34 */
    IdGroupInfo *groups;    /* +0x38 */
};

/* The words of one lesson due for review (8 bytes). */
class LessonReviewInfo
{
public:
    void setLessonIndex(int index);
    int getLessonIndex();
    int getIdCount();
    void appendWordId(int id);
    LessonReviewInfo();
    void clear();
    ~LessonReviewInfo();
    LessonReviewInfo &operator=(const LessonReviewInfo &o);
    LessonReviewInfo(const LessonReviewInfo &o);
    int getId(int i);

private:
    int lesson_index;
    QValueList<int> ids;
};

/* The lessons of one library due for review (8 bytes). */
class LibReviewInfo
{
public:
    void setLibId(int id);
    int getLibId();
    int getLessonNum();
    LibReviewInfo();
    void clear();
    ~LibReviewInfo();
    LibReviewInfo &operator=(const LibReviewInfo &o);
    LibReviewInfo(const LibReviewInfo &o);
    void appendLesson(const LessonReviewInfo &lesson);
    int getTotalIdCount();
    LessonReviewInfo &getLessonReviewInfo(int i);
    void removeLessonReviewInfo(int i);

private:
    int lib_id;
    QValueList<LessonReviewInfo> lessons;
};

#endif
