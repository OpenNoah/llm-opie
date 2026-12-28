// YccFileRead and the list of errors (see yccfileread.h).

#include <iostream>
#include "yccfileread.h"
#include <string.h>
#include <stdlib.h>
#include "tqcrypt.h"
#include <unistd.h>
#include <sys/vfs.h>
#include <qdir.h>
#include <qdatetime.h>
#include <qtextcodec.h>
#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_PORT
#define fopen(file, mode) fopen(NOAH_PATH_C(file), mode)
#endif

static const char s_usrDisk[] = "/mnt/UsrDisk";
#define ERROR_DIR "/mnt/UsrDisk/搜学/英语搜学/语法大全/"

#ifdef __mips__
#define DELETE_BUF(p) delete p      // vendor: not delete[]
#else
#define DELETE_BUF(p) delete[] p
#endif

YccFileRead yccFR;
QString zsdName;
YccErrorList ODER;
YccFileData yfi;
YccMainIndex mIndex;
unsigned char huf1[1024];
unsigned char huf2[1024];
FILE *fpr;
unsigned int defaultType;
int fontSize;
YccDir tdd;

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

bool YccFileRead::readOneQuestionData(int offset)
{
    return readOneQuestionData(offset, yfi.question, yfi.parse);
#ifndef __mips__
    return 1;                       // vendor: nothing; the register happens to be 1
#endif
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

int saveErrorPose()
{
    char sum = 0;
    QString fileName;

    if (!ODER.changed)
        return 1;
    if (!createFileRW())
        return 0;
    fileName = ERROR_DIR + QString::number(ODER.order) + mIndex.id + ".bin";
    FILE *fp = fopen(fileName, "wb");
    if (!fp)
        return 0;
    if (ODER.head == NULL) {
        fclose(fp);
        return 1;
    }
    fwrite(&ODER.order, 1, 4, fp);
    fwrite(&ODER.num, 1, 4, fp);
    fwrite(mIndex.id, 1, 4, fp);
    ODER.cur = ODER.head;
    while (ODER.cur) {
        fwrite(&ODER.cur->id, 1, 4, fp);
        fwrite(&ODER.cur->year, 1, 2, fp);
        fwrite(&ODER.cur->month, 1, 1, fp);
        fwrite(&ODER.cur->day, 1, 1, fp);
        fwrite(&ODER.cur->ans, 1, 1, fp);
        fwrite(ODER.cur->type, 1, 10, fp);
        fwrite(ODER.cur->title, 1, 20, fp);
        ODER.cur = ODER.cur->next;
    }
    fclose(fp);
#ifndef NOAH_HOST_PORT
    system("sync");
#endif
    fp = fopen(fileName, "r+b");
    if (!fp)
        return 0;
    fseek(fp, 0, SEEK_END);
    unsigned int size = ftell(fp);
    char *buf = new char[size + 1];
    rewind(fp);
    fread(buf, 1, size, fp);
    buf[size] = 0;
    for (unsigned int i = 0; i < size; i++)
        sum += buf[i];
#ifndef __mips__
    fseek(fp, 0, SEEK_END);         // ISO C: a write after a read needs it; the vendor's libc does not
#endif
    fwrite(&sum, 1, 1, fp);
    fclose(fp);
#ifndef NOAH_HOST_PORT
    system("sync");
#endif
    DELETE_BUF(buf);
    return 1;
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
        } else if (c == '\r' || c == '\n') {
#ifndef __mips__
            if (n + 5 > YCC_MAX_LEN)        // vendor: no check
                return 0;
#endif
            dst[n++] = '<';
            dst[n++] = '/';
            dst[n++] = 'b';
            dst[n++] = 'r';
            dst[n++] = '>';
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

int YccFileRead::createMainIndex()
{
    unsigned long len = 0;
    unsigned int pos = 0;
    unsigned char buf[1024];

    if (fseek(fpr, 8, SEEK_SET) != 0)
        return 0;
    if (fread(mIndex.id, 1, 4, fpr) != 4)
        return 0;
    mIndex.id[4] = 0;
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
    pos += 34;
    getInt(&mIndex.size, &pos, 4, buf);
    getInt(&mIndex.order, &pos, 4, buf);
    pos += 4;
    getInt(&mIndex.dir, &pos, 4, buf);
    getInt(&mIndex.text, &pos, 4, buf);
    getInt(&mIndex.question[0], &pos, 4, buf);
    getInt(&mIndex.question[1], &pos, 4, buf);
    getInt(&mIndex.unused[0], &pos, 4, buf);
    getInt(&mIndex.unused[1], &pos, 4, buf);
    getInt(&mIndex.unused[2], &pos, 4, buf);
    getInt(&mIndex.testId[0], &pos, 4, buf);
    getInt(&mIndex.testId[1], &pos, 4, buf);
    getInt(&mIndex.test, &pos, 4, buf);
    mIndex.dir += mIndex.start;
    mIndex.text += mIndex.start;
    mIndex.question[0] += mIndex.start;
    mIndex.question[1] += mIndex.start;
    mIndex.unused[0] += mIndex.start;
    mIndex.unused[1] += mIndex.start;
    mIndex.unused[2] += mIndex.start;
    mIndex.testId[0] += mIndex.start;
    mIndex.testId[1] += mIndex.start;
    mIndex.test += mIndex.start;
    return 1;
}

int YccFileRead::getTestId(int index, int kind)
{
    unsigned int base;
    int id = 0;

    if (kind == 0)
        base = mIndex.testId[0];
    else
        base = mIndex.testId[1];
    if (fseek(fpr, base + index * 4 + 4, SEEK_SET) != 0)
        return -1;
    if (fread(&id, 1, 4, fpr) != 4)
        return -1;
    return id;
}

bool YccFileRead::readOneQuestionData(int offset, unsigned char *question, unsigned char *parse)
{
    unsigned int len = 0;
    unsigned char src[YCC_MAX_LEN];
    unsigned char dst[YCC_MAX_LEN];

    if (fseek(fpr, offset, SEEK_SET) != 0)
        return false;
    if (fread(&len, 1, 4, fpr) != 4)
        return false;
    if (len >= YCC_MAX_LEN)
        return false;
    memset(src, 0, sizeof(src));
    memset(dst, 0, sizeof(dst));
    if (fread(src, 1, len, fpr) != len)
        return false;
    if (!unzip_huffman_str(src, dst, 10, huf1, huf2))
        return false;
    memset(question, 0, YCC_MAX_LEN);
    int i = 0;
    int n = 0;
    while (dst[i] != 0 && dst[i] != 16) {
#ifndef __mips__
        if (n + 6 > YCC_MAX_LEN)        // vendor: no check
            break;
#endif
        if (dst[i] == '\r' || dst[i] == '\t') {
            n += 5;
            strcat((char *)question, "</br>");
        } else {
            question[n] = dst[i];
            n++;
        }
        i++;
    }
    if (dst[i] == 0)
        return true;
    i++;
    memset(parse, 0, YCC_MAX_LEN);
    n = 0;
    while (dst[i] != 0) {
#ifndef __mips__
        if (n + 7 > YCC_MAX_LEN)        // vendor: no check
            break;
#endif
        if (dst[i] == '\r') {
            n += 5;
            strcat((char *)parse, "</br>");
        } else {
            if (dst[i] > 0x80) {
                parse[n] = dst[i];
                n++;
                i++;
#ifndef __mips__
                if (dst[i] == 0)            // half a character at the end
                    break;
#endif
            }
            parse[n] = dst[i];
            n++;
        }
        i++;
    }
    return true;
}

int YccFileRead::createDirData()
{
    unsigned int names[64];
    unsigned int i, j;
    int k;
    unsigned char c;

    if (fseek(fpr, mIndex.dir, SEEK_SET) != 0)
        return 0;
    if (fread(&tdd.num, 1, 4, fpr) != 4)
        return 0;
#ifndef __mips__
    if (tdd.num > 64) {             // vendor: no check
        tdd.num = 0;
        return 0;
    }
#endif
    for (i = 0; i < tdd.num; i++) {
        memset(tdd.name[i], 0, sizeof(tdd.name[i]));
        for (k = 0; k < 256; k++) {
            c = fgetc(fpr);
            if (c == 0 || c == 0xff)
                break;
            tdd.name[i][k] = c;
        }
#ifndef __mips__
        tdd.name[i][255] = 0;
#endif
        if (c == 0xff)
            break;
    }
    memset(names, 0, sizeof(names));
    for (i = 0; i < tdd.num; i++) {
        if (fread(&names[i], 1, 4, fpr) != 4)
            return 0;
    }
    for (i = 0; i < tdd.num; i++) {
        if (fread(&tdd.sub[i].num, 1, 4, fpr) != 4)
            return 0;
#ifndef __mips__
        if (tdd.sub[i].num > 64) {  // vendor: no check
            tdd.sub[i].num = 0;
            return 0;
        }
#endif
        if (tdd.sub[i].num != 1) {
            for (j = 0; j < tdd.sub[i].num; j++) {
                memset(tdd.sub[i].name[j], 0, sizeof(tdd.sub[i].name[j]));
                for (k = 0; k < 256; k++) {
                    c = fgetc(fpr);
                    if (c == 0 || c == 0xff)
                        break;
                    tdd.sub[i].name[j][k] = c;
                }
#ifndef __mips__
                tdd.sub[i].name[j][255] = 0;
#endif
                if (c == 0xff)
                    break;
            }
        }
        for (j = 0; j < tdd.sub[i].num; j++) {
            if (fread(&tdd.sub[i].offset[j], 1, 4, fpr) != 4)
                return 0;
        }
    }
    return 1;
}

int YccFileRead::readOneFileData(int file)
{
    unsigned int len = 0;
    unsigned int offset = 0;
    unsigned char src[YCC_MAX_LEN];

    if (fseek(fpr, mIndex.text + 4 + file * 4, SEEK_SET) != 0)
        return 0;
    if (fread(&offset, 1, 4, fpr) != 4)
        return 0;
    if (fseek(fpr, mIndex.text + offset, SEEK_SET) != 0)
        return 0;
    if (fread(&len, 1, 4, fpr) != 4)
        return 0;
    if (len >= YCC_MAX_LEN)
        return 0;
    memset(src, 0, sizeof(src));
    if (fread(src, 1, len, fpr) != len)
        return 0;
    if (!unzip_huffman_str(src, yfi.text, 10, huf1, huf2))
        return 0;
    return 1;
}

/* The questions of a text */
int YccFileRead::readQuestion(unsigned int list, int kind)
{
    unsigned int base;
    unsigned int offset;
    unsigned int i;

    if (kind == YCC_LT)
        base = mIndex.question[0];
    else
        base = mIndex.question[1];
    if (list == 0xffffffff) {
        if (kind == YCC_LT)
            yfi.lt.num = 0;
        else
            yfi.xt.num = 0;
        return 1;
    }
    offset = 0;
    if (fseek(fpr, base + list * 4, SEEK_SET) != 0)
        return 0;
    if (fread(&offset, 1, 4, fpr) != 4)
        return 0;
    if (fseek(fpr, base + offset, SEEK_SET) != 0)
        return 0;
    if (kind == YCC_LT) {
        yfi.lt.theNum = 0;
        yfi.lt.total = 0;
        memset(yfi.lt.right, 0, sizeof(yfi.lt.right));
        if (fread(&yfi.lt.num, 1, 4, fpr) != 4)
            return 0;
        if (yfi.lt.num > 128)
            return 0;
        if (fread(yfi.lt.right, 1, yfi.lt.num, fpr) != yfi.lt.num)
            return 0;
        for (i = 0; i < yfi.lt.num; i++) {
            if (fread(&yfi.lt.offset[i], 1, 4, fpr) != 4)
                return 0;
        }
    } else {
        yfi.xt.theNum = 0;
        yfi.xt.total = 0;
        memset(yfi.xt.right, 0, sizeof(yfi.xt.right));
        if (fread(&yfi.xt.num, 1, 4, fpr) != 4)
            return 0;
        if (yfi.xt.num > 128)
            return 0;
        if (fread(yfi.xt.right, 1, yfi.xt.num, fpr) != yfi.xt.num)
            return 0;
        for (i = 0; i < yfi.xt.num; i++) {
            if (fread(&yfi.xt.offset[i], 1, 4, fpr) != 4)
                return 0;
        }
    }
    return 1;
}

int YccFileRead::createOneSuitTest(int test)
{
    if (test == -1)
        return 0;
    unsigned int offset = 0;
    if (fseek(fpr, mIndex.test + test * 4 + 4, SEEK_SET) != 0)
        return 0;
    if (fread(&offset, 1, 4, fpr) != 4)
        return 0;
    if (fseek(fpr, offset - test * 4 - 8, SEEK_CUR) != 0)
        return 0;
    yfi.ks.num = 0;
    yfi.ks.theNum = 0;
    memset(yfi.ks.right, 0, sizeof(yfi.ks.right));
    memset(yfi.ks.answer, 0, sizeof(yfi.ks.answer));
    if (fread(&yfi.ks.num, 1, 4, fpr) != 4)
        return 0;
    if (yfi.ks.num >= 128)
        return 0;
    yfi.ks.total = yfi.ks.num;
    if (fread(yfi.ks.right, 1, yfi.ks.num, fpr) != yfi.ks.num)
        return 0;
    for (unsigned int i = 0; i < yfi.ks.num; i++) {
        if (fread(&yfi.ks.offset[i], 1, 4, fpr) != 4)
            return 0;
        yfi.ks.offset[i] += mIndex.test;
    }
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
    for (unsigned int i = 0; i < mIndex.huf1Len; i++)
        huf1[i] = buf[i];
    for (unsigned int j = 0; j < mIndex.huf2Len; j++)
        huf2[j] = buf[mIndex.huf1Len + j];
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

int YccFileRead::getTaoTiZongShu()
{
    int num = 0;

    if (fseek(fpr, mIndex.test, SEEK_SET) != 0)
        return 0;
    if (fread(&num, 1, 4, fpr) != 4)
        return 0;
    return num;
}

int PimDiskIsFull()
{
    struct statfs st;

#ifdef NOAH_HOST_PORT
    if (statfs(NOAH_PATH_C(s_usrDisk), &st) != 0)
        return 1;
    if ((unsigned long long)st.f_bsize * st.f_bavail < 1024 * 1024)
#else
    sync();
    if (statfs(s_usrDisk, &st) != 0)
        return 1;
    if (st.f_bsize * st.f_bfree < 1024 * 1024)
#endif
        return 1;
    return 0;
}

/* Makes the directory of the lists of errors, one part of the path after the other */
int createFileRW()
{
    QString part;
    QString path;
    QDir dir;

    if (PimDiskIsFull() == 1)
        return 0;
    path = ERROR_DIR;
    dir.setPath(path);
    unsigned int len = path.length();
    if (!dir.exists()) {
        unsigned int pos = 0;
        while (pos < len) {
            pos = path.find('/', pos) + 1;
            part = QTextCodec::codecForName("GBK")->toUnicode(path.left(pos));
            dir.setPath(part);
            if (!dir.exists())
                dir.mkdir(part);
        }
        if (pos != len)
            return 0;
    }
    return 1;
}

/* Keeps a wrong answer in the list, sorted by the question; takes the question out after the right one */
void addOneErrorAnswer(unsigned int id, unsigned int right, unsigned int answer, QString type, QString title)
{
    int state = -1;
    QDate date;
    YccErrorNode *node;

    ODER.cur = ODER.head;
    while (ODER.cur) {
        if (id > ODER.cur->id) {
            if (!ODER.cur->next)
                break;
            ODER.cur = ODER.cur->next;
        } else if (id == ODER.cur->id) {
            state = 0;
            break;
        } else if (id < ODER.cur->id) {
            state = 1;
            break;
        }
    }
    if (right == answer) {
        if (state == 0) {
            if (ODER.cur == ODER.head) {
                if (ODER.cur->next == NULL) {
                    ODER.head = NULL;
                } else {
                    ODER.head = ODER.cur->next;
                    ODER.head->prev = NULL;
                }
            } else if (ODER.cur->next == NULL) {
                ODER.cur->prev->next = NULL;
            } else {
                ODER.cur->prev->next = ODER.cur->next;
                ODER.cur->next->prev = ODER.cur->prev;
            }
            delete ODER.cur;
            ODER.cur = NULL;
            ODER.num--;
            ODER.changed = true;
        }
        return;
    }
    ODER.changed = true;
    switch (state) {
    case -1:
            node = new YccErrorNode;
            if (ODER.head == NULL) {
                ODER.head = node;
                ODER.cur = node;
                ODER.cur->next = NULL;
                ODER.cur->prev = NULL;
            } else {
                ODER.cur->next = node;
                ODER.cur->next->prev = ODER.cur;
                ODER.cur = ODER.cur->next;
                ODER.cur->next = NULL;
            }
            ODER.num++;
        break;
    case 0:
        break;
    case 1:
            node = new YccErrorNode;
            node->next = ODER.cur;
            node->prev = ODER.cur->prev;
            ODER.cur->prev = node;
            if (node->prev)
                node->prev->next = node;
            else
                ODER.head = node;
            ODER.cur = node;
            ODER.num++;
        break;
    default:
        return;
    }
    ODER.cur->id = id;
    ODER.cur->ans = right;
    date = QDate::currentDate();
    ODER.cur->year = date.year();
    ODER.cur->month = date.month();
    ODER.cur->day = date.day();
    memset(ODER.cur->type, 0, sizeof(ODER.cur->type));
    memset(ODER.cur->title, 0, sizeof(ODER.cur->title));
#ifdef __mips__
    strcpy(ODER.cur->type, type.left(4).local8Bit());
    strcpy(ODER.cur->title, title.left(19).local8Bit());
#else
    // vendor: strcpy; 19 characters of Chinese are 38 bytes and run over prev and next
    strncpy(ODER.cur->type, type.left(4).local8Bit(), sizeof(ODER.cur->type) - 1);
    strncpy(ODER.cur->title, title.left(19).local8Bit(), sizeof(ODER.cur->title) - 1);
#endif
}

/* Loads the list of errors: order, number, id; records of 39 bytes; the sum of all bytes */
void createErrorReview()
{
    unsigned int pos = 0;
    QString fileName;

    ODER.order = mIndex.order;
    ODER.num = 0;
    ODER.head = NULL;
    ODER.cur = NULL;
    if (!createFileRW())
        return;
    fileName = ERROR_DIR + QString::number(mIndex.order) + mIndex.id + ".bin";
    FILE *fp = fopen(fileName, "rb");
    if (!fp)
        return;
    char id[5];
    memset(id, 0, sizeof(id));
    fseek(fp, 0, SEEK_END);
    unsigned int size = ftell(fp);
    rewind(fp);
    if (size < 52) {
        fclose(fp);
        return;
    }
    fread(&pos, 1, 4, fp);
    if (mIndex.order != pos) {
        fclose(fp);
        return;
    }
    fread(&pos, 1, 4, fp);
    if (size != pos * 39 + 13) {
        fclose(fp);
        return;
    }
    fread(id, 1, 4, fp);
    id[4] = 0;
    if (strcmp(id, mIndex.id) != 0) {
        fclose(fp);
        return;
    }
    rewind(fp);
    unsigned char *buf = new unsigned char[size + 1];
    fread(buf, 1, size, fp);
    fclose(fp);
    buf[size] = 0;
    unsigned char sum = 0;
    for (pos = 0; pos < size - 1; pos++)
        sum += buf[pos];
    if (buf[pos] != sum) {
        DELETE_BUF(buf);
        return;
    }
    pos = 12;
    while (pos < size - 1) {
        YccErrorNode *node = new YccErrorNode;
        if (ODER.head == NULL) {
            ODER.head = node;
            ODER.cur = node;
            ODER.cur->prev = NULL;
        } else {
            ODER.cur->next = node;
            ODER.cur->next->prev = ODER.cur;
            ODER.cur = ODER.cur->next;
        }
        ODER.cur->next = NULL;
        ODER.num++;
        ODER.cur->id = 0;
        ODER.cur->year = 0;
        ODER.cur->month = 0;
        ODER.cur->day = 0;
        ODER.cur->ans = 0;
        getInt(&ODER.cur->id, &pos, 4, buf);
        getInt(&ODER.cur->year, &pos, 2, buf);
        getInt(&ODER.cur->month, &pos, 1, buf);
        getInt(&ODER.cur->day, &pos, 1, buf);
        getInt(&ODER.cur->ans, &pos, 1, buf);
        for (int i = 0; i < 10; i++)
            ODER.cur->type[i] = buf[pos++];
        for (int j = 0; j < 20; j++)
            ODER.cur->title[j] = buf[pos++];
#ifndef __mips__
        ODER.cur->type[9] = 0;      // vendor: no check
        ODER.cur->title[19] = 0;
#endif
    }
    DELETE_BUF(buf);
    ODER.changed = false;
}
