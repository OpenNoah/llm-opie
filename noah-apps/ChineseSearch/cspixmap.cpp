// Picture loading (see cspublic.h).

#include "cspublic.h"
// RE: the vendor object has a copy of QGList's vtable and count(): it includes a header that
// pulls in qglist.h (which one is not known; this one does)
#include <qimage.h>

QPixmap csLoadPixmap(const QString &path, const QString &name)
{
    QString dir(path);
    QString file(name);
    if (dir.right(1) != "/")
        dir += QString("/");
    if (file.right(4) != ".png")
        file += QString(".png");
    return QPixmap(dir + file);
}

QPixmap csLoadPixmap(const QString &name)
{
    return csLoadPixmap(CS_PICS_PATH, name);
}

QIconSet csLoadIconSet(const QString &path, const QString &name)
{
    QIconSet icons;
    QString base(name);
    if (base.right(4) == ".png")
        base = base.left(base.length() - 4);
    icons.setPixmap(csLoadPixmap(path, base + ".png"), QIconSet::Automatic, QIconSet::Normal);
    icons.setPixmap(csLoadPixmap(path, base + "_clk.png"), QIconSet::Automatic, QIconSet::Active);
    icons.setPixmap(csLoadPixmap(path, base + "_gry.png"), QIconSet::Automatic, QIconSet::Disabled);
    return icons;
}

// RE: vendor: nothing calls this one. Not declared in cspublic.h, as in HandBookcase.
QIconSet csLoadIconSet(const QString &name)
{
    return csLoadIconSet(CS_PICS_PATH, name);
}

#ifdef NOAH_HOST_RESIZE
#define hbLoadPixmap csLoadPixmap
#include "hbbackground.h"
#endif
