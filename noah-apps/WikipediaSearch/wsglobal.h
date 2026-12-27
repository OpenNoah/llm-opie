// WikipediaSearch's shared declarations: picture loading (wsLoadPixmap) and the paths.
// Header-defined statics: every file that includes this header constructs its own
// copies (as the vendor's code does). Names of the statics ours.

#ifndef WSGLOBAL_H
#define WSGLOBAL_H

#include <qstring.h>
#include <qpixmap.h>
#include <qiconset.h>
#include <stdlib.h>

static QString WS_PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/WikipediaSearch/";
static QString WS_APP_NAME("Wikipedia Search");                         // unused
static QString WS_DATA_PATH("/mnt/UsrDisk/WikipediaSearch/");           // unused
static QString WS_SETTINGS_PATH("/mnt/Settings/WikipediaSearch/");
static QString WS_CONFIG_FILE("wsdata.conf");
static QString WS_BOOKMARK_FILE("bookmark.conf");

// The name of the open pack's own config file. RE: vendor: set, but nothing reads it.
extern QString g_strBookmarkName;

QPixmap wsLoadPixmap(const QString &path, const QString &name);
QPixmap wsLoadPixmap(const QString &name);          // from WS_PICS_PATH
QIconSet wsLoadIconSet(const QString &path, const QString &name);

#endif
