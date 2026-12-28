// The full text search (see gram.h).

#include "yccanswermainform.h"  // not needed; with it the compiler makes the same code as the vendor's
#include <string.h>
#include <math.h>
#include "yccfileread.h"
#include "ycctestmain.h"        // not needed; with it the compiler makes the same code as the vendor's
#include <stdlib.h>
#include "gram.h"
#include "tqcrypt.h"
#include "ycclookparse.h"       // not needed; with it the compiler makes the same code as the vendor's
#include <iostream>
#include <qpixmap.h>            // not needed; with it the compiler makes the same code as the vendor's
#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_PORT
#define fopen(file, mode) fopen(NOAH_PATH_C(file), mode)
#endif

#define NAME_BLOCK 1000             // the names are read in such pieces

#ifndef __mips__
// Vendor: nothing stops a damaged package from reading and writing past the buffers.
#define BUF_SIZE 20000              // of gram->buf, at least
static unsigned long s_srcLen;      // of the packed text
static unsigned int s_tabLen;       // of the Huffman table
#endif

int _SearchKey(GRAM *gram, WORD_LIST *list, char *found, int size);
int _SearchOneKey(GRAM *gram, unsigned char *key, unsigned char *bits);
void _strlow(unsigned char *str);
int _GramDecode(GRAM *gram, unsigned char *src, unsigned char *dst, int write);
int _unzip_byte(unsigned char *tab, unsigned char *src, unsigned long *bit);
int _SearchChar(GRAM *gram, char *ch);
int _LoadGramByPos_Ex(GRAM *gram, unsigned char *bits, int num);
int _LoadGramByPos(GRAM *gram, unsigned char *bits, int num);
void _SplitWord(WORD_LIST *list, const char *text);

#define GET2(i) (buf[i] + (buf[i + 1] << 8))
#define GET3(i) (buf[i] + (buf[i + 1] << 8) + (buf[i + 2] << 16))
#define GET4(i) (buf[i] + (buf[i + 1] << 8) + (buf[i + 2] << 16) + (buf[i + 3] << 24))

GramHandle GramOpen(const char *file, int param)
{
    unsigned long len = 0;
    unsigned char buf[800];
    FILE *fp;

    GRAM *gram = (GRAM *)malloc(sizeof(GRAM));
    if (gram == NULL)
        return 0;
    memset(gram, 0, sizeof(GRAM));
    gram->param = param;
    gram->fpA = fopen(file, "rb");
    if (gram->fpA == NULL) {
        free(gram);
        return 0;
    }
    gram->fpB = fopen(file, "rb");
    if (gram->fpB == NULL) {
        fclose(gram->fpA);
        free(gram);
        return 0;
    }
    fseek(gram->fpA, 0, SEEK_SET);
    fread(buf, 8, 1, gram->fpA);
    buf[8] = 0;
    if (strcmp((char *)buf, "Grarssl") != 0) {
        fclose(gram->fpA);
        fclose(gram->fpB);
        free(gram);
        return 0;
    }
    fp = fopen(file, "rb");
    if (fp == NULL) {
        fclose(gram->fpA);
        fclose(gram->fpB);
        free(gram);
        return 0;
    }
    memset(buf, 0, sizeof(buf));
    if (!yccFR.derypt_index(fp, (int (*)(void *, unsigned long, unsigned long, unsigned char *, unsigned int *))noahReadDiy, &len, buf)) {
        fclose(gram->fpA);
        fclose(gram->fpB);
        fclose(fp);
        free(gram);
        return 0;
    }
    fclose(fp);
    gram->huf1Offset = GET3(0) + 64;
    if (gram->huf1Offset != 192) {
        fclose(gram->fpA);
        fclose(gram->fpB);
        free(gram);
        return 0;
    }
    gram->hufLen[0] = GET2(3);
    gram->huf[0] = (unsigned char *)malloc(gram->hufLen[0] + 1024);
    if (gram->huf[0] == NULL) {
        fclose(gram->fpA);
        fclose(gram->fpB);
        free(gram);
        return 0;
    }
    memset(gram->huf[0], 0, gram->hufLen[0] + 1024);
    gram->huf2Offset = GET3(5) + 64;
    gram->hufLen[1] = GET2(8);
    gram->huf[1] = (unsigned char *)malloc(gram->hufLen[1] + 1024);
    if (gram->huf[1] == NULL) {
        fclose(gram->fpA);
        fclose(gram->fpB);
        free(gram->huf[0]);
        free(gram);
        return 0;
    }
    memset(gram->huf[1], 0, gram->hufLen[1] + 1024);
    gram->order = GET4(48);
    gram->unused16 = GET2(52);
    gram->flag = buf[54];
    gram->dir = GET4(56) + 64;
    gram->text = GET4(60) + 64;
    gram->question[0] = GET4(64) + 64;
    gram->question[1] = GET4(68) + 64;
    gram->starts = GET4(72) + 64;
    gram->chars = GET4(76) + 64;
    gram->names = GET4(80) + 64;
    gram->testId[0] = GET4(84) + 64;
    gram->testId[1] = GET4(88) + 64;
    gram->test = GET4(92) + 64;
    fseek(gram->fpA, gram->text, SEEK_SET);
    fread(&gram->num, 4, 1, gram->fpA);
    int row = (int)sqrt((float)gram->num);
    if (row * row < gram->num)
        row++;
    gram->rowBytes = (row + 7) >> 3;
    gram->bytes = (gram->num + 7) >> 3;
    gram->bits = (unsigned char *)malloc(gram->bytes + gram->rowBytes);
    memset(gram->bits, 0, gram->bytes + gram->rowBytes);
    if (gram->bits == NULL) {
        fclose(gram->fpA);
        fclose(gram->fpB);
        free(gram->huf[0]);
        free(gram->huf[1]);
        free(gram);
        return 0;
    }
    if (gram->bytes + gram->rowBytes > 20000) {
        gram->buf = (unsigned char *)malloc(gram->bytes + gram->rowBytes);
        memset(gram->buf, 0, gram->bytes + gram->rowBytes);
    } else {
        gram->buf = (unsigned char *)malloc(20000);
        memset(gram->buf, 0, 20000);
    }
    if (gram->buf == NULL) {
        fclose(gram->fpA);
        fclose(gram->fpB);
        free(gram->bits);
        free(gram->huf[0]);
        free(gram->huf[1]);
        free(gram);
        return 0;
    }
    unsigned char *huf = gram->buf;
    fp = fopen(file, "rb");
    if (fp == NULL) {
        fclose(gram->fpA);
        fclose(gram->fpB);
        free(gram->bits);
        free(gram->huf[0]);
        free(gram->huf[1]);
        free(gram);
        return 0;
    }
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);
    if (!encyclopedical_decypt_hfm(fp, noahReadDiy, (void *)size, huf)) {
        fclose(gram->fpA);
        fclose(gram->fpB);
        fclose(fp);
        free(gram->bits);
        free(gram->huf[0]);
        free(gram->huf[1]);
        free(gram);
        return 0;
    }
    fclose(fp);
#ifndef __mips__
    if (gram->hufLen[0] + gram->hufLen[1] > BUF_SIZE) {     // vendor: no check
        fclose(gram->fpA);
        fclose(gram->fpB);
        free(gram->bits);
        free(gram->buf);
        free(gram->huf[0]);
        free(gram->huf[1]);
        free(gram);
        return 0;
    }
#endif
    memcpy(gram->huf[0], huf, gram->hufLen[0]);
    memcpy(gram->huf[1], huf + gram->hufLen[0], gram->hufLen[1]);
    gram->posMax = 10000;
    gram->startMax = 2000;
#ifdef __mips__
    return (int)gram;
#else
    return gram;
#endif
}

/* Where the places of a character are; 0: it does not occur */
int _SearchChar(GRAM *gram, char *ch)
{
    unsigned char *p = (unsigned char *)ch;
    int index;
    int pos;
    if (p == NULL)
        return 0;
    if (p[1] == 0)
        index = p[0];
    else
        index = (p[0] - 0x80) * 192 + (p[1] + 0x40);
    pos = gram->chars + 4 + index * 4;
    fseek(gram->fpB, pos, SEEK_SET);
    fread(&pos, 4, 1, gram->fpB);
    if (pos == 0)
        return 0;
    return pos + gram->chars;
}

/* The texts with one word: the places of its characters, one after the other */
int _SearchOneKey(GRAM *gram, unsigned char *key, unsigned char *bits)
{
    int numA = 0;
    int numB = 0;
    char chA[3];
    char chB[3];
    int i;
    int more = 0;
    int len;
    int n = 0;
    int a, b, ia, ib;
    int pos;

    chA[2] = 0;
    chB[2] = 0;
    memset(bits, 0, gram->bytes);
    len = strlen((char *)key);
    _strlow(key);
    if (key[0] & 0x80) {
        chA[0] = key[0];
        chA[1] = key[1];
        i = 2;
    } else {
        chA[0] = key[0];
        chA[1] = 0;
        i = 1;
    }
    pos = _SearchChar(gram, chA);
    if (pos <= 0)
        return 0;
    fseek(gram->fpA, pos, SEEK_SET);
    fread(&numA, 4, 1, gram->fpA);
    fread(gram->bufA, sizeof(gram->bufA), 1, gram->fpA);
    ia = 0;
    while (key[i] != 0 && i < len) {
        if (key[i] & 0x80) {
            chB[0] = key[i];
            chB[1] = key[i + 1];
            i++;
        } else {
            chB[0] = key[i];
            chB[1] = 0;
        }
        pos = _SearchChar(gram, chB);
        if (pos <= 0)
            return 0;
        fseek(gram->fpB, pos, SEEK_SET);
        fread(&numB, 4, 1, gram->fpB);
        fread(gram->bufB, sizeof(gram->bufB), 1, gram->fpB);
        if (!more) {
            a = gram->bufA[ia++];
            if (ia == 256) {
                fread(gram->bufA, sizeof(gram->bufA), 1, gram->fpA);
                ia = 0;
            }
            n = 0;
            b = gram->bufB[0];
            ib = 1;
            while (numA > 0 && numB > 0) {
                if (b <= a) {
                    b = gram->bufB[ib++];
                    if (ib == 256) {
                        fread(gram->bufB, sizeof(gram->bufB), 1, gram->fpB);
                        ib = 0;
                    }
                    numB--;
                } else if (b == a + 1) {
                    if (n < gram->posMax) {
                        gram->pos[n] = b;
                        n++;
                    }
                    a = gram->bufA[ia++];
                    if (ia == 256) {
                        fread(gram->bufA, sizeof(gram->bufA), 1, gram->fpA);
                        ia = 0;
                    }
                    b = gram->bufB[ib++];
                    if (ib == 256) {
                        fread(gram->bufB, sizeof(gram->bufB), 1, gram->fpB);
                        ib = 0;
                    }
                    numA--;
                    numB--;
                } else {
                    a = gram->bufA[ia++];
                    if (ia == 256) {
                        fread(gram->bufA, sizeof(gram->bufA), 1, gram->fpA);
                        ia = 0;
                    }
                    numA--;
                }
            }
            more = 1;
            if (n == 0)
                return n;
        } else if (more == 1) {
            int k;
            b = gram->bufB[0];
            ib = 1;
            a = gram->pos[0];
            k = 1;
            numA = n;
            n = 0;
            while (numA > 0 && numB > 0) {
                if (b <= a) {
                    b = gram->bufB[ib++];
                    if (ib == 256) {
                        fread(gram->bufB, sizeof(gram->bufB), 1, gram->fpB);
                        ib = 0;
                    }
                    numB--;
                } else if (b == a + 1) {
                    gram->pos[n] = b;
                    n++;
                    a = gram->pos[k++];
                    b = gram->bufB[ib++];
                    if (ib == 256) {
                        fread(gram->bufB, sizeof(gram->bufB), 1, gram->fpB);
                        ib = 0;
                    }
                    numA--;
                    numB--;
                } else {
                    a = gram->pos[k++];
                    numA--;
                }
            }
            if (n == 0)
                return n;
        }
        i++;
    }
    if (more == 0) {
        n = numA;
        fseek(gram->fpA, pos + 4, SEEK_SET);
        _LoadGramByPos_Ex(gram, bits, n);
    } else {
        _LoadGramByPos(gram, bits, n);
    }
    return n;
}

/* The texts with all the words that occur at all; the others are left out */
int _SearchKey(GRAM *gram, WORD_LIST *list, char *found, int size)
{
    int n = 0;
    int ok = 0;
    if (list->num == 0)
        return -1;
    for (int i = 0; i < list->num; i++) {
        int num = _SearchOneKey(gram, (unsigned char *)list->word[i], gram->buf);
        int len = strlen(list->word[i]);
        if (n + len < size && num > 0) {
            strcpy(found + n, list->word[i]);
            n += len;
            found[n] = ' ';
            n++;
        }
        if (num > 0) {
            unsigned char *p = gram->bits;
            unsigned char *q = gram->buf;
            for (int j = 0; j < gram->bytes; j++)
                *p++ &= *q++;
            ok = 1;
        }
    }
    if (!ok)
        memset(gram->bits, 0, gram->bytes);
    if (n < size)
        found[n] = 0;
    return 0;
}

/* The texts of the places in the file */
int _LoadGramByPos_Ex(GRAM *gram, unsigned char *bits, int num)
{
    int left;
    int n, m;
    int base = 0;
    int i = 0;
    int j = 0;
    fseek(gram->fpB, gram->starts, SEEK_SET);
    fread(&left, 4, 1, gram->fpB);
    n = left < gram->startMax ? left : gram->startMax;
    left -= n;
    fread(gram->start, n * 4, 1, gram->fpB);
    if (num == 0)
        return -1;
    m = num > gram->posMax ? gram->posMax : num;
    fread(gram->pos, m * 4, 1, gram->fpA);
    num -= m;
    while (1) {
        if (gram->pos[j] < gram->start[i]) {
            int id = base + i - 1;
#ifndef __mips__
            if (id >= 0 && id < gram->bytes * 8)        // vendor: no check
#endif
            bits[id >> 3] |= 0x80 >> (id & 7);
            j++;
            if (j >= m) {
                if (num == 0)
                    return 1;
                m = num > gram->posMax ? gram->posMax : num;
                fread(gram->pos, m * 4, 1, gram->fpA);
                num -= m;
                j = 0;
            }
        } else {
            i++;
            if (i >= n) {
                if (left <= 0)
                    break;
                base += n;
                n = left > gram->startMax ? gram->startMax : left;
                left -= n;
                fread(gram->start, n * 4, 1, gram->fpB);
                i = 0;
            }
        }
    }
    return -1;
}

void _strlow(unsigned char *str)
{
    int len = strlen((char *)str);
    for (int i = 0; i < len; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z')
            str[i] += 'a' - 'A';
    }
}

/* The texts of the places in pos */
int _LoadGramByPos(GRAM *gram, unsigned char *bits, int num)
{
    int left;
    int n;
    int base = 0;
    int i = 0;
    int j = 0;
    fseek(gram->fpB, gram->starts, SEEK_SET);
    fread(&left, 4, 1, gram->fpB);
    n = left < gram->startMax ? left : gram->startMax;
    left -= n;
    fread(gram->start, n * 4, 1, gram->fpB);
    while (j < num) {
        if (gram->pos[j] < gram->start[i]) {
            int id = base + i - 1;
#ifndef __mips__
            if (id >= 0 && id < gram->bytes * 8)        // vendor: no check
#endif
            bits[id >> 3] |= 0x80 >> (id & 7);
            j++;
        } else {
            i++;
            if (i >= n) {
                base += n;
                if (left <= 0)
                    return -1;
                n = left > gram->startMax ? gram->startMax : left;
                left -= n;
                fread(gram->start, n * 4, 1, gram->fpB);
                i = 0;
            }
        }
    }
    return 1;
}

int GramSearch(GramHandle handle, GramParam *param)
{
    static const unsigned char s_last[8] = { 0xff, 0x80, 0xc0, 0xe0, 0xf0, 0xf8, 0xfc, 0xfe };         // of the last byte
    static const unsigned char s_count[16] = { 0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4 };       // bits in half a byte
    GRAM *gram = (GRAM *)handle;
    WORD_LIST *list;
    if (!GRAM_IS_OPEN(handle) || param == NULL)
        return 0;
    if (param->found && param->size > 0)
        param->found[0] = 0;
    if (param->key == NULL)
        return 0;
    memset(gram->bits, 0xff, gram->bytes);
    list = (WORD_LIST *)malloc(sizeof(WORD_LIST));
    if (list == NULL)
        return 0;
    memset(list, 0, sizeof(WORD_LIST));
    _SplitWord(list, param->key);
    _SearchKey(gram, list, param->found, param->size);
    free(list);
    gram->bits[gram->bytes - 1] &= s_last[gram->num & 7];
    gram->found = 0;
    for (int i = 0; i < gram->bytes; i++)
        gram->found += s_count[gram->bits[i] & 15] + s_count[gram->bits[i] >> 4];
    return gram->found;
}

/* Reads and unpacks a text; the size needed */
int GramGetContent(GramHandle handle, int id, int size, char *text)
{
    GRAM *gram = (GRAM *)handle;
    int pos;
    int len;
    int ret = 0;
    unsigned char *src;
    fseek(gram->fpA, gram->text + 4 + id * 4, SEEK_SET);
    fread(&pos, 4, 1, gram->fpA);
    pos += gram->text;
    fseek(gram->fpA, pos, SEEK_SET);
    fread(&len, 4, 1, gram->fpA);
#ifdef __mips__
    src = (unsigned char *)malloc(len);
#else
    if (len <= 0 || len > 0x1000000)
        return 0;
    src = (unsigned char *)malloc(len + 8);
    s_srcLen = len;
#endif
    if (src) {
        memset(src, 0, len);
        fread(src, len, 1, gram->fpA);
        ret = _GramDecode(gram, src, gram->buf, 1);
        free(src);
        strncpy(text, (char *)gram->buf, size);
    }
    return ret;
}

/* One code of the Huffman table: records of six bytes */
struct HufNode {
    unsigned int code;
    unsigned short pos;
};
#define HUF_NODE_SIZE 6

int _unzip_byte(unsigned char *tab, unsigned char *src, unsigned long *bit)
{
    int i = 0;
    HufNode node;
    unsigned int code = src[*bit / 8] >> (7 - *bit % 8) & 1;
    (*bit)++;
    memcpy(&node, tab, HUF_NODE_SIZE);
    while (code < node.code) {
        i++;
#ifndef __mips__
        if (i >= 32 || *bit / 8 >= s_srcLen)
            return '\n';
#endif
        code = code * 2 + (src[*bit / 8] >> (7 - *bit % 8) & 1);
        (*bit)++;
        memcpy(&node, tab + i * HUF_NODE_SIZE, HUF_NODE_SIZE);
    }
#ifndef __mips__
    if (node.pos + code - node.code >= s_tabLen)
        return '\n';
#endif
    return (char)tab[node.pos + code - node.code];
}

int GramClose(GramHandle *handle)
{
    GRAM *gram = (GRAM *)*handle;
    if (!GRAM_IS_OPEN(*handle))
        return -1;
    fclose(gram->fpA);
    fclose(gram->fpB);
    free(gram->bits);
    if (gram->huf[1])
        free(gram->huf[1]);
    if (gram->huf[0])
        free(gram->huf[0]);
#ifndef __mips__
    free(gram->buf);                    // vendor: never freed
#endif
    free(gram);
    *handle = 0;
    return 0;
}

void _SplitWord(WORD_LIST *list, const char *text)
{
    int n = 0;
    list->num = 0;
    if (text == NULL)
        return;
    int i = 0;
    while (text[i] && list->num < 40) {
        int k = list->num;
        if (!(text[i] == ' ' || text[i] == '\t' || text[i] == '\r' || text[i] == '\n')) {
            if (n < 200) {
                list->word[k][n] = text[i];
                n++;
            }
        } else if (n > 0) {
            list->word[k][n] = 0;
            list->num++;
            n = 0;
        }
        i++;
    }
    if (n > 0 && list->num < 40) {
        list->word[list->num][n] = 0;
        list->num++;
    }
}

int GramGetName(GramHandle handle, int id, int size, char *name)
{
    GRAM *gram = (GRAM *)handle;
    int num;
    int i, k, n;
    fseek(gram->fpA, gram->names, SEEK_SET);
    fread(&num, 4, 1, gram->fpA);
    if (id < 0 || id >= num)
        return 0;
    fread(gram->buf, NAME_BLOCK, 1, gram->fpA);
    i = 0;
    for (k = 0; k < id; k++) {
        while (gram->buf[i] != 0) {
            i++;
            if (i == NAME_BLOCK) {
                fread(gram->buf, NAME_BLOCK, 1, gram->fpA);
                i = 0;
            }
        }
        i++;
        if (i == NAME_BLOCK) {
            fread(gram->buf, NAME_BLOCK, 1, gram->fpA);
            i = 0;
        }
    }
    n = 0;
    while (gram->buf[i] != 0) {
        if (n < size)
            name[n] = gram->buf[i];
        n++;
        i++;
        if (i == NAME_BLOCK) {
            fread(gram->buf, NAME_BLOCK, 1, gram->fpA);
            i = 0;
        }
    }
    if (n < size)
        name[n] = 0;
#ifndef __mips__
    else
        name[size - 1] = 0;             // vendor: no end
#endif
    return n + 1;
}

/* Up to the first tabulator or line feed; write 0: nothing is written */
int _GramDecode(GRAM *gram, unsigned char *src, unsigned char *dst, int write)
{
    unsigned long bit = 0;
    int n = 0;
    int table = 0;
    while (1) {
#ifndef __mips__
        if (bit / 8 >= s_srcLen || n >= BUF_SIZE - 1) {
            if (write == 1)
                n++;
            break;
        }
        s_tabLen = gram->hufLen[table] + 1024;
#endif
        unsigned char c = _unzip_byte(gram->huf[table], src, &bit);
        if (c == 2) {
            table = table == 0;
            continue;
        }
        if (write == 1)
            dst[n++] = c;
        if (c == '\t' || c == '\n')
            break;
    }
    int ret = 0;
    if (write == 1) {
        dst[n - 1] = 0;
        ret = n;
    }
    return ret;
}

int GramGetId(GramHandle handle, int index)
{
    GRAM *gram = (GRAM *)handle;
    unsigned char mask[8] = { 0x80, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01 };
    if (index >= 0 || index < gram->found) {        // RE: vendor: "or"
        int i = 0;
        int n = -1;
        for (; i < gram->bytes; i++) {
            for (int j = 0; j < 8; j++) {
                if (gram->bits[i] & mask[j]) {
                    n++;
                    if (n == index)
                        return j + i * 8;
                }
            }
        }
    }
    return -1;
}
