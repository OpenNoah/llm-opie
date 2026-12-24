/* vlpLoadPixmap: VLP's picture loader (nk2LoadPixmap's body with VLP's picture directory). */
#include <qpixmap.h>
#include <qiconset.h>
#include <qstring.h>
#include <stdlib.h>
#include "nk2pub.h"

extern QString PICS_PATH;     /* vlfree.cpp: $OPIEDIR/pics/np1000/VLP/ */


/* name as a file, else PICS_PATH/name.png, else PICS_PATH/name.bmp. */
QPixmap vlpLoadPixmap(const QString& name)
{
    QString file = name;
    QPixmap pm(file);
    if (pm.isNull()) {
        file = PICS_PATH + name + ".png";
        pm.load(file, 0, QPixmap::Auto);
    }
    if (pm.isNull()) {     /* a second, separate test (vendor block order) */
        file = PICS_PATH + name + ".bmp";
        pm.load(file, 0, QPixmap::Auto);
    }
    return pm;
}

/* uncalled (no caller, so no dynamic symbol; the name is ours): an icon
 * set from name, name_clk (active) and name_gry (disabled). */
QIconSet vlpLoadIconSet(const QString& name)
{
    QIconSet ic;
    ic.setPixmap(vlpLoadPixmap(name), QIconSet::Automatic, QIconSet::Normal);
    ic.setPixmap(vlpLoadPixmap(name + "_clk"), QIconSet::Automatic, QIconSet::Active);
    ic.setPixmap(vlpLoadPixmap(name + "_gry"), QIconSet::Automatic, QIconSet::Disabled);
    return ic;
}
