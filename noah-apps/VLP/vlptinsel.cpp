/* vlptinsel.cpp -- VLPTinsel (vendor 0x523B10..0x524FD8). */

#include "vlptinsel.h"
#include <stdlib.h>
#include "nk2pub.h"


/* In grams per cubic cm (names ours). */
#define ROUND_DENSITY 0.5
#define FLAT_DENSITY  2.7

int VLPTinsel::s_iNum = 0;

void VLPTinsel::setWeight(double w)
{
    m_dbWeight = w;
}

double VLPTinsel::volume()
{
    if (m_status == TS_ROUND)
        return m_dbWeight / ROUND_DENSITY;
    return m_dbWeight / FLAT_DENSITY;
}

VLPTinsel::~VLPTinsel()
{
    s_iNum--;
}

void VLPTinsel::setStatus(TINSEL_STATUS status)
{
    switch (status) {
    case TS_ROUND:
        loadResImg(*m_pImage, "tinsel_round", 1);
        break;
    case TS_FLAT:
        loadResImg(*m_pImage, "tinsel_flat", 1);
        break;
    default:
        return;
    }
    m_status = status;
    mainImageChanged();
    attrChanged();
}

void VLPTinsel::readDataOK()
{
    setStatus(m_status);
}

VLPTinsel::VLPTinsel(int x, int y)
    : VLPUtensil(UT_TINSEL, x, y)
{
    s_iNum++;
    setWeight(5);
    setStatus(TS_ROUND);
}

void VLPTinsel::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number((int)m_status));
    list.append(QString::number(m_dbWeight));
}

void VLPTinsel::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_status = (TINSEL_STATUS)list[n++].toInt();
    m_dbWeight = list[n++].toDouble();
}
