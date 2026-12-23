// A mark of one stroke across a line.

#include "dmslinelabel1l.h"

DMSLineLabel1L::DMSLineLabel1L(QCanvas *canvas)
    : DMSLineLabelBase(canvas)
{
    m_384 = 1;
    m_352 = new QCanvasLine *[1];
    m_352[0] = new QCanvasLine(canvas);
    m_352[0]->setVisible(true);
}

DMSLineLabel1L::~DMSLineLabel1L()
{
}

void DMSLineLabel1L::compute()
{
    if (!m_356)
        return;
    DMSLineLabelBase::compute();
    m_352[0]->setPoints(m_376 + m_368, m_380 - m_372, m_376 - m_368, m_380 + m_372);
    for (int i = 0; i < m_384; i++)
        m_352[i]->setPen(dmsPen());
    setModified(false);
}

void DMSLineLabel1L::save(QDataStream &s)
{
    s << 1;             // version
    DMSLineLabelBase::save(s);
}

void DMSLineLabel1L::load(QDataStream &s)
{
    int version;
    s >> version;
    DMSLineLabelBase::load(s);
}

void DMSLineLabel1L::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSLineLabelBase::saveBaseAttr(s);
}

void DMSLineLabel1L::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSLineLabelBase::loadBaseAttr(s);
}

int DMSLineLabel1L::rtti() const
{
    return 0x911;
}
