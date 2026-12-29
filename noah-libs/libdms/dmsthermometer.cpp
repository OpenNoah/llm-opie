// A thermometer on the drawing: a column that shows a value.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <stdio.h>

#include <qcanvas.h>

#include "dmsarc.h"
#include "dmsaxesandgriditem.h"
#include "dmsbaseattribute.h"
#include "dmsglobals.h"
#include "dmshandle.h"
#include "dmsobjectlist.h"
#include "dmsparameterpoint.h"
#include "dmsthermometer.h"
#include "dmszline.h"

void DMSThermometer::save(QDataStream &s)
{
    s << 1;
    s << m_588->m_76;
    s << m_592->m_76;
    s << m_600;
    s << m_601;
    s << m_602;
}

DMSThermometer::DMSThermometer(QCanvas *canvas)
    : DMSZLine(canvas)
{
    m_588 = m_phandle->m_492;
    m_600 = m_588->m_117;
    m_592 = m_phandle->m_496;
    m_601 = m_592->m_117;
    static_cast<DMSLine *>(m_588)->setDmsHide(true);
    static_cast<DMSLine *>(m_592)->setDmsHide(false);
    m_596 = m_phandle->m_488;
    m_602 = m_596->m_117;
    m_596->setDmsHide(true);
    if (m_phandle)
        m_phandle->m_504->m_171 = false;
}

DMSThermometer::~DMSThermometer()
{
    static_cast<DMSLine *>(m_588)->setDmsHide(m_600);
    static_cast<DMSLine *>(m_592)->setDmsHide(m_601);
    m_596->setDmsHide(m_602);
    if (m_phandle) {
        if (m_phandle->m_504)
            m_phandle->m_504->m_171 = true;
        m_phandle->repaintAxesAndGrid();
    }
}

void DMSThermometer::load(QDataStream &s)
{
    int n = 0;
    int id;
    int b;
    DMSBaseAttribute *attr;
    s >> n;
    if (n >= 0) {
        s >> id;
        attr = m_pDMSObjectList->find(id);
        if (!attr) {
            bLoadSuccess = 0;
            printf("load DMSThermometer X Line!!!\n");
            return;
        }
        m_588 = (DMSZLine *)attr;
        s >> id;
        attr = m_pDMSObjectList->find(id);
        if (!attr) {
            bLoadSuccess = 0;
            printf("load DMSThermometer Y Line!!!\n");
            return;
        }
        m_592 = (DMSZLine *)attr;
        s >> b;
        m_600 = b == 1;
        s >> b;
        m_601 = b == 1;
        static_cast<DMSLine *>(m_588)->setDmsHide(true);
        static_cast<DMSLine *>(m_592)->setDmsHide(false);
        if (n > 0) {
            s >> b;
            m_602 = b == 1;
            m_596->setDmsHide(true);
        }
    }
    if (m_phandle)
        m_phandle->m_504->m_171 = false;
}

void DMSThermometer::compute()
{
    static_cast<DMSLine *>(m_592)->setDmsHide(false);
    m_596->show();
}

void DMSThermometer::InitUI()
{
}

void DMSThermometer::reDraw()
{
}

int DMSThermometer::rtti() const
{
    return 3223;
}
