/* vlpruler.cpp -- VLPRuler (vendor 0x4D4890..0x4D56FC). */

#include "vlpruler.h"
#include <stdlib.h>
#include "nk2pub.h"


int VLPRuler::s_iNum = 0;

VLPRuler::~VLPRuler()
{
    s_iNum--;
}

void VLPRuler::setStatus(RULER_STATUS status)
{
    switch (status) {
    case RS_LEVEL:
        loadResImg(*m_pImage, "zhichi_h", 0);
        break;
    case RS_UPRIGHT:
        loadResImg(*m_pImage, "zhichi_v", 0);
        break;
    default:
        return;
    }
    m_status = status;
    mainImageChanged();
}

void VLPRuler::readDataOK()
{
    setStatus(m_status);
}

void VLPRuler::changeStatus()
{
    if (m_status == RS_LEVEL)
        setStatus(RS_UPRIGHT);
    else
        setStatus(RS_LEVEL);
}

/* The change below makes it level. */
VLPRuler::VLPRuler(int x, int y)
    : VLPUtensil(UT_RULER, x, y)
{
    s_iNum++;
    m_status = RS_UPRIGHT;
    changeStatus();
}

void VLPRuler::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_status = (RULER_STATUS)list[n++].toInt();
}

void VLPRuler::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_status));
}
