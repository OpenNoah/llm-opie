/* vlpfireballon.cpp -- VLPFireBallon (vendor 0x510AC0..0x5126B0). */

#include "vlpfireballon.h"
#include <stdlib.h>
#include "nk2pub.h"


#define AIR_DENSITY  1.29   /* kg per cubic metre */
#define KEEP_VISIBLE 8      /* pixels */
#define MAX_Y        232

int VLPFireBallon::s_iNum = 0;

void VLPFireBallon::calOffset()
{
    double air = AIR_DENSITY;
    m_dbOffset = m_dbVolume * m_dbDensity + m_dbWeight - m_dbVolume * air;
}

void VLPFireBallon::attrChanged()
{
    calOffset();
    VLPUtensil::attrChanged();
}

VLPFireBallon::~VLPFireBallon()
{
    s_iNum--;
}

/* It does not matter how much time has gone by. */
void VLPFireBallon::timeChanged(long)
{
    m_dbMove += m_dbOffset * 0.05;
    if (m_dbMove > -1 && m_dbMove < 1)
        return;
    int y = m_rect.top() + (int)m_dbMove;
    m_dbMove = 0;
    int min = KEEP_VISIBLE - m_rect.height();
    if (y > MAX_Y)
        y = MAX_Y;
    else if (y < min)
        y = min;
    if (y != m_rect.top())
        setY(y);
}

VLPFireBallon::VLPFireBallon(int x, int y)
    : VLPUtensil(UT_FIRE_BALLON, x, y)
{
    s_iNum++;
    m_dbWeight = 200;
    m_dbVolume = 500;
    m_dbDensity = 0.6;
    m_dbMove = 0;
    calOffset();
    loadResImg(*m_pImage, "reqiqiu", 1);
    mainImageChanged();
}

void VLPFireBallon::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_dbWeight));
    list.append(QString::number(m_dbVolume));
    list.append(QString::number(m_dbDensity));
}

void VLPFireBallon::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_dbWeight = list[n++].toDouble();
    m_dbVolume = list[n++].toDouble();
    m_dbDensity = list[n++].toDouble();
}
