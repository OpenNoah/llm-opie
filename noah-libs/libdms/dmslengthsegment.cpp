// A segment of a given length from one point; the length is a number or an expression.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"
#include <iostream>     // vendor: not used

#include <math.h>
#include <qregexp.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmslengthsegment.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmsvariables.h"
#include "dmshostinit.h"

DMSLengthSegment::~DMSLengthSegment()
{
    if (m_368)
        m_368->RemovefromList(this);
    if (m_372)
        delete m_372;
}

void DMSLengthSegment::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSLengthSegment On Point!!!");
            return;
        }
        setStartPoint((DMSPoint *)item);
        s >> m_504;
        s >> m_488;
        int value;
        s >> value;
        m_512 = (value == 1);
        removeObjectName(m_516);
        s >> m_516;
    }
    DMSBaseAttribute::load(s);
    setlength(m_488);
    ComputePoint();
    if (dmsShown())
        QCanvasLine::show();
    if (version > 0) {
        if (!m_372) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");
            return;
        }
        m_372->loadBaseAttr(s);
    }
}

void DMSLengthSegment::setlength(QString length)
{
    setLengthText(length);
    setLengthExpression(length);
    if (!m_512)
        setLengthExpression(m_492.replace(QRegExp("-"), "-1*"));
    QString exp = length;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *item = variablelist.at(i);
        QString name = item->variableName();
        if (exp.find(name) != -1) {
            item->AddToRel(this);
            item->setRelModified(true);
        }
    }
}

void DMSLengthSegment::ComputePoint()
{
    if (m_368->dmsExist()) {
        setExist(true);
        m_372->setExist(true);
    } else {
        setExist(false);
        m_372->setExist(false);
        return;
    }
    if (m_512) {
        m_480 = m_492.toDouble();
        if (m_480 > 1000)
            m_480 = ScreenXtoX(DmsWidth * 2 + DmsZoom);
    } else {
        if (ReplaceVariables(m_500, m_492, m_496)) {
            int error;
            m_480 = FunctionValue(m_500.latin1(), &error);
            if (error == 0) {
                setExist(true);
                m_372->setExist(true);
                if (m_480 <= 0)
                    m_480 = 0;
                else if (m_480 > 1000)
                    m_480 = ScreenXtoX(DmsWidth * 2 + DmsZoom);
            } else if (error == 1) {
                setExist(false);
                m_372->setExist(false);
                m_480 = 0;
                return;
            } else if (error == 2) {
                setExist(false);
                m_372->setExist(false);
                m_480 = 0;
                return;
            }
        } else {
            m_480 = ScreenXtoX(DmsWidth * 2 + DmsZoom);
        }
    }
    if (m_372 && m_372->getModified()) {
        double dx = m_372->m_392 - m_368->m_392;
        if (fabs(dx) < 0.1) {
            if (m_368->m_384 < m_372->m_384)
                m_504 = M_PI / 2;
            else
                m_504 = 3 * M_PI / 2;
        } else {
            m_504 = atan((m_372->m_384 - m_368->m_384) / dx);
            if (m_372->m_392 < m_368->m_392)
                m_504 += M_PI;
        }
    }
    m_480 *= DmsZoom;
    if (m_368) {
        m_416 = m_368->m_368;
        m_424 = m_368->m_376;
        if (fabs(m_504 - M_PI / 2) < 0.01) {
            m_432 = m_416;
            m_440 = m_424 - m_480;
        } else if (fabs(m_504 - 3 * M_PI / 2) < 0.01) {
            m_432 = m_416;
            m_440 = m_424 + m_480;
        } else {
            m_432 = m_416 + cos(m_504) * m_480;
            m_440 = m_424 - sin(m_504) * m_480;
        }
        setOnEndPoint(m_432, m_440);
        setPoints(dmsPix(m_416), dmsPix(m_424), dmsPix(m_432), dmsPix(m_440));
    }
}

void DMSLengthSegment::setOnEndPoint(double x, double y)
{
    if (!m_372) {
        m_372 = new DMSPoint(canvas());
        m_372->AddToList(this);
        m_372->setDmsHide(true);
        m_372->setDmsNameStr(m_516);
    }
    m_372->setXY(x, y, true);
}

void DMSLengthSegment::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_504;
        s >> m_492;
        removeObjectName(m_516);
        s >> m_516;
    }
    DMSLine::loadBaseAttr(s);
    if (version > 0)
        m_372->loadBaseAttr(s);
}

DMSLengthSegment::DMSLengthSegment(QCanvas *canvas)
    : DMSLine(canvas)
{
    m_368 = 0;
    m_480 = 0;
    m_500 = "";
    m_504 = 0;
    m_516 = allotName(NamePoint);
    m_496 = "";
    m_492 = "";
    DMSBaseAttribute::setDmsColor(s_colorLengthSegment);
    DMSBaseAttribute::setDmsLineWidth(2);
    m_372 = new DMSPoint(canvas);
    m_372->AddToList(this);
    m_372->setDmsHide(true);
    m_372->setDmsNameStr(m_516);
#ifndef __mips__
    m_512 = false;      // the vendor leaves it unset
#endif
}

void DMSLengthSegment::setLengthStartPoint(DMSPoint *point)
{
    m_368 = point;
    m_368->AddToList(this);
    m_368->ModifyItems();
    setModified(true);
}

void DMSLengthSegment::draw(QPainter &p)
{
    DMSLine::draw(p);
}

void DMSLengthSegment::save(QDataStream &s)
{
    s << 1;             // version
    s << m_368->m_76;
    s << m_504;
    s << m_488;
    s << (int)m_512;
    s << m_516;
    DMSBaseAttribute::save(s);
    m_372->saveBaseAttr(s);
}

void DMSLengthSegment::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_504;
    s << m_492;
    s << m_516;
    DMSLine::saveBaseAttr(s);
    m_372->saveBaseAttr(s);
}

int DMSLengthSegment::rtti() const
{
    return 0x540;
}

void DMSLengthSegment::setDmsRelHide(bool hide)
{
    if (m_372)
        m_372->setDmsHide(hide);
}
