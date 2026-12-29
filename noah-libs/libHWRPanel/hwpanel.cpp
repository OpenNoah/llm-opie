#include "hwpanel.h"
#include "hwrwrapper.h"

#include <qpe/config.h>
#include <qpainter.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_POINTS 1024

void HWPanel::clear()
{
}

void HWPanel::paintEvent(QPaintEvent *)
{
}

/* Vendor bug: compares with what the buffer still holds from before at this place, not with the last point. */
void HWPanel::addStrokePoint(short x, short y)
{
#ifdef NOAH_HOST_PORT
    const int last = m_count > 0 ? m_count - 1 : 0;
    int dx = m_count > 0 && m_points[last].x != -1 ? m_points[last].x - x : 5;      /* 5: a stroke's first point */
#else
    const int last = m_count;
    int dx = m_points[last].x - x;
#endif
    if (dx < 0)
        dx = -dx;
    if (dx < 5) {
        int dy = m_points[last].y - y;
        if (dy < 0)
            dy = -dy;
        if (dy < 5)
            return;
    }
    if (m_count != MAX_POINTS) {
        m_points[m_count].x = x;
        m_points[m_count].y = y;
        m_count++;
    }
}

/* The end of the letter, in place of the last entry (the end of the stroke) */
void HWPanel::addStrokeEnd()
{
    m_points[m_count - 1].x = -1;
    m_points[m_count - 1].y = -1;
}

void HWPanel::clearStroke()
{
    for (int i = 0; i < m_count; i++) {
        m_points[i].x = -1;
        m_points[i].y = -1;
    }
}

HWPanel::HWPanel(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), m_last(-1, -1), m_down(-1, -1)
{
    m_pen = 0;
    m_points = 0;
    m_count = 0;
    m_recogTimer = 0;
    m_writing = false;
    setBackgroundColor(Qt::white);
    m_pen = new QPen;
    readConfigInfo();
    m_points = new SamplePoint[MAX_POINTS];
    m_wrapper = new HWRWrapper;
    m_recogTimer = new QTimer(this);
    connect(m_recogTimer, SIGNAL(timeout()), this, SLOT(recognize()));
    m_writeTimer = new QTimer(this);
    connect(m_writeTimer, SIGNAL(timeout()), this, SLOT(endPenWriting()));
}

void HWPanel::readConfigInfo()
{
    Config cfg("hwsetting");
    cfg.setGroup("interval");
    m_interval = cfg.readNumEntry("value", 500);
    cfg.setGroup("lineWidth");
    int width = cfg.readNumEntry("value", 2);
    cfg.setGroup("LineColor");
    int red = cfg.readNumEntry("red", 255);
    int green = cfg.readNumEntry("green", 0);
    int blue = cfg.readNumEntry("blue", 0);
    m_pen->setColor(QColor(red, green, blue));
    m_pen->setWidth(width);
}

void HWPanel::recognize()
{
    if (m_count == 0)
        return;
    addStrokeEnd();
    m_wrapper->recognize_kernel((unsigned short *)m_points, m_count);
    m_count = 0;
    QString s = m_wrapper->getResult();
    printf("recognize:%c\n", s.at(0).latin1());
#ifdef NOAH_HOST_PORT      /* the second likely letter in the high byte: spellword takes the one that fits */
    if (s.length() > 1)
        emit signalSendChar(s.at(0).latin1() | s.at(1).latin1() << 8);
    else
#endif
    if (s.length() != 0)
        emit signalSendChar(s.at(0).latin1());
    update();
}

void HWPanel::mouseMoveEvent(QMouseEvent *e)
{
    addStrokePoint(e->x(), e->y());
    if (m_last.x() != -1) {
        if (m_down.x() != -1) {
            double dx = m_down.x() - e->x();
            double dy = m_down.y() - e->y();
            double distance = sqrt(dx * dx + dy * dy);
            if (!m_writing && (int)distance > 20) {
                m_down = e->pos();
                m_writing = true;
                m_writeTimer->start(75, TRUE);
                emit signalPenWriting();
            }
        } else {
            m_down = e->pos();
        }
        QPainter p(this);
        p.setPen(*m_pen);
        p.drawLine(m_last, e->pos());
    }
    m_last = e->pos();
}

void HWPanel::mouseReleaseEvent(QMouseEvent *)
{
    addAStrokeEnd();
    m_last = QPoint(-1, -1);
}

/* Vendor bug: m_last is always (-1, -1) here, so signalPenDown() never comes. */
void HWPanel::mousePressEvent(QMouseEvent *e)
{
    addStrokePoint(e->x(), e->y());
    if (m_last.x() != -1) {
        QPainter p(this);
        p.setPen(*m_pen);
        p.drawLine(m_last, e->pos());
        m_down = e->pos();
        emit signalPenDown();
    }
    m_last = e->pos();
}

HWPanel::~HWPanel()
{
    delete m_pen;
    if (m_points)
        delete[] m_points;
    if (m_wrapper)
        delete m_wrapper;
}

void HWPanel::endPenWriting()
{
    emit signalPenStop();
    m_writing = false;
}

void HWPanel::addAStrokeEnd()
{
    m_recogTimer->start(m_interval, TRUE);
    if (m_count != MAX_POINTS) {
        m_points[m_count].x = -1;
        m_points[m_count].y = 0;
        m_count++;
    }
}
