#ifndef PROGRAMSALON_H
#define PROGRAMSALON_H

#include <qstring.h>
#include <qpixmap.h>
#include <qimage.h>

// Length of the buffers for shell commands. 500 is the vendor's: a longer file name writes
// behind the end.
#ifdef __mips__
#define CMD_SIZE 500
#else
#define CMD_SIZE 8192
#endif

// main.cpp
extern QString PICS_PATH;
extern QString CONFIG_PATH;
extern QString CONFIG_NAME;
extern QString DEFAULT_DIR;
extern QString TEMP_DIR;
extern QString HEAD_LEAD_FILENAME;
extern QString GUIDE_FILENAME;
extern QString DissertationIT_FILE;
extern QString gs_projectExt;
extern QString gs_pstExt;
extern QString gs_pscExt;
extern QString BUTTON_STYLE;
extern int g_iPlayHead;
extern const char *IDE_EXT_NAME[];

int isExistsSDCard();
void createDefautDir();
QString logicDiskFileName(QString &name);
void saveConfig();
void loadConfig();
void execIE(const char *path);
void execNEPlayer(const char *path);

// ide.cpp
void execIDE(const char *path, int mode);

// psloadpixmap.cpp
QPixmap psLoadPixmap(const QString &name);
QImage psLoadImage(const QString &name);

// psreader.cpp
void losetupLoop();

#endif
