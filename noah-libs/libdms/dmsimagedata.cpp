// Points and lines painted into the picture of the traces.

#include "dmscolortable.h"
#include "dmsnames.h"
#include <iostream>     // vendor: not used

#include <qpainter.h>

#include "dmsglobals.h"
#include "dmsimagedata.h"
#include "dmstracepixmap.h"
#include "dmshostinit.h"

DMSImageData::DMSImageData(QCanvas *canvas, int kind)
{
    m_68 = canvas;
    m_72 = 0;
    m_76 = kind;
}

DMSImageData::~DMSImageData()
{
    m_36.setAutoDelete(true);
    m_36.clear();
}

void DMSImageData::DrawImage()
{
    if (!m_pTracePixmap)
        return;
    QPainter p(m_pTracePixmap->getPixmap());
    p.setPen(Qt::NoPen);
    p.setBrush(Qt::red);
    for (int i = 0; i < (int)m_36.count(); i++)
        p.drawRect(dmsPix(m_36.at(i)->x) - 2, dmsPix(m_36.at(i)->y) - 2, 4, 4);
}

void DMSImageData::drawLine(int from, int to)
{
    if (!m_pTracePixmap)
        return;
    QPainter p(m_pTracePixmap->getPixmap());
    p.setPen(QPen(Qt::darkGreen, 2));
    p.setBrush(Qt::red);
    p.drawLine(dmsPix(m_36.at(from)->x), dmsPix(m_36.at(from)->y), dmsPix(m_36.at(to)->x), dmsPix(m_36.at(to)->y));
}
