/* vleLoadPixmap: VLE's picture loader. */
#include "vldeps.h"

extern QString PICS_PATH;

/* name as a file, else PICS_PATH/name.png. */
QPixmap vleLoadPixmap(const QString& name)
{
    /* the vendor's shape: one local path, one pixmap returned by NRVO
     * (2026-12-18) */
    QString path(name);
    QPixmap pm(path, 0, QPixmap::Auto);
    if (pm.isNull()) {
        path = PICS_PATH + name + ".png";   /* Qt's inline operator+(QString, const char*) */
        pm.load(path, 0, QPixmap::Auto);
    }
    return pm;
}
