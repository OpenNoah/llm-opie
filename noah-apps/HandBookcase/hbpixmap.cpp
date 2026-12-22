// Picture loading (see hbpublic.h).

#include "hbpublic.h"

QPixmap hbLoadPixmap(const QString &path, const QString &name)
{
    QString dir(path);
    QString file(name);
    if (dir.right(1) != "/")
        dir += QString("/");
    if (file.right(4) != ".png")
        file += QString(".png");
    return QPixmap(dir + file);
}

QPixmap hbLoadPixmap(const QString &name)
{
    return hbLoadPixmap(HB_PICS_PATH, name);
}

QIconSet hbLoadIconSet(const QString &path, const QString &name)
{
    QIconSet icons;
    QString base(name);
    if (base.right(4) == ".png")
        base = base.left(base.length() - 4);
    icons.setPixmap(hbLoadPixmap(path, base + ".png"), QIconSet::Automatic, QIconSet::Normal);
    icons.setPixmap(hbLoadPixmap(path, base + "_clk.png"), QIconSet::Automatic, QIconSet::Active);
    icons.setPixmap(hbLoadPixmap(path, base + "_gry.png"), QIconSet::Automatic, QIconSet::Disabled);
    return icons;
}

// RE: vendor: nothing calls this one. Not declared in hbpublic.h: the extra declaration
// shifts gcc's internal numbering and changes HBViewMenu::procBtnSearchClicked.
QIconSet hbLoadIconSet(const QString &name)
{
    return hbLoadIconSet(HB_PICS_PATH, name);
}
