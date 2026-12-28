#ifndef AVTGLOBAL_H
#define AVTGLOBAL_H

#include <qiconset.h>
#include <qimage.h>
#include <qpixmap.h>
#include <qstring.h>

#define SUBJECTS 5

extern QString PICS_PATH;
extern QString CONFIG_PATH;
extern QString PKG_CONFIG_NAME;
extern QString DEFAULT_DIR;
extern QString DEFAULT_CARD_DIR;
extern QString TEMP_DIR;

const char *GetSubjectName_CN(int subject);
const char *GetSubjectName_EN(int subject);
const char *AVT_GetTextPackageExt(int subject);
const char *AVT_GetAviPackageExt(int subject);
void SetCurrentSubjectID(int subject);
int GetCurrentSubjectID();
QString GetConfigDir();
QString GetDefaultDir();
QString GetTempDir();
QString GetDisplayPath(const QString &path);
QString GetOnlyOneFileName();
void createDefautDir();
bool IsCardInsert();
void RunNEPlayer(const char *fileName);
void RunBrowser(const char *url);
QString st_string2img(QString str, QString dir, int up);
QString TextToHtml(const char *text);

QPixmap avtLoadPixmap(const QString &name);
QImage avtLoadImage(const QString &name);
QIconSet avtLoadIconSet(const QString &name);

#endif
