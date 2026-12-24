#include "nk2slider.h"

#include <iostream>

#include <qpainter.h>

NK2Slider::NK2Slider(const QPixmap& back, const QPixmap& knob, QWidget* parent, const char* name)
    : QWidget(parent, name), m_back(back), m_knob(knob)
{
    m_enabled = true;
    m_value = 0;
    m_min = 0;
    m_max = m_back.width() - m_knob.width();
    m_knobRect = QRect(3, 0, m_knob.width(), m_knob.height());
    m_state = None;
}

NK2Slider::~NK2Slider()
{
}

void NK2Slider::resetState()
{
    m_state = None;
}

void NK2Slider::setValue(int value)
{
    if (value < m_min)
        value = m_min;
    if (value > m_max)
        value = m_max;
    if (m_value != value) {
        m_value = value;
        emit valueChanged(value);
        int pos = (m_value - m_min) * (m_back.width() - m_knob.width()) / (m_max - m_min);
        if (pos < 3)
            pos = 3;
        m_knobRect = QRect(pos, m_knobRect.y(), m_knobRect.width(), m_knobRect.height());
        update();
    }
}

void NK2Slider::setValuePos(int pos)
{
    if (pos < 3)
        pos = 3;
    int w = m_back.width() - m_knob.width();
    if (pos > w)
        pos = w;
    m_value = m_min + (m_max - m_min) * pos / w;
    emit valueChanged(m_value);
    m_knobRect = QRect(pos, m_knobRect.y(), m_knobRect.width(), m_knobRect.height());
    update();
}

void NK2Slider::mousePressEvent(QMouseEvent* e)
{
    if (!m_enabled)
        return;
    resetState();
    if (e->button() == RightButton || e->button() == MidButton)
        return;
    if (m_knobRect.contains(e->pos()))
        m_state = Dragging;
    else
        setValuePos(e->x());
}

void NK2Slider::mouseReleaseEvent(QMouseEvent*)
{
    if (!m_enabled)
        return;
    resetState();
}

void NK2Slider::mouseMoveEvent(QMouseEvent* e)
{
    if (m_enabled && m_state == Dragging)
        setValuePos(e->x());
}

void NK2Slider::paintEvent(QPaintEvent*)
{
    QPixmap pixmap(size());
    QPainter p;
    p.begin(&pixmap, this);
    int y1 = 0;
    int y2 = 0;
    if (m_back.height() > m_knob.height())
        y2 = (m_back.height() - m_knob.height()) / 2 + 1;
    else if (m_knob.height() > m_back.height())
        y1 = (m_knob.height() - m_back.height()) / 2 + 1;
    p.drawPixmap(0, y1, m_back);
    p.drawPixmap(m_knobRect.x(), y2 + m_knobRect.y(), m_knob);
    p.end();
    bitBlt(this, 0, 0, &pixmap, 2, 0);
}
