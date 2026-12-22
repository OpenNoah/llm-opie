/*
 * necadd.c: NEC_*_Add, a second dictionary beside that of nec.c, in the same
 * entry format (newecdic opens NecBu.bin). File: a 0x40-byte header, then the
 * positions read by NEC_DictInit_Add; all offsets count from 0x40. Its entries
 * are a 16-bit length and a bit stream of two alternating byte tables (the
 * byte 2 switches), decoded by code of its own. Names of variables, parameters
 * and fields are ours.
 */
#include "engine.h"

/* The positions in the file (packed). */
struct NecAddHead {
    unsigned char reserved;
    unsigned int count;         /* +0x01 number of entries */
    unsigned int table1Off;     /* +0x05 */
    unsigned int table1Size;    /* +0x09 */
    unsigned int table2Off;     /* +0x0d */
    unsigned int table2Size;    /* +0x11 */
    unsigned int indexOff;      /* +0x15 24-bit entry offsets */
    unsigned int entryOff;      /* +0x19 entries */
} __attribute__((packed));

/* As in nec.c. */
struct NecAttr {
    char has;
    unsigned int off;
} __attribute__((packed));

struct NecEntry {
    char head[0x50];
    char hasLevel;              /* +0x50 */
    unsigned short level;       /* +0x51 */
    struct NecAttr attr[10];    /* +0x53 */
    char phonetic[0x3c];        /* +0x85 */
    char text[0xe10];           /* +0xc1 */
    char head2[0x3c];           /* +0xed1 */
} __attribute__((packed));

static FILE *s_fp;
static unsigned char *s_table1;
static unsigned char *s_table2;
static unsigned char s_inited;
static struct NecAddHead s_head;

int NEC_GetHeadwordByIndex_Add(unsigned int index, char *buf, unsigned int size);

/* Returns 1, 0 if the file cannot be opened or there is no memory. Vendor
   quirk: without memory for the second table the first one is kept. */
int NEC_DictInit_Add(const char *file)
{
    if (s_inited)
        return 1;
    if (s_fp == 0) {
        s_fp = fopen(file, "rb");
        if (s_fp == 0)
            return 0;
    }
    fseek(s_fp, 0x5d, SEEK_SET);
    fread(&s_head.count, 1, 3, s_fp);
    fseek(s_fp, 0x60, SEEK_SET);
    fread(&s_head.table1Off, 1, 3, s_fp);
    s_head.table1Off += 0x40;
    fseek(s_fp, 0x63, SEEK_SET);
    fread(&s_head.table1Size, 1, 2, s_fp);
    fseek(s_fp, 0x65, SEEK_SET);
    fread(&s_head.table2Off, 1, 3, s_fp);
    s_head.table2Off += 0x40;
    fseek(s_fp, 0x68, SEEK_SET);
    fread(&s_head.table2Size, 1, 2, s_fp);
    fseek(s_fp, 0x83, SEEK_SET);
    fread(&s_head.indexOff, 1, 3, s_fp);
    s_head.indexOff += 0x40;
    fseek(s_fp, 0x98, SEEK_SET);
    fread(&s_head.entryOff, 1, 4, s_fp);
    s_head.entryOff += 0x40;
    if (s_table1 == 0) {
        s_table1 = malloc(s_head.table1Size + 1);
        if (s_table1 == 0) {
            fclose(s_fp);
            s_fp = 0;
            return 0;
        }
        memset(s_table1, 0, s_head.table1Size + 1);
        fseek(s_fp, s_head.table1Off, SEEK_SET);
        fread(s_table1, 1, s_head.table1Size, s_fp);
    }
    if (s_table2 == 0) {
        s_table2 = malloc(s_head.table2Size + 1);
        if (s_table2 == 0) {
            fclose(s_fp);
            s_fp = 0;
            return 0;
        }
        memset(s_table2, 0, s_head.table2Size + 1);
        fseek(s_fp, s_head.table2Off, SEEK_SET);
        fread(s_table2, 1, s_head.table2Size, s_fp);
    }
    s_inited = 1;
    return 1;
}

/* Decodes one byte of data at bit *pos. */
/* Residual, 2 lines: the operand order of one addu. */
static int NecAddDecode(const char *table, const char *data, unsigned int *pos)
{
    unsigned int code;
    unsigned int first;
    unsigned short offset;
    unsigned int i;

    i = 0;
    code = ((data[*pos >> 3] >> (7 - (*pos & 7))) & 1);
    (*pos)++;
    memcpy(&first, table + i * 6, 4);
    memcpy(&offset, table + i * 6 + 4, 2);
    while (code < first) {
        code = code * 2 + ((data[*pos >> 3] >> (7 - (*pos & 7))) & 1);
        (*pos)++;
        i++;
        memcpy(&first, table + i * 6, 4);
        memcpy(&offset, table + i * 6 + 4, 2);
    }
    return table[offset + code - first];
}

void NEC_DictFinal_Add(void)
{
    if (s_inited) {
        if (s_table1) {
            free(s_table1);
            s_table1 = 0;
        }
        if (s_table2) {
            free(s_table2);
            s_table2 = 0;
        }
        if (s_fp) {
            fclose(s_fp);
            s_fp = 0;
        }
        s_inited = 0;
    }
}

/* Binary search; of equal words the first. From 0 on; -1 if word is not there,
   with nearest == 1 the place after it. */
unsigned int NEC_GetEntryIndexByHeadword_Add(const char *word, int nearest)
{
    char head[0x50] = "";
    unsigned int lo;
    unsigned int hi;
    unsigned int last;
    unsigned int mid = 0;
    unsigned int option;
    short r = 0;

    lo = 0;
    last = s_head.count - 1;
    hi = last;
    while (lo <= hi) {
        mid = (lo + hi) >> 1;
        memset(head, 0, sizeof(head));
        if (NEC_GetHeadwordByIndex_Add(mid, head, sizeof(head)) == 0)
            return -1;
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(4);
        r = WordCmp(word, head);
        SetSortHeadWordOption(option);
        if (r == 0) {
            while (1) {
                if (mid == 0)
                    return 0;
                mid--;
                memset(head, 0, sizeof(head));
                if (NEC_GetHeadwordByIndex_Add(mid, head, sizeof(head)) == 0)
                    return -1;
                option = GetSortHeadWordOption();
                SetSortHeadWordOption(4);
                r = WordCmp(word, head);
                SetSortHeadWordOption(option);
                if (r != 0)
                    return mid + 1;
            }
        }
        if (r < 0) {
            if (mid == 0)
                break;
            hi = mid - 1;
        } else {
            if (mid >= last)
                break;
            lo = mid + 1;
        }
    }
    if (nearest != 1)
        return -1;
    if (r < 0)
        return mid;
    if (mid == last)
        return mid;
    return mid + 1;
}

unsigned int NEC_GetEntryCount_Add(void)
{
    return s_head.count;
}

/* The file position of entry index (from 0 on). */
static unsigned int NecAddGetEntryPos(unsigned int index)
{
    unsigned int off = 0;

    fseek(s_fp, s_head.indexOff + index * 3, SEEK_SET);
    fread(&off, 3, 1, s_fp);
    return off + s_head.entryOff;
}

/* index: from 0 on. Returns 1, 0 on failure. Vendor quirks: size is not used,
   buf has to be long enough, and it is not terminated if the data ends. */
/* Residual, 20 lines: the result of fread is cut to a signed 16-bit value here,
   to an unsigned one in the vendor's (it is compared with 2 only), and the
   vendor masks the length to 16 bits a second time; register names follow.
   Checked: 10 of 14 branch directions run in the harness, identical; not run: a
   length that cannot be read, and the table switch (no headword has one). */
int NEC_GetHeadwordByIndex_Add(unsigned int index, char *buf, unsigned int size)
{
    unsigned short len;
    unsigned int bitpos;
    unsigned int pos;
    short n;
    unsigned short k;
    unsigned char *data;
    unsigned char *table;
    int c;

    if (index >= s_head.count)
        return 0;
    len = 0;
    pos = NecAddGetEntryPos(index);
    fseek(s_fp, pos, SEEK_SET);
    n = fread(&len, 1, 2, s_fp);
    if (n != 2)
        return 0;
    data = malloc(len + 1);
    if (data == 0)
        return 0;
    memset(data, 0, len + 1);
    fseek(s_fp, pos + 2, SEEK_SET);
    fread(data, 1, len, s_fp);
    len *= 8;
    table = s_table1;
    bitpos = 0;
    k = len;
    while (k--) {
        c = NecAddDecode(table, data, &bitpos);
        if (c == '\t') {
            *buf = 0;
            break;
        }
        if (c == 2) {
            if (table == s_table2)
                table = s_table1;
            else
                table = s_table2;
        } else {
            *buf++ = c;
        }
    }
    free(data);
    return 1;
}

/* index: from 1 on. Returns 1, 0 on failure. Vendor quirks: the length in
   bits is cut to 16; the texts are not limited; and without a line feed the
   loop ends only if a code ends exactly with the data, else it runs on. */
/* Residual, 107 lines: register names only (data table, i and state in other
   registers), and the vendor masks the length to 16 bits a second time, one
   instruction. Checked: 26 of 28 branch directions run in the harness,
   identical; not run: a length that cannot be read, and a state after 3, which
   does not occur. */
int NEC_GetEntryByIndex_Add(unsigned int index, struct NecEntry *entry)
{
    unsigned short size;
    unsigned int bitpos;
    unsigned int pos;
    unsigned short n;
    unsigned char *data;
    unsigned char *table;
    unsigned short state;
    short i;
    int c;

    index--;
    if (index >= s_head.count)
        return 0;
    size = 0;
    pos = NecAddGetEntryPos(index);
    fseek(s_fp, pos, SEEK_SET);
    n = fread(&size, 1, 2, s_fp);
    if (n != 2)
        return 0;
    data = malloc(size + 1);
    if (data == 0)
        return 0;
    memset(data, 0, size + 1);
    fseek(s_fp, pos + 2, SEEK_SET);
    fread(data, 1, size, s_fp);
    table = s_table1;
    size *= 8;
    bitpos = 0;
    n = size;
    entry->hasLevel = 0;
    entry->level = 0;
    entry->attr[0].has = 0;
    entry->attr[0].off = 0;
    entry->attr[1].has = 0;
    entry->attr[1].off = 0;
    entry->attr[2].has = 0;
    entry->attr[2].off = 0;
    entry->attr[3].has = 0;
    entry->attr[3].off = 0;
    entry->attr[4].has = 0;
    entry->attr[4].off = 0;
    entry->attr[5].has = 0;
    entry->attr[5].off = 0;
    entry->attr[6].has = 0;
    entry->attr[6].off = 0;
    entry->attr[7].has = 0;
    entry->attr[7].off = 0;
    entry->attr[8].has = 0;
    entry->attr[8].off = 0;
    entry->attr[9].has = 0;
    entry->attr[9].off = 0;
    state = 0;
    i = 0;
    while (bitpos != n) {
        c = NecAddDecode(table, data, &bitpos);
        if (c == '\n') {
            entry->text[i] = 0;
            break;
        }
        if (c == 2) {
            if (table == s_table2)
                table = s_table1;
            else
                table = s_table2;
            continue;
        }
switch (state) {
case 0:
if (c == '\t') {
 entry->head[i] = 0;
 state = 1;
 i = 0;
 } else {
 entry->head[i] = c;
 i++;
 }
break;
case 1:
if (c == '\t') {
 entry->head2[i] = 0;
 state = 2;
 i = 0;
 } else {
 entry->head2[i] = c;
 i++;
 }
break;
case 2:
if (c == '\t') {
 entry->phonetic[i] = 0;
 state = 3;
 i = 0;
 } else {
 entry->phonetic[i] = c;
 i++;
 }
break;
case 3:
entry->text[i] = c;
 i++;
break;
}
    }
    free(data);
    return 1;
}
