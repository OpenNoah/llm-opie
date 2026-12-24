/* nk2pub.cpp: the picture loaders of the NK2 widgets. */

#include "nk2pub.h"
#include <qiconset.h>

QPixmap nk2LoadPixmap(const QString& name)
{
    /* one local reassigned per extension, as in the vendor; load's result is ignored, isNull
     * decides. */
    QString file = name;
    QPixmap pm(file);
    if (pm.isNull()) {
        file = s_nk2pubPath + name + ".png";
        pm.load(file, 0, QPixmap::Auto);
    }
    if (pm.isNull()) {     /* a second, separate test (vendor block order) */
        file = s_nk2pubPath + name + ".bmp";
        pm.load(file, 0, QPixmap::Auto);
    }
    return pm;
}

QIconSet nk2LoadIconSet(const QString& name)
{
    QIconSet set;
    set.setPixmap(nk2LoadPixmap(name), QIconSet::Automatic, QIconSet::Normal);
    set.setPixmap(nk2LoadPixmap(name + "_clk"), QIconSet::Automatic, QIconSet::Active);
    set.setPixmap(nk2LoadPixmap(name + "_gry"), QIconSet::Automatic, QIconSet::Disabled);
    return set;
}
