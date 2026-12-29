/*
 * srch.c: SRCH_*, the search for dictionary files: runs find and keeps the
 * list of what it found in a file. The names of the exports are the vendor's,
 * all others ours.
 *
 * The file (little-endian):
 *   0x00       "dict"
 *   0x04       the number of records (32 bits)
 *   0x08       struct SrchRecord for each file
 * Every change writes a new file next to it and renames that.
 */
#include "engine.h"

#include <ctype.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#define SRCH_PATH_LEN   256

struct SrchRecord {
    char path[SRCH_PATH_LEN];
    char date[33];              /* ctime() of the file's change or empty */
} __attribute__((packed));

/* The list in memory. */
struct SrchNode {
    int index;
    char *path;
    struct SrchNode *next;
} __attribute__((packed));

/* 1 until SRCH_SetSearchFlag is called: no search. */
static unsigned char s_srchStop = 1;

static unsigned char s_srchInit;
static char s_srchFile[SRCH_PATH_LEN];
static char s_srchTmpFile[SRCH_PATH_LEN];
static struct SrchNode *s_srchHead;
static struct SrchNode *s_srchCur;
static struct SrchNode *s_srchNode;
static struct SrchNode *s_srchTail;
static struct SrchNode *s_srchSaved;
static unsigned char s_srchDates;       /* write the files' dates */
static char s_srchList[SRCH_PATH_LEN];  /* find's output */

static void SrchSync(void);
static void SrchFreeList(void);
static void SrchAddNode(const char *path);
static void SrchLoadList(void);
static int SrchFindNode(const char *path);
static const char *SrchGetDate(const char *path);

/* path is the file; its directory is created. 0: success. Vendor quirk: path
   goes to a shell as it is. */
int SRCH_EngineInit(const char *path)
{
    char cmd[256];
    int len;
    int i;

    memset(cmd, 0, sizeof(cmd));
    printf("========SRCH_EngineInit==07.1016 09:05===%s======\n", path);
    if (s_srchInit) {
        printf("======== SearchEngine is Init !======\n");
        return 0;
    }
    if (path == 0) {
        printf("======== pcFileName is NULL !======\n");
        return 1;
    }
    memset(s_srchFile, 0, sizeof(s_srchFile));
    strcpy(s_srchFile, path);
    len = strlen(path);
    i = len;
    while (path[i] != '/') {
        if (i <= 1)
            return 1;
        i--;
    }
    memset(s_srchTmpFile, 0, sizeof(s_srchTmpFile));
    memcpy(s_srchTmpFile, path, i);
    memset(cmd, 0, sizeof(cmd));
    strcpy(cmd, " cd  /  ");
    system(cmd);
    memset(cmd, 0, sizeof(cmd));
    strcpy(cmd, " mkdir -p ");
    strcat(cmd, s_srchTmpFile);
    system(cmd);
    strcat(s_srchTmpFile, "/SRCH_AimFile$.bin");
    memset(s_srchList, 0, sizeof(s_srchList));
    memcpy(s_srchList, path, i);
    strcat(s_srchList, "/SRCH_temptemp$.list");
    s_srchInit = 1;
    printf("========SRCH_EngineInit=====%s======\n", s_srchFile);
    printf("========SRCH_EngineInit=====%s======\n", s_srchTmpFile);
    return 0;
}

/* Looks for *.ext below dir and adds the files to those in the file. Returns
   how many there are now. dates: also store the files' dates. Vendor quirks:
   without SRCH_SetSearchFlag the message is that dir is missing; the command is
   not checked against the buffer's size. */
int SRCH_DoSearchByDirName(const char *dir, const char *ext, unsigned char dates)
{
    unsigned int count;
    char cmd[256];
    char line[256];
    char pattern[256];
    struct SrchRecord record;
    unsigned int i;
    int n;
    char c;
    FILE *f;

    printf("==========SRCH_DoSearchByDirName=====%s======\n", dir);
    count = 0;
    if (!s_srchInit) {
        printf("======= SearchEngine Not Init !=====\n");
        return 0;
    }
    if (dir == 0) {
        printf("======== pcDirName is NULL !======\n");
        return 0;
    }
    if (ext == 0) {
        printf("======== pExt is NULL !======\n");
        return 0;
    }
    s_srchDates = dates;
    SrchFreeList();
    SrchLoadList();
    if (s_srchStop) {
        printf("======== pcDirName is NULL !======\n");
    } else {
#ifndef __mips__
        if (strlen(ext) * 4 >= sizeof(pattern)
            || strlen(dir) + strlen(ext) * 4 + strlen(s_srchList) + 20 > sizeof(cmd))
            return 0;
#endif
        /* Letters become [aA]. */
        memset(pattern, 0, sizeof(pattern));
        n = 0;
        for (i = 0; i < strlen(ext); i++) {
            c = ext[i];
            if (c >= 'A' && c <= 'Z') {
                pattern[n++] = '[';
                pattern[n++] = ext[i];
                pattern[n++] = tolower(c);
                pattern[n++] = ']';
            } else if (c >= 'a' && c <= 'z') {
                pattern[n++] = '[';
                pattern[n++] = ext[i];
                pattern[n++] = toupper(c);
                pattern[n++] = ']';
            } else {
                pattern[n++] = c;
            }
        }
#ifdef NOAH_HOST_PORT
        strcpy(line, "*.");
        strcat(line, pattern);
        noahCFind(dir, line, s_srchList);
#else
        memset(cmd, 0, sizeof(cmd));
        strcpy(cmd, "find ");
        strcat(cmd, dir);
        strcat(cmd, " -name ");
        strcat(cmd, "*.");
        strcat(cmd, pattern);
        strcat(cmd, " > ");
        strcat(cmd, s_srchList);
        printf("========acCmd======%s==========\n", cmd);
        system(cmd);
#endif
        f = fopen(s_srchList, "rb");
        if (f == 0) {
            printf("=========cannot open %s==========\n", s_srchList);
        } else {
            memset(line, 0, sizeof(line));
            while (fgets(line, sizeof(line), f) != 0) {
                n = strlen(line);
                if (line[n - 1] == '\n')
                    line[n - 1] = 0;
                if (SrchFindNode(line) == 0)
                    SrchAddNode(line);
                memset(line, 0, sizeof(line));
            }
            fclose(f);
            remove(s_srchList);
            SrchSync();
        }
    }
    printf("====\xc0\xfb\xd3\xc3linux find \xd6\xb8\xc1\xee\xcb\xd1\xcb\xf7 ======\n");
    f = fopen(s_srchFile, "wb");
    if (f == 0) {
        printf("===========open file fail!=============\n");
        return 0;
    }
    rewind(f);
    fwrite("dict", 4, 1, f);
    fwrite(&count, 4, 1, f);
    if (s_srchHead != 0) {
        s_srchCur = s_srchHead;
        while (s_srchCur != 0) {
            memset(&record, 0, sizeof(record));
            strcpy(record.path, s_srchCur->path);
            strcpy(record.date, SrchGetDate(s_srchCur->path));
            fwrite(&record, sizeof(record), 1, f);
            count = s_srchCur->index + 1;
            s_srchCur = s_srchCur->next;
        }
    }
    SrchFreeList();
    fseek(f, 4, SEEK_SET);
    fwrite(&count, 4, 1, f);
    fclose(f);
    if (count == 0) {
        remove(s_srchFile);
        return 0;
    }
    SrchSync();
    return count;
}

/* 1 if the file is there and can be written. */
int SRCH_CheckIniFileIsExist(void)
{
    if (!s_srchInit) {
        printf("======= SearchEngine Not Init !=====\n");
        return 0;
    }
    if (access(s_srchFile, W_OK) == 0) {
        printf("=======%s exist!=====\n", s_srchFile);
        return 1;
    }
    printf("=======%s not exist!=====\n", s_srchFile);
    return 0;
}

/* Stops a search (of another thread). */
void SRCH_GiveUpSearch(void)
{
    if (!s_srchInit) {
        printf("======= SearchEngine Not Init !=====\n");
        return;
    }
    s_srchStop = 1;
#ifndef NOAH_HOST_PORT          /* host builds start no find; this would end the user's */
    system(" killall -9 find ");
#endif
    printf("=========SRCH_GiveUpSearch====%d==========\n", s_srchStop);
}

static int SrchCreateFile(const char *path);

/* Adds one file; 1: success. Vendor bug: the date is copied over the path, not
   behind it: with dates the record has the date as its path, without them the
   path's first character is lost (0). */
int SRCH_AddFilePathToIniFile(const char *path)
{
    unsigned int count = 0;
    unsigned int newCount = 0;
    char magic[5] = {0};
    struct SrchRecord record;
    unsigned int i;
    int size;
    int newSize;
    FILE *f;
    FILE *g;

    if (!s_srchInit) {
        printf("======= SearchEngine Not Init !=====\n");
        return 0;
    }
    if (path == 0) {
        printf("===========add file path is NULL !=============\n");
        return 0;
    }
    if (*path == 0) {
        printf("===========add file path is empty!=============\n");
        return 0;
    }
    f = fopen(s_srchFile, "rb");
    if (f == 0)
        return SrchCreateFile(path);
    SrchFreeList();
    SrchLoadList();
    if (SrchFindNode(path) != 0) {
        fclose(f);
        return 0;
    }
    g = fopen(s_srchTmpFile, "wb");
    if (g == 0) {
        printf("===========open file fail!=============\n");
        fclose(f);
        return 0;
    }
    rewind(f);
    fread(magic, 4, 1, f);
    if (strcmp(magic, "dict") != 0) {
        fclose(f);
        fclose(g);
        return 0;
    }
    fseek(f, 4, SEEK_SET);
    fread(&count, 4, 1, f);
    if (count == 0) {
        fclose(f);
        fclose(g);
        return SrchCreateFile(path);
    }
    rewind(g);
    fwrite("dict", 4, 1, g);
    newCount = count + 1;
    fwrite(&newCount, 4, 1, g);
    for (i = 0; i < count; i++) {
        memset(&record, 0, sizeof(record));
        fread(&record, sizeof(record), 1, f);
        fwrite(&record, sizeof(record), 1, g);
    }
    memset(&record, 0, sizeof(record));
    strcpy(record.path, path);
    strcpy(record.path, SrchGetDate(path));
    fwrite(&record, sizeof(record), 1, g);
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(g, 0, SEEK_END);
    newSize = ftell(g);
    fclose(f);
    fclose(g);
    if (size == newSize - (int)sizeof(record)) {
        remove(s_srchFile);
        rename(s_srchTmpFile, s_srchFile);
        printf("========add path succeed !===========\n");
        SrchSync();
        return 1;
    }
    remove(s_srchTmpFile);
    printf("========add path  fail !===========\n");
    SrchSync();
    return 0;
}

/* Makes the file with one record. Vendor bug: always crashes: the date is
   copied to the address record.date[0] (0) instead of record.date. The record
   was never written either. */
static int SrchCreateFile(const char *path)
{
    unsigned int count = 0;
    struct SrchRecord record;
    FILE *f;

    if (!s_srchInit) {
        printf("======= SearchEngine Not Init !=====\n");
        return 0;
    }
    if (path == 0) {
        printf("===========add file path is NULL !=============\n");
        return 0;
    }
    if (*path == 0) {
        printf("===========add file path is empty!=============\n");
        return 0;
    }
    f = fopen(s_srchFile, "wb");
    if (f == 0) {
        printf("===========open file fail!=============\n");
        return 0;
    }
    rewind(f);
    fwrite("dict", 4, 1, f);
    count = 1;
    fwrite(&count, 4, 1, f);
    memset(&record, 0, sizeof(record));
    strcpy(record.path, path);
#ifdef __mips__
    strcpy((char *)0 + record.date[0], SrchGetDate(path));
#else
    strcpy(record.date, SrchGetDate(path));
    fwrite(&record, sizeof(record), 1, f);
#endif
    fclose(f);
    SrchSync();
    return 1;
}

/* The vendor returns the address of its local buffer; the callers copy it at
   once, which works with the vendor's compiler. Newer ones return 0 instead. */
#if __GNUC__ >= 5 || defined(__clang__)
#define DATE_STORAGE static
#else
#define DATE_STORAGE
#endif

/* When the file was changed, as text; empty if s_srchDates is not set. */
static const char *SrchGetDate(const char *path)
{
    time_t t;
    DATE_STORAGE char date[33] = {0};
    struct stat st;

    if (!s_srchDates)
        return "";
    if (path == 0) {
        printf("======== pcFileName is NULL !======\n");
        return "";
    }
    if (stat(path, &st) == -1)
        return "";
    t = st.st_mtime;
    strcpy(date, ctime(&t));
    return date;
}

/* 1 if path is in the list. */
static int SrchFindNode(const char *path)
{
    if (path == 0)
        return 0;
    s_srchSaved = s_srchCur;
    if (s_srchHead != 0) {
        s_srchCur = s_srchHead;
        while (s_srchCur != 0) {
            if (strcmp(s_srchCur->path, path) == 0) {
                s_srchCur = s_srchHead;
                return 1;
            }
            s_srchCur = s_srchCur->next;
        }
    }
    s_srchCur = s_srchSaved;
    return 0;
}

/* The file's records into the list. */
static void SrchLoadList(void)
{
    unsigned int count = 0;
    char magic[5] = {0};
    struct SrchRecord record;
    unsigned int i;
    FILE *f;

    f = fopen(s_srchFile, "rb");
    if (f == 0) {
        printf("===========open file fail!=============\n");
        return;
    }
    rewind(f);
    fread(magic, 4, 1, f);
    if (strcmp(magic, "dict") != 0) {
        fclose(f);
        return;
    }
    fseek(f, 4, SEEK_SET);
    fread(&count, 4, 1, f);
    for (i = 0; i < count; i++) {
        memset(&record, 0, sizeof(record));
        fread(&record, sizeof(record), 1, f);
        SrchAddNode(record.path);
    }
    fclose(f);
}

static void SrchAddNode(const char *path)
{
    if (path == 0) {
        printf("======== pcDirName is NULL !======\n");
        return;
    }
    s_srchNode = malloc(sizeof(*s_srchNode));
    if (s_srchNode == 0) {
        printf("========\xc9\xea\xc7\xeb\xc4\xda\xb4\xe6\xca\xa7\xb0\xdc!=====\n");
        return;
    }
    if (s_srchTail == 0)
        s_srchTail = s_srchNode;
    s_srchCur = s_srchTail;
    if (s_srchHead == 0) {
        s_srchHead = s_srchNode;
        s_srchCur = s_srchNode;
        s_srchNode->index = 0;
    } else {
        if (s_srchCur == 0)
            return;
        s_srchCur->next = s_srchNode;
        s_srchNode->index = s_srchCur->index + 1;
        s_srchCur = s_srchCur->next;
    }
    s_srchCur->next = 0;
    s_srchCur->path = malloc(SRCH_PATH_LEN);
    memset(s_srchCur->path, 0, SRCH_PATH_LEN);
    strcpy(s_srchCur->path, path);
    s_srchTail = s_srchCur;
}

void SRCH_EngineUnInit(void)
{
    SrchFreeList();
    s_srchInit = 0;
    printf("SRCH_EngineUnInit ok\n");
}

/* Vendor quirk: s_srchTail keeps its value; it is not used while the list is
   empty. */
static void SrchFreeList(void)
{
    if (s_srchHead == 0)
        return;
    s_srchCur = s_srchHead;
    while (s_srchCur != 0) {
        s_srchNode = s_srchCur->next;
        if (s_srchCur->path != 0)
            free(s_srchCur->path);
        s_srchCur->path = 0;
        free(s_srchCur);
        s_srchCur = s_srchNode;
    }
    s_srchHead = 0;
}

/* Deletes the index-th file itself and its record; 1: success. Vendor bugs: the
   other records are written without their dates' bytes, so that the new file has
   the wrong size and is dropped unless there was only one record: the file is
   gone, its record is not; the files stay open if index is too big. */
int SRCH_DeleteFilePathFromIniFile(unsigned short index)
{
    unsigned int count = 0;
    unsigned int newCount = 0;
    char magic[5] = {0};
    char path[SRCH_PATH_LEN];
    struct SrchRecord record;
    unsigned int i;
    unsigned int size;
    int newSize;
    FILE *f;
    FILE *g;

    printf("========SRCH_DeleteFilePathFromIniFile=======\n");
    if (!s_srchInit) {
        printf("======= SearchEngine Not Init !=====\n");
        return 0;
    }
    f = fopen(s_srchFile, "rb");
    if (f == 0) {
        printf("===========open file fail!=============\n");
        return 0;
    }
    g = fopen(s_srchTmpFile, "wb");
    if (g == 0) {
        printf("===========open file fail!=============\n");
        fclose(f);
        return 0;
    }
    rewind(f);
    fread(magic, 4, 1, f);
    if (strcmp(magic, "dict") != 0) {
        fclose(f);
        return 0;
    }
    fseek(f, 4, SEEK_SET);
    fread(&count, 4, 1, f);
    if (count == 0 || index > count - 1)
        return 0;
    rewind(g);
    fwrite("dict", 4, 1, g);
    newCount = count - 1;
    fwrite(&newCount, 4, 1, g);
    for (i = 0; i < count; i++) {
        memset(&record, 0, sizeof(record));
        fread(&record, sizeof(record), 1, f);
        memset(path, 0, sizeof(path));
        strcpy(path, record.path);
        if (i == index)
            remove(path);
        else
            fwrite(path, sizeof(path), 1, g);
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(g, 0, SEEK_END);
    newSize = ftell(g);
    fclose(f);
    fclose(g);
    if (newSize == size - (int)sizeof(record)) {
        remove(s_srchFile);
        rename(s_srchTmpFile, s_srchFile);
        printf("========delete path succeed===========\n");
        SrchSync();
        return 1;
    }
    remove(s_srchTmpFile);
    printf("========delete path  fail===========\n");
    SrchSync();
    return 0;
}

/* Is meant to drop the records of files that are not there. Vendor bug: the
   number is written at the end of the new file instead of at 4 (the seek is in
   the other one), so that the size is wrong and nothing is changed. */
void SRCH_TrimFilePath(void)
{
    unsigned int count = 0;
    unsigned int newCount = 0;
    char magic[5] = {0};
    struct SrchRecord record;
    unsigned int i;
    int size;
    int newSize;
    FILE *f;
    FILE *g;

    if (!s_srchInit) {
        printf("======= SearchEngine Not Init !=====\n");
        return;
    }
    f = fopen(s_srchFile, "rb");
    if (f == 0)
        return;
    g = fopen(s_srchTmpFile, "wb");
    if (g == 0) {
        printf("===========open file fail!=============\n");
        fclose(f);
        return;
    }
    rewind(f);
    fread(magic, 4, 1, f);
    if (strcmp(magic, "dict") != 0) {
        fclose(f);
        fclose(g);
        remove(s_srchTmpFile);
        return;
    }
    fseek(f, 4, SEEK_SET);
    fread(&count, 4, 1, f);
    if (count == 0) {
        fclose(f);
        fclose(g);
        remove(s_srchTmpFile);
        return;
    }
    rewind(g);
    fwrite("dict", 4, 1, g);
    fwrite(&count, 4, 1, g);
    newCount = 0;
    for (i = 0; i < count; i++) {
        memset(&record, 0, sizeof(record));
        fread(&record, sizeof(record), 1, f);
        if (access(record.path, W_OK) == 0) {
            fwrite(&record, sizeof(record), 1, g);
            newCount++;
        }
    }
    fseek(f, 4, SEEK_SET);
    fwrite(&newCount, 4, 1, g);
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(g, 0, SEEK_END);
    newSize = ftell(g);
    fclose(f);
    fclose(g);
    if ((unsigned int)(size - newSize) == (count - newCount) * (unsigned int)sizeof(record)) {
        remove(s_srchFile);
        rename(s_srchTmpFile, s_srchFile);
        printf("========trim file path succeed !===========\n");
        SrchSync();
        return;
    }
    remove(s_srchTmpFile);
    printf("========trim file path fail !===========\n");
    SrchSync();
}

/* Writes everything to the flash. */
static void SrchSync(void)
{
    sync();
    system(" cat /proc/jz/ssfdc ");
}

/* num records from index on into list, which has room for *size of them; *size
   becomes their number, which is also returned. */
unsigned short SRCH_GetFileList(unsigned short index, unsigned short num, struct SrchRecord *list, unsigned int *size)
{
    unsigned int count = 0;
    char magic[5] = {0};
    unsigned int n = num;
    unsigned int i;
    unsigned int max;
    FILE *f;

    if (!s_srchInit) {
        printf("======= SearchEngine Not Init !=====\n");
        return 0;
    }
    if (list == 0) {
        printf("======== pcDirName is NULL !======\n");
        return 0;
    }
    if (*size < num) {
        printf("======== \xc9\xea\xc7\xeb\xb5\xc4\xbb\xba\xb3\xe5\xc7\xf8\xcc\xab\xd0\xa1!======\n");
        return 0;
    }
    f = fopen(s_srchFile, "rb");
    if (f == 0) {
        printf("===========open file fail!=============\n");
        return 0;
    }
    rewind(f);
    fread(magic, 4, 1, f);
    if (strcmp(magic, "dict") != 0) {
        fclose(f);
        return 0;
    }
    fseek(f, 4, SEEK_SET);
    fread(&count, 4, 1, f);
    if (count == 0 || index > count - 1) {
        fclose(f);
        return 0;
    }
    max = *size;
    if (max < num) {
        printf("=====\xbf\xaa\xb1\xd9\xb5\xc4\xbb\xba\xb3\xe5\xc7\xf8\xcc\xab\xd0\xa1!=====\n");
        fclose(f);
        return 0;
    }
    if (index + (int)n > count)
        n = count - index;
    fseek(f, index * sizeof(*list), SEEK_CUR);
    memset(list, 0, max * sizeof(*list));
    for (i = 0; i < n; i++)
        fread(&list[i], sizeof(*list), 1, f);
    fclose(f);
    *size = n;
    return n;
}

/* The number of records. */
unsigned short SRCH_GetFileCount(void)
{
    unsigned int count;
    FILE *f;

    printf("==========GetFileCount===========\n");
    count = 0;
    if (!s_srchInit) {
        printf("======= SearchEngine Not Init !=====\n");
        return 0;
    }
    f = fopen(s_srchFile, "rb");
    if (f == 0) {
        printf("===========open file fail!=============\n");
        return 0;
    }
    rewind(f);
    fseek(f, 4, SEEK_CUR);
    fread(&count, 4, 1, f);
    fclose(f);
    return count;
}

/* Allows searches (again). */
void SRCH_SetSearchFlag(void)
{
    if (!s_srchInit) {
        printf("======= SearchEngine Not Init !=====\n");
        return;
    }
    s_srchStop = 0;
}
