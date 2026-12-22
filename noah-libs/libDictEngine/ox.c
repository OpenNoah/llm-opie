/*
 * ox.c: the 牛津词典 (Oxford) engine over an .ox user dictionary
 * (oxforddict): OX*. C, reconstructed from the vendor library; the names of
 * the exports and of g_ptGlbVar are the vendor's, all others ours.
 *
 * The file (little-endian). Positions marked * are from 0x40:
 *   0x840  3 bytes   code table 1 *; it ends where table 2 starts
 *   0x843  3 bytes   code table 2 *; it ends where the entry count starts
 *   0x846  3 bytes   the entry count (3 bytes) *, then a 24-bit offset for
 *                    each entry, from the records
 *   0x849  4 bytes   the records *
 *   0x84d  4 bytes   the attributes *: a 32-bit size, then the data
 * A code table starts with 16-bit offsets into itself, one for each code
 * length from 0, 0 if there are no codes of that length; the first list
 * follows the last offset. A list is a count byte, then a code (4 bytes, first
 * bit first) and its character for each.
 * A record is a 16-bit length, then the text as a bit stream, each byte from
 * its lowest bit. The code 2 in the text switches between the two tables; 10
 * ends it. The headword ends with 9; a bit after that says whether a 32-bit
 * attribute position follows. Then come the phonetics, 9, the text and 9.
 */
#include "engine.h"

#define OX_WORD_SIZE    128
#define OX_ENTRY_SIZE   0x538c
#define OX_BASE         0x40

/* One code. */
struct OXNode {
    const unsigned char *bits;  /* first bit first */
    char length;                /* in bits */
    char ch;
};

/* The open dictionary. */
struct OXDict {
    FILE *fpDict;
    unsigned int count;
    unsigned int table1;
    unsigned int table1Size;
    char *table1Data;
    unsigned int table2;
    unsigned int table2Size;
    char *table2Data;
    unsigned int index;
    unsigned int data;
    unsigned int attrs;
    struct OXNode *nodes1;
    struct OXNode *nodes2;
    unsigned int nodes1Count;
    unsigned int nodes2Count;
};

/* A record. */
struct OXRecord {
    char length[2];             /* little-endian */
    char data[OX_ENTRY_SIZE - 2];
};

/* The same, as much of it as a headword needs. */
struct OXWordRecord {
    char length[2];
    char data[OX_WORD_SIZE - 2];
};

/* What OXGetWordContentByIndex fills (0x538c bytes). */
struct OXEntry {
    char word[OX_WORD_SIZE];    /* +0x0000 */
    char phonetic[256];         /* +0x0080 */
    char text[0x5208];          /* +0x0180 */
    int attr;                   /* +0x5388 for OXGetAttrDataByAddr, 0: none */
};

static struct OXDict *g_ptGlbVar;

/* The bits of a byte from the highest down. */
const char bitbuf[] = "\x80\x40\x20\x10\x08\x04\x02\x01";

int OXGetWordByIndex(unsigned int index, char *buf, unsigned int size);
unsigned int OXGetWordCount(void);

void OXConvertString(char *dst, const char *src);
static unsigned int OXGetEntryAddr(unsigned int index);
int OXGetAttrDataByAddr(unsigned int addr, char *buf);
static int OXDecodeText(const char *data, unsigned short endch, char *out, unsigned short bits);
unsigned short OXGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                    unsigned int size);
int OXSearchWordIndexByEnter(const char *word, int flag, unsigned int *index);
unsigned int OXFuzzySearchIndex(struct FuzzySearchContext *ctx, int backward, unsigned int size,
                                char *word);
int OXGetWordContentByIndex(unsigned int index, struct OXEntry *entry);
void OXUnInit(void);
static int OXLoadNodes(const char *table, struct OXNode **nodes);
int OXInit(const char *file);

/* Decodes text up to endch. After the headword, the attribute position is
   written as a decimal number between two 1s. Vendor quirk: bits, the length
   of the record, is not used. */
// Residual, about 30 instructions and the registers: the vendor keeps the addresses of num and buf in variables outside the loop, and pos is set in another block.
// The harness takes both directions of all 18 branches in the vendor's copy (36 of 36, three made-up dictionaries for the cases the real one never has: a code of length 0, bits without a code, an empty table) with the same output.
static int OXDecodeText(const char *data, unsigned short endch, char *out, unsigned short bits)
{
    struct OXNode *nodes;
    struct OXNode *other;
    struct OXNode *tmp;
    unsigned int count;
    unsigned int pos;
    unsigned int p;
    unsigned int k;
    unsigned int i;
    unsigned short field;
    unsigned int num;
    char buf[12];
    int len;

    nodes = g_ptGlbVar->nodes1;
    other = g_ptGlbVar->nodes2;
    count = g_ptGlbVar->nodes1Count;
    pos = 0;
    field = 0;
    while (1) {
        p = pos;
        for (i = 0; i < count; i++) {
            const unsigned char *code = nodes[i].bits;
            char length = nodes[i].length;

            p = pos;
            for (k = 0; k < length; k++) {
                char a = bitbuf[k & 7] & code[k >> 3];
                char m = bitbuf[~p & 7];

                if ((a && !(char)(m & data[p >> 3])) || (!a && (char)(m & data[p >> 3])))
                    break;
                p++;
            }
            if (k == length) {
                *out = nodes[i].ch;
                break;
            }
        }
        pos = p;
        if (*out == endch) {
            *out = 0;
            return 1;
        }
        if (*out == 2) {
            if (other == g_ptGlbVar->nodes1)
                count = g_ptGlbVar->nodes1Count;
            else
                count = g_ptGlbVar->nodes2Count;
            tmp = nodes;
            nodes = other;
            other = tmp;
        }
        out++;
        if (out[-1] == 9) {
            field++;
            if (field == 1) {
                *out = 1;
                out++;
                if ((char)(bitbuf[~pos & 7] & data[pos >> 3])) {
                    pos++;
                    num = 0;
                    for (k = 0; k < 32; k++) {
                        if ((char)(bitbuf[~(pos + k) & 7] & data[(pos + k) >> 3]))
                            ((char *)&num)[k >> 3] |= bitbuf[k & 7];
                    }
                    pos += 32;
                    sprintf(buf, "%d", num);
                    len = strlen(buf);
                    memcpy(out, buf, len);
                    out += len;
                } else {
                    *out = '0';
                    out++;
                    pos++;
                }
                *out = 1;
                out++;
            }
        }
    }
}

void OXUnInit(void)
{
    if (g_ptGlbVar == 0)
        return;
    fclose(g_ptGlbVar->fpDict);
    if (g_ptGlbVar->nodes1) {
        free(g_ptGlbVar->nodes1);
        g_ptGlbVar->nodes1 = 0;
    }
    if (g_ptGlbVar->nodes2) {
        free(g_ptGlbVar->nodes2);
        g_ptGlbVar->nodes2 = 0;
    }
    if (g_ptGlbVar->table1Data) {
        free(g_ptGlbVar->table1Data);
        g_ptGlbVar->table1Data = 0;
    }
    if (g_ptGlbVar->table2Data) {
        free(g_ptGlbVar->table2Data);
        g_ptGlbVar->table2Data = 0;
    }
    if (g_ptGlbVar) {
        free(g_ptGlbVar);
        g_ptGlbVar = 0;
    }
    printf("EngineUninit\n");
}

/* Returns 1; 0 if a dictionary is open already or if this one can't be read.
   Vendor quirk: a second table that can't be read leaves the first one
   allocated. */
int OXInit(const char *file)
{
    int n;

    if (g_ptGlbVar) {
        printf("NULL != g_ptGlbVar;\n");
        return 0;
    }
    g_ptGlbVar = malloc(sizeof(*g_ptGlbVar));
    if (g_ptGlbVar == 0) {
        printf("NULL == g_ptGlbVar;\n");
        return 0;
    }
    memset(g_ptGlbVar, 0, sizeof(*g_ptGlbVar));
    g_ptGlbVar->fpDict = fopen(file, "rb");
    if (g_ptGlbVar->fpDict == 0) {
        free(g_ptGlbVar);
        g_ptGlbVar = 0;
        printf("NULL == g_ptGlbVar->fpDict;\n");
        return 0;
    }
    fseek(g_ptGlbVar->fpDict, 0x840, SEEK_SET);
    n = fread(&g_ptGlbVar->table1, 1, 3, g_ptGlbVar->fpDict);
    g_ptGlbVar->table1 += OX_BASE;
    if (n != 3) {
        fclose(g_ptGlbVar->fpDict);
        if (g_ptGlbVar) {
            free(g_ptGlbVar);
            g_ptGlbVar = 0;
        }
        printf("return ERC_ZIP_TABLE_OFFSET_READ_FAIL;\n");
        return 0;
    }
    fseek(g_ptGlbVar->fpDict, 0x843, SEEK_SET);
    n = fread(&g_ptGlbVar->table2, 1, 3, g_ptGlbVar->fpDict);
    g_ptGlbVar->table2 += OX_BASE;
    if (n != 3) {
        fclose(g_ptGlbVar->fpDict);
        if (g_ptGlbVar) {
            free(g_ptGlbVar);
            g_ptGlbVar = 0;
        }
        printf("return ERC_ZIP_TABLE_OFFSET_READ_FAIL;\n");
        return 0;
    }
    fseek(g_ptGlbVar->fpDict, 0x846, SEEK_SET);
    n = fread(&g_ptGlbVar->index, 1, 3, g_ptGlbVar->fpDict);
    g_ptGlbVar->index += OX_BASE + 3;
    if (n != 3) {
        fclose(g_ptGlbVar->fpDict);
        if (g_ptGlbVar) {
            free(g_ptGlbVar);
            g_ptGlbVar = 0;
        }
        printf("return ERC_INDEX_TABLE_OFFSET_READ_FAIL;\n");
        return 0;
    }
    fseek(g_ptGlbVar->fpDict, 0x849, SEEK_SET);
    n = fread(&g_ptGlbVar->data, 1, 4, g_ptGlbVar->fpDict);
    g_ptGlbVar->data += OX_BASE;
    if (n != 4) {
        fclose(g_ptGlbVar->fpDict);
        if (g_ptGlbVar) {
            free(g_ptGlbVar);
            g_ptGlbVar = 0;
        }
        printf("return ERC_MAIN_ADDR_SIZE_READ_FAIL;\n");
        return 0;
    }
    fseek(g_ptGlbVar->fpDict, 0x84d, SEEK_SET);
    n = fread(&g_ptGlbVar->attrs, 1, 4, g_ptGlbVar->fpDict);
    g_ptGlbVar->attrs += OX_BASE;
    if (n != 4) {
        fclose(g_ptGlbVar->fpDict);
        if (g_ptGlbVar) {
            free(g_ptGlbVar);
            g_ptGlbVar = 0;
        }
        printf("return ERC_MAIN_ADDR_SIZE_READ_FAIL;\n");
        return 0;
    }
    g_ptGlbVar->table1Size = g_ptGlbVar->table2 - g_ptGlbVar->table1;
    g_ptGlbVar->table1Data = malloc(g_ptGlbVar->table1Size + 1);
    if (g_ptGlbVar->table1Data == 0) {
        fclose(g_ptGlbVar->fpDict);
        if (g_ptGlbVar) {
            free(g_ptGlbVar);
            g_ptGlbVar = 0;
        }
        printf("return ERC_ALLOCMEM_FAIL;\n");
        return 0;
    }
    memset(g_ptGlbVar->table1Data, 0, g_ptGlbVar->table1Size + 1);
    fseek(g_ptGlbVar->fpDict, g_ptGlbVar->table1, SEEK_SET);
    n = fread(g_ptGlbVar->table1Data, 1, g_ptGlbVar->table1Size, g_ptGlbVar->fpDict);
    if (n != g_ptGlbVar->table1Size) {
        fclose(g_ptGlbVar->fpDict);
        if (g_ptGlbVar->table1Data) {
            free(g_ptGlbVar->table1Data);
            g_ptGlbVar->table1Data = 0;
        }
        if (g_ptGlbVar) {
            free(g_ptGlbVar);
            g_ptGlbVar = 0;
        }
        printf("return ERC_ZIP_TABLE_DATA_FAIL;\n");
        return 0;
    }
    g_ptGlbVar->table2Size = g_ptGlbVar->index - g_ptGlbVar->table2;
    g_ptGlbVar->table2Data = malloc(g_ptGlbVar->table2Size + 1);
    if (g_ptGlbVar->table2Data == 0) {
        fclose(g_ptGlbVar->fpDict);
        if (g_ptGlbVar) {
            free(g_ptGlbVar);
            g_ptGlbVar = 0;
        }
        printf("return ERC_ALLOCMEM_FAIL;\n");
        return 0;
    }
    memset(g_ptGlbVar->table2Data, 0, g_ptGlbVar->table2Size + 1);
    if (g_ptGlbVar->table2 != 0xffffff) {
        fseek(g_ptGlbVar->fpDict, g_ptGlbVar->table2, SEEK_SET);
        n = fread(g_ptGlbVar->table2Data, 1, g_ptGlbVar->table2Size, g_ptGlbVar->fpDict);
        if (n != g_ptGlbVar->table2Size) {
            fclose(g_ptGlbVar->fpDict);
            if (g_ptGlbVar->table2Data) {
                free(g_ptGlbVar->table2Data);
                g_ptGlbVar->table2Data = 0;
            }
            if (g_ptGlbVar) {
                free(g_ptGlbVar);
                g_ptGlbVar = 0;
            }
            printf("return ERC_ZIP_TABLE_DATA_FAIL;\n");
            return 0;
        }
    }
    OXGetWordCount();
    g_ptGlbVar->nodes1Count = OXLoadNodes(g_ptGlbVar->table1Data, &g_ptGlbVar->nodes1);
    g_ptGlbVar->nodes2Count = OXLoadNodes(g_ptGlbVar->table2Data, &g_ptGlbVar->nodes2);
    printf("engine init ok\n");
    return 1;
}

/* Reads the count again each time. */
unsigned int OXGetWordCount(void)
{
    if (g_ptGlbVar->fpDict == 0) {
        free(g_ptGlbVar);
        g_ptGlbVar = 0;
        printf("NULL == g_ptGlbVar->fpDict;\n");
        return 0;
    }
    fseek(g_ptGlbVar->fpDict, g_ptGlbVar->index - 3, SEEK_SET);
    if (fread(&g_ptGlbVar->count, 1, 3, g_ptGlbVar->fpDict) != 3) {
        fclose(g_ptGlbVar->fpDict);
        if (g_ptGlbVar) {
            free(g_ptGlbVar);
            g_ptGlbVar = 0;
        }
        printf("return ERC_HEADWORD_COUOX_READ_FAIL;\n");
        return 0;
    }
    return g_ptGlbVar->count;
}

/* Vendor quirk: the attribute position goes through a 10-byte buffer. */
// Residual, 16 lines: the place of the block that ends the headword.
int OXGetWordContentByIndex(unsigned int index, struct OXEntry *entry)
{
    struct OXRecord rec;
    char text[OX_ENTRY_SIZE];
    unsigned int addr;
    char *s;
    short n;
    unsigned int field;
    char ch;

    memset(&rec, 0, sizeof(rec));
    memset(text, 0, sizeof(text));
    memset(entry, 0, sizeof(*entry));
    if (index >= g_ptGlbVar->count)
        return 0;
    addr = OXGetEntryAddr(index);
    fseek(g_ptGlbVar->fpDict, addr, SEEK_SET);
    fread(&rec, 1, sizeof(rec), g_ptGlbVar->fpDict);
    OXDecodeText(rec.data, 10, text, rec.length[0] + rec.length[1] * 256);
    s = text;
    n = 0;
    field = 0;
    if (*s != 10 && *s != 0) {
        char num[10] = {0};

        while ((ch = *s) != 10 && ch != 0) {
            switch (field) {
            case 0:
                if (ch != 9) {
                    entry->word[n] = ch;
                    n++;
                } else {
                    entry->word[n] = 0;
                    n = 0;
                    field = 1;
                    s++;
                }
                break;
            case 1:
                if (ch != 1) {
                    num[n] = ch;
                    n++;
                } else {
                    num[n] = 0;
                    entry->attr = atoi(num);
                    n = 0;
                    field = 2;
                }
                break;
            case 2:
                if (ch != 9) {
                    entry->phonetic[n] = ch;
                    n++;
                } else {
                    entry->phonetic[n] = 0;
                    n = 0;
                    field = 3;
                }
                break;
            case 3:
                if (ch == 9) {
                    strcat(&entry->text[n], "<br>");
                    n += 4;
                    entry->text[n] = 0;
                    return 1;
                } else if (ch != 2) {
                    entry->text[n] = ch;
                    n++;
                }
                break;
            }
            s++;
        }
    }
    return 1;
}

/* The next entry (backward: the previous one) that matches a wildcard search,
   -1 if there is none; word, if it has room, gets its headword. Vendor quirk:
   the headword is copied without its NUL. */
// Residual, 41 lines: the vendor has separate branches for i + 1 and i - 1, this adds 1 or -1; the branch targets follow from that.
// The harness takes 29 of the 30 branch directions in the vendor's copy with the same output; the other one is the first search returning 0.
unsigned int OXFuzzySearchIndex(struct FuzzySearchContext *ctx, int backward, unsigned int size,
                                char *word)
{
    unsigned int index;
    unsigned int i;
    unsigned int len;
    char copy[255];
    char head[255];

    if (ctx == 0 || word == 0)
        return -1;
    if (ctx->current == 0) {
        if (OXSearchWordIndexByEnter(ctx->prefix, 0, &index) != 1)
            return -1;
    } else if (backward == 0) {
        index = ctx->current + 1;
    } else {
        index = ctx->current - 1;
    }
    i = index;
    while (1) {
        memset(head, 0, sizeof(head));
        if (OXGetWordByIndex(i, head, sizeof(head)) != 1)
            return -1;
        memset(copy, 0, sizeof(copy));
        OXConvertString(copy, head);
        if (StartsWith(copy, ctx->prefix) == 0) {
            ctx->end = 1;
            return -1;
        }
        if (FuzzyMatch(ctx, copy) != 0) {
            ctx->current = i;
            if (ctx->first == 0)
                ctx->first = i;
            if (backward == 0 && i > ctx->highest)
                ctx->total++;
            if (i > ctx->highest)
                ctx->highest = i;
            len = strlen(head);
            if (len <= size)
                memcpy(word, head, len);
            return i;
        }
        i += backward ? -1 : 1;
    }
}

/* Binary search for word, both sides as OXConvertString makes them. *index:
   the first entry with that headword, or where the search ended. flag 1:
   returns whether the word was found, else 1. */
int OXSearchWordIndexByEnter(const char *word, int flag, unsigned int *index)
{
    unsigned int lo;
    unsigned int hi;
    unsigned int prev;
    short r;
    unsigned int mid;
    char found;
    char head[OX_WORD_SIZE];
    char conv[OX_WORD_SIZE];
    char input[OX_WORD_SIZE];

    hi = g_ptGlbVar->count;
    memset(input, 0, sizeof(input));
    OXConvertString(input, word);
    found = 0;
    lo = 0;
    mid = 0;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        memset(head, 0, sizeof(head));
        memset(conv, 0, sizeof(conv));
        if (OXGetWordByIndex(mid, head, sizeof(head)) == 0)
            return 0;
        OXConvertString(conv, head);
        r = strcmp(conv, input);
        if (r == 0) {
            found = 1;
            while (mid != 0) {
                memset(head, 0, sizeof(head));
                memset(conv, 0, sizeof(conv));
                prev = mid;
                mid--;
                OXGetWordByIndex(mid, head, sizeof(head));
                OXConvertString(conv, head);
                r = strcmp(conv, input);
                if (r != 0) {
                    mid = prev;
                    break;
                }
            }
            goto out;
        }
        if (r < 0) {
            if (lo >= mid) {
                if (mid != g_ptGlbVar->count - 1)
                    mid++;
                break;
            }
            lo = mid;
        } else {
            if (mid >= hi)
                break;
            hi = mid;
        }
    }
out:
    *index = mid;
    if (flag != 1)
        found = 1;
    return found;
}

/* Reads an attribute into buf. Vendor quirk: the size is put together without
   parentheses, a + b << 8 + c << 16 + d << 24, so all of it is shifted out and
   nothing is read. */
int OXGetAttrDataByAddr(unsigned int addr, char *buf)
{
    unsigned char head[5] = {0};
    int size;

    if (addr == 0)
        return 0;
    fseek(g_ptGlbVar->fpDict, addr + g_ptGlbVar->attrs, SEEK_SET);
    fread(head, 1, 4, g_ptGlbVar->fpDict);
    size = head[0] + head[1] << 8 + head[2] << 16 + head[3] << 24;
    fseek(g_ptGlbVar->fpDict, addr + g_ptGlbVar->attrs + 4, SEEK_SET);
    fread(buf, 1, size, g_ptGlbVar->fpDict);
    return 1;
}

int OXGetWordByIndex(unsigned int index, char *buf, unsigned int size)
{
    if (size < OX_WORD_SIZE)
        return 0;
    {
        struct OXWordRecord rec = {{0}};
        unsigned int addr;

        if (index >= g_ptGlbVar->count)
            return 0;
        addr = OXGetEntryAddr(index);
        fseek(g_ptGlbVar->fpDict, addr, SEEK_SET);
        fread(&rec, 1, sizeof(rec), g_ptGlbVar->fpDict);
        OXDecodeText(rec.data, 9, buf, (unsigned char)rec.length[0] + (unsigned char)rec.length[1] * 256);
    }
    return 1;
}

/* The file position of an entry's record. */
static unsigned int OXGetEntryAddr(unsigned int index)
{
    unsigned int addr = 0;

    fseek(g_ptGlbVar->fpDict, g_ptGlbVar->index + index * 3, SEEK_SET);
    fread(&addr, 1, 3, g_ptGlbVar->fpDict);
    return g_ptGlbVar->data + addr;
}

/* Vendor quirk: if a list starts past the last entry, the count is 0; one
   that reaches the last entry ends there. */
unsigned short OXGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                    unsigned int size)
{
    struct OXWordRecord rec;
    unsigned int addr;
    unsigned short n;
    char *p;

    if (size < count * OX_WORD_SIZE)
        return 0;
    p = buf;
    n = 0;
    while (count--) {
        if (index >= g_ptGlbVar->count)
            return 0;
        addr = OXGetEntryAddr(index);
        memset(&rec, 0, sizeof(rec));
        fseek(g_ptGlbVar->fpDict, addr, SEEK_SET);
        fread(&rec, 1, sizeof(rec), g_ptGlbVar->fpDict);
        OXDecodeText(rec.data, 9, p, rec.length[0] + rec.length[1] * 256);
        n++;
        p += OX_WORD_SIZE;
        index++;
        if (index == g_ptGlbVar->count)
            break;
    }
    return n;
}

/* Makes the list of codes of a table; returns their number, 0 without
   memory. */
// Residual, 44 lines: 4 instructions, the order of two stores and a load; the rest are registers.
// The harness takes 28 of the 30 branch directions in the vendor's copy with the same output; the other two need a first offset of 0, which the loops have already skipped.
static int OXLoadNodes(const char *table, struct OXNode **nodes)
{
    const char *p;
    const char *q;
    struct OXNode *node;
    unsigned short offset;
    unsigned int first;
    int count;
    unsigned int k;
    unsigned char n;
    char length;

    p = table;
    first = 0;
    count = 0;
    for (;;) {
        if (p[0] != 0 || p[1] != 0) {
            offset = *(const unsigned short *)p;
            count += (unsigned char)table[offset];
            if (first == 0)
                first = offset;
            p += 2;
            if (p - table >= first && first != 0)
                break;
        } else {
            p += 2;
        }
    }
    *nodes = malloc(count * sizeof(**nodes));
    if (*nodes == 0)
        return 0;
    node = *nodes;
    p = table;
    first = 0;
    length = -1;
    do {
        length++;
        if (p[0] == 0 && p[1] == 0) {
            do {
                p += 2;
                length++;
            } while (p[0] == 0 && p[1] == 0);
        }
        offset = *(const unsigned short *)p;
        q = table + offset;
        if (first == 0)
            first = offset;
        n = *q;
        q++;
        for (k = 0; k < n; k++) {
            node->bits = (const unsigned char *)q;
            node->length = length;
            node->ch = q[4];
            q += 5;
            node++;
        }
        p += 2;
    } while (p - table < first || first == 0);
    return count;
}

/* The headword src in the form the input is compared with: small letters,
   without ' ( ) - . / [ ] ` ~, up to the first , or ;. Kana and other double
   bytes that stand for accented letters become the plain ones. */
// Residual, 33 lines: 4 instructions and the branch targets that follow: which of them fill the delay slots at the end of the loop.
void OXConvertString(char *dst, const char *src)
{
    unsigned char c;
    char *p = dst;

    while (*src) {
        c = *src;
        if (c >= 'A' && c <= 'Z') {
            *p = c + 32;
            p++;
        } else if ((c >= '\'' && c <= ')') || *src == '-' || *src == '.' || *src == '/' || *src == '['
                   || *src == ']' || *src == '`' || *src == '~') {
            src++;
            continue;
        } else if (*src == ',' || *src == ';') {
            *p = 0;
            return;
        } else if (c == 0xa5) {
            src++;
            switch ((unsigned char)*src) {
            case 0x42:
            case 0x43:
            case 0x44:
                *p = 'e';
                break;
            case 0x4c:
                *p = 'c';
                break;
            case 0x52:
                *p = 'n';
                break;
            case 0x57:
                *p = 'o';
                break;
            case 0x67:
            case 0x69:
                *p = 'a';
                break;
            }
            p++;
        } else if (c == 0xa2) {
            src++;
            *p = *src - 0x40;
            p++;
        } else if (c == 0xf8) {
            src++;
            *p = *src - 0x72;
            p++;
        } else {
            *p = *src;
            p++;
        }
        src++;
    }
}
