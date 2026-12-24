/* vleLoadPixmap: VLE's picture loader. */
#include "vldeps.h"
#include <qiconset.h>
#include <qimage.h>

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

/* Nobody calls these two; the names are ours (VLC's vlcLoadIconSet is used). The icon set of name, name_clk, name_gry. */
QIconSet vleLoadIconSet(const QString& name)
{
    QIconSet set;
    set.setPixmap(vleLoadPixmap(name), QIconSet::Automatic, QIconSet::Normal);
    set.setPixmap(vleLoadPixmap(name + "_clk"), QIconSet::Automatic, QIconSet::Active);
    set.setPixmap(vleLoadPixmap(name + "_gry"), QIconSet::Automatic, QIconSet::Disabled);
    return set;
}

QImage vleLoadImage(const QString& name)
{
    QString path(name);
    QImage img(path);
    if (img.isNull()) {
        path = PICS_PATH + name + ".png";
        img.load(path);
    }
    return img;
}
