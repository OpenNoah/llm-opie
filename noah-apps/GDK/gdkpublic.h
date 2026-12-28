// GDK's shared declarations: the paths, picture loading, the main window. Header-defined statics: every file that
// includes this header constructs its own copies (as the vendor's code does). Names of the statics ours.

#ifndef GDKPUBLIC_H
#define GDKPUBLIC_H

#include <qstring.h>
#include <qpixmap.h>
#include <qiconset.h>
#include <stdlib.h>
#include "nk2common.h"

static const QString GDK_SETTINGS_PATH("/mnt/Settings/GDK/");
static const QString GDK_DATA_FILE("gdkdata.conf");
static const QString GDK_FAVORITE_FILE("gdkfavorite.conf");
static const QString GDK_PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/GDK/";

class GDKMainWindow;
extern GDKMainWindow *g_pMainWindow;

// A picture by its path, or by its name in GDK_PICS_PATH (without ".png").
QPixmap gdkLoadPixmap(const QString &name);
QIconSet gdkLoadIconSet(const QString &name);

// Where the pictures and drawings of a theme are copied to.
#ifdef NOAH_HOST_PORT
const QString &gdkTmp();                // this process's own
#define GDK_TMP gdkTmp()
#else
#define GDK_TMP "/tmp/"
#endif

#endif
