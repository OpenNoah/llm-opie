/*
 * nmmainnewwordwidget.cpp: NMMainNewwordWidget. The caption is drawn one
 * line above the two items; a release over item i emits clicked(id[i]).
 */
#include "nmmainnewwordwidget.h"

#include <qpixmap.h>
#include <qpainter.h>
#include <stdlib.h>

void NMMainNewwordWidget::setFunction(E_MainNewwordFlag flag, int id, const QString &text)
{
    if (flag != MAINNEWWORD_NONE) {
        m_ids[flag] = id;
        m_texts[flag] = text;
    }
    update();
}

void NMMainNewwordWidget::setTitle(const QString &title)
{
    setCaption(title);
    update();
}

/* Not identical: the operand order of one instruction. */
void NMMainNewwordWidget::mouseReleaseEvent(QMouseEvent *e)
{
    int h = m_itemSize.height();
    int x = e->x() - m_origin.x();
    int y = e->y() - m_origin.y() + h - h / 2;
    if (x > 0 && x < m_itemSize.width() && y > 0 && y < 2 * h)
        emit clicked(m_ids[y / h]);
}

void NMMainNewwordWidget::drawBackground(QPainter &p)
{
    if (caption() != 0)
        p.drawText(m_origin.x(), m_origin.y() - m_itemSize.height(), caption());
    for (int i = 0; i < 2; i++)
        p.drawText(m_origin.x(), i * m_itemSize.height() + m_origin.y(), m_texts[i]);
}

NMMainNewwordWidget::NMMainNewwordWidget(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), m_itemSize(96, 24), m_origin(24, 96)
{
    setFixedSize(320, 192);
    setBackgroundPixmap(QPixmap(QString(getenv("OPIEDIR"))
                                .append("/pics/np1000/dict/MAINNEWWORD_BACKGROUND.png")));
}

void NMMainNewwordWidget::paintEvent(QPaintEvent *e)
{
    QRect r = e->rect();
    QPixmap pix(r.size());
    pix.fill(this, r.topLeft());
    QPainter p(&pix, this);
    p.translate(-r.x(), -r.y());
    drawBackground(p);
    p.end();
    bitBlt(this, r.x(), r.y(), &pix);
}

NMMainNewwordWidget::~NMMainNewwordWidget()
{
}
