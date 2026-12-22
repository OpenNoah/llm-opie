/* vloloadpixmap.cpp -- VLO's picture loader (vendor TU 0x5363B0..0x537360:
 * static initialiser 0x5363B0, vloLoadPixmap 0x5366A4, an uncalled icon
 * set loader 0x536E6C). The source name is unknown; the name is ours.
 * nk2LoadPixmap's body with VLO's picture directory.
 *
 * Verification: checked against the disassembly only (first pass). */

#include <qpixmap.h>
#include <qiconset.h>
#include <qstring.h>
#include <stdlib.h>

extern QString PICS_PATH;     /* vlfree.cpp: $OPIEDIR/pics/np1000/VLO/ */

/* The NK2 picture directory every NK2 TU gets (unused here). */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

/* name as a file, else PICS_PATH/name.png, else PICS_PATH/name.bmp. */
QPixmap vloLoadPixmap(const QString& name)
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
QIconSet vloLoadIconSet(const QString& name)
{
    QIconSet ic;
    ic.setPixmap(vloLoadPixmap(name), QIconSet::Automatic, QIconSet::Normal);
    ic.setPixmap(vloLoadPixmap(name + "_clk"), QIconSet::Automatic, QIconSet::Active);
    ic.setPixmap(vloLoadPixmap(name + "_gry"), QIconSet::Automatic, QIconSet::Disabled);
    return ic;
}
