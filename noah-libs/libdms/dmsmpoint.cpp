// The point that divides the segment between two points in a ratio; the ratio is a number or a
// formula with variables.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <stdlib.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsmpoint.h"
#include "dmsobjectlist.h"
#include "dmsvariables.h"

DMSMPoint::DMSMPoint(QCanvas *canvas)
    : DMSPoint(canvas)
{
    DMSPoint::SetFocus(false);
    DMSPoint::setXY(0, 0, true);
    m_488 = 1;
    m_496 = 0;
    m_500 = 0;
    m_504 = "";
    m_512 = "";
    m_516 = false;
    m_508 = "";
    m_444 = 0;
    m_412 = 0;
    DMSPoint::setDmsLineWidth(3);
    DMSBaseAttribute::setDmsColor(s_colorMPoint);
}

DMSMPoint::~DMSMPoint()
{
}

// With a ratio of more than 60 the point is beside the end point (a formula then gives 62).
void DMSMPoint::ComputePoint()
{
    if (m_496->m_165 && m_500->m_165) {
        setExist(true);
    } else {
        setExist(false);
        return;
    }
    setExist(true);
    if (m_516) {
        m_488 = m_504.toDouble();
        if (m_488 == -1) {
            setExist(false);
            return;
        }
        if (m_488 > 60) {
            setXY(m_500->m_368 + 1, m_500->m_376 + 1, true);
        } else {
            if (!m_496 || !m_500)
                return;
            tag_CDMSPOINT p1, p2;
            p1.x = m_496->m_368;
            p1.y = m_496->m_376;
            p2.x = m_500->m_368;
            p2.y = m_500->m_376;
            tag_CDMSPOINT *p = CTwoPointRatioPoint(p1, p2, m_488);
            setXY(p->x, p->y, true);
            free(p);
        }
    } else {
        if (ReplaceVariables(m_512, m_504, m_508)) {
            int error;
            m_488 = FunctionValue(m_512.latin1(), &error);
            if (error == 0) {
                if (m_488 == -1) {
                    setExist(false);
                    return;
                }
                if (m_488 > 60) {
                    m_488 = 62;
                    setXY(m_500->m_368 + 1, m_500->m_376 + 1, true);
                } else {
                    if (!m_496 || !m_500)
                        return;
                    tag_CDMSPOINT p1, p2;
                    p1.x = m_496->m_368;
                    p1.y = m_496->m_376;
                    p2.x = m_500->m_368;
                    p2.y = m_500->m_376;
                    tag_CDMSPOINT *p = CTwoPointRatioPoint(p1, p2, m_488);
                    setXY(p->x, p->y, true);
                    free(p);
                }
            } else if (error == 1) {
                setExist(false);
                m_488 = 0;
            } else if (error == 2) {
                setExist(false);
                m_488 = 0;
            }
        } else {
            setExist(false);
            m_488 = 0;
            return;
        }
    }
    DMSPoint::ComputePoint();
}

void DMSMPoint::load(QDataStream &s)
{
    int version, i;
    s >> version;
    if (version > 0) {
        s >> i;
        DMSPoint *point = (DMSPoint *)m_pDMSObjectList->find(i);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSMPoint Strat Point error!!!");
            return;
        }
        setStartPoint(point);
        s >> i;
        point = (DMSPoint *)m_pDMSObjectList->find(i);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSMPoint end point error!!!");
            return;
        }
        setEndPoint(point);
        s >> m_504;
        setratio(m_504);
    }
    if (version > 1) {
        s >> i;
        m_516 = i == 1;
    }
    DMSPoint::load(s);
}

void DMSMPoint::save(QDataStream &s)
{
    s << 2;             // version
    s << m_496->m_76;
    s << m_500->m_76;
    s << m_504;
    s << (int)m_516;
    DMSPoint::save(s);
}

void DMSMPoint::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSPoint::saveBaseAttr(s);
}

void DMSMPoint::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSPoint::loadBaseAttr(s);
}

int DMSMPoint::rtti() const
{
    return 772;
}

// the point follows the variables in the formula
void DMSMPoint::setratio(QString ratio)
{
    m_504 = ratio;
    QString text = ratio;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->m_376;
        if (text.find(name) != -1) {
            variable->AddToRel(this);
            variable->setRelModified(true);
        }
    }
}

void DMSMPoint::setStartPoint(DMSPoint *point)
{
    m_496 = point;
    m_496->AddToList(this);
}

void DMSMPoint::setEndPoint(DMSPoint *point)
{
    m_500 = point;
    point->AddToList(this);
    setModified(true);
}
