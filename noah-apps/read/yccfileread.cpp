// YccFileRead (see yccfileread.h).

#include "yccfileread.h"
#include <iostream>
#include <string.h>
#include "tqcrypt.h"

YccMainIndex mIndex;
YccDir tdd;
unsigned int defaultType;
int windowCode;
int fontSize;
unsigned char huf1[1024];
unsigned char huf2[1024];
FILE *fpr;

int setFontSize(int size)
{
    switch (size) {
    case 12: size = 16; break;
    case 24: size = 12; break;
    default: size = 24; break;
    }
    return size;
}

/* The next len bytes of buf as a number, the lowest first */
void getInt(unsigned int *value, unsigned int *pos, unsigned int len, unsigned char *buf)
{
    *value = 0;
    for (unsigned int i = 0; i < len; i++) {
        *value += buf[(*pos)++] << (i % 4 * 8);
    }
}

int noahReadDiy(void *fp, unsigned long offset, unsigned long len, unsigned char *buf, unsigned long *got)
{
    if (fseek((FILE *)fp, offset, SEEK_SET) != 0)
        return 0;
    if (fread(buf, 1, len, (FILE *)fp) != len)
        return 0;
    *got = len;
    return 1;
}

YccFileRead::YccFileRead()
{
}

YccFileRead::~YccFileRead()
{
}

int YccFileRead::derypt_index(FILE *fp, int (*read)(void *, unsigned long, unsigned long, unsigned char *, unsigned int *),
                              unsigned long *len, unsigned char *buf)
{
    if (!encyclopedical_decypt_index(fp, (TQReadFunc)read, len, buf))
        return 0;
    return 1;
}

/* One code of the Huffman table: records of six bytes, the smallest code of each length and
   the place of its byte */
struct HufNode {
    unsigned int code;
    unsigned short pos;
};
#define HUF_NODE_SIZE 6

unsigned char YccFileRead::unzip_byte(unsigned char *tab, unsigned char *src, unsigned long *bit)
{
    int i = 0;
    HufNode node;
    unsigned int code = src[*bit / 8] >> (7 - *bit % 8) & 1;
    (*bit)++;
    memcpy(&node, tab, HUF_NODE_SIZE);
    while (code < node.code) {
        i++;
#ifndef __mips__
        // Vendor: nothing stops a damaged text from reading past the table and the text.
        if ((i + 1) * HUF_NODE_SIZE > 1024 || *bit / 8 >= YCC_MAX_LEN)
            return 10;
#endif
        code = code * 2 + (src[*bit / 8] >> (7 - *bit % 8) & 1);
        (*bit)++;
        memcpy(&node, tab + i * HUF_NODE_SIZE, HUF_NODE_SIZE);
    }
#ifndef __mips__
    if (node.pos + code - node.code >= 1024 || *bit / 8 >= YCC_MAX_LEN)
        return 10;
#endif
    return tab[node.pos + code - node.code];
}

int YccFileRead::unzip_huffman_str(unsigned char *src, unsigned char *dst, unsigned char end, unsigned char *tab1, unsigned char *tab2)
{
    unsigned int n = 0;
    int first = 1;
    unsigned long bit = 0;
    unsigned char c;
    do {
        if (first)
            c = unzip_byte(tab1, src, &bit);
        else
            c = unzip_byte(tab2, src, &bit);
        if (c == 2) {
            if (first)
                first = 0;
            else
                first = 1;
        } else {
            dst[n++] = c;
        }
        if (c == end)
            break;
    } while (n < YCC_MAX_LEN);
    if (n == YCC_MAX_LEN)
        return 0;
    dst[n] = 0;
    return 1;
}

int YccFileRead::readHuffmanCode()
{
    unsigned char buf[2048];
    memset(huf1, 0, sizeof(huf1));
    memset(huf2, 0, sizeof(huf2));
    memset(buf, 0, sizeof(buf));
    fseek(fpr, 0, SEEK_SET);
    long start = ftell(fpr);
    if (!encyclopedical_decypt_hfm(fpr, noahReadDiy, (void *)start, buf))
        return 0;
#ifndef __mips__
    // Vendor: no check of the lengths of the two tables.
    if (mIndex.huf1Len > sizeof(huf1) || mIndex.huf2Len > sizeof(huf2))
        return 0;
#endif
    for (unsigned int i = 0; mIndex.huf1Len > i; i++)
        huf1[i] = buf[i];
    for (unsigned int j = 0; j < mIndex.huf2Len; j++)
        huf2[j] = buf[mIndex.huf1Len + j];
    return 1;
}

int YccFileRead::createMainIndex()
{
    unsigned long len = 0;
    unsigned int pos = 0;
    unsigned char buf[1024];

    if (fseek(fpr, 16, SEEK_SET) != 0)
        return 0;
    if (fread(&mIndex.start, 1, 2, fpr) != 2)
        return 0;
    if (fseek(fpr, mIndex.start + 1, SEEK_SET) != 0)
        return 0;
    if (fread(&mIndex.version, 1, 2, fpr) != 2)
        return 0;
    memset(buf, 0, sizeof(buf));
    if (!derypt_index(fpr, (int (*)(void *, unsigned long, unsigned long, unsigned char *, unsigned int *))noahReadDiy, &len, buf))
        return 0;
    getInt(&mIndex.huf1Offset, &pos, 3, buf);
    getInt(&mIndex.huf1Len, &pos, 2, buf);
    getInt(&mIndex.huf2Offset, &pos, 3, buf);
    getInt(&mIndex.huf2Len, &pos, 2, buf);
    pos += 9;
    getInt(&mIndex.size, &pos, 4, buf);
    pos += 33;
    getInt(&mIndex.dir[0], &pos, 4, buf);
    getInt(&mIndex.dir[1], &pos, 4, buf);
    getInt(&mIndex.dir[2], &pos, 4, buf);
    getInt(&mIndex.jqText, &pos, 4, buf);
    getInt(&mIndex.index[0], &pos, 4, buf);
    getInt(&mIndex.index[1], &pos, 4, buf);
    getInt(&mIndex.text[0], &pos, 4, buf);
    getInt(&mIndex.text[1], &pos, 4, buf);
    getInt(&mIndex.question[0], &pos, 4, buf);
    getInt(&mIndex.question[1], &pos, 4, buf);
    mIndex.dir[0] += mIndex.start;
    mIndex.dir[1] += mIndex.start;
    mIndex.dir[2] += mIndex.start;
    mIndex.jqText += mIndex.start;
    mIndex.index[0] += mIndex.start;
    mIndex.text[0] += mIndex.start;
    mIndex.question[0] += mIndex.start;
    mIndex.index[1] += mIndex.start;
    mIndex.text[1] += mIndex.start;
    mIndex.question[1] += mIndex.start;
    if (fseek(fpr, mIndex.dir[0], SEEK_SET) != 0)
        return 0;
    if (fread(&mIndex.dirList[0], 1, 4, fpr) != 4)
        return 0;
    if (fread(&mIndex.dirName[0], 1, 4, fpr) != 4)
        return 0;
    if (fseek(fpr, mIndex.dir[1], SEEK_SET) != 0)
        return 0;
    if (fread(&mIndex.dirList[1], 1, 4, fpr) != 4)
        return 0;
    if (fread(&mIndex.dirName[1], 1, 4, fpr) != 4)
        return 0;
    if (fseek(fpr, mIndex.dir[2], SEEK_SET) != 0)
        return 0;
    if (fread(&mIndex.dirList[2], 1, 4, fpr) != 4)
        return 0;
    if (fread(&mIndex.dirName[2], 1, 4, fpr) != 4)
        return 0;
    return 1;
}

int YccFileRead::createDirData(unsigned int offset)
{
    unsigned int names[256];
    unsigned int i;

    if (fseek(fpr, mIndex.dir[defaultType] + mIndex.dirList[defaultType] + offset, SEEK_SET) != 0)
        return 0;
    if (fread(&tdd.parent, 1, 4, fpr) != 4)
        return 0;
    if (fread(&tdd.type, 1, 1, fpr) != 1)
        return 0;
    if (fread(&tdd.num, 1, 2, fpr) != 2)
        return 0;
#ifndef __mips__
    // Vendor: no check against the size of the tables.
    if (tdd.num > 256) {
        tdd.num = 0;
        return 0;
    }
#endif
    memset(tdd.name, 0, sizeof(tdd.name));
    for (i = 0; i < tdd.num; i++) {
        names[i] = 0;
        if (fread(&names[i], 1, 4, fpr) != 4)
            return 0;
    }
    switch (tdd.type) {
    case 1:
        for (i = 0; i < tdd.num; i++) {
            if (fread(&tdd.offset[i], 1, 4, fpr) != 4)
                return 0;
        }
        break;
    case 4:
        for (i = 0; i < tdd.num; i++) {
            if (fread(&tdd.kind[i], 1, 1, fpr) != 1)
                return 0;
            if (fread(&tdd.offset[i], 1, 4, fpr) != 4)
                return 0;
        }
    }
    for (i = 0; i < tdd.num; i++) {
        if (fseek(fpr, mIndex.dir[defaultType] + mIndex.dirName[defaultType] + names[i], SEEK_SET) != 0)
            return 0;
        int j = 0;
        do {
#ifndef __mips__
            if (j == 255 || feof(fpr)) {
                tdd.name[i][j] = 0;
                break;
            }
#endif
            tdd.name[i][j] = fgetc(fpr);
        } while (tdd.name[i][j++] != 0);
    }
    return 1;
}

int YccFileRead::createTestTaoTi()
{
    unsigned int names[256];
    unsigned int i;

    if (fseek(fpr, mIndex.dir[defaultType] + mIndex.dirList[defaultType] + tdd.offset[tId.dirIndex], SEEK_SET) != 0)
        return 0;
    if (fseek(fpr, 5, SEEK_CUR) != 0)
        return 0;
    tId.taoTiNum = 0;
    if (fread(&tId.taoTiNum, 1, 2, fpr) != 2)
        return 0;
#ifndef __mips__
    if (tId.taoTiNum > 256) {       // vendor: no check
        tId.taoTiNum = 0;
        return 0;
    }
#endif
    for (i = 0; i < tId.taoTiNum; i++) {
        names[i] = 0;
        if (fread(&names[i], 1, 4, fpr) != 4)
            return 0;
    }
    for (i = 0; i < tId.taoTiNum; i++) {
        if (fseek(fpr, mIndex.dir[defaultType] + mIndex.dirName[defaultType] + names[i], SEEK_SET) != 0)
            return 0;
        memset(tId.taoTi[i], 0, sizeof(tId.taoTi[i]));
        for (int j = 0; j < 256; j++) {
            unsigned char c = fgetc(fpr);
            tId.taoTi[i][j] = c;
            if (c == 0)
                break;
        }
#ifndef __mips__
        tId.taoTi[i][255] = 0;
#endif
    }
    return 1;
}

int YccFileRead::createTestIndex()
{
    unsigned int offset = 0;
    unsigned int i;

    if (defaultType == YCC_MNKS) {
        if (fseek(fpr, mIndex.index[1], SEEK_SET) != 0)
            return 0;
    } else {
        if (fseek(fpr, mIndex.index[0], SEEK_SET) != 0)
            return 0;
    }
    if (fseek(fpr, tId.index * 4 + 4, SEEK_CUR) != 0)
        return 0;
    if (fread(&offset, 1, 4, fpr) != 4)
        return 0;
    if (fseek(fpr, offset - tId.index * 4 - 8, SEEK_CUR) != 0)
        return 0;
    tId.num = 0;
    tId.theFileNum = 0;
    if (fread(&tId.num, 1, 4, fpr) != 4)
        return 0;
#ifndef __mips__
    if (tId.num > 300) {            // vendor: no check
        tId.num = 0;
        return 0;
    }
#endif
    for (i = 0; i < tId.num; i++) {
        tId.textOffset[i] = 0;
        tId.questionOffset[i] = 0;
        if (fread(&tId.textOffset[i], 1, 4, fpr) != 4)
            return 0;
        if (defaultType == YCC_MNKS)
            tId.textOffset[i] += mIndex.text[1];
        else
            tId.textOffset[i] += mIndex.text[0];
        if (fread(&tId.questionOffset[i], 1, 4, fpr) != 4)
            return 0;
    }
    for (i = 0; i < tId.num; i++) {
        if (!readOneFileAllQuestionIndex(i))
            return 0;
    }
    return 1;
}

int YccFileRead::readOneFileAllQuestionIndex(int file)
{
    unsigned int base;

    if (defaultType == YCC_JTJQ) {
        tId.fdr[file].num = 0;
        return 1;
    }
    if (defaultType == YCC_MNKS)
        base = mIndex.question[1];
    else
        base = mIndex.question[0];
    if (fseek(fpr, base + tId.questionOffset[file], SEEK_SET) != 0)
        return 0;
    tId.fdr[file].num = 0;
    if (fread(&tId.fdr[file].num, 1, 4, fpr) != 4)
        return 0;
#ifndef __mips__
    if (tId.fdr[file].num > 32) {   // vendor: no check
        tId.fdr[file].num = 0;
        return 0;
    }
#endif
    for (unsigned int i = 0; i < tId.fdr[file].num; i++) {
        tId.fdr[file].offset[i] = 0;
        if (fread(&tId.fdr[file].offset[i], 1, 4, fpr) != 4)
            return 0;
        tId.fdr[file].offset[i] += base;
        tId.fdr[file].AT[i] = 0;
        tId.fdr[file].AD[i] = 0;
    }
    return 1;
}

int YccFileRead::readOneFileData(int file)
{
    unsigned int len = 0;
    unsigned char src[YCC_MAX_LEN];
    unsigned char dst[YCC_MAX_LEN];

    if (defaultType == YCC_JTJQ) {
        if (fseek(fpr, mIndex.jqText + 4 + file * 4, SEEK_SET) != 0)
            return 0;
        if (fread(&len, 1, 4, fpr) != 4)
            return 0;
        if (fseek(fpr, mIndex.jqText + len, SEEK_SET) != 0)
            return 0;
        if (fread(&len, 1, 4, fpr) != 4)
            return 0;
    } else {
#ifndef __mips__
        if (file < 0 || file >= 300)    // vendor: no check (a package without texts)
            return 0;
#endif
        if (fseek(fpr, tId.textOffset[file], SEEK_SET) != 0)
            return 0;
        if (fread(&len, 1, 4, fpr) != 4)
            return 0;
    }
    if (len >= YCC_MAX_LEN)
        return 0;
    memset(src, 0, sizeof(src));
    memset(dst, 0, sizeof(dst));
    if (fread(src, 1, len, fpr) != len)
        return 0;
    if (!unzip_huffman_str(src, dst, 10, huf1, huf2))
        return 0;
    memset(tId.text, 0, YCC_MAX_LEN);
    unsigned int n = 0;
    for (unsigned int i = 0; dst[i] != 0; i++) {
#ifndef __mips__
        if (n + 6 > YCC_MAX_LEN)        // vendor: no check; each line grows by four
            break;
#endif
        if (dst[i] == '\r') {
            strcat((char *)tId.text, "</br>");
            n = strlen((char *)tId.text);
        } else {
            tId.text[n] = dst[i];
            n++;
        }
    }
    return 1;
}

int YccFileRead::readOneQuestionData(int question)
{
    unsigned int len = 0;
    unsigned char src[YCC_MAX_LEN];
    unsigned char dst[YCC_MAX_LEN];

#ifndef __mips__
    if (question < 0 || question >= 32)
        return 0;
#endif
    if (fseek(fpr, tId.fdr[tId.theFileNum].offset[question], SEEK_SET) != 0)
        return 0;
    if (fread(&len, 1, 4, fpr) != 4)
        return 0;
    if (len >= YCC_MAX_LEN)
        return 0;
    memset(src, 0, sizeof(src));
    memset(dst, 0, sizeof(dst));
    if (fread(src, 1, len, fpr) != len)
        return 0;
    if (!unzip_huffman_str(src, dst, 10, huf1, huf2))
        return 0;
    memset(tId.question, 0, sizeof(tId.question));
    int i = 0;
    int n = 0;
    while (dst[i] != 0 && dst[i] != '\t') {
#ifndef __mips__
        if (n + 6 > YCC_MAX_LEN)        // vendor: no check
            break;
#endif
        if (dst[i] == '\r') {
            strcat((char *)tId.question, "</br>");
            n += 5;
        } else {
            tId.question[n] = dst[i];
            n++;
        }
        i++;
    }
    if (dst[i] == 0)
        return 1;
    i++;
    if (dst[i] >= 'A' && dst[i] <= 'D')
        tId.fdr[tId.theFileNum].AT[tId.fdr[tId.theFileNum].theNum] = dst[i] - 'A' + 1;
    else
        tId.fdr[tId.theFileNum].AT[tId.fdr[tId.theFileNum].theNum] = dst[i] - 'a' + 1;
    while (dst[i] != '\t' && dst[i] != 0)
        i++;
    memset(tId.parse, 0, sizeof(tId.parse));
    while (dst[i] != 0) {
        if (dst[i] != '\r' && dst[i] != '\n' && dst[i] != '\t')
            break;
        i++;
    }
    n = 0;
    while (dst[i] != 0) {
#ifndef __mips__
        if (n + 7 > YCC_MAX_LEN)        // vendor: no check
            break;
#endif
        if (dst[i] == '\r') {
            strcat((char *)tId.parse, "</br>");
            n += 5;
        } else {
            if (dst[i] > 0x80) {
                tId.parse[n] = dst[i];
                n++;
                i++;
#ifndef __mips__
                if (dst[i] == 0)            // half a character at the end
                    break;
#endif
            }
            tId.parse[n] = dst[i];
            n++;
        }
        i++;
    }
    if (n == 0) {
        strcpy((char *)tId.parse, "本题答案为:");
        tId.parse[strlen((char *)tId.parse)] = tId.fdr[tId.theFileNum].AT[tId.fdr[tId.theFileNum].theNum] + 'A' - 1;
    }
    return 1;
}
