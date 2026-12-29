// Keeps a text or a picture at a point.

#include "dmscolortable.h"
#include "dmsnames.h"
#include <iostream>     // vendor: not used
#include "dmsglobals.h"
#include "dmsimage.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmsrelatepoint.h"
#include "dmstext.h"

void DMSRelatePoint::compute()
{
    if (m_308 == 1) {
        if (m_296 && m_304)
            m_296->setXY(m_304->m_368, m_304->m_376);
    } else if (m_308 == 2) {
        if (m_300 && m_304)
            m_300->setXY(m_304->m_368, m_304->m_376);
    }
    setModified(false);
}

void DMSRelatePoint::save(QDataStream &s)
{
    s << 1;             // version
    s << m_308;
    if (m_308 == 1)
        s << m_296->m_76;
    else if (m_308 == 2)
        s << m_300->m_76;
    s << m_304->m_76;
    DMSBaseAttribute::saveNoPic(s);
}

DMSRelatePoint::DMSRelatePoint(QCanvas *canvas)
    : DMSBaseAttribute(canvas)
{
    m_296 = 0;
    m_300 = 0;
    m_304 = 0;
    m_308 = 0;
}

DMSRelatePoint::~DMSRelatePoint()
{
}

void DMSRelatePoint::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_308;
        int id = 0;
        if (m_308 == 1) {
            s >> id;
            DMSBaseAttribute *item = m_pDMSObjectList->find(id);
            if (!item) {
                bLoadSuccess = false;
                qWarning("------DMSRelatePoint::load text error!!!");
                return;
            }
            m_296 = (DMSText *)item;
            m_308 = 1;
        } else if (m_308 == 2) {
            s >> id;
            DMSBaseAttribute *item = m_pDMSObjectList->find(id);
            if (!item) {
                bLoadSuccess = false;
                qWarning("------DMSRelatePoint::load image error!!!");
                return;
            }
            m_300 = (DMSImage *)item;
            m_308 = 2;
        }
        s >> id;
        DMSPoint *point = (DMSPoint *)m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            qWarning("------DMSRelatePoint::load relpoint error!!!");
            return;
        }
        setDMSPoint(point);
    }
    DMSBaseAttribute::loadNoPic(s);
    showRelPoint();
}

void DMSRelatePoint::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_308;
    DMSBaseAttribute::saveBaseAttrNoPic(s);
}

void DMSRelatePoint::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_308;
    DMSBaseAttribute::loadBaseAttrNoPic(s);
}

void DMSRelatePoint::setDMSPoint(DMSPoint *point)
{
    if (m_304)
        m_304->RemoveFromRel(this);
    m_304 = point;
    m_304->AddToList(this);
}

void DMSRelatePoint::showRelPoint()
{
    compute();
}
