// The colours of new objects in the programs of 数学画板 (DMS). The vendor's header defines them as statics, so each
// object file that sees it has its own copy and its own initialiser.
#ifndef DMSCOLORTABLE_H
#define DMSCOLORTABLE_H

#include <qstring.h>
#include <qcolor.h>

static QColor s_dmsColors[] = {
    Qt::blue, Qt::red, Qt::green, Qt::cyan, Qt::darkYellow,
    Qt::darkMagenta, Qt::darkGray, Qt::darkGreen, Qt::darkBlue, Qt::yellow
};

#endif
