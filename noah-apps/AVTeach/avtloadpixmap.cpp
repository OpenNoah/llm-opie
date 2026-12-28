#include "avtglobal.h"
#include "nk2pub.h"

QPixmap avtLoadPixmap(const QString &name)
{
    QString fileName = name;
    QPixmap pixmap(fileName);
    if (pixmap.isNull()) {
        fileName = PICS_PATH + name + ".png";
        pixmap.load(fileName);
    }
    return pixmap;
}

QImage avtLoadImage(const QString &name)
{
    QString fileName = name;
    QImage image(fileName);
    if (image.isNull()) {
        fileName = PICS_PATH + name + ".png";
        image.load(fileName);
    }
    return image;
}

QIconSet avtLoadIconSet(const QString &name)
{
    QIconSet set;
    set.setPixmap(avtLoadPixmap(name), QIconSet::Automatic, QIconSet::Normal);
    set.setPixmap(avtLoadPixmap(name + "_clk"), QIconSet::Automatic, QIconSet::Active);
    set.setPixmap(avtLoadPixmap(name + "_gry"), QIconSet::Automatic, QIconSet::Disabled);
    return set;
}
