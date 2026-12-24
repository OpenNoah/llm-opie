/* vlpoverflowcup.cpp -- VLPOverflowCup (vendor 0x4F6E60..0x4F78F0). */

#include "vlpoverflowcup.h"
#include <stdlib.h>
#include "nk2pub.h"


int     VLPOverflowCup::s_iNum = 0;
QImage* VLPOverflowCup::s_pImgUpright = 0;

/* The room of the liquid, the lip (relative to the picture) and the capacity
 * (names ours). */
static QRect  s_rectUpright(QPoint(2, 1), QPoint(60, 75));
static QPoint s_pntDump(82, 24);
static double s_dbMaxVolume = s_rectUpright.height() * 4.0;

double VLPOverflowCup::maxVolume()
{
    return s_dbMaxVolume;
}

QRect VLPOverflowCup::fullLiquidRect()
{
    return s_rectUpright;
}

QPoint VLPOverflowCup::dumpPoint()
{
    return s_pntDump;
}

/* What stays under the spout. */
double VLPOverflowCup::dumpMinVolume()
{
    return 200;
}

void VLPOverflowCup::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgUpright) {
        delete s_pImgUpright;
        s_pImgUpright = 0;
    }
}

void VLPOverflowCup::readDataFromStringList(QStringList& list, int& n)
{
    VLPVessel::readDataFromStringList(list, n);
}

void VLPOverflowCup::saveDataToStringList(QStringList& list)
{
    VLPVessel::saveDataToStringList(list);
}

VLPOverflowCup::~VLPOverflowCup()
{
    s_iNum--;
    freeOriginImages();
}

void VLPOverflowCup::loadOriginImages()
{
    if (!s_pImgUpright) {
        s_pImgUpright = new QImage;
        loadResImg(*s_pImgUpright, "jiaobei", 1);
    }
}

/* The change below makes it upright. */
VLPOverflowCup::VLPOverflowCup(int x, int y)
    : VLPVessel(UT_OVERFLOW_CUP, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_status = VS_SLANT;
    changeStatus();
}
