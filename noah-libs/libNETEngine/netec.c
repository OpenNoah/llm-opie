/*
 * netec.c: the engine of libNETEngine_EC.so, which reads English-Chinese
 * 专业词典 (prodic) *.dic files. Reconstructed from the vendor library
 * (code and data compile to the same bytes with the vendor's gcc 4.1.2 at
 * -O0 -g); vendor bugs are kept and marked "vendor bug".
 *
 * File layout (little-endian), as far as this engine reads it:
 *   0x00  struct ECHeader: "DIC", 0xff 0xfc, type 0x60, version text
 *         ("v1.00"), entry count
 *   0x10  five 24-bit offsets of the decoding tables (0xffffff: absent)
 *   0x20  a 32-bit offset per entry, then the entries' bit streams
 * An entry is a bit stream of prefix codes. A code table is a list of
 * records {length in bits, code bytes masked to the length, symbol}: 3 bytes
 * for codes of up to 8 bits, 4 for 9..16, 5 for 17..24 and 6 for 25..32,
 * ordered by length; 0xff ends the table. The headword is decoded with the
 * first table up to a 0x0d, the text with the fourth (the third while
 * between two '^'), up to a 0x00. Text bytes from 0x80 up are pairs that the
 * fifth table maps to the GBK pairs written out.
 *
 * Not netengine.h: ECNET_GetEntryByIndex returns a byte here, an int in the
 * CE engine and in netengine.h.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "nethelp.h"

void CENET_WipeScript(char *s);         /* libNETEngine_CE.so */
int EnsureDictInited(void);
int decode_dic(int index, char *hw, char *text, int full);

/* The first 16 bytes of the file (packed). */
struct ECHeader {
    char magic[3];              /* +0x0 "DIC" */
    unsigned char sig[2];       /* +0x3 0xff 0xfc */
    unsigned char type;         /* +0x5 0x60: English-Chinese */
    char version[6];            /* +0x6 "v1.00" */
    uint32_t count;             /* +0xc number of entries */
} __attribute__((packed));

/* The open dictionary (0x3d bytes, packed). The tables are read whole into
   memory; each runs from its offset to the next present one. */
struct ECDict {
    unsigned char inited;       /* +0x00 */
    FILE *fp;                   /* +0x01 */
    struct ECHeader hdr;        /* +0x05 */
    uint32_t off_head;          /* +0x15 headword code table */
    unsigned char *head;        /* +0x19 */
    uint32_t off_b;             /* +0x1d not used by the decoder */
    unsigned char *tab_b;       /* +0x21 */
    uint32_t off_quote;         /* +0x25 text code table between '^' marks */
    unsigned char *quote;       /* +0x29 */
    uint32_t off_text;          /* +0x2d text code table */
    unsigned char *text;        /* +0x31 */
    uint32_t off_pair;          /* +0x35 GBK pair table */
    unsigned char *pair;        /* +0x39 */
} __attribute__((packed));

/* The buffer of ECNET_GetEntryByIndex (struct NETEntry in netengine.h). */
struct ECEntry {
    char headword[0x1ff];
    char text[0x800];
};

/* A record of ECNET_GetWordlistByIndex (257 bytes, packed; the index is a
   bitfield, as the vendor declares it). */
struct ECWordlistItem {
    unsigned int index : 16;
    char headword[0xff];
} __attribute__((packed));

struct ECDict *ptDict = NULL;

static const unsigned char dic_type = 0x60;
static const char dic_magic[] = "DIC";
static const unsigned char dic_sig[2] = { 0xff, 0xfc };
/* mask[n]: the top n bits of a byte. */
static const unsigned char mask[9] = { 0x00, 0x80, 0xc0, 0xe0, 0xf0, 0xf8, 0xfc, 0xfe, 0xff };

static unsigned int SearchHeadword(const char *word, int nearest);
static int ReadHeadword(unsigned int index, unsigned int size, char *buf);

/* Opens file: 0 on success, 4 (NULL path or fopen failed), 2 (no memory),
   6 (read error), 5 (seek error) or 10 (not an English-Chinese file).
   1 and 3 (already open) cannot happen: ptDict is cleared first (vendor bug:
   a second call leaks the open dictionary). */
unsigned int ECNET_DictInit(const char *file)
{
    FILE *fp;
    int r;
    size_t n;
    size_t size;
    uint32_t first;

    ptDict = NULL;      /* vendor bug */
    fp = NULL;
    r = 0;
    n = 0;
    size = 0;
    first = 0;
    if (ptDict != NULL) {
        if (ptDict->inited)
            return 1;
        else
            return 3;
    }
    if (file == NULL)
        return 4;
    fp = fopen(file, "rb");
    if (fp == NULL) {
        printf("ECNET_DictInit:file open error:%s.\n", file);
        return 4;
    }
    ptDict = malloc(sizeof(*ptDict));
    if (ptDict == NULL) {
        puts("ECNET_DictInit:out of memory");
        return 2;
    }
    memset(ptDict, 0, sizeof(*ptDict));
    ptDict->fp = fp;
    n = fread(&ptDict->hdr, 1, sizeof(ptDict->hdr), fp);
    if (n != sizeof(ptDict->hdr)) {
        fclose(fp);
        free(ptDict);
        ptDict = NULL;
        puts("ECNET_DictInit file type error  1.");
        return 6;
    }
    if (memcmp(ptDict->hdr.magic, dic_magic, 3) || ptDict->hdr.type != dic_type ||
        memcmp(dic_sig, ptDict->hdr.sig, 2)) {
        fclose(fp);
        free(ptDict);
        ptDict = NULL;
        puts("ECNET_DictInit:file type error  2.");
        return 10;
    }
    /* The 24-bit offsets are read into the low bytes of 32-bit fields
       (little-endian). */
    n = fread(&ptDict->off_head, 1, 3, fp);
    if (n != 3) {
        fclose(fp);
        free(ptDict);
        ptDict = NULL;
        puts("ECNET_DictInit file type error   3.");
        return 6;
    }
    n = fread(&ptDict->off_b, 1, 3, fp);
    if (n != 3) {
        fclose(fp);
        free(ptDict);
        ptDict = NULL;
        puts("ECNET_DictInit file type error  4.");
        return 6;
    }
    n = fread(&ptDict->off_quote, 1, 3, fp);
    if (n != 3) {
        fclose(fp);
        free(ptDict);
        ptDict = NULL;
        puts("ECNET_DictInit file type error  5.");
        return 6;
    }
    n = fread(&ptDict->off_text, 1, 3, fp);
    if (n != 3) {
        fclose(fp);
        free(ptDict);
        ptDict = NULL;
        puts("ECNET_DictInit file type error  6.");
        return 6;
    }
    n = fread(&ptDict->off_pair, 1, 3, fp);
    if (n != 3) {
        fclose(fp);
        free(ptDict);
        ptDict = NULL;
        puts("ECNET_DictInit file type error  7.");
        return 6;
    }
    r = fseek(fp, 0x20, SEEK_SET);
    if (r != 0) {
        fclose(ptDict->fp);
        free(ptDict);
        ptDict = NULL;
        puts("ECNET_DictInit file type error  8.");
        return 5;
    }
    n = fread(&first, 1, 4, fp);
    if (n != 4) {
        fclose(fp);
        free(ptDict);
        ptDict = NULL;
        puts("ECNET_DictInit file type error  7.");
        return 6;
    }
    if (ptDict->off_head != 0xffffff) {
        r = fseek(fp, ptDict->off_head, SEEK_SET);
        if (r != 0) {
            fclose(ptDict->fp);
            free(ptDict);
            ptDict = NULL;
            puts("ECNET_DictInit file type error  8.");
            return 5;
        }
        if (ptDict->off_b == 0xffffff)
            size = ptDict->off_text - ptDict->off_head;
        else
            size = ptDict->off_b - ptDict->off_head;
        if (size != 0) {
            ptDict->head = malloc(size);
            n = fread(ptDict->head, 1, size, fp);
            if (n != size) {
                fclose(fp);
                free(ptDict->head);
                free(ptDict);
                ptDict = NULL;
                puts("ECNET_DictInit file type error  9.");
                return 6;
            }
        }
    }
    if (ptDict->off_b != 0xffffff) {
        r = fseek(fp, ptDict->off_b, SEEK_SET);
        if (r != 0) {
            fclose(ptDict->fp);
            free(ptDict->head);
            free(ptDict);
            ptDict = NULL;
            puts("ECNET_DictInit file type error  10.");
            return 5;
        }
        size = ptDict->off_quote - ptDict->off_b;
        if (size != 0) {
            ptDict->tab_b = malloc(size);
            n = fread(ptDict->tab_b, 1, size, fp);
            if (n != size) {
                fclose(fp);
                free(ptDict->head);
                free(ptDict->tab_b);
                free(ptDict);
                ptDict = NULL;
                puts("ECNET_DictInit file type error  11.");
                return 6;
            }
        }
    }
    if (ptDict->off_quote != 0xffffff) {
        r = fseek(fp, ptDict->off_quote, SEEK_SET);
        if (r != 0) {
            fclose(ptDict->fp);
            free(ptDict->head);
            free(ptDict->tab_b);
            free(ptDict->text);
            free(ptDict);
            ptDict = NULL;
            puts("ECNET_DictInit file type error  14.");
            return 5;
        }
        size = ptDict->off_text - ptDict->off_quote;
        if (size != 0) {
            ptDict->quote = malloc(size);
            n = fread(ptDict->quote, 1, size, fp);
            if (n != size) {
                fclose(fp);
                free(ptDict->head);
                free(ptDict->tab_b);
                free(ptDict->text);
                free(ptDict->quote);
                free(ptDict);
                ptDict = NULL;
                puts("ECNET_DictInit file type error  15.");
                return 6;
            }
        }
    }
    if (ptDict->off_text != 0xffffff) {
        r = fseek(fp, ptDict->off_text, SEEK_SET);
        if (r != 0) {
            fclose(ptDict->fp);
            free(ptDict->head);
            free(ptDict->tab_b);
            free(ptDict);
            ptDict = NULL;
            puts("ECNET_DictInit file type error  12.");
            return 5;
        }
        size = ptDict->off_pair - ptDict->off_text;
        if (size != 0) {
            ptDict->text = malloc(size);
            n = fread(ptDict->text, 1, size, fp);
            if (n != size) {
                fclose(fp);
                free(ptDict->head);
                free(ptDict->tab_b);
                free(ptDict->text);
                free(ptDict);
                ptDict = NULL;
                puts("ECNET_DictInit file type error  13.");
                return 6;
            }
        }
    }
    if (ptDict->off_pair != 0xffffff) {
        r = fseek(fp, ptDict->off_pair, SEEK_SET);
        if (r != 0) {
            fclose(ptDict->fp);
            free(ptDict->head);
            free(ptDict->tab_b);
            free(ptDict->text);
            free(ptDict->quote);
            free(ptDict);
            ptDict = NULL;
            puts("ECNET_DictInit file type error  16.");
            return 5;
        }
        /* vendor bug: sized from the quote table's offset, not off_pair
           (reads past the pair table into the entry data) */
        size = first - ptDict->off_quote;
        if (size != 0) {
            ptDict->pair = malloc(size);
            n = fread(ptDict->pair, 1, size, fp);
            if (n != size) {
                fclose(fp);
                free(ptDict->head);
                free(ptDict->tab_b);
                free(ptDict->text);
                free(ptDict->quote);
                free(ptDict->pair);
                free(ptDict);
                ptDict = NULL;
                puts("ECNET_DictInit file type error  16.");
                return 6;
            }
        }
    }
    ptDict->inited = 1;
    return 0;
}

/* Closes the dictionary: 0 (also when none is open), 3 (not initialised)
   or 8 (fclose failed; everything is freed anyway). */
int ECNET_DictFinal(void)
{
    int r;

    if (ptDict != NULL) {
        if (ptDict->inited) {
            r = fclose(ptDict->fp);
            if (r != 0) {
                if (ptDict->head != NULL) {
                    free(ptDict->head);
                    ptDict->head = NULL;
                }
                if (ptDict->tab_b != NULL) {
                    free(ptDict->tab_b);
                    ptDict->tab_b = NULL;
                }
                if (ptDict->text != NULL) {
                    free(ptDict->text);
                    ptDict->text = NULL;
                }
                if (ptDict->quote != NULL) {
                    free(ptDict->quote);
                    ptDict->quote = NULL;
                }
                if (ptDict->pair != NULL) {
                    free(ptDict->pair);
                    ptDict->pair = NULL;
                }
                free(ptDict);
                ptDict = NULL;
                perror("ECNET_DictFinal:fclose");
                return 8;
            }
            if (ptDict->head != NULL) {
                free(ptDict->head);
                ptDict->head = NULL;
            }
            if (ptDict->tab_b != NULL) {
                free(ptDict->tab_b);
                ptDict->tab_b = NULL;
            }
            if (ptDict->text != NULL) {
                free(ptDict->text);
                ptDict->text = NULL;
            }
            if (ptDict->quote != NULL) {
                free(ptDict->quote);
                ptDict->quote = NULL;
            }
            if (ptDict->pair != NULL) {
                free(ptDict->pair);
                ptDict->pair = NULL;
            }
            free(ptDict);
            ptDict = NULL;
            return 0;
        } else
            return 3;
    } else
        return 0;
}

/* Number of entries, 0 when nothing is open. */
unsigned int ECNET_GetEntryCount(void)
{
    if (ptDict == NULL)
        return 0;
    return ptDict->hdr.count;
}

/* Headword of an entry: its length, 0 if index > count, -1 on failure. */
int ECNET_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf)
{
    unsigned int count;

    count = ECNET_GetEntryCount();
    if (index > count)
        return 0;
    return ReadHeadword(index, size, buf);
}

/* vendor bug: no return statement; the caller gets the search result, left
   in the return register by SearchHeadword. */
unsigned int ECNET_GetEntryIndexByHeadword(const char *word, int nearest)
{
#if __GNUC__ > 4 || defined(__clang__)
    return SearchHeadword(word, nearest);
#else
    SearchHeadword(word, nearest);
#endif
}

int ECNET_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int count,
                             unsigned int size, char *buf)
{
    unsigned int start;
    unsigned int end;
    unsigned int i;
    int r;
    int n;

    if (!EnsureDictInited())
        return 0;
    if (buf == NULL)
        return 0;
    if (size < before + count + 1)      /* vendor bug: bytes against records */
        return 0;
    if (index <= before)
        start = 0;
    else
        start = index - before;
    end = index + count;
    i = ECNET_GetEntryCount();
    if (end > i)
        end = i;
    if (start > end)
        start = end;
    memset(buf, 0, size);
    n = 0;
    for (i = start; i < end; i++) {
        r = ECNET_GetHeadwordByIndex(i, 0xff, ((struct ECWordlistItem *)buf)[i - start].headword);
        ((struct ECWordlistItem *)buf)[i - start].index = i;
        if (r == 0)
            break;
        n++;
    }
    return n;
}

/* Meant to cut s at a 0xa2 'r'/'s'/'t' script mark. vendor bug: compares
   the 0xa2 byte itself with the letters, so it never changes s. */
void ECNET_WipeScript(char *s)
{
    static const char marks[] = "rst";

    if (s != NULL) {
        int len = strlen(s);
        unsigned char c = 0;
        int i = 0;

        for (i = 0; i < len; i++) {
            c = s[i];
            if (c == 0xa2 && (c == marks[0] || c == marks[1] || c == marks[2])) {
                s[i] = 0;
                if (len - 1 != i)
                    s[i + 1] = 0;
            }
        }
    }
}

/* Binary search (see ECNET_GetEntryIndexByHeadword in netengine.h). */
static unsigned int SearchHeadword(const char *word, int nearest)
{
    unsigned int lo = 0;
    unsigned int hi = -1;
    unsigned int mid = 0;
    int cmp = 0;
    char buf[0xff] = "";
    int r = 0;
    unsigned int last = 0;
    unsigned int found = 0;
    unsigned int j = 0;

    last = ECNET_GetEntryCount() - 1;
    hi = last;
    while (lo <= hi) {
        mid = (lo + hi) >> 1;
        memset(buf, 0, sizeof(buf));
        r = ReadHeadword(mid, 0xff, buf);
        if (r == -1)
            return -1;
        ECNET_WipeScript(buf);
        cmp = StrCmpIgnoreCase(word, buf);
        if (cmp == 0) {
            /* Walk back to the first equal headword. */
            j = mid;
            while (j != 0) {
                r = ReadHeadword(j, 0xff, buf);
                if (r == 0)
                    break;
                CENET_WipeScript(buf);
                cmp = StrCmpIgnoreCase(word, buf);
                if (cmp != 0)
                    break;
                found = j;
                j--;
            }
            if (found != 0)
                return found;
            return mid;
        }
        if (cmp < 0) {
            if (mid == 0)
                break;
            hi = mid - 1;
        } else if (cmp > 0) {
            lo = mid + 1;
        }
    }
    if (nearest == 1) {
        if (cmp < 0 || mid == last)
            return mid;
        return mid + 1;
    }
    return -1;
}

/* 1 if a dictionary is open and initialised. */
int EnsureDictInited(void)
{
    if (ptDict == NULL || !ptDict->inited)
        return 0;
    return 1;
}

/* Decodes the headword of an entry into buf: its length, or -1. size is
   not used, and buf is not checked: a NULL buf is written to (the CE
   engine returns 0 instead). */
static int ReadHeadword(unsigned int index, unsigned int size, char *buf)
{
    int r;

    if (!EnsureDictInited())
        return -1;
    r = decode_dic(index, buf, NULL, 0);
    if (r != 1)
        return -1;
    return strlen(buf);
}

/* Headword and text of an entry into buf (a struct NETEntry): 1 on
   success, else 0. */
unsigned char ECNET_GetEntryByIndex(unsigned int index, struct ECEntry *buf)
{
    unsigned char ok = 0;
    int r;

    memset(buf, 0, sizeof(*buf));
    r = decode_dic(index, buf->headword, buf->text, 1);
    if (r == 1)
        ok = 1;
    return ok;
}

/* Decodes entry index: the headword into hw, then, if full, the text into
   text. 1 on success, 0 on a bad code. Reads at most 4096 bytes of the
   entry; nothing bounds hw or text. */
int decode_dic(int index, char *hw, char *text, int full)
{
    unsigned char *table;
    unsigned char *p;
    FILE *fp;
    char *t;
    int state;
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned char ch;
    int shift;
    int bitpos;
    int found;
    int k;
    unsigned char data[0x1000];
    uint32_t off;

    fp = ptDict->fp;
    off = index * 4 + 0x20;
    fseek(fp, off, SEEK_SET);
    fread(&off, 4, 1, fp);
    fseek(fp, off, SEEK_SET);
    fread(data, 0x1000, 1, fp);
    shift = 0;
    bitpos = 0;
    state = 0;
    table = ptDict->head;
    p = data;
    t = text;
    do {
        /* The next 32 bits from bit bitpos. */
        b0 = p[0];
        b1 = p[1];
        b2 = p[2];
        b3 = p[3];
        for (; shift != 0; shift--) {
            b0 = b0 << 1;
            ch = b1 & 0x80;
            if (ch != 0)
                b0 = b0 | 1;
            b1 = b1 << 1;
            ch = b2 & 0x80;
            if (ch != 0)
                b1 = b1 | 1;
            b2 = b2 << 1;
            ch = b3 & 0x80;
            if (ch != 0)
                b2 = b2 | 1;
            b3 = b3 << 1;
        }

        /* Look the code up: a record matches when its code equals the
           first table[0] bits. */
        found = 0;
        for (; *table < 9; table += 3) {
            ch = mask[*table] & b0;
            if (ch == table[1]) {
                ch = table[2];
                found = 1;
                bitpos = bitpos + *table;
                break;
            }
        }
        if (*table == 0xff)
            return 0;
        for (; found == 0 && *table < 17; table += 4) {
            if (b0 == table[1]) {
                ch = mask[*table - 8] & b1;
                if (ch == table[2]) {
                    ch = table[3];
                    found = 2;
                    bitpos = bitpos + *table;
                    break;
                }
            }
        }
        if (*table == 0xff)
            return 0;
        for (; found == 0 && *table < 25; table += 5) {
            if (b0 == table[1] && b1 == table[2]) {
                ch = mask[*table - 16] & b2;
                if (ch == table[3]) {
                    ch = table[4];
                    found = 3;
                    bitpos = bitpos + *table;
                    break;
                }
            }
        }
        if (*table == 0xff)
            return 0;
        for (; found == 0 && *table < 33; table += 6) {
            if (b0 == table[1] && b1 == table[2] && b2 == table[3]) {
                ch = mask[*table - 24] & b3;
                if (ch == table[4]) {
                    ch = table[5];
                    found = 4;
                    bitpos = bitpos + *table;
                    break;
                }
            }
        }
        if (found == 0)
            return 0;
        p = data;
        p += bitpos / 8;
        shift = bitpos % 8;

        switch (state) {
        case 0:         /* headword */
            if (ch == 0x0d) {
                *hw = 0;
                if (full == 0)
                    return 1;
                table = ptDict->head;
                state = 1;
            } else {
                *hw = ch;
                hw++;
                table = ptDict->head;
            }
            break;
        case 1:         /* up to the text */
            if (ch == 0x0d) {
                state = 2;
                table = ptDict->text;
            }
            break;
        case 2:         /* text */
            if (ch == 0) {
                *text = 0;
                *text = 0;
                text++;
                found = 100;
            } else if (ch == '^') {
                table = ptDict->quote;
                state = 3;
            } else {
                *text = ch;
                text++;
                table = ptDict->text;
            }
            break;
        case 3:         /* text between '^' marks */
            if (ch == 0) {
                *text = 0;
                text++;
                *text = 0;
                found = 100;
            } else if (ch == '^') {
                table = ptDict->text;
                state = 2;
            } else {
                *text = ch;
                text++;
                table = ptDict->quote;
            }
            break;
        }
    } while (found != 100);

    /* Map the text's byte pairs from 0x80 up through the pair table: its
       first byte is the row length, then two bytes per pair. */
    while (*t != 0) {
        if (*t < 0) {
            k = (unsigned char)*t;
            k = k - 0x80;
            k = k * *ptDict->pair;
            k = (unsigned char)t[1] + k - 0x80;
            k = k * 2;
            *t = ptDict->pair[k + 1];
            t++;
            *t = ptDict->pair[k + 2];
            t++;
        } else
            t++;
    }
    return 1;
}
