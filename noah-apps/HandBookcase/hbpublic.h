// HandBookcase's shared declarations: picture loading (hbLoadPixmap) and the paths.
// Header-defined statics: every file that includes this header constructs its own
// copies (as the vendor's code does). Names of the statics ours.

#ifndef HBPUBLIC_H
#define HBPUBLIC_H

#include <qstring.h>
#include <qpixmap.h>
#include <qiconset.h>
#include <stdlib.h>

static const QString HB_PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/HandBookcase/";
static const QString HB_SETTINGS_PATH("/mnt/Settings/HandBookcase/");

// The name of the bookmark list given to txtview.
extern QString g_strBookmarkName;

QPixmap hbLoadPixmap(const QString &path, const QString &name);
QPixmap hbLoadPixmap(const QString &name);          // from HB_PICS_PATH
#ifdef NOAH_HOST_RESIZE
// A background picture for a page of size w x h: the picture at the top, in the middle, its
// stripes around it.
QPixmap hbBackground(const QString &name, int w, int h);
#endif
QIconSet hbLoadIconSet(const QString &path, const QString &name);

#endif
