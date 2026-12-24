/* vlpmercurybaro.cpp -- VLPMercuryBaro (vendor 0x4E4360..0x4E5260). */

#include "vlpmercurybaro.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qfontmetrics.h>
#include <stdlib.h>
#include "nk2pub.h"

#define FULL_HEIGHT 100     /* cmHg, one pixel each */


int     VLPMercuryBaro::s_iNum = 0;
QImage* VLPMercuryBaro::s_pImgBase = 0;
QImage* VLPMercuryBaro::s_pImgLine = 0;

void VLPMercuryBaro::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgBase) {
        delete s_pImgBase;
        s_pImgBase = 0;
    }
    if (s_pImgLine) {
        delete s_pImgLine;
        s_pImgLine = 0;
    }
}

void VLPMercuryBaro::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
}

void VLPMercuryBaro::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
}

VLPMercuryBaro::~VLPMercuryBaro()
{
    s_iNum--;
    freeOriginImages();
}

void VLPMercuryBaro::loadOriginImages()
{
    if (!s_pImgBase) {
        s_pImgBase = new QImage;
        loadResImg(*s_pImgBase, "qiyaji_d", 1);
    }
    if (!s_pImgLine) {
        s_pImgLine = new QImage;
        loadResImg(*s_pImgLine, "qiyaji_g", 0);
    }
}

void VLPMercuryBaro::atmPressureChanged()
{
    if (g_dbAtmPressure > ATM_PRESSURE_MAX || g_dbAtmPressure < ATM_PRESSURE_MIN)
        return;
    if (g_dbAtmPressure > FULL_HEIGHT || g_dbAtmPressure < 0)
        return;
    int h = (int)g_dbAtmPressure;
    int y = FULL_HEIGHT - h;
    int w = s_pImgLine->width();
    QPixmap pix;
    pix = *s_pImgBase;
    QPainter p(&pix);
    if (h >= s_pImgLine->height())
        p.drawImage(15, y, *s_pImgLine);
    else
        p.drawImage(15, y, *s_pImgLine, 0, 0, w, h);
    p.setPen(Qt::blue);
    QFont font("noah", 12);
    p.setFont(font);
    p.drawText(1, y + QFontMetrics(font).height() / 2, QString::number(g_dbAtmPressure));
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(TRUE);
    mainImageChanged();
}

VLPMercuryBaro::VLPMercuryBaro(int x, int y)
    : VLPUtensil(UT_MERCURY_BARO, x, y)
{
    s_iNum++;
    loadOriginImages();
    atmPressureChanged();
}
