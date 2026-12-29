// A mark across a line (equal lengths): one or more short strokes.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsline.h"
#include "dmslinelabelbase.h"
#include "dmsobjectlist.h"

#include "dmshostinit.h"

DMSLineLabelBase::DMSLineLabelBase(QCanvas *canvas)
    : QCanvasPolygonalItem(canvas), DMSBaseAttribute(canvas)
{
    m_356 = 0;
    m_352 = 0;
    m_384 = 0;
}

DMSLineLabelBase::~DMSLineLabelBase()
{
    if (m_352) {
        for (int i = 0; i < m_384; i++)
            delete m_352[i];
        delete [] m_352;
    }
}

void DMSLineLabelBase::compute()
{
    if (!m_356->dmsExist()) {
        for (int i = 0; i < m_384; i++)
            m_352[i]->setVisible(false);
        setExist(false);
        return;
    }
    if (!dmsExist()) {
        for (int i = 0; i < m_384; i++)
            m_352[i]->setVisible(true);
        setExist(true);
    }
    Tag_CDMSLine line HOST_ZERO;
    line.x1 = ScreenXtoX(m_356->m_416);
    line.y1 = ScreenYtoY(m_356->m_424);
    line.x2 = ScreenXtoX(m_356->m_432);
    line.y2 = ScreenYtoY(m_356->m_440);
    Tag_CDMSLine l = Coefficient(line);
    double a = -l.a;
    if (fabs(l.b) < 0.0001)
        m_360 = M_PI / 2;
    else
        m_360 = atan(a / l.b);
    m_368 = dmsInt(cos(m_360 + M_PI / 3) * 8);
    m_372 = dmsInt(sin(m_360 + M_PI / 3) * 8);
    m_376 = dmsPix(m_356->m_416 + (m_356->m_432 - m_356->m_416) * 0.25);
    m_380 = dmsPix(m_356->m_424 + (m_356->m_440 - m_356->m_424) * 0.25);
    setModified(false);
}

void DMSLineLabelBase::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSLineLabelBase!!!");
            return;
        }
        setRelLine((DMSLine *)item);
    }
    DMSBaseAttribute::load(s);
    setDmsHideName(false);
    if (dmsShown())
        show();
}

void DMSLineLabelBase::setRelLine(DMSLine *line)
{
    m_356 = line;
    line->AddToRel(this);
    line->m_476 = true;
    setModified(true);
}

QPointArray DMSLineLabelBase::areaPoints() const
{
    return QPointArray();
}

void DMSLineLabelBase::save(QDataStream &s)
{
    s << 1;             // version
    s << m_356->m_76;
    DMSBaseAttribute::save(s);
}

void DMSLineLabelBase::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSLineLabelBase::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttr(s);
}

void DMSLineLabelBase::setDmsRelHide(bool on)
{
    for (int i = 0; i < m_384; i++)
        m_352[i]->setVisible(on);
}

void DMSLineLabelBase::drawShape(QPainter &)
{
}

int DMSLineLabelBase::getRTTI()
{
    return rtti();
}
