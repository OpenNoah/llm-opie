// Picture loading (see gdkpublic.h).

#include "gdkpublic.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>

const QString &gdkTmp()
{
    static QString s_base;
    if (s_base.isNull()) {
        s_base = noahUnpackBase("/tmp/GDK/");
        noahMakeDirs("/tmp/GDK");
    }
    return s_base;
}
#endif

QPixmap gdkLoadPixmap(const QString &name)
{
    QString file = name;
    QPixmap pix(file);
    if (pix.isNull()) {
        file = GDK_PICS_PATH + name + ".png";
        pix.load(file);
    }
    return pix;
}

QIconSet gdkLoadIconSet(const QString &name)
{
    QIconSet icons;
    icons.setPixmap(gdkLoadPixmap(name), QIconSet::Automatic, QIconSet::Normal);
    icons.setPixmap(gdkLoadPixmap(name + "_clk"), QIconSet::Automatic, QIconSet::Active);
    icons.setPixmap(gdkLoadPixmap(name + "_gry"), QIconSet::Automatic, QIconSet::Disabled);
    return icons;
}
