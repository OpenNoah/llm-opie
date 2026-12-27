#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include "wdjkitem.h"

WDJKItem::WDJKItem(QString text, QWidget *parent, QWidget *other)
    : QLabel(text, parent), m_box(parent), m_other(other)
{
    m_flag = FALSE;
    m_selected = FALSE;
    m_clicks = 0;
#ifndef __mips__
    m_orderIndex = 0;   // vendor bug: never set for the punctuation, but read if it is marked
    m_posIndex = 0;
#endif
    setDataString(QTextCodec::codecForName("gbk")->toUnicode(text.latin1()));
    setFocusPolicy(ClickFocus);
}

WDJKItem::~WDJKItem()
{
    m_box = 0;
}

void WDJKItem::setDataString(const QString &text)
{
    m_data = text;
    repaint();
}

QString WDJKItem::getDataString() const
{
    return m_data;
}

void WDJKItem::setSelected(const bool &on)
{
    m_selected = on;
}

bool WDJKItem::getSelected() const
{
    return m_selected;
}

void WDJKItem::setOrderIndex(const int &index)
{
    m_orderIndex = index;
}

int WDJKItem::getOrderIndex() const
{
    return m_orderIndex;
}

void WDJKItem::setPosIndex(const int &index)
{
    m_posIndex = index;
}

int WDJKItem::getPosIndex() const
{
    return m_posIndex;
}

void WDJKItem::paintEvent(QPaintEvent *)
{
    drawFocusBackground();
}

// Also gives the label the width of its text.
void WDJKItem::drawFocusBackground()
{
    QPixmap pixmap(width(), height());
    if (m_selected)
        pixmap.fill(QColor(0, 124, 192));
    else
        pixmap.fill(QColor(111, 188, 232));
    QPainter p;
    p.begin(this);
    p.drawPixmap(0, 0, pixmap);
    p.setPen(Qt::white);
    p.drawText(2, 0, width() - 2, height(), AlignCenter, m_data);
    QRect r;
    r = p.fontMetrics().boundingRect(m_data);
    if (r.right() - r.left() != width() - 4 || r.height() - 1 != height())
        setFixedSize(r.width() + 3, r.height() - 1);
    p.end();
}

void WDJKItem::focusInEvent(QFocusEvent *)
{
    m_selected = TRUE;
    repaint();
    emit my_mouseClick(this);
}

void WDJKItem::focusOutEvent(QFocusEvent *)
{
    m_selected = FALSE;
    repaint();
}

// Every second click moves the word.
void WDJKItem::mouseReleaseEvent(QMouseEvent *e)
{
    m_clicks++;
    if ((e->button() & LeftButton) && m_clicks % 2 == 0) {
        m_selected = TRUE;
        qDebug("emit my_mouseReleaseEvent");
        emit my_mouseReleaseEvent();
    }
}
