/* vlpwood.cpp -- VLPWood (vendor 0x50AA40..0x50C8E0). */

#include "vlpwood.h"
#include <math.h>
#include <stdlib.h>
#include "nk2pub.h"


const double WOOD_DENSITY = 0.42;

int     VLPWood::s_iNum = 0;
QImage* VLPWood::s_pImgOrigin = 0;

void VLPWood::setWeight(double w)
{
    m_dbWeight = w;
}

void VLPWood::setHeight(double h)
{
    m_dbHeight = h;
}

void VLPWood::setArea(double a)
{
    m_dbArea = a;
}

double VLPWood::volume()
{
    return m_dbArea * m_dbHeight;
}

void VLPWood::readDataOK()
{
    attrChanged();
}

void VLPWood::calWeight()
{
    m_dbWeight = m_dbHeight * m_dbArea * WOOD_DENSITY;
}

void VLPWood::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgOrigin) {
        delete s_pImgOrigin;
        s_pImgOrigin = 0;
    }
}

void VLPWood::attrChanged()
{
    calWeight();
    int w = (int)(PIXELS_PER_CM * sqrt(m_dbArea));
    int h = (int)(PIXELS_PER_CM * m_dbHeight);
    qDebug("w: %d, h: %d", w, h);
    *m_pImage = s_pImgOrigin->copy(0, 0, w, h);
    mainImageChanged();
    VLPUtensil::attrChanged();
}

VLPWood::~VLPWood()
{
    s_iNum--;
    freeOriginImages();
}

void VLPWood::loadOriginImages()
{
    if (!s_pImgOrigin) {
        s_pImgOrigin = new QImage;
        loadResImg(*s_pImgOrigin, "muwen", 1);
    }
}

VLPWood::VLPWood(int x, int y)
    : VLPUtensil(UT_WOOD, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_dbWeight = 5;
    m_dbHeight = 3;
    m_dbArea = 4;
    attrChanged();
}

void VLPWood::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_dbWeight));
    list.append(QString::number(m_dbHeight));
    list.append(QString::number(m_dbArea));
}

void VLPWood::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_dbWeight = list[n++].toDouble();
    m_dbHeight = list[n++].toDouble();
    m_dbArea = list[n++].toDouble();
}
