// Picture loading (see wsglobal.h).

#include "wsglobal.h"
// RE: the vendor object has a copy of QGList's vtable and count(): it includes a header that
// pulls in qglist.h (which one is not known; this one does)
#include <qimage.h>

QPixmap wsLoadPixmap(const QString &path, const QString &name)
{
    QString dir(path);
    QString file(name);
    if (dir.right(1) != "/")
        dir += QString("/");
    if (file.right(4) != ".png")
        file += QString(".png");
    return QPixmap(dir + file);
}

QPixmap wsLoadPixmap(const QString &name)
{
    return wsLoadPixmap(WS_PICS_PATH, name);
}

QIconSet wsLoadIconSet(const QString &path, const QString &name)
{
    QIconSet icons;
    QString base(name);
    if (base.right(4) == ".png")
        base = base.left(base.length() - 4);
    icons.setPixmap(wsLoadPixmap(path, base + ".png"), QIconSet::Automatic, QIconSet::Normal);
    icons.setPixmap(wsLoadPixmap(path, base + "_clk.png"), QIconSet::Automatic, QIconSet::Active);
    icons.setPixmap(wsLoadPixmap(path, base + "_gry.png"), QIconSet::Automatic, QIconSet::Disabled);
    return icons;
}

// RE: vendor: nothing calls this one.
QIconSet wsLoadIconSet(const QString &name)
{
    return wsLoadIconSet(WS_PICS_PATH, name);
}

#ifdef NOAH_HOST_RESIZE
#include "hbpublic.h"
#include "hbbackground.h"
#endif
