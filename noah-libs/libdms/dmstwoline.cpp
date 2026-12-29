// The base of the straight lines that depend on another line and a point.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <math.h>

#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmstwoline.h"
#include "dmshostinit.h"

DMSTwoLine::DMSTwoLine(QCanvas *canvas)
    : DMSLine(canvas)
{
    DMSBaseAttribute::setDmsColor(s_colorTwoLine);
    DMSBaseAttribute::setDmsLineWidth(1);
    m_479 = false;
    m_478 = false;
    m_484 = 0;
    m_480 = 0;
}

DMSTwoLine::~DMSTwoLine()
{
    if (m_372) {
        delete m_372;
        m_372 = 0;
    }
    if (m_484)
        m_484->RemovefromList(this);
    if (m_480)
        m_480->RemoveFromRel(this);
}

void DMSTwoLine::compute()
{
    if (!m_484 || !m_480)
        return;
    if (!AdjustExist())
        return;
    if (sqrt((m_480->m_368->m_368 - m_480->m_372->m_368) * (m_480->m_368->m_368 - m_480->m_372->m_368)
             + (m_480->m_368->m_376 - m_480->m_372->m_376) * (m_480->m_368->m_376 - m_480->m_372->m_376)) <= 1e-5)
        return;
    ComputePoint();
    if (dmsInt(m_416) == dmsInt(m_432) && dmsInt(m_424) == dmsInt(m_440))
        return;
    setPoints(dmsPix(m_416), dmsPix(m_424), dmsPix(m_432), dmsPix(m_440));
    if (dmsNameShown()) {
        QCanvasItem *name = dmsNameItem();
        if (name) {
            name->setX((m_416 + m_432) / 2);
            name->setY((m_424 + m_440) / 2);
        }
    }
    if (dmsHideExp()) {
        if (!dmsExist())
            return;
        getcoef();
        QString exp;
        switch (m_72) {
        case 2:
            exp = FormExpession2();
            break;
        case 1:
            exp = FormExpession1();
            break;
        default:
            exp = FormExpession0();
            break;
        }
        setExpression(exp);
        setFormulaPos(dmsInt((m_416 + m_432) / 2 + 16), dmsInt((m_424 + m_440) / 2));
    }
    setModified(false);
}

bool DMSTwoLine::AdjustExist()
{
    if (!m_484->dmsExist() || !m_480->dmsExist()) {
        if (dmsExist())
            setExist(false);
        return false;
    }
    if (dmsExist())
        return true;
    setExist(true);
    return true;
}

void DMSTwoLine::setRelPoint(DMSPoint *point)
{
    m_484 = point;
    setStartPoint(point);
    if (m_480) {
        m_484->AddToList(this);
        m_480->AddToRel(this);
        setModified(true);
    }
    m_478 = true;
}

void DMSTwoLine::setRelLine(DMSLine *line)
{
    m_480 = line;
    if (m_484) {
        line->AddToRel(this);
        m_484->AddToList(this);
        setModified(true);
    }
    m_479 = true;
}

void DMSTwoLine::setPointLine(DMSPoint *, DMSLine *)
{
}

void DMSTwoLine::save(QDataStream &s)
{
    s << 1;             // version
    s << m_480->m_76;
    s << m_484->m_76;
    DMSBaseAttribute::save(s);
}

void DMSTwoLine::load(QDataStream &s)
{
    int version, id;
    s >> version;
    if (version > 0) {
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSTwoLine line Point!!!");
            return;
        }
        setRelLine((DMSLine *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSTwoLine point Point!!!");
            return;
        }
        setRelPoint((DMSPoint *)item);
    }
    DMSBaseAttribute::load(s);
    ComputePoint();
    if (dmsShown())
        QCanvasLine::show();
}

void DMSTwoLine::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSLine::saveBaseAttr(s);
}

void DMSTwoLine::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSLine::loadBaseAttr(s);
}

int DMSTwoLine::rtti() const
{
    return -1;
}
