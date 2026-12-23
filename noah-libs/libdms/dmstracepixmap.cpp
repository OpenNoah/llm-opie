// The trace of moving objects: an invisible canvas item that hands out the pixmap to draw
// on and the next colour of a table running from blue to orange and back.

#include <iostream>
#include <algorithm>

#define DMSPUBLIC_NO_COLORS
#include "dmspublic.h"

#include <stdlib.h>

#include <qpainter.h>
#include <qpixmap.h>

#include "dmsaxesandgriditem.h"
#include "dmshandle.h"
#include "dmstracepixmap.h"

static QColor s_firstColor(0, 0, 255);
static QColor s_lastColor(255, 128, 0);

DMSTracePixmap::DMSTracePixmap(QCanvas *canvas)
    : QCanvasPolygon(canvas)
{
    m_60 = 0;
    m_64 = 0;
    m_72 = 0;
    m_76 = true;
    initColorTable();
}

DMSTracePixmap::~DMSTracePixmap()
{
    if (m_64)
        delete [] m_64;
}

void DMSTracePixmap::initPixmap()
{
    setVisible(false);
    setPoints(QPointArray());
    m_60->repaintAxesAndGrid();
}

void DMSTracePixmap::initColorTable()
{
    int dRed = s_lastColor.red() - s_firstColor.red();
    int dGreen = s_lastColor.green() - s_firstColor.green();
    int dBlue = s_lastColor.blue() - s_firstColor.blue();
    int red = s_firstColor.red();
    int green = s_firstColor.green();
    int blue = s_firstColor.blue();
    int count = std::max(abs(dRed), std::max(abs(dGreen), abs(dBlue)));

    m_68 = count;
    float stepRed = (float)dRed / count;
    float stepGreen = (float)dGreen / count;
    float stepBlue = (float)dBlue / count;
    m_64 = new QColor[count];
    for (int i = 0; i < count; i++) {
        m_64[i].setRgb((int)(stepRed * i + red), (int)(stepGreen * i + green),
                       (int)(stepBlue * i + blue));
    }
}

QColor DMSTracePixmap::getCurrentColor()
{
    if (m_72 >= m_68) {
        m_76 = false;
        m_72--;
    } else if (m_72 < 0) {
        m_76 = true;
        m_72++;
    }
    if (m_76)
        return m_64[m_72++];
    return m_64[m_72--];
}

QPixmap *DMSTracePixmap::getPixmap()
{
    return getTracePainter();
}

QPixmap *DMSTracePixmap::getTracePainter()
{
    return &m_60->m_504->m_60;
}

void DMSTracePixmap::drawShape(QPainter &p)
{
    p.setBrush(Qt::SolidPattern);
    p.setBrush(Qt::green);
    QCanvasPolygon::drawShape(p);
}

int DMSTracePixmap::hit(const QPoint &) const
{
    return 0;
}
