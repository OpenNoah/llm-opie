// The program's pictures
#include <qiconset.h>

#include "nk2pub.h"
#include "noahrtx.h"

QImage rtxLoadImage(const QString &name)
{
    QString file = name;
    QImage img(file);
    if (img.isNull()) {
        file = PICS_PATH + name + ".png";
        img.load(file);
    }
    return img;
}

// Nothing calls it, the name is ours
QIconSet rtxLoadIconSet(const QString &name)
{
    QIconSet set;
    set.setPixmap(rtxLoadPixmap(name), QIconSet::Automatic, QIconSet::Normal);
    set.setPixmap(rtxLoadPixmap(name + "_clk"), QIconSet::Automatic, QIconSet::Active);
    set.setPixmap(rtxLoadPixmap(name + "_gry"), QIconSet::Automatic, QIconSet::Disabled);
    return set;
}

QPixmap rtxLoadPixmap(const QString &name)
{
    QString file = name;
    QPixmap pm(file);
    if (pm.isNull()) {
        file = PICS_PATH + name + ".png";
        pm.load(file);
    }
    return pm;
}
