/* libnoone.so: activation of the question packs, and the record of the packs a user has tried. The class names are the
 * vendor's; the names of the files, types and members are not known. */
#ifndef NOONE_H
#define NOONE_H

#include <qstring.h>

class QWidget;
class CReadZip;

/* 128 records of a pack, behind the head of the data file (/Settings/eask/data.db, 4096 bytes) */
struct tagRecord {
    char id[16];
    unsigned char date[8];      /* last use, yyyymmdd, no end mark */
    int times;                  /* uses that were counted by saveResult() */
    char passed;
    char tasted;
    char unused[2];
};

struct tagFileInfo {
    char unknown[28];
    int count;                  /* of records */
};

#define DATA_SIZE       4096
#define DATA_INFO       32      /* offset of tagFileInfo */
#define DATA_RECORDS    64

extern QString REG_OPIEDIR;
extern QString REG_ICONPATH;
extern char gs_reg_sSN[20];             /* serial number of the device; nothing fills it here */
extern unsigned char gs_FileData[DATA_SIZE];

/* In this firmware every pack counts as free: all of these do nothing and return a constant. */
int isRegist(const unsigned char *id);
class CRegister
{
public:
    int package_register(CReadZip *zip, bool must, bool quiet, QWidget *parent);
    int canDoExamOrNot(CReadZip *zip, QWidget *parent);
    int get_registered_info(char *info);
    int isRegisted(CReadZip *zip);
    int doRegister(CReadZip *zip, QWidget *parent);
};

int getPackgeInfoByID(const unsigned char *id, tagRecord *record);     /* 1: found */
void tasteExam(const unsigned char *id);
int saveResult(const unsigned char *id, bool passed);

#endif
