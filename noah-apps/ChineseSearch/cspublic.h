// ChineseSearch's shared declarations: picture loading (csLoadPixmap) and the paths.
// Header-defined statics: every file that includes this header constructs its own
// copies (as the vendor's code does). Names of the statics ours.

#ifndef CSPUBLIC_H
#define CSPUBLIC_H

#include <qstring.h>
#include <qpixmap.h>
#include <qiconset.h>
#include <stdlib.h>

static const QString CS_PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/ChineseSearch/";
static const QString CS_SETTINGS_PATH("/mnt/Settings/ChineseSearch/");

// The name of the bookmark list of the open pack.
extern QString g_strBookmarkName;

QPixmap csLoadPixmap(const QString &path, const QString &name);
QPixmap csLoadPixmap(const QString &name);          // from CS_PICS_PATH
#ifdef NOAH_HOST_RESIZE
// See ../HandBookcase/hbpublic.h
QPixmap hbBackground(const QString &name, int w, int h);
#endif
QIconSet csLoadIconSet(const QString &path, const QString &name);

#endif
