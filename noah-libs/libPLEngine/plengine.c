/*
 * libPLEngine.so: reads the packages of words of pocketeng and libPLObjectImpl.
 *
 * A package: the header, the places of five sections and the sections. Each section
 * is a list of offsets followed by what they point to:
 *   SECTION_CATALOG    the title, the categories, their groups, divisions and word numbers
 *   SECTION_WORDS      a code table, then the words and their explanations in that code
 *   SECTION_PRONOUNCE  an mp3 for each word, each byte combined with a key
 *   SECTION_HELP       a text for the package and one for each category
 *
 * Reconstructed from the binary. The names of the PL_ functions and load_hfmcode are
 * the vendor's, all others ours.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "PLEngine.h"

enum { SECTION_CATALOG, SECTION_WORDS, SECTION_PRONOUNCE, SECTION_3, SECTION_HELP, SECTIONS };

#pragma pack(1)
typedef struct {
    char mark[6];
    int id;
    unsigned char version[3];
    char name[23];
    int categories;
    int groups;
    int words;
} PackageHeader;

typedef struct {
    unsigned char inited;
    FILE *fp;
    PackageHeader header;
    int sections[SECTIONS];
    unsigned char *hfm;         /* the words' code table, read with the first word */
} Package;

typedef struct {
    unsigned char version;
    unsigned char method;
    unsigned char key_length;
    unsigned char *key;
} SoundHead;
#pragma pack()

/* The table of a canonical Huffman code: an entry of HFM_ENTRY bytes for each length of a
   code word, then the characters. */
#define HFM_ENTRY 6
typedef struct HfmEntry {
    unsigned int first;         /* the lowest code word of this length */
    unsigned short chars;       /* where its characters begin in the table */
} HfmEntry;

static Package *package;

static int not_open(void);
static int section_offset(int section, int *offset);
static int decode(const unsigned char *hfm, const unsigned char *data, unsigned int *pos, char end,
                  unsigned int max, char *out);

/* RE: vendor: opening a second package without PL_EngineFinal loses the first file and
   keeps the first one's code table. The header is not checked. */
int PL_EngineInit(const char *path)
{
    FILE *fp;

    if (path == NULL)
        return PL_BAD_ARGUMENT;
    fp = fopen(path, "rb");
    if (fp == NULL)
        return PL_CANNOT_OPEN;
    if (package == NULL) {
        package = malloc(sizeof(Package));
        if (package == NULL)
            return PL_NO_MEMORY;
        memset(package, 0, sizeof(Package));
    }
    package->fp = fp;
    fread(&package->header, sizeof(PackageHeader), 1, fp);
    fread(package->sections, sizeof(package->sections), 1, fp);
    package->inited = 1;
    return PL_OK;
}

int PL_EngineFinal(void)
{
    if (package && package->inited) {
        if (package->fp)
            fclose(package->fp);
        if (package->hfm)
            free(package->hfm);
        if (package) {
            free(package);
            package = NULL;
        }
    }
    return PL_OK;
}

int PL_GetPackageName(unsigned int size, char *name)
{
    if (not_open())
        return PL_NOT_OPEN;
    if (size < strlen(package->header.name) || name == NULL)
        return PL_BAD_ARGUMENT;
    strncpy(name, package->header.name, sizeof(package->header.name));
    return PL_OK;
}

int PL_GetCategoryList(unsigned int *count, PLItem *list)
{
    FILE *fp;
    int section = 0;
    int offset = 0;
    unsigned int i;
    unsigned int n;
    long pos;
    char name[128];
    char title[128];

    if (not_open())
        return PL_NOT_OPEN;
    n = package->header.categories;
    if (*count < n || list == NULL)
        return PL_BAD_ARGUMENT;
    section_offset(SECTION_CATALOG, &section);
    fp = package->fp;
    pos = section;
    fseek(fp, pos, SEEK_SET);
    memset(title, 0, sizeof(title));
    fread(title, 1, sizeof(title), fp);
    pos += (int)strlen(title) + 1 + 4;
    memset(list, 0, *count * sizeof(PLItem));
    for (i = 0; i < n; i++) {
        fseek(fp, pos, SEEK_SET);
        offset = 0;
        fread(&offset, 4, 1, fp);
        pos = ftell(fp);
        fseek(fp, section + offset, SEEK_SET);
        memset(name, 0, sizeof(name));
        fread(name, sizeof(name), 1, fp);
        strncpy(list[i].name, name, sizeof(name));
        list[i].index = i;
        list[i].offset = section + offset + (int)strlen(name) + 1;
    }
    *count = n;
    return PL_OK;
}

int PL_GetGroupList(const PLItem *category, unsigned int *count, PLItem *list)
{
    FILE *fp;
    int section = 0;
    unsigned int n = 0;
    int offset = 0;
    unsigned int i;
    long pos;
    char name[128];

    if (not_open())
        return PL_NOT_OPEN;
    if (list == NULL)
        return PL_BAD_ARGUMENT;
    fp = package->fp;
    section_offset(SECTION_CATALOG, &section);
    fseek(fp, category->offset, SEEK_SET);
    fread(&n, 4, 1, fp);
    if (*count < n)
        return PL_BAD_ARGUMENT;
    pos = category->offset + 4;
    memset(list, 0, *count * sizeof(PLItem));
    for (i = 0; i < n; i++) {
        fseek(fp, pos, SEEK_SET);
        offset = 0;
        fread(&offset, 4, 1, fp);
        pos = ftell(fp);
        fseek(fp, section + offset, SEEK_SET);
        memset(name, 0, sizeof(name));
        fread(name, sizeof(name), 1, fp);
        strncpy(list[i].name, name, sizeof(name));
        list[i].index = i;
        list[i].offset = section + offset + (int)strlen(name) + 1;
    }
    *count = n;
    return PL_OK;
}

int PL_GetDivisionList(const PLItem *group, unsigned int *count, PLDivision *list)
{
    FILE *fp;
    int section = 0;
    unsigned int n = 0;
    int offset = 0;
    unsigned int i;
    long pos;
    char name[128];

    if (not_open())
        return PL_NOT_OPEN;
    if (list == NULL)
        return PL_BAD_ARGUMENT;
    fp = package->fp;
    section_offset(SECTION_CATALOG, &section);
    fseek(fp, group->offset, SEEK_SET);
    fread(&n, 4, 1, fp);
    if (*count < n)
        return PL_BAD_ARGUMENT;
    pos = group->offset + 4;
    memset(list, 0, *count * sizeof(PLDivision));
    for (i = 0; i < n; i++) {
        fseek(fp, pos, SEEK_SET);
        offset = 0;
        fread(&offset, 4, 1, fp);
        pos = ftell(fp);
        fseek(fp, section + offset, SEEK_SET);
        memset(name, 0, sizeof(name));
        fread(name, sizeof(name), 1, fp);
        list[i].index = i;
        list[i].offset = section + offset + (int)strlen(name) + 1;
    }
    *count = n;
    return PL_OK;
}

int PL_GetWordIndexList(const PLDivision *division, unsigned int *count, int *list)
{
    FILE *fp;
    int section = 0;
    unsigned int n = 0;
    int index = 0;
    unsigned int i;
    long pos;

    if (not_open())
        return PL_NOT_OPEN;
    if (list == NULL)
        return PL_BAD_ARGUMENT;
    fp = package->fp;
    section_offset(SECTION_CATALOG, &section);
    fseek(fp, division->offset, SEEK_SET);
    fread(&n, 4, 1, fp);
    if (*count < n)
        return PL_BAD_ARGUMENT;
    pos = division->offset + 4;
    memset(list, 0, *count * sizeof(int));
    for (i = 0; i < n; i++) {
        fseek(fp, pos, SEEK_SET);
        index = 0;
        fread(&index, 4, 1, fp);
        pos = ftell(fp);
        list[i] = index;
    }
    *count = n;
    return PL_OK;
}

/* RE: vendor: neither the malloc nor a short read stops it. */
static void load_hfmcode(FILE *fp, int from, int size, unsigned char **hfm)
{
    int n;

    if (fp == NULL)
        return;
    if (fseek(fp, from, SEEK_SET) != 0) {
        perror("load_hfmcode");
        return;
    }
    *hfm = malloc(size);
    memset(*hfm, 0, size);
    n = fread(*hfm, 1, size, fp);
    if (size != n)
        printf("load_hfmcode:fread returns %d, should be%d\n", n, size);
}

int PL_GetWordByIndex(int index, PLWord *word)
{
    FILE *fp;
    int section = 0;
    int offset = 0;
    unsigned short size = 0;
    unsigned int pos = 0;
    unsigned char *data;
    int table_size;
    int parts[3];               /* the code table, the offsets, the words */

    if (not_open())
        return PL_NOT_OPEN;
    fp = package->fp;
    section_offset(SECTION_WORDS, &section);
    fseek(fp, section, SEEK_SET);
    memset(parts, 0, sizeof(parts));
    fread(parts, 4, 3, fp);
    table_size = parts[1] - parts[0];
    if (package->hfm == NULL)
        load_hfmcode(fp, parts[0] + section, table_size, &package->hfm);
    /* RE: vendor: that address is odd, the pointer is stored through it as if it were aligned */
    fseek(fp, parts[1] + section + index * 4, SEEK_SET);
    fread(&offset, 4, 1, fp);
    fseek(fp, parts[2] + section + offset, SEEK_SET);
    fread(&size, 2, 1, fp);
    data = malloc(size);
    fread(data, 1, size, fp);
    pos = 0;
    memset(word, 0, sizeof(PLWord));
    decode(package->hfm, data, &pos, '\r', sizeof(word->word), word->word);
    decode(package->hfm, data, &pos, '\n', sizeof(word->explain), word->explain);
    free(data);
    return PL_OK;
}

/* The bits of a byte come highest first. */
static inline int next_bit(const unsigned char *data, unsigned int *pos)
{
    int bit = (data[*pos >> 3] >> (7 - (*pos & 7))) & 1;

    (*pos)++;
    return bit;
}

/* Writes the text up to `end` (which is not written), returns 0 if `max` characters came first.
   RE: vendor: the length of the data is not known here, nor that of the table. */
static int decode(const unsigned char *hfm, const unsigned char *data, unsigned int *pos, char end,
                  unsigned int max, char *out)
{
    HfmEntry e;
    unsigned int code;
    unsigned int n = 0;
    unsigned int i;
    char ch;

    for (;;) {
        code = next_bit(data, pos);
        i = 0;
        memcpy(&e.first, hfm + i * HFM_ENTRY, 4);
        memcpy(&e.chars, hfm + i * HFM_ENTRY + 4, 2);
        while (code < e.first) {
            code <<= 1;
            code += next_bit(data, pos);
            i++;
            memcpy(&e.first, hfm + i * HFM_ENTRY, 4);
            memcpy(&e.chars, hfm + i * HFM_ENTRY + 4, 2);
        }
        ch = hfm[code + e.chars - e.first];
        n++;
        if (ch == end)
            return 1;
        *out++ = ch;
        if (n >= max)
            return 0;
    }
}

int PL_GetPronounce(int index, unsigned int *size, unsigned char *data)
{
    FILE *fp;
    int section = 0;
    int offset = 0;
    unsigned short length = 0;
    unsigned char length2 = 0;
    unsigned char key = 0;
    unsigned char key2 = 0;
    unsigned char mask;
    unsigned char key_length;
    SoundHead sound;
    int parts[3];               /* the head, the offsets, the sounds */
    unsigned int n;
    unsigned int i;

    if (not_open())
        return PL_NOT_OPEN;
    fp = package->fp;
    section_offset(SECTION_PRONOUNCE, &section);
    fseek(fp, section, SEEK_SET);
    memset(parts, 0, sizeof(parts));
    fread(parts, 4, 3, fp);
    fseek(fp, parts[0] + section, SEEK_SET);
    fread(&sound, 1, 3, fp);
    if (sound.version != 1 || sound.method != 1 || sound.key_length != 1)
        return PL_BAD_DATA;
    key_length = sound.key_length;
    fread(&key, 1, 1, fp);
    sound.key = &key;
    fseek(fp, parts[1] + section + index * 4, SEEK_SET);
    fread(&offset, 4, 1, fp);
    if (offset == -1) {
        *size = 0;
        return PL_OK;
    }
    fseek(fp, parts[2] + section + offset, SEEK_SET);
    fread(&length, 2, 1, fp);
    fread(&length2, 1, 1, fp);
    if (length2 != key_length)
        return PL_BAD_DATA;
    fread(&key2, 1, 1, fp);
    n = length - length2 - 3;
    mask = key ^ key2;
    if (*size < n)
        return PL_BAD_ARGUMENT;
    fread(data, 1, n, fp);
    for (i = 0; i < length - length2 - 3; i++)
        data[i] ^= mask;
    *size = length - length2 - 3;
    return PL_OK;
}

int PL_GetPackageHelp(unsigned int size, char *buf)
{
    FILE *fp;
    int section = 0;
    unsigned int length = 0;

    if (not_open())
        return PL_NOT_OPEN;
    if (size == 0 || buf == NULL)
        return PL_BAD_ARGUMENT;
    fp = package->fp;
    section_offset(SECTION_HELP, &section);
    fseek(fp, section, SEEK_SET);
    fread(&length, 4, 1, fp);
    if (size < length)
        return PL_BAD_ARGUMENT;
    memset(buf, 0, size);
    fread(buf, length, 1, fp);
    return PL_OK;
}

int PL_GetCategoryHelp(unsigned int category, unsigned int size, char *buf)
{
    FILE *fp;
    int section = 0;
    int skip = 0;
    int offset = 0;
    unsigned int length = 0;

    if (not_open())
        return PL_NOT_OPEN;
    if (category >= package->header.categories || size == 0 || buf == NULL)
        return PL_BAD_ARGUMENT;
    fp = package->fp;
    section_offset(SECTION_HELP, &section);
    fseek(fp, section, SEEK_SET);
    fread(&skip, 4, 1, fp);     /* the package's text comes first */
    fseek(fp, section + skip + 5 + category * 4, SEEK_SET);
    fread(&offset, 4, 1, fp);
    fseek(fp, section + offset, SEEK_SET);
    fread(&length, 4, 1, fp);
    if (size < length)
        return PL_BAD_ARGUMENT;
    memset(buf, 0, size);
    fread(buf, length, 1, fp);
    return PL_OK;
}

static int section_offset(int section, int *offset)
{
    if (not_open())
        return PL_NOT_OPEN;
    *offset = package->sections[section] + sizeof(PackageHeader);
    return PL_OK;
}

int PL_GetPackageID(int *id)
{
    if (not_open())
        return PL_NOT_OPEN;
    *id = package->header.id;
    return PL_OK;
}

int PL_GetPackageVersion(unsigned char *version)
{
    if (not_open())
        return PL_NOT_OPEN;
    if (version == NULL)
        return PL_BAD_ARGUMENT;
    version[0] = package->header.version[0];
    version[1] = package->header.version[1];
    version[2] = package->header.version[2];
    return PL_OK;
}

int PL_GetCategoryCount(int *count)
{
    if (not_open())
        return PL_NOT_OPEN;
    if (count == NULL)
        return PL_BAD_ARGUMENT;
    *count = package->header.categories;
    return PL_OK;
}

int PL_GetGroupCount(int *count)
{
    if (not_open())
        return PL_NOT_OPEN;
    if (count == NULL)
        return PL_BAD_ARGUMENT;
    *count = package->header.groups;
    return PL_OK;
}

int PL_GetWordCount(int *count)
{
    if (not_open())
        return PL_NOT_OPEN;
    if (count == NULL)
        return PL_BAD_ARGUMENT;
    *count = package->header.words;
    return PL_OK;
}

static int not_open(void)
{
    if (package == NULL || !package->inited)
        return 1;
    return package->fp == NULL;
}
