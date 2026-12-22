// tvpublic.h: libTxtView's shared declarations: picture loading (tvLoad*) and the
// window lookup used by the C API. Names of the functions are the vendor's.

#ifndef TVPUBLIC_H
#define TVPUBLIC_H

#include <qstring.h>
#include <qimage.h>
#include <qpixmap.h>
#include <qiconset.h>

class QWidget;

// The pictures of name under path: ".png" is appended when missing, and "/" between
// them when path does not end in one. The one-argument forms load from
// $OPIEDIR/pics/np1000/txtview/.
QImage tvLoadImage(const QString &path, const QString &name);
QImage tvLoadImage(const QString &name);
QPixmap tvLoadPixmap(const QString &path, const QString &name);
QPixmap tvLoadPixmap(const QString &name);
// An icon set from <name>_NOR.png (normal), _CLK.png (active) and _GRY.png (disabled).
QIconSet tvLoadIconSet(const QString &path, const QString &name);
QIconSet tvLoadIconSet(const QString &name);

// The parent for the reader's windows: the active window, else the focus widget, else
// the main widget.
QWidget *getParentWidget();

// Shared state of the C API (txtview.cpp; names are the vendor's).
// The general bookmark list: the file under $OPIEDIR that NK2_TV_OpenLocalFile and the
// bookmark window use.
extern char GeneralBookmarkName[];
// The bookmark list name (bytes 0..255) and the item id within it (from byte 256) of
// the text being read; set by the C API before it opens the reader.
extern char gs_BookmarkInfo[512];
// Group of the general bookmark list mapping file ids to file paths.
extern QString gs_FileId_GroupName;

#endif
