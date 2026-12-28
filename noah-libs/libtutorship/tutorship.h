// What the units of libtutorship.so share.
#ifndef TUTORSHIP_H
#define TUTORSHIP_H

#include <qlist.h>
#include <qpixmap.h>
#include <qstring.h>

#include "cstrubric.h"

class CReadZip;
class QWidget;

QString nk2_qembed_findData(const char *name);      // libeaskimg.so

// libnoone.so. RE: the vendor's calls here pass no object, so the function is static; ../libnoone/noone.h has it without "static"
class CRegister
{
public:
    static int package_register(CReadZip *zip, bool must, bool quiet, QWidget *parent);
};

// What the description of a pack says ("key=value" lines)
struct TPackageInfoCfg
{
    QPixmap picture;
    QString file;               // 16
    QString version;            // 20
    QString subject;            // 24
    QString grade;              // 28
    QString name;               // 32
    QString id;                 // 36
    QString create;             // 40
    unsigned long total;        // 44
    unsigned long indexSize;    // 48
    unsigned long totalSize;    // 52
};

extern int gs_nFontSize;
extern int st_g_QuoterType;             // not 0: no question about the registration of a pack
extern QString OPIEDIR;
extern QString ST_ICONPATH;
extern QString ST_DATAPATH;
extern CReadZip *st_gs_zipFileList;     // the pack in use
extern TPackageInfoCfg g_pkgCfg;        // its description

// Makes the pack the one in use. 0: it is none
int st_gs_loadZip(const char *file);
void st_openFileInZip(QString &zip, QString &name, QString title, QWidget *parent);
QString st_getPhotoPath(QString &zip, QString &name);
void st_parseInfoCfg(TPackageInfoCfg *cfg, const char *text, int size);
QString st_convertToPlainText(QString &text, int max);
void st_clearTempDir(QString path);
void clearTempDir(QString path);
void st_browse(QList<CRubricIndex> *list, QWidget *parent);
void st_createDB();
void st_saveDB(CSTRubric *rubric, QString table);
QString st_string2img(QString text, QString path, int sup);
QString st_converRichText(QString &text, QString &zip);
void st_search(QString &zip, QString &keyword, int type, int count, QWidget *parent);
int st_getMajor(const char *version);

#endif
