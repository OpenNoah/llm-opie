/* vlpstone.cpp -- VLPStone (vendor 0x50C8E0..0x50E050). */

#include "vlpstone.h"
#include <stdlib.h>
#include "nk2pub.h"


const double STONE_DENSITY = 49.0 / 8;

int     VLPStone::s_iNum = 0;
QImage* VLPStone::s_pImgOrigin = 0;

void VLPStone::setWeight(double w)
{
    m_dbWeight = w;
}

void VLPStone::setVolume(double v)
{
    m_dbVolume = v;
}

void VLPStone::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgOrigin) {
        delete s_pImgOrigin;
        s_pImgOrigin = 0;
    }
}

void VLPStone::attrChanged()
{
    VLPUtensil::attrChanged();
}

VLPStone::~VLPStone()
{
    s_iNum--;
    freeOriginImages();
}

void VLPStone::loadOriginImages()
{
    if (!s_pImgOrigin) {
        s_pImgOrigin = new QImage;
        loadResImg(*s_pImgOrigin, "shikuai", 1);
    }
}

VLPStone::VLPStone(int x, int y)
    : VLPUtensil(UT_STONE, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_dbWeight = 49;
    m_dbVolume = 8;
    *m_pImage = s_pImgOrigin->copy();
    mainImageChanged();
}

void VLPStone::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_dbWeight));
    list.append(QString::number(m_dbVolume));
}

void VLPStone::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_dbWeight = list[n++].toDouble();
    m_dbVolume = list[n++].toDouble();
}
