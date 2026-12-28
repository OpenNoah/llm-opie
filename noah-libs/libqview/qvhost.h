// Host-native builds (noah-qws): included before every source of sdzs, libqview, libtutorship,
// libprecise, libnoone and libAskEdit (native/Makefile). Files under the device's root, a folder for
// temporary files of this process alone, popups over their window, pages of any size.
#ifndef QVHOST_H
#define QVHOST_H
#if defined(NOAH_HOST_PORT) && defined(__cplusplus)

#include <stdio.h>
#include <sys/vfs.h>
#include <sqlite3.h>
#include <qpe/noahfileops.h>
#include <qpe/noahpage.h>
#include <qpe/noahresize.h>
#include <qpe/noahrootfs.h>

#define fopen(p, m)         fopen(NOAH_PATH_C(p), m)
#define sqlite3_open(p, d)  sqlite3_open(NOAH_PATH_C(p), d)

// The vendor's messages have whole texts as the format
static inline void qvDebug(const char *, ...) {}
#define qDebug qvDebug

// "/tmp/qview/<pid>-/" (libeaskimg)
const QString &qvTmp();

// The vendor's places for popups: the middle of the screen
static inline void qvCentre(QWidget *w)
{
    w->setGeometry(noahPopupRect(w->parentWidget(), QRect((320 - w->width()) / 2, (240 - w->height()) / 2, w->width(), w->height())));
}

// A page opens at the size of the one before it, also if it has no parent
static inline void qvPage(QWidget *w)
{
    NoahPage *p = new NoahPage(w);
    if (!w->parentWidget())
        p->openFrom(noahPageOf(0));
}

#endif
#endif
