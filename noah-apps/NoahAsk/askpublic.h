// Shared declarations: pictures, the loader thread and its libraries, the package of the command line.

#ifndef ASKPUBLIC_H
#define ASKPUBLIC_H

#include <iostream>

#include <qstring.h>

#define PACKAGE_DB "/Settings/eask/qpkg.db"

/* The path of a picture in noahask's directory (libeaskimg) */
QString nk2_qembed_findData(const char *name);

/* loadso(), a thread, opens the libraries when the program starts */
enum SO_THREAD_STATE { SO_IDLE = 0, SO_RUN = 1, SO_STOP = 2, SO_END = 3 };
SO_THREAD_STATE getThreadState();
void setThreadState(SO_THREAD_STATE state);
void unloadso();

extern void *qview_handle;          // libqview.so
extern void *tutorship_handle;      // libtutorship.so
extern void *askedit_handle;        // libAskEdit.so

/* The package given on the command line, or null */
extern QString gs_eask_PackageSSL;

/* 0: the package is one of the vendor's; else what is wrong with it */
int checkout(QString path);

#endif
