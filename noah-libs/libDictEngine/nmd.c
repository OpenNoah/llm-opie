/*
 * nmd.c: NMD_*, the engine of the cartoon dictionary (动漫词典, cartondic). A
 * word has a sound, background music, pictures (the frames of an animation),
 * its phonetics and an explanation. The firmware has no data file for it, so
 * the format is only known from this code. The names of the exports and the
 * messages are the vendor's, all others ours.
 *
 * The file (little-endian; every position but those of the three headers is
 * relative to 0x40):
 *   0x00       struct NMDHeader: read, not used
 *   0x40       struct NMDNote: the dictionary's ID and the number of words
 *   0x60       struct NMDAddr: the positions of the parts
 *   index      a 24-bit offset in entries for each word, in the words' order
 *   entries    a 16-bit length in bytes, then the text as a bit stream: the
 *              word, 9, the name of its sound file, 9, two optional 24-bit
 *              offsets (a bit that says whether it is there, then the
 *              number), the phonetics, 9, the explanation, 10. The code 2
 *              switches between the two Huffman tables.
 *   frames     lists of pictures: the number (a byte), then 32-bit offsets in
 *              pics
 *   pics       the pictures: the size (32 bits), then the image
 *   sounds     the background music: likewise
 */
#include "engine.h"

#include <wctype.h>

/* The first 0x28 bytes of the file. */
struct NMDHeader {
    char magic[8];
    unsigned int unused08;
    unsigned int unused0c;
    unsigned int unused10;
    char unused14[12];
    unsigned short unused20;
    unsigned short unused22;
    unsigned char unused24;
    unsigned char unused25;
    unsigned char unused26;
    unsigned char unused27;
    char unused28[26];          /* not filled */
} __attribute__((packed));

struct NMDNote {
    unsigned char id;
    char unused[28];
    unsigned int count;         /* 24 bits in the file */
} __attribute__((packed));

/* The numbers up to index are 24-bit (positions) and 16-bit (lengths) ones in
   the file, those from entries on 32-bit ones. */
struct NMDAddr {
    unsigned int table1;        /* +0x00 */
    unsigned int table1Len;
    unsigned int table2;
    unsigned int table2Len;
    unsigned int table3;        /* +0x10 not used */
    unsigned int table3Len;
    char unused18[10];
    unsigned int unused22;
    unsigned int unused26;
    char unused2a[4];
    unsigned int index;         /* +0x2e */
    unsigned int frames;        /* +0x32 */
    unsigned int unused36;
    char unused3a[12];
    unsigned int entries;       /* +0x46 */
    unsigned int pics;          /* +0x4a -1: none */
    unsigned int sounds;        /* +0x4e */
    unsigned int unused52[7];
} __attribute__((packed));

/* The entry record that was read last. */
struct NMDEntry {
    char *data;
    unsigned int bits;          /* +4 its length */
    unsigned int pos;           /* +8 the current bit */
    unsigned char wordOnly;     /* +0x0c stop after the word */
    unsigned char second;               /* +0x0d the second table is in use */
    char endch;                 /* +0x0e */
    char unused[2];
} __attribute__((packed));

struct NMDTables {
    char *table1;
    char *table2;
    unsigned int table1Len;
    unsigned int table2Len;
    char sw;                    /* +0x10 the code that switches between them */
} __attribute__((packed));

/* What NMD_GetDataByIndex fills (0x99a bytes). */
struct NMDData {
    char word[100];
    char sound[100];            /* +0x064 */
    unsigned int pics;          /* +0x0c8 for NMD_GetPicInfoByIndex; -1: none */
    unsigned int bgSound;       /* +0x0cc likewise */
    char phonetics[250];        /* +0x0d0 */
    char text[2000];            /* +0x1ca */
} __attribute__((packed));

/* A picture or a piece of music. */
struct NMDInfo {
    unsigned int addr;
    unsigned int len;
} __attribute__((packed));

static struct NMDNote *s_nmdNote;
static struct NMDEntry *s_nmdEntry;
static struct NMDAddr *s_nmdAddr;
static FILE *s_nmdFile;
static struct NMDTables *s_nmdTables;
static unsigned char s_nmdInited;
static struct NMDHeader *s_nmdHeader;

/* All positions in struct NMDAddr are relative to this one. */
#define NMD_BASE    0x40

int NMD_WordCmp(const char *a, const char *b);
int NMD_GetDataByIndex(unsigned short index, int wordOnly, struct NMDData *data);

static void NMDLoadTables(void)
{
    unsigned int pos;
    unsigned int len;

    s_nmdTables = malloc(sizeof(*s_nmdTables));
    pos = s_nmdAddr->table1;
    len = s_nmdAddr->table1Len;
    s_nmdTables->table1 = malloc(len + 1);
    memset(s_nmdTables->table1, 0, len + 1);
    fseek(s_nmdFile, pos + NMD_BASE, SEEK_SET);
    fread(s_nmdTables->table1, len, 1, s_nmdFile);
    s_nmdTables->table1Len = len;
    pos = s_nmdAddr->table2;
    len = s_nmdAddr->table2Len;
    s_nmdTables->table2 = malloc(len + 1);
    memset(s_nmdTables->table2, 0, len + 1);
    fseek(s_nmdFile, pos + NMD_BASE, SEEK_SET);
    fread(s_nmdTables->table2, len, 1, s_nmdFile);
    s_nmdTables->table2Len = len;
    s_nmdTables->sw = 2;
}

/* Returns 0 (also if the engine was initialised already) or 1. */
int NMD_EngineInit(const char *file)
{
    printf("==========NMD_EngineInit======08.1014 14:00=====\n");
    if (s_nmdInited) {
        /* The cartoon dictionary's engine is initialised already. */
        printf("=============\xb6\xaf\xc2\xfe\xb4\xca\xb5\xe4\xd2\xfd\xc7\xe6\xd2\xd1\xbe\xad\xb3\xf5\xca\xbc\xbb\xaf!===========\n");
        return 0;
    }
    if (file == 0) {
        printf("\xc2\xb7\xbe\xb6\xb4\xed\xce\xf3!\n");          /* bad path */
        return 1;
    }
    if (*file == 0) {
        printf("\xc2\xb7\xbe\xb6\xb2\xbb\xc4\xdc\xce\xaa\xbf\xd5!\n");      /* the path must not be empty */
        return 1;
    }
    s_nmdFile = fopen(file, "rb");
    if (s_nmdFile == 0) {
        printf("\xce\xc4\xbc\xfe\xb4\xed\xce\xf3!\n");          /* file error */
        return 1;
    }
    s_nmdHeader = malloc(sizeof(*s_nmdHeader));
    if (s_nmdHeader == 0) {
        printf("\xc4\xda\xb4\xe6\xb7\xd6\xc5\xe4\xb4\xed\xce\xf3!\n");      /* out of memory */
        fclose(s_nmdFile);
        return 1;
    }
    memset(s_nmdHeader, 0, sizeof(*s_nmdHeader));
    fseek(s_nmdFile, 0, SEEK_SET);
    fread(s_nmdHeader->magic, 8, 1, s_nmdFile);
    fread(&s_nmdHeader->unused08, 4, 1, s_nmdFile);
    fread(&s_nmdHeader->unused0c, 4, 1, s_nmdFile);
    fread(&s_nmdHeader->unused10, 4, 1, s_nmdFile);
    fread(s_nmdHeader->unused14, 12, 1, s_nmdFile);
    fread(&s_nmdHeader->unused20, 2, 1, s_nmdFile);
    fread(&s_nmdHeader->unused22, 2, 1, s_nmdFile);
    fread(&s_nmdHeader->unused24, 1, 1, s_nmdFile);
    fread(&s_nmdHeader->unused25, 1, 1, s_nmdFile);
    fread(&s_nmdHeader->unused26, 1, 1, s_nmdFile);
    fread(&s_nmdHeader->unused27, 1, 1, s_nmdFile);
    s_nmdNote = malloc(sizeof(*s_nmdNote));
    if (s_nmdNote == 0) {
        printf("\xc4\xda\xb4\xe6\xb7\xd6\xc5\xe4\xb4\xed\xce\xf3!\n");
        if (s_nmdHeader) {
            free(s_nmdHeader);
            s_nmdHeader = 0;
        }
        fclose(s_nmdFile);
        return 1;
    }
    memset(s_nmdNote, 0, sizeof(*s_nmdNote));
    fseek(s_nmdFile, NMD_BASE, SEEK_SET);
    fread(&s_nmdNote->id, 1, 1, s_nmdFile);
    fread(s_nmdNote->unused, 28, 1, s_nmdFile);
    fread(&s_nmdNote->count, 3, 1, s_nmdFile);
    printf("=========g_ptNMDFileNote->dwWordNum=======%d=============\n", s_nmdNote->count);
    s_nmdAddr = malloc(sizeof(*s_nmdAddr));
    if (s_nmdAddr == 0) {
        printf("\xc4\xda\xb4\xe6\xb7\xd6\xc5\xe4\xb4\xed\xce\xf3!\n");
        if (s_nmdHeader) {
            free(s_nmdHeader);
            s_nmdHeader = 0;
        }
        if (s_nmdNote) {
            free(s_nmdNote);
            s_nmdNote = 0;
        }
        fclose(s_nmdFile);
        return 1;
    }
    memset(s_nmdAddr, 0, sizeof(*s_nmdAddr));
    fseek(s_nmdFile, 0x60, SEEK_SET);
    fread(&s_nmdAddr->table1, 3, 1, s_nmdFile);
    fread(&s_nmdAddr->table1Len, 2, 1, s_nmdFile);
    fread(&s_nmdAddr->table2, 3, 1, s_nmdFile);
    fread(&s_nmdAddr->table2Len, 2, 1, s_nmdFile);
    fread(&s_nmdAddr->table3, 3, 1, s_nmdFile);
    fread(&s_nmdAddr->table3Len, 2, 1, s_nmdFile);
    fseek(s_nmdFile, 10, SEEK_CUR);
    fread(&s_nmdAddr->unused22, 3, 1, s_nmdFile);
    fread(&s_nmdAddr->unused26, 3, 1, s_nmdFile);
    fseek(s_nmdFile, 4, SEEK_CUR);
    fread(&s_nmdAddr->index, 3, 1, s_nmdFile);
    fread(&s_nmdAddr->frames, 3, 1, s_nmdFile);
    printf("=====g_ptNMDFileAddrIndex->dwTwoIndexAddr===%d==\n", s_nmdAddr->frames + NMD_BASE);
    fread(&s_nmdAddr->unused36, 3, 1, s_nmdFile);
    fseek(s_nmdFile, 12, SEEK_CUR);
    fread(&s_nmdAddr->entries, 4, 1, s_nmdFile);
    fread(&s_nmdAddr->pics, 4, 1, s_nmdFile);
    fread(&s_nmdAddr->sounds, 4, 1, s_nmdFile);
    fread(&s_nmdAddr->unused52[0], 4, 1, s_nmdFile);
    fread(&s_nmdAddr->unused52[1], 4, 1, s_nmdFile);
    fread(&s_nmdAddr->unused52[2], 4, 1, s_nmdFile);
    fread(&s_nmdAddr->unused52[3], 4, 1, s_nmdFile);
    fread(&s_nmdAddr->unused52[4], 4, 1, s_nmdFile);
    fread(&s_nmdAddr->unused52[5], 4, 1, s_nmdFile);
    fread(&s_nmdAddr->unused52[6], 4, 1, s_nmdFile);
    s_nmdEntry = malloc(sizeof(*s_nmdEntry));
    if (s_nmdEntry == 0) {
        printf("\xc4\xda\xb4\xe6\xb7\xd6\xc5\xe4\xb4\xed\xce\xf3!\n");
        if (s_nmdHeader) {
            free(s_nmdHeader);
            s_nmdHeader = 0;
        }
        if (s_nmdNote) {
            free(s_nmdNote);
            s_nmdNote = 0;
        }
        if (s_nmdAddr) {
            free(s_nmdAddr);
            s_nmdAddr = 0;
        }
        fclose(s_nmdFile);
        return 1;
    }
    memset(s_nmdEntry, 0, sizeof(*s_nmdEntry));
    s_nmdEntry->data = 0;
    /* Vendor quirk: the tables' memory is not checked. */
    NMDLoadTables();
    s_nmdInited = 1;
    printf("=======NMD_EngineInit is Succeed===%s==\n", file);
    return 0;
}

int NMD_EngineUninit(void)
{
    if (!s_nmdInited) {
        /* The engine was not initialised: nothing to unload. */
        printf("=======\xb6\xaf\xc2\xfe\xd2\xfd\xc7\xe6\xc3\xbb\xd3\xd0\xb3\xf5\xca\xbc\xbb\xaf\xa3\xac\xb2\xbb\xd3\xc3\xd0\xb6\xd4\xd8!=========\n");
        return 0;
    }
    if (s_nmdHeader) {
        free(s_nmdHeader);
        s_nmdHeader = 0;
    }
    if (s_nmdNote) {
        free(s_nmdNote);
        s_nmdNote = 0;
    }
    if (s_nmdAddr) {
        free(s_nmdAddr);
        s_nmdAddr = 0;
    }
    if (s_nmdEntry->data) {
        free(s_nmdEntry->data);
        s_nmdEntry->data = 0;
    }
    free(s_nmdEntry);
    s_nmdEntry = 0;
    if (s_nmdTables->table1) {
        free(s_nmdTables->table1);
        s_nmdTables->table1 = 0;
    }
    if (s_nmdTables->table2) {
        free(s_nmdTables->table2);
        s_nmdTables->table2 = 0;
    }
    free(s_nmdTables);
    s_nmdTables = 0;
    if (s_nmdFile) {
        fclose(s_nmdFile);
        s_nmdFile = 0;
    }
    s_nmdInited = 0;
    return 0;
}

/* The number of words. */
static inline unsigned int NMDGetCount(void)
{
    if (s_nmdNote == 0)
        return 0;
    return s_nmdNote->count;
}

/* The offset of an entry in the entries. */
static unsigned int NMDGetEntryAddr(int index)
{
    unsigned int addr = 0;

    fseek(s_nmdFile, index * 3 + (s_nmdAddr->index + NMD_BASE), SEEK_SET);
    fread(&addr, 3, 1, s_nmdFile);
    return addr;
}

/* Reads the entry record at addr. Returns its length, 0 on failure. */
static unsigned short NMDReadEntry(unsigned int addr, unsigned char wordOnly)
{
    unsigned short len = 0;
    unsigned int size;

    if (s_nmdAddr->pics == -1) {
        fseek(s_nmdFile, 0, SEEK_END);
        size = ftell(s_nmdFile) - s_nmdAddr->entries - NMD_BASE;
    } else {
        size = s_nmdAddr->pics - s_nmdAddr->entries;
    }
    if (addr >= size) {
        printf("Address Error!\n");
        return 0;
    }
    fseek(s_nmdFile, addr + (s_nmdAddr->entries + NMD_BASE), SEEK_SET);
    fread(&len, 2, 1, s_nmdFile);
    if (s_nmdEntry->data) {
        free(s_nmdEntry->data);
        s_nmdEntry->data = 0;
    }
    s_nmdEntry->data = malloc(len + 2);
    if (s_nmdEntry->data == 0) {
        printf("\xc4\xda\xb4\xe6\xb7\xd6\xc5\xe4\xca\xa7\xb0\xdc!\n");      /* out of memory */
        return 0;
    }
    memset(s_nmdEntry->data, 0, len + 2);
    fread(s_nmdEntry->data, len, 1, s_nmdFile);
    s_nmdEntry->pos = 0;
    s_nmdEntry->bits = len * 8;
    s_nmdEntry->second = 1;
    s_nmdEntry->endch = 10;
    s_nmdEntry->wordOnly = wordOnly;
    return len;
}

/* Decodes one character of s_nmdEntry at *bitpos. Vendor quirk: the length of
   the record is not checked here, only before a character. bitpos is int (the
   caller's variable is unsigned) because that gives the vendor's code. */
static char NMDDecode(char *table, int *bitpos)
{
    char c;
    char *data;
    int k;
    unsigned int code;
    unsigned int idx;
    struct HfmNode node;

    k = 0;
    memcpy(&node, table, sizeof(node));
    data = s_nmdEntry->data;
    code = (data[(unsigned int)*bitpos >> 3] >> (~*bitpos & 7)) & 1;
    (*bitpos)++;
    while (code < node.first) {
        code = code * 2 + ((data[(unsigned int)*bitpos >> 3] >> (~*bitpos & 7)) & 1);
        (*bitpos)++;
        k++;
        memcpy(&node, table + k * sizeof(node), sizeof(node));
    }
    idx = node.offset + code - node.first;
    c = table[idx];
    return c;
}

/* An optional 24-bit number: a bit that says whether it is there, then the
   number; -1 if it is not. */
static int NMDReadOffset(unsigned int *pos)
{
    unsigned int bit = *pos;
    unsigned int value;
    unsigned char *p;
    int i;
    int ret = -1;

    if ((((unsigned char *)s_nmdEntry->data)[bit >> 3] >> (~bit & 7)) & 1) {
        bit++;
        value = 0;
        p = (unsigned char *)&value;
        for (i = 0; i < 3; i++) {
            *p++ = (((unsigned char *)s_nmdEntry->data)[bit >> 3] << (bit & 7)) |
                   (((unsigned char *)s_nmdEntry->data)[(bit + 8) >> 3] >> (8 - (bit & 7)));
            bit += 8;
        }
        ret = value & 0xffffff;
    } else {
        bit++;
    }
    *pos = bit;
    return ret;
}

/* Decodes the entry that NMDReadEntry read, and frees it. */
/* Residual, 48 lines: the order of the loads for the first bit of a character
   (the vendor reads the bit before the table's first node, we after it) and
   the registers that follow from it. Checked: the harness output is the same
   (synthetic data), and by reading, every block paired. */
static int NMDDecodeEntry(struct NMDEntry *entry, struct NMDData *data)
{
    int state;
    unsigned int n;
    unsigned int pos;
    unsigned int start;
    char *table;
    char ch[2];
    int haveOffsets;
    char c;

    if (entry == 0 || data == 0)
        return -1;
    pos = 0;
    pos = s_nmdEntry->pos;
    entry->second = 0;
    table = s_nmdTables->table1;
    memset(data, 0, sizeof(*data));
    n = 0;
    state = 0;
    haveOffsets = 0;
    memset(ch, 0, sizeof(ch));
    while (pos < s_nmdEntry->bits) {
        if (state == 2) {
            if (!haveOffsets) {
                data->pics = NMDReadOffset(&pos);
                data->bgSound = NMDReadOffset(&pos);
            }
            haveOffsets = 1;
        }
        start = pos;
        c = NMDDecode(table, (int *)&pos);
        s_nmdEntry->pos = start;
        if (s_nmdTables->sw == c) {
            if (!entry->second) {
                entry->second = 1;
                table = s_nmdTables->table2;
            } else {
                entry->second = 0;
                table = s_nmdTables->table1;
            }
            continue;
        }
        memset(ch, 0, sizeof(ch));
        ch[0] = c;
        if (state == 0) {
            if (c == 9) {
                state = 1;
                if (entry->wordOnly)
                    break;
                n = 0;
            } else {
                n++;
                strcat(data->word, ch);
                if (n > 100) {
                    printf("======\xb4\xca\xcd\xb7\xb3\xac\xb3\xf6\xbb\xba\xb3\xe5\xc7\xf8\xb7\xb6\xce\xa7 ====\n");       /* word too long */
                    break;
                }
            }
        } else if (state == 1) {
            if (c == 9) {
                state = 2;
                n = 0;
            } else {
                n++;
                strcat(data->sound, ch);
                if (n > 100) {
                    printf("======\xc9\xf9\xd2\xf4\xce\xc4\xbc\xfe\xc3\xfb\xb3\xac\xb3\xf6\xbb\xba\xb3\xe5\xc7\xf8\xb7\xb6\xce\xa7 ====\n"); /* file name too long */
                    break;
                }
            }
        } else if (state == 2) {
            if (c == 9) {
                state = 3;
                n = 0;
            } else {
                n++;
                strcat(data->phonetics, ch);
                if (n > 150) {
                    printf("======\xd2\xf4\xb1\xea\xb3\xac\xb3\xf6\xbb\xba\xb3\xe5\xc7\xf8\xb7\xb6\xce\xa7 ====\n");       /* phonetics too long */
                    break;
                }
            }
        } else if (state == 3) {
            if (s_nmdEntry->endch == c)
                break;
            n++;
            strcat(data->text, ch);
            if (n > 2000) {
                printf("======\xbd\xe2\xca\xcd\xb3\xac\xb3\xf6\xbb\xba\xb3\xe5\xc7\xf8\xb7\xb6\xce\xa7 ====\n");           /* explanation too long */
                break;
            }
        }
    }
    if (s_nmdEntry->data) {
        free(s_nmdEntry->data);
        s_nmdEntry->data = 0;
    }
    return 0;
}

/* The index of word; if it is not there, -1 (exact) or the index of the first
   word after it. */
int NMD_GetIndexByWordHead(const char *word, unsigned char exact)
{
    int lo;
    int hi;
    int mid;
    int r;
    unsigned int addr = 0;
    char head[200];
    struct NMDData data;

    if (word == 0) {
        printf("==========WordHead is NULL!====pcWord==%s=====\n", word);
        return -1;
    }
    if (*word == 0) {
        printf("==========WordHead is empty!====pcWord==%s=====\n", word);
        return -1;
    }
    mid = 0;
    r = 0;
    lo = 0;
    hi = NMDGetCount() - 1;
    while (lo <= hi) {
        mid = (lo + hi) / 2;
        fseek(s_nmdFile, s_nmdAddr->index + NMD_BASE + mid * 3, SEEK_SET);
        addr = 0;
        fread(&addr, 3, 1, s_nmdFile);
        NMDReadEntry(addr, 1);
        memset(&data, 0, sizeof(data));
        NMDDecodeEntry(s_nmdEntry, &data);
        memset(head, 0, sizeof(head));
        strcpy(head, data.word);
        r = NMD_WordCmp(word, head);
        if (r < 0)
            hi = mid - 1;
        else if (r == 0)
            break;
        else
            lo = mid + 1;
    }
    if (exact) {
        if (r != 0)
            return -1;
    } else {
        if (r > 0)
            mid++;
    }
    printf("NMD_GetIndexByWordHead=dwMid=%d====\n", mid);
    return mid;
}

/* The pictures of a word; info has room for max. Returns their number, 0 if
   there are none or more than max. */
int NMD_GetPicInfoByIndex(unsigned short index, unsigned int max, struct NMDInfo *info)
{
    unsigned int len = 0;
    unsigned int num = 0;
    unsigned int i;
    struct NMDData data;

    memset(&data, 0, sizeof(data));
    if (NMD_GetDataByIndex(index, 0, &data) == -1)
        return 0;
    memset(info, 0, max * sizeof(*info));
    if (data.pics == -1) {
        /* The offset of the pictures is -1: there are none. */
        printf("========\xcd\xbc\xc6\xac\xc6\xab\xd2\xc6\xb5\xd8\xd6\xb7\xce\xaa-1\xa3\xac\xcd\xbc\xc6\xac\xb2\xbb\xb4\xe6\xd4\xda!============\n");
        return 0;
    }
    fseek(s_nmdFile, s_nmdAddr->frames + (data.pics + NMD_BASE), SEEK_SET);
    fread(&num, 1, 1, s_nmdFile);
    printf("========NMD_GetPicInfoByIndex==\xcd\xbc\xc6\xac\xca\xfd\xc1\xbf===%d=======\n", num);
    if (num > max) {
        printf("=====dwFramesMax\xb2\xce\xca\xfd\xd6\xb5\xb4\xf3\xd0\xa1\xa3\xac\xca\xb5\xbc\xca\xcd\xbc\xc6\xac\xca\xfd\xb4\xf3\xd0\xa1" "dwFramesMax\xb2\xce\xca\xfd========\n");
        return 0;
    }
    for (i = 0; i < num; i++)
        fread(&info[i].addr, 4, 1, s_nmdFile);
    for (i = 0; i < num; i++) {
        fseek(s_nmdFile, s_nmdAddr->pics + NMD_BASE + info[i].addr, SEEK_SET);
        fread(&len, 4, 1, s_nmdFile);
        if (len)
            info[i].len = len;
    }
    return num;
}

unsigned int NMD_GetPicData(struct NMDInfo *info, char *buf)
{
    printf("==NMD_GetPicData==ptPicInfo->dwFrameLen==%d===\n", info->len);
    fseek(s_nmdFile, s_nmdAddr->pics + NMD_BASE + 4 + info->addr, SEEK_SET);
    fread(buf, info->len, 1, s_nmdFile);
    return info->len;
}

/* The background music of a word. Returns its length, 0 if there is none. */
unsigned int NMD_GetBGSoundInfoByIndex(unsigned short index, struct NMDInfo *info)
{
    unsigned int len = 0;
    struct NMDData data;

    memset(&data, 0, sizeof(data));
    if (NMD_GetDataByIndex(index, 0, &data) == -1)
        return 0;
    if (data.bgSound == -1) {
        /* The offset of the music is -1: there is none. */
        printf("========\xd2\xf4\xd0\xa7\xb5\xc4\xc6\xab\xd2\xc6\xb5\xd8\xd6\xb7\xce\xaa-1\xa3\xac\xd2\xf4\xd0\xa7\xca\xfd\xbe\xdd\xb2\xbb\xb4\xe6\xd4\xda!============\n");
        return 0;
    }
    memset(info, 0, sizeof(*info));
    info->addr = data.bgSound;
    fseek(s_nmdFile, s_nmdAddr->sounds + NMD_BASE + data.bgSound, SEEK_SET);
    fread(&len, 4, 1, s_nmdFile);
    info->len = len;
    return len;
}

/* Returns 0, or -1 if there is no such word. */
int NMD_GetDataByIndex(unsigned short index, int wordOnly, struct NMDData *data)
{
    unsigned int addr;

    if (index >= NMDGetCount())
        return -1;
    addr = NMDGetEntryAddr(index);
    NMDReadEntry(addr, wordOnly);
    memset(data, 0, sizeof(*data));
    NMDDecodeEntry(s_nmdEntry, data);
    return 0;
}

/* The num words before index, 100 bytes each. Returns their number. */
unsigned short NMD_GetDataPreByIndex(unsigned short index, unsigned short num, char *buf)
{
    unsigned int addr;
    unsigned int n;
    unsigned int i;
    int first;
    unsigned short len;
    struct NMDData *data;
    char *p;
    int pos;

    if (index > NMDGetCount()) {
        /* The word's index must not be greater than the number of words. */
        printf("\xca\xe4\xc8\xeb\xb5\xc4\xb5\xa5\xb4\xca\xcb\xf7\xd2\xfd\xba\xc5\xb2\xbb\xbf\xc9\xd2\xd4\xb4\xf3\xd3\xda\xb4\xca\xbf\xe2\xd7\xdc\xca\xfd!\n");
        return 0;
    }
    first = index - num;
    if (first < 0)
        first = 0;
    n = index - first;
    addr = NMDGetEntryAddr(first);
    if (n > num) {
        printf("NMD_GetDataPreByIndex:\xbb\xba\xb3\xe5\xc7\xf8\xb2\xbb\xd7\xe3!========\n");      /* buffer too small */
        return 0;
    }
    data = malloc(sizeof(*data));
    memset(data, 0, sizeof(*data));
    pos = addr;
    p = buf;
    for (i = 0; i < n; i++) {
        len = NMDReadEntry(pos, 1);
        memset(data, 0, sizeof(*data));
        NMDDecodeEntry(s_nmdEntry, data);
        memset(p, 0, sizeof(data->word));
        memcpy(p, data->word, sizeof(data->word));
        pos += len + 2;
        p += sizeof(data->word);
    }
    if (data)
        free(data);
    return n;
}

/* The num words from index on, likewise. */
unsigned short NMD_GetDataNextByIndex(unsigned short index, unsigned short num, char *buf)
{
    unsigned int addr;
    unsigned int n;
    unsigned int i;
    unsigned int count;
    unsigned short len;
    struct NMDData *data;
    char *p;
    int pos;

    p = buf;
    count = NMDGetCount();
    if (index > count) {
        /* The word's index is greater than the number of words. */
        printf("\xca\xe4\xc8\xeb\xb5\xc4\xb5\xa5\xb4\xca\xcb\xf7\xd2\xfd\xba\xc5\xb4\xf3\xd3\xda\xb4\xca\xbf\xe2\xd7\xdc\xca\xfd!\n");
        return 0;
    }
    if (index + num > count)
        n = count - index;
    else
        n = num;
    addr = NMDGetEntryAddr(index);
    pos = addr;
    if (n > num) {
        printf("NMD_GetDataNextByIndex:\xbb\xba\xb3\xe5\xc7\xf8\xb2\xbb\xd7\xe3!========\n");
        return 0;
    }
    data = malloc(sizeof(*data));
    memset(data, 0, sizeof(*data));
    for (i = 0; i < n; i++) {
        len = NMDReadEntry(pos, 1);
        memset(data, 0, sizeof(*data));
        NMDDecodeEntry(s_nmdEntry, data);
        memset(p, 0, sizeof(data->word));
        memcpy(p, data->word, sizeof(data->word));
        pos += len + 2;
        p += sizeof(data->word);
    }
    if (data)
        free(data);
    return n;
}

unsigned int NMD_GetBGSoundData(struct NMDInfo *info, char *buf, int unused1, int unused2)
{
    if (info == 0)
        return 0;
    fseek(s_nmdFile, s_nmdAddr->sounds + NMD_BASE + 4 + info->addr, SEEK_SET);
    fread(buf, info->len, 1, s_nmdFile);
    return info->len;
}

/* Prepares a word for comparison: lower case, up to the first comma, without
   the characters below. */
static void NMDStripWord(char *word)
{
    unsigned char c;
    int len;
    int i;
    int n;

    len = strlen(word);
    n = 0;
    for (i = 0; i < len; i++) {
        c = word[i];
        if (c == ',')
            break;
        word[n] = towlower(c);
        switch (c) {
        case 0x1c:
        case '\'':
        case '(':
        case ')':
        case '-':
        case '.':
        case '/':
        case '<':
        case '>':
        case '\\':
            n--;
            break;
        }
        n++;
    }
    word[n] = 0;
}

/* strcmp of two words as NMDStripWord leaves them. */
int NMD_WordCmp(const char *a, const char *b)
{
    char *s1 = 0;
    char *s2 = 0;
    int ret = 0;

    if (a == 0) {
        if (b == 0)
            return 0;
        else
            return -1;
    }
    if (b == 0)
        return 1;
    s1 = malloc(strlen(a) + 1);
    s2 = malloc(strlen(b) + 1);
    if (s1) {
        memset(s1, 0, strlen(a) + 1);
        memcpy(s1, a, strlen(a));
        NMDStripWord(s1);
    }
    if (s2) {
        memset(s2, 0, strlen(b) + 1);
        memcpy(s2, b, strlen(b));
        NMDStripWord(s2);
    }
    if (s1 && s2)
        ret = strcmp(s1, s2);
    else
        printf("malloc failed, the result is wrong.\n");
    if (s1) {
        free(s1);
        s1 = 0;
    }
    if (s2) {
        free(s2);
        s2 = 0;
    }
    return ret;
}

/* Vendor quirk: crashes if the engine is not initialised. */
unsigned char NMD_GetDictID(void)
{
#ifndef __mips__
    if (s_nmdNote == 0)
        return 0;
#endif
    return s_nmdNote->id;
}

unsigned short NMD_GetWordCount(void)
{
    return NMDGetCount();
}
