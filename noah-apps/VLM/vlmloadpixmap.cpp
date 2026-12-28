/* vlmLoadPixmap: VLM's picture loader, a unit of its own as in the vendor binary. */
#include <qpixmap.h>
#include <qiconset.h>
#include <qstring.h>
#include <stdlib.h>
#include "nk2pub.h"

extern QString PICS_PATH;     /* vlfree.cpp */

QPixmap vlmLoadPixmap(const QString& name)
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

/* An icon set: name, name_clk (active), name_gry (disabled). Nobody calls it, the name is ours. */
QIconSet vlmLoadIconSet(const QString& name)
{
    QIconSet set;
    set.setPixmap(vlmLoadPixmap(name), QIconSet::Automatic, QIconSet::Normal);
    set.setPixmap(vlmLoadPixmap(name + "_clk"), QIconSet::Automatic, QIconSet::Active);
    set.setPixmap(vlmLoadPixmap(name + "_gry"), QIconSet::Automatic, QIconSet::Disabled);
    return set;
}
