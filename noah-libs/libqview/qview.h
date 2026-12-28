// What the units of libqview.so share.
#ifndef QVIEW_H
#define QVIEW_H

#include <qlist.h>
#include <qstring.h>

class CReadZip;
class QStringList;
class QWidget;

QString nk2_qembed_findData(const char *name);      // libeaskimg.so

// libnoone.so. RE: the vendor's calls here pass no object, so the functions are static; ../libnoone/noone.h has them without "static"
class CRegister
{
public:
    static int package_register(CReadZip *zip, bool must, bool quiet, QWidget *parent);
    static int canDoExamOrNot(CReadZip *zip, QWidget *parent);
    static int get_registered_info(char *info);
    static int isRegisted(CReadZip *zip);
    static int doRegister(CReadZip *zip, QWidget *parent);
};

class QView
{
public:
    static void Favorite(QWidget *parent);
    static void Review(QWidget *parent);
    static void Search(QStringList *packages, QString &keyword, int option, int level, QWidget *parent);
};

extern int gs_nFontSize;                // 12 or 16
extern int qv_g_QuoterType;             // not 0: no question about the registration of a pack
extern CReadZip *gs_zipFileList;        // the pack in use
extern QString OPIEDIR;
extern QString QV_ICONPATH;
extern QString QV_DATAPATH;

// Makes the pack the one in use. 0: it is none
int gs_loadZip(const char *file);

#endif
