// Picture loading (see tvpublic.h): vendor object 4. tvLoadPixmap is the search apps'
// hbLoadPixmap (HandBookcase) with another directory.

#include "tvpublic.h"
#include <stdlib.h>

// The pictures' directory (name ours).
static QString TV_PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/txtview/";

QIconSet tvLoadIconSet(const QString &name)
{
    return tvLoadIconSet(TV_PICS_PATH, name);
}

QImage tvLoadImage(const QString &name)
{
    return tvLoadImage(TV_PICS_PATH, name);
}

QIconSet tvLoadIconSet(const QString &path, const QString &name)
{
    QIconSet icons;
    QString n = name;
    if (n.right(4) == ".png")
        n = n.left(n.length() - 4);
    icons.setPixmap(tvLoadPixmap(path, n + "_NOR.png"), QIconSet::Automatic, QIconSet::Normal);
    icons.setPixmap(tvLoadPixmap(path, n + "_CLK.png"), QIconSet::Automatic, QIconSet::Active);
    icons.setPixmap(tvLoadPixmap(path, n + "_GRY.png"), QIconSet::Automatic,
                    QIconSet::Disabled);
    return icons;
}

QPixmap tvLoadPixmap(const QString &path, const QString &name)
{
    QString p = path;
    QString n = name;
    if (p.right(1) != "/")
        p += QString("/");
    if (n.right(4) != ".png")
        n += QString(".png");
    return QPixmap(p + n);
}

QImage tvLoadImage(const QString &path, const QString &name)
{
    QString p = path;
    QString n = name;
    if (p.right(1) != "/")
        p += QString("/");
    if (n.right(4) != ".png")
        n += QString(".png");
    return QImage(p + n);
}

QPixmap tvLoadPixmap(const QString &name)
{
    return tvLoadPixmap(TV_PICS_PATH, name);
}
