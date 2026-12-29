/* libnoone.so: the record of the question packs. np1501/notes/60-system-programs.md */
#include "noone.h"

#include <dlfcn.h>
#include <stdio.h>
#include <string.h>

#include <qpe/qpeapplication.h>
#include <qdatetime.h>

static const char DATA_FILE[] = "/Settings/eask/data.db";

QString REG_OPIEDIR = "";
QString REG_ICONPATH = "";
char gs_reg_sSN[20];
unsigned char gs_FileData[DATA_SIZE];

struct RegInit {
    RegInit()
    {
        REG_OPIEDIR = QPEApplication::qpeDir();
        REG_ICONPATH = REG_OPIEDIR + "pics/np1000/noahask/";
        memset(gs_reg_sSN, 0, sizeof(gs_reg_sSN));
    }
};
static RegInit s_init;

static unsigned char checkSum(const unsigned char *data, int size)
{
    if (!data || size <= 0)
        return 0;
    unsigned char sum = 0;
    for (int i = 0; i < size; i++)
        sum += data[i];
    return sum;
}

/* where 0: into the flash and the file, 1: only the flash, 2: only the file. Always 0 */
static int writeData(const unsigned char *data, int where)
{
    char buf[DATA_SIZE] = "";
    memcpy(buf, data, DATA_SIZE);
    for (int i = DATA_INFO; i < DATA_SIZE; i++)
        buf[i] ^= buf[DATA_INFO - 1];
#ifndef NOAH_HOST_PORT          // never the flash of another computer: only the file
    if (where == 0 || where == 1) {
        /* noah-libs/libregisternum; it writes the flash */
        void *lib = dlopen("libregisternum.so", RTLD_LAZY);
        if (lib) {
            int (*set)(char *) = (int (*)(char *))dlsym(lib, "setregisternum");
            if (set) {
                int ret = set(buf);
                if (ret)
                    printf("WARNING: setregisternum return value is: %d\n", ret);
            } else {
                printf("WARNING: load funtion setregisternum from libregisternum.so failed: %s\n", dlerror());
            }
            dlclose(lib);
        } else {
            printf("WARNING: load libregisternum.so failed: %s\n", dlerror());
        }
    }
#endif
    if (where == 2 || where == 0) {
        FILE *f = fopen(DATA_FILE, "wb");
        if (f) {
            fwrite(buf, 1, DATA_SIZE, f);
            fclose(f);
        }
    }
    return 0;
}

int isRegist(const unsigned char *id)
{
    return 0;
}

int CRegister::package_register(CReadZip *zip, bool must, bool quiet, QWidget *parent)
{
    return 0;
}

int CRegister::canDoExamOrNot(CReadZip *zip, QWidget *parent)
{
    return 0;
}

int CRegister::get_registered_info(char *info)
{
    return 2;
}

int CRegister::isRegisted(CReadZip *zip)
{
    return 0;
}

int CRegister::doRegister(CReadZip *zip, QWidget *parent)
{
    return 0;
}

void tasteExam(const unsigned char *id)
{
    tagFileInfo info;
    memcpy(&info, gs_FileData + DATA_INFO, sizeof(info));
    tagRecord record;
    memset(&record, 0, sizeof(record));
    int index = -1;
    for (int i = 0; i < info.count; i++) {
        memcpy(&record, &gs_FileData[DATA_RECORDS + i * sizeof(record)], sizeof(record));
        if (strcmp((char *)&record, (const char *)id) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
#ifndef __mips__
        if ((info.count + 3) * 32 > DATA_SIZE)
            return 0;
#endif
        info.count++;
        index = info.count - 1;
        memcpy(gs_FileData + DATA_INFO, &info, sizeof(info));
        memcpy(&record, &gs_FileData[(index + 2) * 32], sizeof(record));
        memcpy(record.id, id, sizeof(record.id));
        record.times = 0;
        record.passed = 0;
        record.tasted = 0;
        record.unused[0] = 0;
        record.unused[1] = 0;
    }
    record.tasted = 1;
    QString date;
    date.sprintf("%04d%02d%02d", QDate::currentDate().year(), QDate::currentDate().month(),
        QDate::currentDate().day());
    for (int i = 0; i < 8; i++)
        record.date[i] = date.at(i).latin1();
    memcpy(&gs_FileData[(index + 2) * 32], &record, sizeof(record));
    gs_FileData[3] = checkSum(gs_FileData + 4, DATA_SIZE - 4);
    writeData(gs_FileData, 0);
}

/* Finds the pack's record or starts a new one. Vendor bug: no limit, the 127th pack is written past gs_FileData. */
int saveResult(const unsigned char *id, bool passed)
{
    tagFileInfo info;
    memcpy(&info, gs_FileData + DATA_INFO, sizeof(info));
    tagRecord record;
    memset(&record, 0, sizeof(record));
    int index = -1;
    for (int i = 0; i < info.count; i++) {
        memcpy(&record, &gs_FileData[DATA_RECORDS + i * sizeof(record)], sizeof(record));
        if (strcmp((char *)&record, (const char *)id) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
#ifndef __mips__
        if ((info.count + 3) * 32 > DATA_SIZE)
            return 0;
#endif
        info.count++;
        index = info.count - 1;
        memcpy(gs_FileData + DATA_INFO, &info, sizeof(info));
        memcpy(&record, &gs_FileData[(index + 2) * 32], sizeof(record));
        memcpy(record.id, id, sizeof(record.id));
        record.times = 0;
        record.passed = 0;
        record.tasted = 0;
        record.unused[0] = 0;
        record.unused[1] = 0;
    }
    if (passed)
        record.passed = 1;
    else
        record.passed = 0;
    record.times++;
    QString date;
    date.sprintf("%04d%02d%02d", QDate::currentDate().year(), QDate::currentDate().month(),
        QDate::currentDate().day());
    for (int i = 0; i < 8; i++)
        record.date[i] = date.at(i).latin1();
    memcpy(&gs_FileData[(index + 2) * 32], &record, sizeof(record));
    gs_FileData[3] = checkSum(gs_FileData + 4, DATA_SIZE - 4);
    writeData(gs_FileData, 0);
    return 0;
}

int getPackgeInfoByID(const unsigned char *id, tagRecord *record)
{
    tagFileInfo info;
    memcpy(&info, gs_FileData + DATA_INFO, sizeof(info));
    for (int i = 0; i < info.count; i++) {
        memset(record, 0, sizeof(*record));
        memcpy(record, &gs_FileData[DATA_RECORDS + i * sizeof(*record)], sizeof(*record));
        if (strcmp(record->id, (const char *)id) == 0)
            return 1;
    }
    return 0;
}
