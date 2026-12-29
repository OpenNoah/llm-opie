// A mark of two strokes across a line.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>

#include "dmslinelabel.h"
#include "dmshostinit.h"

DMSLineLabel::DMSLineLabel(QCanvas *canvas)
    : DMSLineLabelBase(canvas)
{
    m_384 = 2;
    m_352 = new QCanvasLine *[m_384];
    for (int i = 0; i < m_384; i++) {
        m_352[i] = new QCanvasLine(canvas);
        m_352[i]->setVisible(true);
    }
}

DMSLineLabel::~DMSLineLabel()
{
}

void DMSLineLabel::compute()
{
    if (!m_356)
        return;
    DMSLineLabelBase::compute();
    int x = dmsInt(cos(m_360) * 3);
    int y = dmsInt(sin(m_360) * 3);
    int x1 = m_376 - x;
    int y1 = m_380 + y;
    int x2 = m_376 + x;
    int y2 = m_380 - y;
    m_352[0]->setPoints(x1 + m_368, y1 - m_372, x1 - m_368, y1 + m_372);
    m_352[1]->setPoints(x2 + m_368, y2 - m_372, x2 - m_368, y2 + m_372);
    for (int i = 0; i < m_384; i++)
        m_352[i]->setPen(dmsPen());
    setModified(false);
}

void DMSLineLabel::save(QDataStream &s)
{
    s << 1;             // version
    DMSLineLabelBase::save(s);
}

void DMSLineLabel::load(QDataStream &s)
{
    int version;
    s >> version;
    DMSLineLabelBase::load(s);
}

void DMSLineLabel::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSLineLabelBase::saveBaseAttr(s);
}

void DMSLineLabel::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSLineLabelBase::loadBaseAttr(s);
}

int DMSLineLabel::rtti() const
{
    return 0x912;
}
