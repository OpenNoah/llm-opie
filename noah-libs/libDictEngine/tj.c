/*
 * tj.c: TJ_*, the picture dictionary (graphicdic: 图解词典.tjd). Classes hold
 * groups, groups are pictures. File: the version at 0x0a, at 0x10 five
 * offsets (struct TJHeader). At classes: the number of classes (one byte) and
 * a 0x13-byte record for each; from there on to pics: the groups of each class
 * (a count byte, then 0x15-byte records). Names of variables, parameters and
 * fields are ours.
 */
#include "engine.h"

/* The two records. Vendor quirk: their 32-bit fields are read through int
   pointers although they are not aligned (the MIPS kernel's unaligned access
   emulation makes this work). */
#define TJ_CLASS_SIZE 0x13      /* name[15], +0x0f offset of its groups in TJState.groups */
#define TJ_GROUP_SIZE 0x15      /* name[17], +0x11 pic for TJ_GetLinkedPicData */

/* The file's first 0x24 bytes; only these fields are read. */
struct TJHeader {
    unsigned char unused[10];
    unsigned short version;     /* +0x0a */
    unsigned char unused2[4];
    unsigned int picEnd;        /* +0x10 */
    unsigned int classes;       /* +0x14 */
    unsigned int groups;        /* +0x18 */
    unsigned int pics;          /* +0x1c */
    unsigned int sounds;        /* +0x20 */
} __attribute__((packed));

struct TJState {
    FILE *fp;
    char *classes;
    char *groups;
    int classNum;
} __attribute__((packed));

static int s_tjInited;
static struct TJHeader *s_tjHeader;
static struct TJState *s_tj;

unsigned char TJ_GetMainClassNum(void);
unsigned char TJ_GetPicGroupNumFrmClassID(unsigned char classId);
int TJ_GetLinkedPicData(unsigned int pic, char *buf, int *len);

unsigned short TJ_GetDataVersion(void);
int TJ_GetSoundData(int off, int len, char *buf);
int TJ_EngineUninit(void);
int TJ_EngineInit(const char *file);
int TJ_GetPicData(unsigned char classId, unsigned char id, char *buf, int *len);
unsigned char TJ_GetNPicGroupNames(unsigned char classId, unsigned char id, char n, char *buf);
unsigned char TJ_GetNMainName(unsigned char id, char n, char *buf);

/* classId, id: from 1 on. n > 0: from id forwards, n < 0: the -n ones up to
   id. Each name takes 15 bytes in buf. Returns the number of names. */
unsigned char TJ_GetNMainName(unsigned char id, char n, char *buf)
{
    unsigned char num;
    unsigned char i;
    unsigned char first;
    char *q;
    char *p;

    if (!s_tjInited)
        return 0;
    num = TJ_GetMainClassNum();
    if (id == 0 || id > num || buf == 0 || n == 0)
        return 0;
    if (n > 0) {
        if (id + n - 1 > num)
            num = num - id + 1;
        else
            num = n;
        first = id;
    } else {
        if (id + n < 0) {
            num = id;
            first = 1;
        } else {
            num = -n;
            first = id + n + 1;
        }
    }
    if (num == 0)
        return 0;
    q = buf;
    p = s_tj->classes + (first - 1) * TJ_CLASS_SIZE;
    for (i = 0; i < num; i++) {
        strncpy(q, p, 15);
        p += TJ_CLASS_SIZE;
        q += 15;
    }
    return num;
}

unsigned char TJ_GetMainClassNum(void)
{
    if (!s_tjInited)
        return 0;
    return s_tj->classNum;
}

unsigned char TJ_GetPicGroupNumFrmClassID(unsigned char classId)
{
    unsigned char num;

    if (!s_tjInited)
        return 0;
    num = TJ_GetMainClassNum();
    if (classId == 0 || classId > num)
        return 0;
    return *(s_tj->groups + *(int *)(s_tj->classes + (classId - 1) * TJ_CLASS_SIZE + 0x0f));
}

unsigned short TJ_GetDataVersion(void)
{
    if (!s_tjInited)
        return 0;
    return s_tjHeader->version;
}

/* As TJ_GetNMainName, for the groups of a class; 17 bytes each. */
/* Residual, 34 lines: the order of the blocks for n > 0 and n < 0. Checked:
   23 of 26 branch directions are run (not: no buffer, and the two for a count
   that is 0 after truncation to 8 bits) and the harness output is the same.
   */
unsigned char TJ_GetNPicGroupNames(unsigned char classId, unsigned char id, char n, char *buf)
{
    unsigned char num;
    unsigned char i;
    unsigned char first;
    int off;
    char *q;
    char *g;
    char *p;

    if (!s_tjInited)
        return 0;
    if (buf == 0 || n == 0)
        return 0;
    num = TJ_GetMainClassNum();
    if (classId == 0 || classId > num)
        return 0;
    num = TJ_GetPicGroupNumFrmClassID(classId);
    if (id == 0 || id > num)
        return 0;
    if (n > 0) {
        if (id + n - 1 > num)
            num = num - id + 1;
        else
            num = n;
        first = id;
    } else {
        if (id + n < 0) {
            num = id;
            first = 1;
        } else {
            num = -n;
            first = id + n + 1;
        }
    }
    if (num == 0)
        return 0;
    off = (first - 1) * TJ_GROUP_SIZE;
    g = s_tj->groups + *(int *)(s_tj->classes + (classId - 1) * TJ_CLASS_SIZE + 0x0f) + 1;
    q = buf;
    p = g + off;
    for (i = 0; i < num; i++) {
        strncpy(q, p, 17);
        q += 17;
        p += TJ_GROUP_SIZE;
    }
    return num;
}

/* A picture record: 600 bytes, the number of 0x4a-byte areas (one byte), the
   areas, the size of the image (32 bits) and the image. buf gets the whole
   record; returns its length (also in *len), 0 on failure. */
int TJ_GetLinkedPicData(unsigned int pic, char *buf, int *len)
{
    char n;
    int size;
    int addr;
    int total;

    if (!s_tjInited)
        return 0;
    n = 0;
    size = 0;
    if (pic >= s_tjHeader->picEnd - s_tjHeader->pics || buf == 0)
        return 0;
    addr = pic + s_tjHeader->pics + 600;
    if (len == 0)
        return 0;
    if (fseek(s_tj->fp, addr, SEEK_SET))
        perror("TJ_GetLinkedPicData \n");
    fread(&n, 1, 1, s_tj->fp);
    total = n * 0x4a;
    fseek(s_tj->fp, total, SEEK_CUR);
    fread(&size, 1, 4, s_tj->fp);
    total += size + 0x25d;
    fseek(s_tj->fp, addr - 600, SEEK_SET);
    if (total != fread(buf, 1, total, s_tj->fp))
        return 0;
    *len = total;
    return total;
}

/* Returns 0, 1 (no memory) or 2 (cannot open the file); also 0 without a
   file name. */
int TJ_EngineInit(const char *file)
{
    char n;
    int size;

    if (s_tjInited)
        return 0;
    if (file == 0)
        return 0;
    n = 0;
    s_tj = malloc(sizeof(*s_tj));
    if (s_tj == 0)
        return 1;
    memset(s_tj, 0, sizeof(*s_tj));
    s_tjHeader = malloc(sizeof(*s_tjHeader));
    if (s_tjHeader == 0) {
        if (s_tj)
            free(s_tj);
        s_tj = 0;
        return 1;
    }
    memset(s_tjHeader, 0, sizeof(*s_tjHeader));
    if ((s_tj->fp = fopen(file, "rb")) == 0) {
        if (s_tj)
            free(s_tj);
        s_tj = 0;
        if (s_tjHeader)
            free(s_tjHeader);
        s_tjHeader = 0;
        return 2;
    }
    fseek(s_tj->fp, 10, SEEK_SET);
    fread(&s_tjHeader->version, 1, 2, s_tj->fp);
    fseek(s_tj->fp, 0x10, SEEK_SET);
    fread(&s_tjHeader->picEnd, 1, 4, s_tj->fp);
    fread(&s_tjHeader->classes, 1, 4, s_tj->fp);
    fread(&s_tjHeader->groups, 1, 4, s_tj->fp);
    fread(&s_tjHeader->pics, 1, 4, s_tj->fp);
    fread(&s_tjHeader->sounds, 1, 4, s_tj->fp);
    fseek(s_tj->fp, s_tjHeader->classes, SEEK_SET);
    fread(&n, 1, 1, s_tj->fp);
    s_tj->classNum = n;
    size = n * TJ_CLASS_SIZE;
    s_tj->classes = malloc(size + 2);
    if (s_tj->classes == 0) {
        fclose(s_tj->fp);
        if (s_tj)
            free(s_tj);
        s_tj = 0;
        if (s_tjHeader)
            free(s_tjHeader);
        s_tjHeader = 0;
        return 1;
    }
    memset(s_tj->classes, 0, size + 2);
    fread(s_tj->classes, 1, size, s_tj->fp);
    size = s_tjHeader->pics - s_tjHeader->groups;
    s_tj->groups = malloc(size + 2);
    if (s_tj->groups == 0) {
        fclose(s_tj->fp);
        if (s_tj->classes)
            free(s_tj->classes);
        s_tj->classes = 0;
        if (s_tj)
            free(s_tj);
        s_tj = 0;
        if (s_tjHeader)
            free(s_tjHeader);
        s_tjHeader = 0;
        return 1;
    }
    memset(s_tj->groups, 0, size + 2);
    fread(s_tj->groups, 1, size, s_tj->fp);
    s_tjInited = 1;
    return 0;
}

/* Vendor quirk: classId 0 is not refused and reads before the classes. */
/* Residual, 2 lines: the operand order of one addu. Checked: all branches are
   run and the harness output is the same. */
int TJ_GetPicData(unsigned char classId, unsigned char id, char *buf, int *len)
{
    char *g;

    if (!s_tjInited || classId > s_tj->classNum || len == 0 || buf == 0)
        return 0;
    g = s_tj->groups + *(int *)(s_tj->classes + (classId - 1) * TJ_CLASS_SIZE + 0x0f);
    if (id > *(unsigned char *)g || id == 0)
        return 0;
    return TJ_GetLinkedPicData(*(int *)(g + 1 + (id - 1) * TJ_GROUP_SIZE + 0x11), buf, len);
}

int TJ_EngineUninit(void)
{
    if (s_tjInited) {
        s_tjInited = 0;
        if (s_tj->fp) {
            fclose(s_tj->fp);
            s_tj->fp = 0;
        }
        if (s_tjHeader)
            free(s_tjHeader);
        s_tjHeader = 0;
        if (s_tj->classes)
            free(s_tj->classes);
        s_tj->classes = 0;
        if (s_tj->groups)
            free(s_tj->groups);
        s_tj->groups = 0;
        free(s_tj);
        s_tj = 0;
    }
    return 0;
}

/* Always returns 0. */
int TJ_GetSoundData(int off, int len, char *buf)
{
    if (s_tjInited) {
        fseek(s_tj->fp, s_tjHeader->sounds + off, SEEK_SET);
        fread(buf, 1, len, s_tj->fp);
    }
    return 0;
}
