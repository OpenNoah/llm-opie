#include <qmath.h>
#include <qpainter.h>
#include <qpixmap.h>
#include "global.h"
#include "analogclock.h"

AnalogClock::AnalogClock(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    setFixedSize(65, 64);
    setBackgroundPixmap(QPixmap(g_Path + "/pics/np1000/worldtime/analogclock_1.png"));
}

void AnalogClock::setTime(QTime time)
{
    m_time = time;
    update();
}

void AnalogClock::paintEvent(QPaintEvent *)
{
    int w = width();
    int h = height();
    int x, y;
    if (w > h) {
        x = (w - h) / 2;
        y = 0;
        w = h;
    } else {
        x = 0;
        y = (h - w) / 2;
        h = w;
    }
    int r = w / 2;
    x = x + r;
    y = y + h / 2;
    QPainter p(this);
    p.setPen(QColor(172, 255, 255));
    p.drawLine(x, y, x + (int)((r - 10) * qCos(m_time.second() * 3.1415 / 30 + 3.1415 * 1.5)),
               y + (int)((r - 10) * qSin(m_time.second() * 3.1415 / 30 + 3.1415 * 1.5)));
    p.drawLine(x, y, x + (int)((r - 13) * qCos(m_time.minute() * 3.1415 / 30 + m_time.second() * 3.1415 / 1800 + 3.1415 * 1.5)),
               y + (int)((r - 13) * qSin(m_time.minute() * 3.1415 / 30 + m_time.second() * 3.1415 / 1800 + 3.1415 * 1.5)));
    p.drawLine(x, y, x + (int)((r - 18) * qCos(m_time.hour() * 3.1415 / 6 + m_time.minute() * 3.1415 / 360 + 3.1415 * 1.5)),
               y + (int)((r - 18) * qSin(m_time.hour() * 3.1415 / 6 + m_time.minute() * 3.1415 / 360 + 3.1415 * 1.5)));
}
