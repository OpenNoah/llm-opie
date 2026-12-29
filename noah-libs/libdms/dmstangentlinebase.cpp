// Base of the tangents: a straight line with two points of its own.

#include "dmscolors.h"
#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmstangentlinebase.h"
#include "dmsglobals.h"
#include "dmspoint.h"
#include "dmshostinit.h"

DMSTangentLineBase::DMSTangentLineBase(QCanvas *canvas)
    : DMSZLine(canvas)
{
    m_368 = new DMSPoint(canvas);
    m_368->AddToList(this);
    m_368->setDmsHide(false);
    m_372 = new DMSPoint(canvas);
    m_372->AddToList(this);
    m_372->setDmsHide(false);
    DMSBaseAttribute::setDmsColor(s_colorTangentLine);
}

DMSTangentLineBase::~DMSTangentLineBase()
{
    if (m_368) {
        delete m_368;
        m_368 = 0;
    }
    if (m_372) {
        delete m_372;
        m_372 = 0;
    }
}

void DMSTangentLineBase::setStartPoint(double x, double y)
{
    setModified(true);
    DMSLine::setStartPoint(x, y);
}

void DMSTangentLineBase::setEndPoint(double x, double y)
{
    setModified(true);
    DMSLine::setEndPoint(x, y);
}

void DMSTangentLineBase::save(QDataStream &s)
{
    s << 1;             // version
    DMSZLine::save(s);
    m_368->saveBaseAttr(s);
    m_372->saveBaseAttr(s);
}

void DMSTangentLineBase::load(QDataStream &s)
{
    int version;
    s >> version;
    DMSZLine::load(s);
    if (version > 0) {
        if (!m_368 || !m_372) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");    // the vendor's text
            return;
        }
        m_368->loadBaseAttr(s);
        m_372->loadBaseAttr(s);
    }
}

void DMSTangentLineBase::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSZLine::saveBaseAttr(s);
    m_368->saveBaseAttr(s);
    m_372->saveBaseAttr(s);
}

void DMSTangentLineBase::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSZLine::loadBaseAttr(s);
    if (version > 0) {
        m_368->loadBaseAttr(s);
        m_372->loadBaseAttr(s);
    }
}

bool DMSTangentLineBase::AdjustExist()
{
    return dmsExist();
}
