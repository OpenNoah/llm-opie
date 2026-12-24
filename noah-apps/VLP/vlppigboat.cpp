/* vlppigboat.cpp -- VLPPigboat (vendor 0x5126B0..0x514850). */

#include "vlppigboat.h"
#include <stdlib.h>
#include "nk2pub.h"


/* It keeps its depth with this much water. */
#define BALANCE_MIN 20
#define BALANCE_MAX 22

int     VLPPigboat::s_iNum = 0;
QImage* VLPPigboat::s_pImgBase = 0;
QImage* VLPPigboat::s_pImgBoat = 0;

void VLPPigboat::redraw()
{
    *m_pImage = s_pImgBase->copy();
    paintTransImage(*s_pImgBoat, *m_pImage, 0.5, m_iBoatX, m_iBoatY, -1, -1);
}

void VLPPigboat::endMoveSelectedPart(int dx, int dy)
{
    QRect r = tryToMoveSelectedPart(dx, dy);
    m_iBoatX = r.left();
    m_iBoatY = r.top();
    redraw();
}

void VLPPigboat::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgBase) {
        delete s_pImgBase;
        s_pImgBase = 0;
    }
    if (s_pImgBoat) {
        delete s_pImgBoat;
        s_pImgBoat = 0;
    }
}

void VLPPigboat::setWaterCapability(int n)
{
    m_dbMove = 0;
    m_iWaterCapability = n;
    qDebug("m_iWaterCapability: %d", n);
}

VLPPigboat::~VLPPigboat()
{
    s_iNum--;
    freeOriginImages();
}

void VLPPigboat::timeChanged(long ms)
{
    int old = m_iBoatY;
    int y;
    if (m_iWaterCapability < BALANCE_MIN) {
        m_dbMove += (double)(BALANCE_MIN - m_iWaterCapability) * ms / TIME_UNIT;
        int d = (int)m_dbMove;
        m_dbMove -= d;
        y = old - d;
        if (y < 0)
            y = 0;
    } else if (m_iWaterCapability > BALANCE_MAX) {
        int max = s_pImgBase->height() - s_pImgBoat->height();
        m_dbMove += (double)(m_iWaterCapability - BALANCE_MAX) * ms / TIME_UNIT;
        int d = (int)m_dbMove;
        m_dbMove -= d;
        y = old + d;
        if (y > max)
            y = max;
    } else {
        return;
    }
    if (y != old) {
        m_iBoatY = y;
        redraw();
    }
}

QRect VLPPigboat::tryToMoveSelectedPart(int dx, int dy)
{
    int w = s_pImgBoat->width();
    int h = s_pImgBoat->height();
    int x = m_iBoatX + dx;
    int y = m_iBoatY + dy;
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    if (x > s_pImgBase->width() - w)
        x = s_pImgBase->width() - w;
    if (y > s_pImgBase->height() - h)
        y = s_pImgBase->height() - h;
    return QRect(x, y, w, h);
}

long VLPPigboat::selectPart(int x, int y)
{
    QRect r(m_iBoatX, m_iBoatY, s_pImgBoat->width(), s_pImgBoat->height());
    m_bSelected = x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom();
    return m_bSelected;
}

QRect VLPPigboat::selectedPartRect()
{
    if (!m_bSelected)
        return QRect();
    return QRect(m_iBoatX, m_iBoatY, s_pImgBoat->width(), s_pImgBoat->height());
}

void VLPPigboat::loadOriginImages()
{
    if (!s_pImgBase) {
        s_pImgBase = new QImage;
        loadResImg(*s_pImgBase, "shuichi", 1);
    }
    if (!s_pImgBoat) {
        s_pImgBoat = new QImage;
        loadResImg(*s_pImgBoat, "qianting", 1);
    }
}

VLPPigboat::VLPPigboat(int x, int y)
    : VLPUtensil(UT_PIGBOAT, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_iWaterCapability = 14;
    m_iBoatX = 35;
    m_bSelected = 0;
    m_iBoatY = 0;
    m_dbMove = 0;
    redraw();
    mainImageChanged();
}

void VLPPigboat::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_iWaterCapability));
    list.append(QString::number(m_iBoatX));
    list.append(QString::number(m_iBoatY));
}

void VLPPigboat::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_iWaterCapability = list[n++].toInt();
    m_iBoatX = list[n++].toInt();
    m_iBoatY = list[n++].toInt();
    redraw();
}
