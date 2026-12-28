#include "vpackageparse.h"
#include <qtextcodec.h>
#include <stdlib.h>
#include <string.h>
#include <qpe/noahrootfs.h>

VPackageParse::VPackageParse(const char *fileName)
    : file(0), valid(false), fileType(0), filmLength(0)
{
    file = fopen(NOAH_PATH_C(fileName), "rb");
    if (!file) {
        valid = false;
        return;
    }
    if ("noahAVX" == getVBFFlag(file)) {
        valid = true;
        fileType = 0;
    } else if ("noahAVY" == getVBFFlag(file)) {
        fileType = 1;
        valid = true;
    } else {
        valid = false;
        return;
    }
    filmLength = getVFLen();
}

VPackageParse::~VPackageParse()
{
    if (file)
        fclose(file);
}

QString VPackageParse::getVBFFlag(FILE *f)
{
    QString flag;
    if (!f)
        return flag;
    char s[8] = { 0 };
    fseek(f, 0, SEEK_SET);
    fread(s, 8, 1, f);
    int i;
    for (i = 0; i < 8 && s[i]; i++)
        ;
    if (i < 8)
        flag = s;
    return flag;
}

/* RE: the numbers of the packet have four bytes, for the ones, tens, hundreds and thousands */
int VPackageParse::getVFLen()
{
    if (!file)
        return -1;
    int n[4] = { 0 };
    fseek(file, 8, SEEK_SET);
    fread(n, 4, 1, file);
    return n[0] + n[1] * 10 + n[2] * 100 + n[3] * 1000;
}

int VPackageParse::getVFileID(FILE *f, QString &id)
{
    if (!f)
        return -1;
    char s[256];
    memset(s, 0, 256);
    fseek(f, 12, SEEK_SET);
    fread(s, 256, 1, f);
    for (int i = 0; i < 256; i++) {
        if (s[i] == 0) {
            id = s;
            return 0;
        }
    }
    return 1;
}

/* 0: the id is set, 1: not a film, -1: no file */
int VPackageParse::getVFileID(const char *fileName, QString &id)
{
    FILE *f = fopen(NOAH_PATH_C(fileName), "rb");
    if (!f) {
        printf("error: open file fail!\n");
        return -1;
    }
    int ret;
    if ("noahAVX" != getVBFFlag(f) && "noahAVY" != getVBFFlag(f))
        ret = 1;
    else
        ret = getVFileID(f, id);
    fclose(f);
    return ret;
}

/* 0: *.avx or *.avy, 1: neither, -1: no file */
int VPackageParse::GetVFileType(const char *fileName)
{
    FILE *f = fopen(NOAH_PATH_C(fileName), "rb");
    if (!f) {
        printf("error: NULL==fp\n");
        return -1;
    }
    QString flag = getVBFFlag(f);
    fclose(f);
    if ("noahAVX" != flag && "noahAVY" != flag)
        return 1;
    return 0;
}

int VPackageParse::getContentAddr(int pos)
{
    if (!file)
        return -1;
    int n[4] = { 0 };
    fseek(file, pos + filmLength, SEEK_SET);
    fread(n, 4, 1, file);
    return n[0] + n[1] * 10 + n[2] * 100 + n[3] * 1000 + filmLength;
}

T_CONTENTITEM VPackageParse::getContentStruct(int addr)
{
    T_CONTENTITEM item;
    item.reset();
    if (!file)
        return item;
    char name[256];
    memset(name, 0, 256);
    fseek(file, addr, SEEK_SET);
    int i = 0;
    while (true) {
        fread(&name[i], 1, 1, file);
        if (name[i] == '\t') {
            name[i] = 0;
            break;
        }
        if (++i >= 256) {
            printf("suxc: %s name error!\n", __PRETTY_FUNCTION__);
            return item;
        }
    }
    item.name = name;
    int n[4] = { 0 };
    fread(n, 4, 1, file);
    item.length = n[0] + n[1] * 10 + n[2] * 100 + n[3] * 1000;
    if (item.length <= 0)
        return item;
    char *data = new char[item.length];         // Vendor bug: never deleted
    fread(data, item.length, 1, file);
    item.data.resize(item.length);
    for (int j = 0; j < item.length; j++)
        item.data[j] = data[j];
#ifndef __mips__
    delete[] data;
#endif
    return item;
}

void VPackageParse::unCodeContentStruct(T_CONTENTITEM &item)
{
    char key = item.length;
    for (int i = 0; i < item.length; i++)
        item.data[i] = item.data[i] ^ key;
}

T_CONTENTITEM VPackageParse::getVPicStruct()
{
    T_CONTENTITEM item;
    item.reset();
    if (!file)
        return item;
    int addr = getContentAddr(0);
    item = getContentStruct(addr);
    return item;
}

T_CONTENTITEM VPackageParse::getVTimeTagStruct()
{
    T_CONTENTITEM item;
    item.reset();
    if (!file)
        return item;
    int addr = getContentAddr(4);
    item = getContentStruct(addr);
    unCodeContentStruct(item);
    return item;
}

T_CONTENTITEM VPackageParse::getLeaderStruct()
{
    T_CONTENTITEM item;
    item.reset();
    if (!file)
        return item;
    int addr = getContentAddr(8);
    item = getContentStruct(addr);
    unCodeContentStruct(item);
    item.data.resize(item.length + 1);
    item.data[item.length] = 0;
    return item;
}

T_CONTENTITEM VPackageParse::getTeacherIntroStruct()
{
    T_CONTENTITEM item;
    item.reset();
    if (!file)
        return item;
    int addr = getContentAddr(12);
    item = getContentStruct(addr);
    unCodeContentStruct(item);
    item.data.resize(item.length + 1);
    item.data[item.length] = 0;
    return item;
}

T_CONTENTITEM VPackageParse::Addr2ImageData(long addr)
{
    T_CONTENTITEM item;
    item.reset();
    if (!file)
        return item;
    item = getContentStruct(addr + filmLength);
    return item;
}

int VPackageParse::saveData2File(long addr, const char *fileName)
{
    if (file) {
        T_CONTENTITEM item = Addr2ImageData(addr);
        FILE *f = fopen(NOAH_PATH_C(fileName), "w+");
        if (!f) {
            printf("open %s error!\n", fileName);
            return DATA_PIC;
        }
        fwrite(item.data.data(), item.length, 1, f);
        fclose(f);
    }
    return DATA_PIC;
}

/* The text about the teacher, and the file with the picture out of it */
void VPackageParse::outTeacherIntro(QString &text, QString &pic)
{
    T_CONTENTITEM item;
    item = getTeacherIntroStruct();
    text = QTextCodec::codecForName("GBK")->toUnicode(item.data.data());
    int start = text.find(QChar(0x11), 0);
    if (start >= 0) {
        int end = text.find(QChar(0x11), start + 1);
        if (end >= 0) {
            QString s = text.mid(start + 1, end - start - 1);
            long addr = s.toLong();
            pic = GetOnlyOneFileName();
            saveData2File(addr, pic.ascii());
            text.replace(start, end - start + 1, "");
        }
    }
}

QString VPackageParse::getLeaderHtmlStr()
{
    T_CONTENTITEM item;
    item = getLeaderStruct();
    return TextToHtml(item.data.data());
}

bool VPackageParse::isVFile()
{
    return valid;
}

int VPackageParse::GetVFileType()
{
    return fileType;
}
