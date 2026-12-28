#include "nk2shorthandinput.h"

#include <iostream>
#include <qpainter.h>
#include <qtimer.h>

#define INPUT_SIZE 64           // of the field, in pixels
#define WORD_SIZE  24           // of a word, in dots

NK2ShortHandInput::~NK2ShortHandInput()
{
    if (m_pTimer)
        delete m_pTimer;
    m_pTimer = 0;
    if (m_pPainter)
        delete m_pPainter;
    m_pPainter = 0;
}

void NK2ShortHandInput::mousePressEvent(QMouseEvent *e)
{
    m_writing = true;
    m_points[0] = e->pos();
    m_points[1] = e->pos();
    m_points[2] = e->pos();
    if (m_pTimer->isActive())
        m_pTimer->stop();
#ifdef NOAH_HOST_PORT           // a dot: the pen of the device always moves a little, a mouse does not
    int x = QMAX(0, QMIN(e->x(), INPUT_SIZE - 1));
    int y = QMAX(0, QMIN(e->y(), INPUT_SIZE - 1));
    m_font.data[y * WORD_SIZE / INPUT_SIZE] |= 1 << (x * WORD_SIZE / INPUT_SIZE);
    m_pPainter->fillRect(x - 1, y - 1, 2, 2, QBrush(m_color));
#endif
}

void NK2ShortHandInput::mouseMoveEvent(QMouseEvent *e)
{
    if (!m_writing)
        return;
    int x = e->x();
    int y = e->y();
    if (x <= 0)
        x = 1;
    else if (x >= INPUT_SIZE - 1)
        x = INPUT_SIZE - 2;
    if (y <= 0)
        y = 1;
    else if (y >= INPUT_SIZE)
        y = INPUT_SIZE - 1;
    m_points[2] = m_points[1];
    m_points[1] = m_points[0];
    m_points[0] = QPoint(x, y);
    m_pPainter->drawPolyline(m_points);
    fillPointToPoint(m_points[0], m_points[1]);
}

NK2ShortHandInput::NK2ShortHandInput(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    setFixedSize(INPUT_SIZE, INPUT_SIZE);
    setBackgroundColor(white);
    m_writing = false;
    m_color = black;
    m_points.resize(3);
    m_intervalTime = 600;
    m_pTimer = new QTimer();
    connect(m_pTimer, SIGNAL( timeout() ), this, SLOT( dealConvertData() ));
    m_pPainter = new QPainter(this);
    m_pPainter->setPen(QPen(m_color, 2));
    initHandData();
}

void NK2ShortHandInput::mouseReleaseEvent(QMouseEvent *)
{
    if (m_writing)
        m_pTimer->start(m_intervalTime, TRUE);
}

void NK2ShortHandInput::leaveEvent(QEvent *)
{
    if (m_writing)
        m_pTimer->start(m_intervalTime, TRUE);
}

void NK2ShortHandInput::setColor(QColor &color)
{
    m_color = color;
    m_pPainter->setPen(QPen(m_color, 2));
}

void NK2ShortHandInput::dealConvertData()
{
    if (m_writing) {
        m_writing = false;
        m_font.type = 1;
        m_font.red = m_color.red();
        m_font.green = m_color.green();
        m_font.blue = m_color.blue();
        emit getData(m_font);
        initHandData();
        erase();
    }
    m_writing = false;
}

// Marks the dots of the word on the way from one point to the other.
void NK2ShortHandInput::fillPointToPoint(QPoint p1, QPoint p2)
{
    int x1 = p1.x();
    int y1 = p1.y();
    int x2 = p2.x();
    int y2 = p2.y();
    if (x1 >= x2) {
        if (y1 >= y2) {
            int dx = x1 - x2;
            int dy = y1 - y2;
            int n = dx < dy ? dy : dx;
            for (int i = 0; i < n; i++) {
                int x = x1 - i * dx / n;
                int y = y1 - i * dy / n;
                m_font.data[y * WORD_SIZE / INPUT_SIZE] |= 1 << (x * WORD_SIZE / INPUT_SIZE);
            }
        } else {
            int dx = x1 - x2;
            int dy = y2 - y1;
            int n = dx < dy ? dy : dx;
            for (int i = 0; i < n; i++) {
                int x = x1 - i * dx / n;
                int y = y1 + i * dy / n;
                m_font.data[y * WORD_SIZE / INPUT_SIZE] |= 1 << (x * WORD_SIZE / INPUT_SIZE);
            }
        }
    } else {
        if (y1 >= y2) {
            int dx = x2 - x1;
            int dy = y1 - y2;
            int n = dx < dy ? dy : dx;
            for (int i = 0; i < n; i++) {
                int x = x1 + i * dx / n;
                int y = y1 - i * dy / n;
                m_font.data[y * WORD_SIZE / INPUT_SIZE] |= 1 << (x * WORD_SIZE / INPUT_SIZE);
            }
        } else {
            int dx = x2 - x1;
            int dy = y2 - y1;
            int n = dx < dy ? dy : dx;
            for (int i = 0; i < n; i++) {
                int x = x1 + i * dx / n;
                int y = y1 + i * dy / n;
                m_font.data[y * WORD_SIZE / INPUT_SIZE] |= 1 << (x * WORD_SIZE / INPUT_SIZE);
            }
        }
    }
}

void NK2ShortHandInput::setIntervalTime(int time)
{
    m_intervalTime = time;
}

void NK2ShortHandInput::initHandData()
{
    m_font.type = 0;
    m_font.red = 0;
    m_font.green = 0;
    m_font.blue = 0;
    for (int i = 0; i < WORD_SIZE; i++)
        m_font.data[i] = 0;
}
