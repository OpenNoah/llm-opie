#ifndef LESSONFILE_H
#define LESSONFILE_H

#include <qpe/noahrootfs.h>
#include <qstring.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static const char mmcDir[] = "/mnt/mmc/学习/学科学习/英语/词汇同步/";
static const char diskDir[] = "/mnt/UsrDisk/学习/学科学习/英语/词汇同步/";

// The file of a synchronous lesson is neither on the SD card nor on the disk
static inline bool lessonMissing(QString file)
{
    char acCmd2[256];
    char acCmd[256];
    // Vendor bug: a long name runs over the two buffers
#ifndef __mips__
    if (sizeof(diskDir) + strlen(file.local8Bit()) + strlen(".nwe") > sizeof(acCmd2))
        return true;
#endif
    memset(acCmd2, 0, sizeof(acCmd2));
    memset(acCmd, 0, sizeof(acCmd));
    strcat(acCmd, mmcDir);
    strcat(acCmd2, diskDir);
    strcat(acCmd, file.local8Bit());
    strcat(acCmd2, file.local8Bit());
    strcat(acCmd, ".nwe");
    strcat(acCmd2, ".nwe");
    printf("acCmd = %s \n", acCmd);
    QString mmc = QTextCodec::codecForName("gbk")->toUnicode(acCmd);
    QString disk = QTextCodec::codecForName("gbk")->toUnicode(acCmd2);
    return access(NOAH_PATH_C(mmc.local8Bit()), F_OK) != 0 && access(NOAH_PATH_C(disk.local8Bit()), F_OK) != 0;
}

#endif
