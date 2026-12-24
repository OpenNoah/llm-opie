/*
 * zjgsitem.cpp: ZJGSItem (see zjgsitem.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include "zjgsitem.h"

ZJGSItem::ZJGSItem(QString text, QWidget *parent, QWidget *other)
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

ZJGSItem::~ZJGSItem()
{
    m_box = 0;
}

void ZJGSItem::setDataString(const QString &text)
{
    m_data = text;
    repaint();
}

QString ZJGSItem::getDataString() const
{
    return m_data;
}

void ZJGSItem::setSelected(const bool &on)
{
    m_selected = on;
}

bool ZJGSItem::getSelected() const
{
    return m_selected;
}

void ZJGSItem::setOrderIndex(const int &index)
{
    m_orderIndex = index;
}

int ZJGSItem::getOrderIndex() const
{
    return m_orderIndex;
}

void ZJGSItem::setPosIndex(const int &index)
{
    m_posIndex = index;
}

int ZJGSItem::getPosIndex() const
{
    return m_posIndex;
}

void ZJGSItem::paintEvent(QPaintEvent *)
{
    drawFocusBackground();
}

/* Also gives the label the width of its text. */
void ZJGSItem::drawFocusBackground()
{
    QPixmap pixmap(width(), height());
    if (m_selected)
        pixmap.fill(QColor(0, 124, 192));
    else
        pixmap.fill(QColor(111, 188, 232));
    QPainter p;
    p.begin(this);
    p.drawPixmap(0, 0, pixmap);
    p.drawText(2, 0, width() - 2, height(), AlignCenter, m_data);
    QRect r;
    r = p.fontMetrics().boundingRect(m_data);
    if (r.right() - r.left() != width() - 4 || r.height() - 1 != height())
        setFixedSize(r.width() + 3, r.height() - 1);
    p.end();
}

void ZJGSItem::focusInEvent(QFocusEvent *)
{
    m_selected = TRUE;
    repaint();
    emit my_mouseClick(this);
}

void ZJGSItem::focusOutEvent(QFocusEvent *)
{
    m_selected = FALSE;
    repaint();
}

/* Every second click moves the word. */
void ZJGSItem::mouseReleaseEvent(QMouseEvent *e)
{
    m_clicks++;
    if ((e->button() & LeftButton) && m_clicks % 2 == 0) {
        m_selected = TRUE;
        qDebug("emit my_mouseReleaseEvent");
        emit my_mouseReleaseEvent();
    }
}
