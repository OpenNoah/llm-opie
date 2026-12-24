/* vlpgraduatedflask.cpp -- VLPGraduatedFlask (vendor 0x4DF940..0x4E05B0). */

#include "vlpgraduatedflask.h"
#include <stdlib.h>
#include "nk2pub.h"


int     VLPGraduatedFlask::s_iNum = 0;
QImage* VLPGraduatedFlask::s_pImgUpright = 0;
QImage* VLPGraduatedFlask::s_pImgSlant = 0;

/* The room of the liquid, the lip (relative to the picture) and the capacity
 * (names ours). */
static QRect  s_rectUpright(QPoint(7, 1), QPoint(34, 164));
static QRect  s_rectSlant(QPoint(1, 7), QPoint(164, 34));
static QPoint s_pntDump(1, 38);
static double s_dbMaxVolume = s_rectUpright.height() / 1.5;

double VLPGraduatedFlask::maxVolume()
{
    return s_dbMaxVolume;
}

QRect VLPGraduatedFlask::fullLiquidRect()
{
    if (m_status == VS_SLANT)
        return s_rectSlant;
    return s_rectUpright;
}

QPoint VLPGraduatedFlask::dumpPoint()
{
    if (m_status == VS_SLANT)
        return s_pntDump;
    return QPoint(0, 0);
}

void VLPGraduatedFlask::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgUpright) {
        delete s_pImgUpright;
        s_pImgUpright = 0;
    }
    if (s_pImgSlant) {
        delete s_pImgSlant;
        s_pImgSlant = 0;
    }
}

void VLPGraduatedFlask::readDataFromStringList(QStringList& list, int& n)
{
    VLPVessel::readDataFromStringList(list, n);
}

void VLPGraduatedFlask::saveDataToStringList(QStringList& list)
{
    VLPVessel::saveDataToStringList(list);
}

VLPGraduatedFlask::~VLPGraduatedFlask()
{
    s_iNum--;
    freeOriginImages();
}

void VLPGraduatedFlask::loadOriginImages()
{
    if (!s_pImgUpright) {
        s_pImgUpright = new QImage;
        loadResImg(*s_pImgUpright, "liangt", 1);
    }
    if (!s_pImgSlant) {
        s_pImgSlant = new QImage;
        loadResImg(*s_pImgSlant, "liangt2", 1);
    }
}

/* The change below makes it upright. */
VLPGraduatedFlask::VLPGraduatedFlask(int x, int y)
    : VLPVessel(UT_GRADUATED_FLASK, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_status = VS_SLANT;
    changeStatus();
}
