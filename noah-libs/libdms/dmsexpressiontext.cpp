// The text on the canvas that shows an expression as a formula.

#include <qcanvas.h>
#include <qpainter.h>

#include "dmsbaseattribute.h"
#include "dmsexpressiontext.h"

void DMSExpressionText::setText(QString &str)
{
    if (!m_88) {
        m_92 = str;
    } else {
        m_92 = QString(m_88->m_124);
        m_92.append(": ");
        m_92 += str;
    }
    QCanvasText::setText(m_92);
}

DMSExpressionText::DMSExpressionText(QCanvas *canvas)
    : QCanvasText(canvas)
{
    m_92 = "";
    m_88 = 0;
}

DMSExpressionText::~DMSExpressionText()
{
}

void DMSExpressionText::movePos()
{
    move(m_80, m_84);
}

void DMSExpressionText::move(int n, int n2)
{
    m_80 = n;
    m_84 = n2;
    QCanvasText::move(n + m_88->m_236, n2 + m_88->m_240);
}

void DMSExpressionText::draw(QPainter &painter)
{
    QCanvasText::draw(painter);
}

void DMSExpressionText::ModPos(int n, int n2)
{
    m_88->m_236 += n;
    m_88->m_240 += n2;
}

void DMSExpressionText::setItem(DMSBaseAttribute *attr)
{
    m_88 = attr;
}

DMSBaseAttribute*DMSExpressionText::getItem()
{
    return m_88;
}

int DMSExpressionText::rtti() const
{
    return 2819;
}
