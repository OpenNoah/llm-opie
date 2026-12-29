// The NK2 pictures, GDK's version of ../nk2public/src/nk2common.h: a name that is no picture itself is looked up in the
// NK2 folder (with ".png").

#ifndef NK2COMMON_H
#define NK2COMMON_H

#include <qstring.h>
#include <qpixmap.h>
#include <stdlib.h>

// The NK2 pictures directory; a file static in every object that includes this.
static const QString NK2_PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

inline QPixmap nk2Pixmap(const QString &name)
{
    QString file = name;
    QPixmap pix(file);
    if (pix.isNull()) {
        file = NK2_PICS_PATH + name + ".png";
        pix.load(file);
    }
    return pix;
}

#endif // NK2COMMON_H
