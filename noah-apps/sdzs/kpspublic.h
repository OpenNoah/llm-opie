// Shared declarations: pictures, the data directory, the loader thread and its libraries.

#ifndef KPSPUBLIC_H
#define KPSPUBLIC_H

#include <qstring.h>

static QString KPS_SETTINGS_PATH("/Settings/");

/* The path of a picture, ".png" added if the name has no ending */
QString kpsLoadPixmap(const QString &path, const QString &name);
QString kpsLoadPixmap(const QString &name);
QString kpsLoadIconSet(const QString &path, const QString &name);

/* The path of a picture in noahask's directory (libeaskimg) */
QString nk2_qembed_findData(const char *name);

/* loadso(), a thread, opens the two libraries when the program starts */
enum SO_THREAD_STATE { SO_IDLE = 0, SO_RUN = 1, SO_STOP = 2, SO_END = 3 };
SO_THREAD_STATE getThreadState();
void setThreadState(SO_THREAD_STATE state);

extern void *qview_handle;          // libqview.so: the questions
extern void *tutorship_handle;      // libtutorship.so: menu and search

#endif
