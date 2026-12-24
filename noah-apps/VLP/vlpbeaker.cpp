/* vlpbeaker.cpp -- VLPBeaker (vendor 0x4F5850..0x4F6E60). */

#include "vlpbeaker.h"
#include "vlphobdais.h"
#include "vlpalcoholburner.h"
#include "vlpthermometer.h"
#include <stdlib.h>
#include "nk2pub.h"


int     VLPBeaker::s_iNum = 0;
QImage* VLPBeaker::s_pImgUpright = 0;
QImage* VLPBeaker::s_pImgSlant = 0;

/* The room of the liquid, the lip (relative to the picture) and the capacity
 * (names ours). */
static QRect  s_rectUpright(QPoint(4, 1), QPoint(48, 60));
static QRect  s_rectSlant(QPoint(1, 2), QPoint(60, 46));
static QPoint s_pntDump(1, 50);
static double s_dbMaxVolume = s_rectUpright.height() / 0.55;

double VLPBeaker::emptyWeight()
{
    return 10;
}

double VLPBeaker::maxVolume()
{
    return s_dbMaxVolume;
}

QRect VLPBeaker::fullLiquidRect()
{
    if (m_status == VS_SLANT)
        return s_rectSlant;
    return s_rectUpright;
}

QPoint VLPBeaker::dumpPoint()
{
    if (m_status == VS_SLANT)
        return s_pntDump;
    return QPoint(0, 0);
}

void VLPBeaker::freeOriginImages()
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

void VLPBeaker::readDataFromStringList(QStringList& list, int& n)
{
    VLPVessel::readDataFromStringList(list, n);
}

void VLPBeaker::saveDataToStringList(QStringList& list)
{
    VLPVessel::saveDataToStringList(list);
}

/* Burners under it, or under the hob dais it stands on, heat it; otherwise it
 * goes to the temperature around. Boiling, it loses liquid. */
void VLPBeaker::timeChanged(long ms)
{
    int n = 0;
    if (!isEmpty() && m_status == VS_UPRIGHT) {
        VLPUtensil* cur = g_utensilList.current();
        VLPUtensil* dais = 0;
        VLPUtensil* u;
        for (u = g_utensilList.first(); u; u = g_utensilList.next()) {
            if (u->getType() == UT_HOB_DAIS && ((VLPHobDais*)u)->getVessel() == this) {
                dais = u;
                break;
            }
        }
        for (u = g_utensilList.first(); u; u = g_utensilList.next()) {
            if (u->getType() == UT_ALCOHOL_BURNER) {
                VLPUtensil* heated = ((VLPAlcoholBurner*)u)->getHeated();
                if (heated && (heated == this || heated == dais))
                    n++;
            }
        }
        g_utensilList.find(cur);
    }
    double old = m_dbTemperature;
    if (n > 0) {
        m_dbTemperature += ms * 6e-5 * n / (LIQUID_SPECIFIC_VOTUME[m_liquid] * LIQUID_DENSITY[m_liquid] * m_dbLiquidVolume);
    } else if (m_dbTemperature < g_dbEnvTemperatue) {
        double d = ms * 4.5e-5 / (LIQUID_SPECIFIC_VOTUME[m_liquid] * LIQUID_DENSITY[m_liquid] * m_dbLiquidVolume);
        m_dbTemperature = d + old;
        if (m_dbTemperature > g_dbEnvTemperatue)
            m_dbTemperature = g_dbEnvTemperatue;
    } else if (m_dbTemperature > g_dbEnvTemperatue) {
        double d = ms * 4.5e-5 / (LIQUID_SPECIFIC_VOTUME[m_liquid] * LIQUID_DENSITY[m_liquid] * m_dbLiquidVolume);
        m_dbTemperature = old - d;
        if (m_dbTemperature < g_dbEnvTemperatue)
            m_dbTemperature = g_dbEnvTemperatue;
    }
    if (!isEmpty() && m_dbTemperature > LIQUID_MAX_TEMPER[m_liquid])
        m_dbTemperature = LIQUID_MAX_TEMPER[m_liquid];
    if (m_dbTemperature != old)
        liquidChanged();
    if (!isEmpty() && m_dbTemperature >= LIQUID_BOILING_POINT[m_liquid]) {
        m_dbLiquidVolume -= 0.05;
        if (m_dbLiquidVolume < LIQUID_VOLUME_PREC)
            m_dbLiquidVolume = 0;
        procInclusion(0);
    } else if (m_pBuble->count() > 0) {
        redraw();
    }
    VLPVessel::timeChanged(ms);
}

void VLPBeaker::someUtensilWillBeRemoved(VLPUtensil* u)
{
    if (!u || u == this || u->getType() == UT_ALCOHOL_BURNER)
        return;
    VLPVessel::someUtensilWillBeRemoved(u);
}

VLPBeaker::~VLPBeaker()
{
    s_iNum--;
    freeOriginImages();
    if (m_pBuble) {
        delete m_pBuble;
        m_pBuble = 0;
    }
}

void VLPBeaker::liquidChanged()
{
    for (VLPUtensil* u = g_utensilList.first(); u; u = g_utensilList.next())
        if (u->getType() == UT_THERMOMETER)
            ((VLPThermometer*)u)->vesselLiquidChanged(this);
    VLPVessel::liquidChanged();
}

long VLPBeaker::tryToLinkSomeUtensil(VLPUtensil* u)
{
    if (!u || u == this || u->getType() == UT_ALCOHOL_BURNER)
        return 0;
    return VLPVessel::tryToLinkSomeUtensil(u);
}

void VLPBeaker::drawBuble(QPainter& p)
{
    if (isEmpty() || m_status != VS_UPRIGHT)
        return;
    if (m_dbTemperature >= LIQUID_BOILING_POINT[m_liquid]) {
        m_pBuble->ChangeLiquidface(s_rectUpright.height() - liquidHeight() - 5);
        m_pBuble->CreateParticle(s_rectUpright.left() + 13, s_rectUpright.width(), 5, 10, 1, 3, 0, 0, 0);
        m_pBuble->MoveParticle();
        m_pBuble->Draw_Particle(p);
    } else if (m_pBuble->count() > 0) {
        m_pBuble->MoveParticle();
        m_pBuble->Draw_Particle(p);
    }
}

void VLPBeaker::loadOriginImages()
{
    if (!s_pImgUpright) {
        s_pImgUpright = new QImage;
        loadResImg(*s_pImgUpright, "shaobei", 1);
    }
    if (!s_pImgSlant) {
        s_pImgSlant = new QImage;
        loadResImg(*s_pImgSlant, "shaobei2", 1);
    }
}

VLPBeaker::VLPBeaker(int x, int y)
    : VLPVessel(UT_BEAKER, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_pBuble = new VLPBuble(s_rectUpright);
    setStatus(VS_UPRIGHT);
}
