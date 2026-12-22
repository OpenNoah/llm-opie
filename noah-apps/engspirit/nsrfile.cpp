/*
 * nsrfile.cpp: NsrFile and ReviewReport (vendor TU 0x646720..0x6492c0).
 * Function order follows the vendor's addresses. The static NsrFile lives
 * at .bss 0x73ad50 (its name is ours).
 *
 * Vendor quirks kept:
 * - cal_best_score() divides by total before checking it (traps on 0).
 * - reset() overwrites the file's magic with "RSNI" before closing it, so
 *   checkNsrFileFormat() recreates an empty file.
 * - path2id() appends unknown paths without checking the write.
 */
#include <stdio.h>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "nsrfile.h"
#include "wqwindows.h"
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

static NsrFile nsr_file;       /* .bss 0x73ad50..0x73b000 */

bool NsrFile::createNullNsrFile()
{
    fp = fopen(NOAH_PATH_C( "/Settings/pe/engspirit.nsr" ), "w+");
    if (fp == NULL)
        return false;
    memset(&head, 0, sizeof(head));
    strcpy(head.magic, "NSR");
    head.version = 10;
    head.lib_count = 1;
    head.path_offset = sizeof(head);
    fwrite(&head, sizeof(head), 1, fp);
    memcpy(&saved_head, &head, sizeof(head));
    return true;
}

void NsrFile::increaseDayRecord(int a, int b, int c)
{
}

int NsrFile::cal_best_score(int right, int total)
{
#ifndef __mips__
    if (total == 0)
        return 5;
#endif
    int percent = right * 100 / total;
    if (total < 6) {
        if (percent >= 60)
            return 4;
    } else if (total < 11) {
        if (percent >= 80)
            return 3;
        if (percent >= 60)
            return 4;
    } else if (total < 16) {
        if (percent >= 90)
            return 2;
        if (percent >= 80)
            return 3;
        if (percent >= 60)
            return 4;
    } else {
        if (percent >= 90)
            return 1;
        if (percent >= 80)
            return 2;
        if (percent >= 60)
            return 3;
        if (percent >= 40)
            return 4;
    }
    return 5;
}

int NsrFile::checkDayRecord(int a, int b, bool c)
{
    return 1;
}

DataPackInfo *NsrFile::getDictPackInfo()
{
    if (lib_loaded)
        return &pack_info;
    return NULL;
}

NsrFile::NsrFile()
{
    mkdir(NOAH_PATH_C( "/Settings/pe" ), 0777);
    valid = false;
    if (checkNsrFileFormat() == 0)
        return;
    lib_loaded = false;
    active_lib = 0;
    lsr = NULL;
    valid = true;
}

DataPackInfo *NsrFile::getActiveDictPackInfo()
{
    if (lib_loaded)
        return &pack_info;
    return NULL;
}

int NsrFile::isValid()
{
    if (fp != NULL)
        return 1;
    return 0;
}

int NsrFile::getCupNum()
{
    return head.contest_words / 500;
}

int NsrFile::getMedalNum()
{
    return head.school_words / 200;
}

void NsrFile::incContestWordNum()
{
    head.contest_words++;
}

void NsrFile::incSchoolWordNum()
{
    head.school_words++;
}

LsrFile *NsrFile::GetActiveLsrInfo()
{
    if (lib_loaded)
        return lsr;
    return NULL;
}

NsrFile::~NsrFile()
{
    puts("Nsr Destructor.");
    if (fp != NULL) {
        fseek(fp, 0, SEEK_SET);
        fwrite(&head, sizeof(head), 1, fp);
        fclose(fp);
        sync();
    }
    UnLoadLib();
}

int NsrFile::getDefaultLibId()
{
    return head.default_lib;
}

int NsrFile::checkRecord(int a, int b)
{
    return 1;
}

NsrFile *get_nsrhandle()
{
    return &nsr_file;
}

ReviewReport::ReviewReport()
{
}

int ReviewReport::getTotalIdCount()
{
    return getIdCount(0) + getIdCount(1) + getIdCount(2) + getIdCount(3);
}

LibReviewInfo &ReviewReport::getLibReviewInfo(int level, int i)
{
    return libs[level][i];
}

ReviewReport::~ReviewReport()
{
}

bool NsrFile::id2path(int id, char *path)
{
    if (id <= 0 || id >= head.lib_count)
        return false;
    fseek(fp, head.path_offset + (id - 1) * 256, SEEK_SET);
    fread(path, 256, 1, fp);
    return true;
}

bool NsrFile::haveReviewWord()
{
    bool have = false;
    ReviewReport *report = generateReviewReport();
    if (report->getTotalIdCount() > 0)
        have = true;
    delete report;
    return have;
}

bool NsrFile::changeDefaultLib(char *path, bool active)
{
    int id = path2id(path);
    if (id <= 0)
        return 0;
    head.default_lib = id;
    if (active)
        return activeLib(id);
    return 1;
}

int NsrFile::activeLib(const char *path)
{
    int id = path2id(path);
    if (id > 0)
        return activeLib(id);
    return 0;
}

bool NsrFile::activeDefaultLib(bool select)
{
    if (lib_loaded && active_lib == head.default_lib)
        return 1;
    if (head.default_lib <= 0 || activeLib(head.default_lib) == false) {
        if (select)
            return selectDefaultLib(true);
        return 0;
    }
    return 1;
}

void NsrFile::save()
{
    if (fp != NULL) {
        fseek(fp, 0, SEEK_SET);
        fwrite(&head, sizeof(head), 1, fp);
        sync();
    }
    if (lsr != NULL)
        lsr->save();
}

bool NsrFile::selectDefaultLib(bool active)
{
    char path[260];
    NsrSelectLibWnd *w = new NsrSelectLibWnd(path, 0, 0, 0x12);
    if (w->exec())
        return changeDefaultLib(path, active);
    return 0;
}

int NsrFile::path2id(const char *path)
{
    char buf[260];
    fseek(fp, head.path_offset, SEEK_SET);
    int i;
    for (i = 0; i < head.lib_count - 1; i++) {
        fread(buf, 256, 1, fp);
        if (strcmp(path, buf) == 0)
            return i + 1;
    }
    strcpy(buf, path);
    fseek(fp, head.path_offset + i * 256, SEEK_SET);
    fwrite(buf, 256, 1, fp);
    i = head.lib_count++;
    return i;
}

bool NsrFile::activeLib(int id)
{
    if (lib_loaded) {
        if (active_lib == id)
            return 1;
        UnLoadLib();
    }
    char path[256];
    if (id2path(id, path) == false)
        return 0;
    if (DictInit(path, &pack_info) == 0) {
        active_lib = id;
        lib_loaded = true;
        lsr = new LsrFile(path);
        return 1;
    }
    return 0;
}

ReviewReport *NsrFile::generateReviewReport()
{
    ReviewReport *report = new ReviewReport;
    int i;
    LsrFile *lib = NULL;

    if (lsr != NULL)
        lsr->save();
    LibReviewInfo r0, r1, r2, r3;
    for (i = 1; i < head.lib_count; i++) {
        char path[256];
        if (id2path(i, path)) {
            r0.setLibId(i);
            r1.setLibId(i);
            r2.setLibId(i);
            r3.setLibId(i);
            lib = new LsrFile(path);
            if (lib->isValid()) {
                if (lib->search(QDateTime::currentDateTime(), &r0, &r1, &r2, &r3)) {
                    report->appendLib(0, r0);
                    report->appendLib(1, r1);
                    report->appendLib(2, r2);
                    report->appendLib(3, r3);
                }
            }
        } else {
            lib = NULL;
        }
        if (lib != NULL) {
            delete lib;
            lib = NULL;
        }
    }
    return report;
}

int NsrFile::checkNsrFileFormat()
{
    fp = fopen(NOAH_PATH_C( "/Settings/pe/engspirit.nsr" ), "r+");
    if (fp != NULL) {
        fseek(fp, 0, SEEK_END);
        if (ftell(fp) < sizeof(head))
            goto bad;
        fseek(fp, 0, SEEK_SET);
        fread(&head, sizeof(head), 1, fp);
        if (strcmp(head.magic, "NSR") == 0 && head.version == 10) {
            memcpy(&saved_head, &head, sizeof(head));
            return 1;
        }
    }
bad:
    if (fp != NULL)
        fclose(fp);
    fp = NULL;
    return createNullNsrFile();
}

void NsrFile::UnLoadLib()
{
    if (lib_loaded) {
        DictUnload();
        if (lsr != NULL) {
            delete lsr;
            lsr = NULL;
        }
        lib_loaded = false;
        active_lib = 0;
    }
}

void NsrFile::reset()
{
    UnLoadLib();
    for (int i = 1; i < head.lib_count; i++) {
        char path[256];
        if (id2path(i, path)) {
            int len = strlen(path);
            if (len > 4)
                strcpy(path + len - 4, ".lsr");
            unlink(NOAH_PATH_C( path ));
        }
    }
    fseek(fp, 0, SEEK_SET);
    fwrite("RSNI", 4, 1, fp);
    if (fp != NULL)
        fclose(fp);
    fp = NULL;
    valid = false;
    if (checkNsrFileFormat() == 0)
        return;
    valid = true;
}

ReviewReport::ReviewReport(const ReviewReport &o)
{
    libs[0] = o.libs[0];
    libs[1] = o.libs[1];
    libs[2] = o.libs[2];
    libs[3] = o.libs[3];
}

void ReviewReport::removeLibReviewInfo(int level, int index)
{
    QValueListIterator<LibReviewInfo> it;
    it = libs[level].begin();
    for (int i = 0; it != libs[level].end(); i++, ++it) {
        if (i == index) {
            libs[level].remove(it);
            break;
        }
    }
}

int ReviewReport::getIdCount(int level)
{
    int i;
    int total = 0;
    int n = libs[level].count();
    for (i = 0; i < n; i++)
        total += libs[level][i].getTotalIdCount();
    return total;
}

void ReviewReport::appendLib(int level, LibReviewInfo &info)
{
    libs[level].append(info);
}
