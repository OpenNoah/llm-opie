// Coordinate axes, grid and polar grid behind the drawing, painted into a pixmap.

#include "dmscolors.h"
#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include <qdatastream.h>
#include <qfontmetrics.h>
#include <qpainter.h>
#include <qpointarray.h>
#include <qtextcodec.h>

#include "dmsaxesandgriditem.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmshostinit.h"

const char *XUNIT[2] = { "1", "π" };
sem_t AxesPaintSem;

// The vendor's buffers for the numbers at the axes are just large enough for the usual
// scales; "%.2f" of a large number runs over them.
#ifdef __mips__
#define COORDINATE_TEXT 8
#define AXES_TEXT       12
#else
#define COORDINATE_TEXT 64
#define AXES_TEXT       64
#endif

// Whole numbers without decimals. Negative ones always get them: the test is for "not less
// than the truncated value and less than 0.01 above it".
static inline void numberText(char *text, float value)
{
    if (value >= (int)value && value < (float)((int)value + 0.01))
        sprintf(text, "%d", (int)value);
    else
        sprintf(text, "%.2f", value);
}

// Vendor bug: does not end when the limit of Zoomin or Zoomout is reached before the ratio.
void DMSAxesAndGridItem::ZoomAxesAccRatio(double ratio)
{
    if (ratio < DmsZoomX) {
        while (ratio < DmsZoomX) {
#ifndef __mips__
            if (m_136 >= 100)
                return;
#endif
            Zoomout();
        }
    } else {
        while (DmsZoomX < ratio) {
#ifndef __mips__
            if (!(m_136 > 0.1))
                return;
#endif
            Zoomin();
        }
        if (ratio < DmsZoomX)
            Zoomout();
    }
}

void DMSAxesAndGridItem::Zoomin()
{
    if (m_136 > 0.1) {
        if (m_128 == 1) {
            m_128 = 0;
            m_144 = (m_144 + 2) % 3;
            m_136 = m_136 / m_88[m_144];
        } else {
            m_128 = 1;
        }
        double ratio = DmsZoomY / DmsZoomX;
        DmsZoom = DmsZoomX = m_112[m_128] / m_136;
        DmsZoomY = ratio * DmsZoomX;
        DrawAxesAndGrid((long)DmsSysX, (long)DmsSysY, (unsigned long)DmsWidth,
                        (unsigned long)DmsHeigth, m_169, m_168, m_170);
    }
}

void DMSAxesAndGridItem::Zoomout()
{
    if (m_136 < 100) {
        if (m_128 == 0) {
            m_128 = 1;
            m_136 = m_136 * m_88[m_144];
            m_144 = (m_144 + 1) % 3;
        } else {
            m_128 = 0;
        }
        double ratio = DmsZoomY / DmsZoomX;
        DmsZoom = DmsZoomX = m_112[m_128] / m_136;
        DmsZoomY = ratio * DmsZoomX;
        DrawAxesAndGrid((long)DmsSysX, (long)DmsSysY, (unsigned long)DmsWidth,
                        (unsigned long)DmsHeigth, m_169, m_168, m_170);
    }
}

void DMSAxesAndGridItem::DrawAxesAndGrid(long x, long y, unsigned long width, unsigned long height,
                                         bool axes, bool grid, bool polar)
{
    sem_wait(&AxesPaintSem);
    m_60.resize(width, height);
    m_60.fill(Qt::white);
    m_168 = grid;
    m_169 = axes;
    m_170 = polar;
    if (polar) {
        drawCircles(x, y, width, height);
        drawLines(x, y);
        drawCoordinates(x, y, width, height, true);
    } else {
        drawGrid(x, y, width, height, grid);
        drawAxes(x, y, width, height, axes);
        setSize(width, height);
    }
    sem_post(&AxesPaintSem);
}

void DMSAxesAndGridItem::drawAxes(long x, long y, unsigned long width, unsigned long height,
                                  bool draw)
{
    if (draw || !m_171) {
        char text[AXES_TEXT];
        QPainter p(&m_60);
        p.setPen(QPen(Qt::red, 1, Qt::SolidLine));
        p.setBrush(QBrush(Qt::red));
        p.drawLine(0, y, width - 1, y);
        if (m_171)
            p.drawLine(x, 0, x, height - 1);
        QPointArray arrow(3);
        arrow.setPoint(0, width - 1, y);
        arrow.setPoint(1, width - 5, y - 3);
        arrow.setPoint(2, width - 5, y + 3);
        p.drawPolygon(arrow);
        if (m_171) {
            arrow.setPoint(0, x, 0);
            arrow.setPoint(1, x - 3, 5);
            arrow.setPoint(2, x + 3, 5);
            p.drawPolygon(arrow);
        }
        p.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        QFont font = p.font();
        font.setPixelSize(12);
        p.setFont(font);
        QFontMetrics metrics = p.fontMetrics();
        int i, pos;
        if (m_171) {
            i = 1;
            pos = y - (int)(i * m_112[m_128]);
            while (pos > 0) {
                pos = y - (int)(i * m_112[m_128]);
                p.drawLine(x, pos, x + 3, pos);
                numberText(text, i * m_136 * DmsZoomX / DmsZoomY);
                QRect rect = metrics.boundingRect(text);
                p.drawText(x - rect.width(), pos + rect.height() / 2, text);
                i++;
            }
            i = 1;
            pos = y + (int)(i * m_112[m_128]);
            while (pos < (int)height) {
                pos = y + (int)(i * m_112[m_128]);
                p.drawLine(x, pos, x + 3, pos);
                numberText(text, i * -m_136 * DmsZoomX / DmsZoomY);
                QRect rect = metrics.boundingRect(text);
                p.drawText(x - rect.width(), pos + rect.height() / 2,
                           QTextCodec::codecForName("GBK")->toUnicode(text));
                i++;
            }
        }
        if (m_164 == 0) {
            i = 1;
            pos = x - (int)(i * m_112[m_128]);
            while (pos > 0) {
                pos = x - (int)(i * m_112[m_128]);
                p.drawLine(pos, y, pos, y - 3);
                numberText(text, i * -m_136);
                QRect rect = metrics.boundingRect(text);
                p.drawText(pos - rect.width() / 2, y + rect.height(),
                           QTextCodec::codecForName("GBK")->toUnicode(text));
                i++;
            }
            i = 1;
            pos = x + (int)(i * m_112[m_128]);
            while (pos < (int)width) {
                pos = x + (int)(i * m_112[m_128]);
                p.drawLine(pos, y, pos, y - 3);
                numberText(text, i * m_136);
                QRect rect = metrics.boundingRect(text);
                p.drawText(pos - rect.width() / 2, y + rect.height(),
                           QTextCodec::codecForName("GBK")->toUnicode(text));
                i++;
            }
        } else if (m_164 == 1) {
            // multiples of pi / 2
            i = 1;
            pos = x - (int)(i * m_112[m_128] * M_PI * 0.5);
            while (pos > 0) {
                pos = x - (int)(i * m_112[m_128] * M_PI * 0.5);
                p.drawLine(pos, y, pos, y - 3);
                numberText(text, i * -m_136 * 0.5);
                QRect rect = metrics.boundingRect(text);
                strcat(text, "π");
                p.drawText(pos - rect.width() / 2, y + rect.height(),
                           QTextCodec::codecForName("GBK")->toUnicode(text));
                i++;
            }
            i = 1;
            pos = x + (int)(i * m_112[m_128] * M_PI * 0.5);
            while (pos < (int)width) {
                pos = x + (int)(i * m_112[m_128] * M_PI * 0.5);
                p.drawLine(pos, y, pos, y - 3);
                numberText(text, i * m_136 * 0.5);
                QRect rect = metrics.boundingRect(text);
                strcat(text, "π");
                p.drawText(pos - rect.width() / 2, y + rect.height(),
                           QTextCodec::codecForName("GBK")->toUnicode(text));
                i++;
            }
        }
        p.drawText(width - 12, y + 12, "x");
        if (m_171)
            p.drawText(x - 10, 12, "y");
        QFont originFont = p.font();
        originFont.setPixelSize(20);
        p.setFont(originFont);
        p.drawText(x - 10, y + 16, "o");
    }
}

// The axes of the polar grid; the numbers count from the middle in all four directions.
void DMSAxesAndGridItem::drawCoordinates(long x, long y, unsigned long width, unsigned long height,
                                         bool draw)
{
    if (draw) {
        char text[COORDINATE_TEXT];
        QPainter p(&m_60);
        p.setPen(QPen(Qt::black, 1, Qt::SolidLine));
        p.drawLine(0, y, width - 1, y);
        p.drawLine(x, 0, x, height - 1);
        QFont font = p.font();
        font.setPixelSize(10);
        p.setFont(font);
        QFontMetrics metrics = p.fontMetrics();
        int i, pos;
        i = 1;
        pos = y - (int)(i * m_112[m_128]);
        while (pos > 0) {
            pos = y - (int)(i * m_112[m_128]);
            p.drawLine(x, pos, x + 3, pos);
            numberText(text, i * m_136 * DmsZoomX / DmsZoomY);
            QRect rect = metrics.boundingRect(text);
            p.drawText(x - rect.width(), pos + rect.height() / 2, text);
            i++;
        }
        i = 1;
        pos = y + (int)(i * m_112[m_128]);
        while (pos < (int)height) {
            pos = y + (int)(i * m_112[m_128]);
            p.drawLine(x, pos, x + 3, pos);
            numberText(text, i * m_136 * DmsZoomX / DmsZoomY);
            QRect rect = metrics.boundingRect(text);
            p.drawText(x - rect.width(), pos + rect.height() / 2, text);
            i++;
        }
        i = 1;
        pos = x - (int)(i * m_112[m_128]);
        while (pos > 0) {
            pos = x - (int)(i * m_112[m_128]);
            p.drawLine(pos, y, pos, y - 3);
            numberText(text, i * m_136);
            QRect rect = metrics.boundingRect(text);
            p.drawText(pos - rect.width() / 2, y + rect.height(), text);
            i++;
        }
        i = 1;
        pos = x + (int)(i * m_112[m_128]);
        while (pos < (int)width) {
            pos = x + (int)(i * m_112[m_128]);
            p.drawLine(pos, y, pos, y - 3);
            numberText(text, i * m_136);
            QRect rect = metrics.boundingRect(text);
            p.drawText(pos - rect.width() / 2, y + rect.height(), text);
            i++;
        }
    }
}

void DMSAxesAndGridItem::drawCircles(long x, long y, unsigned long width, unsigned long height)
{
    QPainter p(&m_60);
    p.setPen(QPen(QColor(230, 230, 230), 1, Qt::SolidLine));

    // the distance of the farthest corner
    float radius, d;
    radius = sqrt((double)(x * x + y * y));
    d = sqrt((double)((x - width) * (x - width) + y * y));
    if (radius < d)
        radius = d;
    d = sqrt((double)((x - width) * (x - width) + (y - height) * (y - height)));
    if (radius < d)
        radius = d;
    d = sqrt((double)(x * x + (y - height) * (y - height)));
    if (radius < d)
        radius = d;

    for (int i = 1; i * m_112[m_128] < radius; i++) {
        int r = (int)(i * m_112[m_128]);
        p.drawEllipse(x - r, y - r, r * 2, r * 2);
    }
}

void DMSAxesAndGridItem::drawLines(long x, long y)
{
    QPainter p(&m_60);
    p.setPen(QPen(QColor(240, 240, 240), 1, Qt::SolidLine));
    int i;
    tag_CDMSPOINT p1, p2;
    for (i = 1; i < 5; i++) {
        Tag_CDMSLine line HOST_ZERO;
        line.x1 = x;
        line.y1 = y;
        line.x2 = x + 100;
        line.y2 = y + 100 * tan(i * (M_PI / 10));
        Line_two(line, &p1, &p2);
        p.drawLine((int)p1.x, (int)p1.y, (int)p2.x, (int)p2.y);
    }
    for (i = 1; i < 5; i++) {
        Tag_CDMSLine line HOST_ZERO;
        line.x1 = x;
        line.y1 = y;
        line.x2 = x - 100;
        double angle = i * (M_PI / 10);
        line.y2 = y + 100 * tan(M_PI / 2 - angle);
        Line_two(line, &p1, &p2);
        p.drawLine((int)p1.x, (int)p1.y, (int)p2.x, (int)p2.y);
    }
}

DMSAxesAndGridItem::DMSAxesAndGridItem(QCanvas *canvas)
    : QCanvasRectangle(canvas)
{
    setZ(-1);
    m_88[0] = 2;
    m_88[1] = 2.5;
    m_88[2] = 2;
    m_112[0] = 30;
    m_112[1] = 45;
    m_171 = true;
    m_164 = 0;
    sem_init(&AxesPaintSem, 0, 1);
    initAxes();
}

DMSAxesAndGridItem::~DMSAxesAndGridItem()
{
    sem_destroy(&AxesPaintSem);
}

void DMSAxesAndGridItem::drawShape(QPainter &p)
{
    p.drawPixmap(0, 0, m_60);
}

void DMSAxesAndGridItem::drawGrid(long x, long y, unsigned long width, unsigned long height,
                                  bool draw)
{
    if (draw) {
        QPainter p(&m_60);
        p.setPen(QPen(Qt::gray, 1, Qt::DotLine));
        int i, pos;
        for (i = 0; (int)(y - i * m_112[m_128]) > 0; i++) {
            p.drawLine(0, y - (int)(i * m_112[m_128]), width - 1, y - (int)(i * m_112[m_128]));
        }
        i = 0;
        pos = y + (int)(i * m_112[m_128]);
        while (pos < (int)height) {
            pos = y + (int)(i * m_112[m_128]);
            p.drawLine(0, pos, width - 1, pos);
            i++;
        }
        i = 0;
        pos = x - (int)(i * m_112[m_128]);
        while (pos > 0) {
            pos = x - (int)(i * m_112[m_128]);
            p.drawLine(pos, 0, pos, height - 1);
            i++;
        }
        i = 0;
        pos = x + (int)(i * m_112[m_128]);
        while (pos < (int)width) {
            pos = x + (int)(i * m_112[m_128]);
            p.drawLine(pos, 0, pos, height - 1);
            i++;
        }
    }
}

void DMSAxesAndGridItem::Update()
{
    show();
}

void DMSAxesAndGridItem::save(QDataStream &s)
{
    s << 3;
    s << m_144;
    s << m_128;
    s << m_136;
    s << m_164;
    s << (int)m_171;
}

void DMSAxesAndGridItem::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_144;
        s >> m_128;
        s >> m_136;
        m_148 = m_128;
        m_152 = m_136;
        m_160 = m_144;
    }
    if (version > 1)
        s >> m_164;
    if (version > 2) {
        int yAxis = 0;
        s >> yAxis;
        m_171 = yAxis == 1;
    }
}

void DMSAxesAndGridItem::getPara(double *factors, double *steps, int *step, double *unit)
{
    factors[0] = m_88[0];
    factors[1] = m_88[1];
    factors[2] = m_88[2];
    steps[0] = m_112[0];
    steps[1] = m_112[1];
    *step = m_128;
    *unit = m_136;
}

void DMSAxesAndGridItem::initAxes()
{
    DmsZoomX = DmsZoomY = DmsZoom = 30;
    if (gScreenFlag == 1) {
        DmsSysX = 224;
        DmsSysY = 121;
    } else {
        DmsSysX = 144;
        DmsSysY = 105;
    }
    m_144 = 0;
    m_128 = 0;
    m_76 = 1;
    m_80 = 1;
    m_136 = 1;
    m_148 = m_128;
    m_152 = m_136;
    m_160 = m_144;
    m_171 = true;
    DmsZoomY = DmsZoomY / DmsZoomX * m_112[m_128];
    DmsZoomX = m_112[m_128];
}

void DMSAxesAndGridItem::setXUnit(int unit)
{
    m_164 = unit;
}

int DMSAxesAndGridItem::getXUnit()
{
    return m_164;
}
