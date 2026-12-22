/*
 * lsrfile.cpp: LsrFile (the learning record of a word library),
 * LessonReviewInfo and LibReviewInfo (vendor TU 0x6492c0..0x6510b0).
 * Function order follows the vendor's addresses.
 *
 * The QValueList<LibReviewInfo> template instances just before this TU's
 * first function (0x6492c0..0x64a4e0) belong to nsrfile.cpp (only
 * ReviewReport uses them).
 *
 * Vendor quirks kept:
 * - incPracticeNum() does not check getIdInfo() for NULL (an id outside
 *   1..id_count crashes).
 * - calIdGold()/calIdExp() index gold[] with the practice number, so the
 *   gold of a word practised 1..4 times is gold[1..4], and 5 gives gold[0].
 * - The constructor leaves fp, ids and groups uninitialised when lib is
 *   NULL, and ids/groups when the file check fails; the destructor then
 *   tests and frees garbage.
 * - create_null_lsr_file() stops reading the tree at the first lesson node
 *   or at the first directory GetDirContent() cannot read, and writes the
 *   (shorter) tree anyway; the DirItem's 20 bytes at +0x10 go straight
 *   into gold[].
 * - LibReviewInfo::clear() and LibReviewInfo::operator=() are never called.
 */
#include <stdio.h>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "lsrfile.h"
#include "nsrfile.h"

/* The vendor .bss has 0x10 more after nsrfile's nsr_file (0x73ad50..0x73b000;
 * wordqueue's __ioinit is at 0x73b010): something at 0x73b000, never
 * referenced. Not in nsrfile.o (a global there is laid out before the static
 * nsr_file, an unreferenced static is dropped); it could also be a trailing
 * NsrFile member. Name ours. */
int lsrfile_unused_000;             /* 0x73b000 */

void LsrFile::save()
{
    if (fp != NULL) {
        if (modified) {
            fseek(fp, head.id_offset, SEEK_SET);
            fwrite(ids, head.id_size, 1, fp);
            fseek(fp, head.group_offset, SEEK_SET);
            fwrite(groups, head.group_size, 1, fp);
            modified = false;
        }
        sync();
    }
}

/* Vendor quirk: when the constructor failed (no lib, bad file) fp, ids and
 * groups were never initialised, and the destructor still tests them. */
LsrFile::~LsrFile()
{
    if (fp != NULL) {
        if (modified) {
            fseek(fp, head.id_offset, SEEK_SET);
            fwrite(ids, head.id_size, 1, fp);
            fseek(fp, head.group_offset, SEEK_SET);
            fwrite(groups, head.group_size, 1, fp);
        }
        fclose(fp);
        sync();
    }
    if (ids != NULL)
        free(ids);
    if (groups != NULL)
        free(groups);
}

/* Builds a fresh record for the library: one blank IdTimeInfo per word and
 * the library's directory tree (breadth first). */
int LsrFile::create_null_lsr_file(const char *lib, const char *path)
{
    int i;
    NsrFile *nsr;
    DataPackInfo *pack;
    DirItem *e;
    int prev;
    int p;
    unsigned int n;
    int next;
    IdTimeInfo blank;

    nsr = get_nsrhandle();
    if (!nsr->isValid())
        return 0;
    nsr->activeLib(lib);
    pack = nsr->getDictPackInfo();
    if (pack == NULL)
        return 0;
    fp = fopen(NOAH_PATH_C( path ), "w+");
    if (fp == NULL)
        return 0;

    strcpy(head.magic, "LSR");
    head.version = 9;
    head.head_size = sizeof(LsrHead);
    head.id_count = pack->wordCount;
    head.id_offset = sizeof(LsrHead);
    head.id_size = head.id_count * sizeof(IdTimeInfo);

    memset(&blank, 0, sizeof(blank));
    blank.potential = 1;
    fseek(fp, head.id_offset, SEEK_SET);
    for (i = 0; i < head.id_count; i++)
        fwrite(&blank, sizeof(blank), 1, fp);
    head.group_offset = head.id_offset + head.id_size;
    head.lesson_count = 0;
    head.first_lesson = 0;

    QValueList<IdGroupInfo> list;
    DirContent dc;
    IdGroupInfo g;
    char dir[256];
    char buf[256];
    memset(&g, 0, sizeof(g));
    g.type = 1;
    g.first_id = 1;
    g.name[0] = '/';
    strcpy(g.name + 1, pack->rootName);
    g.parent = -1;
    g.child = -1;
    g.brother = -1;
    list.append(g);

    n = 0;
    next = 1;
    for (;;) {
        if (n >= list.count())
            break;
        g = list[n];
        if (g.type == 0)
            break;
        strcpy(dir, g.name);
        for (p = g.parent; p >= 0; p = list[p].parent) {
            sprintf(buf, "%s%s", list[p].name, dir);
            strcpy(dir, buf);
        }
        if (!GetDirContent(dir, &dc))
            break;
        prev = -1;
        for (i = 0; i < dc.count; i++) {
            e = dc.items[i];
            g.type = e->type;
            strcpy(g.name + 1, e->name);
            memcpy(g.gold, e->flags, sizeof(g.gold));
            g.parent = n;
            g.child = -1;
            g.brother = -1;
            if (e->type == 1) {
                g.first_id = 0xffffff;
                g.id_count = 0;
            } else {
                sprintf(buf, "%s%s", dir, g.name);
                g.first_id = GetFileFirstWordId(buf);
                g.id_count = GetWordCountInFile(buf);
                for (p = g.parent; p >= 0; p = list[p].parent) {
                    if (list[p].first_id > g.first_id)
                        list[p].first_id = g.first_id;
                    list[p].id_count += g.id_count;
                }
                if (head.first_lesson == 0)
                    head.first_lesson = next;
                head.lesson_count++;
            }
            if (g.parent >= 0) {
                if (prev < 0)
                    list[g.parent].child = next;
                else
                    list[prev].brother = next;
                prev = next;
            }
            list.append(g);
            next++;
        }
        FreeDirContent(&dc);
        n++;
    }

    head.group_count = next;
    head.group_size = next * sizeof(IdGroupInfo);
    fseek(fp, head.group_offset, SEEK_SET);
    QValueListIterator<IdGroupInfo> it;
    for (it = list.begin(); it != list.end(); ++it) {
        g = *it;
        fwrite(&g, sizeof(g), 1, fp);
    }
    fseek(fp, 0, SEEK_SET);
    fwrite(&head, sizeof(LsrHead), 1, fp);
    return 1;
}

bool LsrFile::isValid()
{
    if (fp != NULL)
        return true;
    return false;
}

IdTimeInfo *LsrFile::getIdInfo(int id)
{
    if (id < 1 || id > head.id_count)
        return NULL;
    return &ids[id - 1];
}

/* Walks the tree from the root to the lesson that holds the word id;
 * returns the lesson number or -1. */
int LsrFile::wordId2LessonId(int id)
{
    int i = head.first_lesson;
    IdGroupInfo *g;

    i = 0;
    while (i >= 0) {
        g = &groups[i];
        if (id >= g->first_id && id < g->first_id + g->id_count) {
            if (g->type == 0)
                return i - head.first_lesson;
            i = g->child;
        } else {
            i = g->brother;
        }
    }
    return -1;
}

int LsrFile::takePotentialPoint(IdTimeInfo *info)
{
    if (info != NULL && info->potential > 0) {
        modified = true;
        return info->potential--;
    }
    return 0;
}

IdGroupInfo *LsrFile::getLessonInfo(int lesson)
{
    if (lesson < 0 || lesson >= head.lesson_count)
        return NULL;
    return groups + head.first_lesson + lesson;
}

IdGroupInfo *LsrFile::getRawRootInfo()
{
    return groups;
}

IdGroupInfo *LsrFile::getRawChildInfo(IdGroupInfo *g)
{
    if (g == NULL || g->child < 0)
        return NULL;
    return &groups[g->child];
}

IdGroupInfo *LsrFile::getRawBrotherInfo(IdGroupInfo *g)
{
    if (g == NULL || g->brother < 0)
        return NULL;
    return &groups[g->brother];
}

int LsrFile::getLessonCount()
{
    return head.lesson_count;
}

int LsrFile::calIdGold(int lesson, IdTimeInfo *info)
{
    IdGroupInfo *g = getLessonInfo(lesson);

    if (g == NULL)
        return 0;
    if (info->practice_num < 5)
        return g->gold[info->practice_num];
    return g->gold[0];
}

/* Vendor quirk: the experience is the lesson's gold value; a word already
 * practised gives none outside review mode. */
int LsrFile::calIdExp(int lesson, IdTimeInfo *info, bool review)
{
    IdGroupInfo *g = getLessonInfo(lesson);

    if (g == NULL)
        return 0;
    if (info->practice_num != 0 && review == false)
        return 0;
    if (info->practice_num < 5)
        return g->gold[info->practice_num];
    return g->gold[0];
}

void LessonReviewInfo::setLessonIndex(int index)
{
    lesson_index = index;
}

int LessonReviewInfo::getLessonIndex()
{
    return lesson_index;
}

void LibReviewInfo::setLibId(int id)
{
    lib_id = id;
}

int LibReviewInfo::getLibId()
{
    return lib_id;
}

int LessonReviewInfo::getIdCount()
{
    return ids.count();
}

int LibReviewInfo::getLessonNum()
{
    return lessons.count();
}

LessonReviewInfo::LessonReviewInfo()
{
    lesson_index = 0;
}

LibReviewInfo::LibReviewInfo()
{
    lib_id = 0;
}

int LessonReviewInfo::getId(int i)
{
    return ids[i];
}

LessonReviewInfo &LibReviewInfo::getLessonReviewInfo(int i)
{
    return lessons[i];
}

void LsrFile::incPracticeNum(int id, bool review)
{
    IdTimeInfo *info = getIdInfo(id);

#ifndef __mips__
    if (info == NULL)
        return;
#endif
    if (info->practice_num == 0) {
        info->year = QDate::currentDate().year();
        info->month = QDate::currentDate().month();
        info->day = QDate::currentDate().day();
        info->secs = QTime::currentTime().hour() * 3600 + QTime::currentTime().minute() * 60
                     + QTime::currentTime().second();
    }
    if (info->practice_num < 5) {
        int lesson = wordId2LessonId(id);
        if (lesson >= 0) {
            IdGroupInfo *g = getLessonInfo(lesson);
            g->practice[info->practice_num]++;
            while (g->parent >= 0) {
                g = &groups[g->parent];
                g->practice[info->practice_num]++;
            }
        }
        info->practice_num++;
        modified = true;
    }
    if (review && info->review_level < 4) {
        info->review_level++;
        modified = true;
    }
}

void LibReviewInfo::removeLessonReviewInfo(int i)
{
    QValueList<LessonReviewInfo>::Iterator it = lessons.begin();

    for (int n = 0; it != lessons.end(); n++, ++it) {
        if (n == i) {
            lessons.remove(it);
            return;
        }
    }
}

LsrFile::LsrFile(const char *lib)
{
#ifndef __mips__
    fp = NULL;
    ids = NULL;
    groups = NULL;
    modified = false;
#endif
    if (lib != NULL) {
        if (!check_lsr_file_format(lib))
            return;
        modified = false;
        int size = head.id_count * sizeof(IdTimeInfo);
        ids = (IdTimeInfo *)malloc(size);
        fseek(fp, head.id_offset, SEEK_SET);
        fread(ids, size, 1, fp);
        load_group_info();
    }
}

LessonReviewInfo::LessonReviewInfo(const LessonReviewInfo &o)
{
    lesson_index = o.lesson_index;
    ids = o.ids;
}

LessonReviewInfo &LessonReviewInfo::operator=(const LessonReviewInfo &o)
{
    lesson_index = o.lesson_index;
    ids = o.ids;
    return *this;
}

LessonReviewInfo::~LessonReviewInfo()
{
}

/* Sorts the words due for review into r0..r3 by review level: level 0
 * after 20 minutes, 1 after a day, 2 after a week, 3 after 30 days (from
 * the first practice). */
bool LsrFile::search(QDateTime now, LibReviewInfo *r0, LibReviewInfo *r1, LibReviewInfo *r2,
                     LibReviewInfo *r3)
{
    int interval[4] = { 1200, 86400, 604800, 2592000 };
    LibReviewInfo *libs[4] = { r0, r1, r2, r3 };
    LessonReviewInfo lessons[4];
    int i;
    int k;
    int j;
    int count;
    int first;
    IdTimeInfo *t;
    IdGroupInfo *g;
    int found;

    found = 0;
    for (i = 0; i < head.lesson_count; i++) {
        for (j = 0; j < 4; j++) {
            lessons[j].setLessonIndex(i);
            lessons[j].clear();
        }
        g = getLessonInfo(i);
        count = g->id_count;
        first = g->first_id;
        for (k = 0; k < count; k++) {
            t = getIdInfo(first + k);
            if (t != NULL && t->practice_num > 0) {
                if (t->review_level < 1
                    && now >= QDateTime(QDate(t->year, t->month, t->day)).addSecs(t->secs + interval[0]))
                    lessons[0].appendWordId(first + k);
                else if (t->review_level < 2
                         && now >= QDateTime(QDate(t->year, t->month, t->day)).addSecs(t->secs + interval[1]))
                    lessons[1].appendWordId(first + k);
                else if (t->review_level < 3
                         && now >= QDateTime(QDate(t->year, t->month, t->day)).addSecs(t->secs + interval[2]))
                    lessons[2].appendWordId(first + k);
                else if (t->review_level < 4
                         && now >= QDateTime(QDate(t->year, t->month, t->day)).addSecs(t->secs + interval[3]))
                    lessons[3].appendWordId(first + k);
            }
        }
        for (j = 0; j < 4; j++) {
            if (lessons[j].getIdCount()) {
                found++;
                libs[j]->appendLesson(lessons[j]);
            }
        }
    }
    if (found)
        return true;
    return false;
}

LibReviewInfo::LibReviewInfo(const LibReviewInfo &o)
{
    lib_id = o.lib_id;
    lessons = o.lessons;
}

/* Never called (the vendor binary does not export it). */
LibReviewInfo &LibReviewInfo::operator=(const LibReviewInfo &o)
{
    lib_id = o.lib_id;
    lessons = o.lessons;
    return *this;
}

void LsrFile::load_group_info()
{
    int size = head.group_count * sizeof(IdGroupInfo);

    groups = (IdGroupInfo *)malloc(size);
    fseek(fp, head.group_offset, SEEK_SET);
    fread(groups, size, 1, fp);
}

LibReviewInfo::~LibReviewInfo()
{
}

/* Never called (the vendor binary does not export it). */
void LibReviewInfo::clear()
{
    lessons.clear();
}

/* Opens <lib minus extension>.lsr and checks its header; on any problem
 * rebuilds it. */
int LsrFile::check_lsr_file_format(const char *lib)
{
    char path[260];
    char *p;

    strcpy(path, lib);
    p = rindex(path, '.');
    if (p != NULL)
        strcpy(p, ".lsr");
    else
        strcat(path, ".lsr");
    fp = fopen(NOAH_PATH_C( path ), "r+");
    if (fp == NULL)
        goto bad;
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) < sizeof(LsrHead))
        goto bad;
    fseek(fp, 0, SEEK_SET);
    if (fread(&head, sizeof(LsrHead), 1, fp) != 1)
        goto bad;
    if (strcmp(head.magic, "LSR") != 0)
        goto bad;
    if (head.version != 9)
        goto bad;
    return 1;

bad:
    if (fp != NULL)
        fclose(fp);
    fp = NULL;
    return create_null_lsr_file(lib, path);
}

int LibReviewInfo::getTotalIdCount()
{
    int i;
    int total = 0;
    int n = lessons.count();

    for (i = 0; i < n; i++)
        total += lessons[i].getIdCount();
    return total;
}

void LessonReviewInfo::clear()
{
    ids.clear();
}

void LibReviewInfo::appendLesson(const LessonReviewInfo &lesson)
{
    lessons.append(lesson);
}

void LessonReviewInfo::appendWordId(int id)
{
    ids.append(id);
}
