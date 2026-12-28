#ifndef VPACKAGEPARSE_H
#define VPACKAGEPARSE_H

#include <qarray.h>
#include <stdio.h>
#include "nhpackparsebase.h"

/* A part of the packet: name, tab, length, data */
struct T_CONTENTITEM
{
    QString name;
    int length;
    QArray<char> data;

    void reset()
    {
        name = "";
        length = 0;
        data.resize(0);
    }
};

/* A lesson, *.avx or *.avy: "noahAVX", the length of the film that comes first, the name of the lesson; after the
   film the addresses of picture, time marks, introduction and teacher */
class VPackageParse : public NHPackParseBase
{
public:
    VPackageParse(const char *fileName);
    ~VPackageParse();

    bool isVFile();
    int GetVFileType();
    static int getVFileID(FILE *f, QString &id);
    static int getVFileID(const char *fileName, QString &id);
    static int GetVFileType(const char *fileName);
    T_CONTENTITEM getVPicStruct();
    T_CONTENTITEM getVTimeTagStruct();
    T_CONTENTITEM getLeaderStruct();
    T_CONTENTITEM getTeacherIntroStruct();
    void outTeacherIntro(QString &text, QString &pic);
    QString getLeaderHtmlStr();
    int saveData2File(long addr, const char *fileName);

private:
    static QString getVBFFlag(FILE *f);
    int getVFLen();
    int getContentAddr(int pos);
    T_CONTENTITEM getContentStruct(int addr);
    T_CONTENTITEM Addr2ImageData(long addr);
    void unCodeContentStruct(T_CONTENTITEM &item);

    FILE *file;
    bool valid;
    int fileType;               // 0: *.avx, 1: *.avy
    int filmLength;
};

#endif
