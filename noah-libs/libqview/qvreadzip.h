// CReadZip with its head open to all: the vendor's code reads the place of the pack's description from it (libqview.so).
#ifndef QVREADZIP_H
#define QVREADZIP_H

#include <vector>

#define private public
#include "../libprecise/readzip.h"
#undef private

// What the description of a pack says ("key=value" lines)
struct TPackageInfoCfg
{
    QString file;
    QString version;            // 4
    QString subject;            // 8
    QString grade;              // 12
    QString name;               // 16
    QString id;                 // 20
    QString create;             // 24
    unsigned long total;        // 28
    unsigned long indexSize;    // 32
    unsigned long totalSize;    // 36
};

void parseInfoCfg(TPackageInfoCfg *cfg, const char *text, int size);

#endif
