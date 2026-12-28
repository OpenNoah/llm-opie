// The program's pictures
#include <qiconset.h>

#include "nk2pub.h"
#include "programsalon.h"

QImage psLoadImage(const QString &name)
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
QIconSet psLoadIconSet(const QString &name)
{
    QIconSet set;
    set.setPixmap(psLoadPixmap(name), QIconSet::Automatic, QIconSet::Normal);
    set.setPixmap(psLoadPixmap(name + "_clk"), QIconSet::Automatic, QIconSet::Active);
    set.setPixmap(psLoadPixmap(name + "_gry"), QIconSet::Automatic, QIconSet::Disabled);
    return set;
}

QPixmap psLoadPixmap(const QString &name)
{
    QString file = name;
    QPixmap pm(file);
    if (pm.isNull()) {
        file = PICS_PATH + name + ".png";
        pm.load(file);
    }
    return pm;
}
