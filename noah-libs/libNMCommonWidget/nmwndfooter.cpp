/*
 * nmwndfooter.cpp: NMWndFooter. Buttons are inserted at the front of a
 * left-aligned layout; the caption is drawn centred in white.
 */
#include "nmwndfooter.h"
#include "nmcommondefs.h"

#include <qpixmap.h>
#include <qpainter.h>
#include <qlayout.h>
#include <qimage.h>

void NMWndFooter::setAlignment(Qt::AlignmentFlags align)
{
    m_layout->setAlignment(align);
}

NMWndFooter::~NMWndFooter()
{
    if (m_layout) {
        delete m_layout;
        m_layout = 0;
    }
}

void NMWndFooter::setUpdatesEnabled(bool enable)
{
    QWidget::setUpdatesEnabled(enable);
}

void NMWndFooter::addButton(QWidget *button)
{
    m_layout->insertWidget(0, button);
}

NMWndFooter::NMWndFooter(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    setFixedSize(320, 20);
    setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_attrsbanner_bg.png")));
    m_layout = new QHBoxLayout(this);
    m_layout->setAlignment(AlignLeft);
    QPalette pal(palette());
    QColorGroup cg(pal.active());
    cg.setColor(QColorGroup::Background, white);
    cg.setColor(QColorGroup::Text, white);
    pal.setActive(cg);
    setPalette(pal);
}

void NMWndFooter::drawBackground(QPainter &p)
{
    p.drawText(0, 0, width(), height(), AlignCenter, caption());
}

void NMWndFooter::paintEvent(QPaintEvent *e)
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

#ifdef NOAH_HOST_RESIZE
/* The background picture is a gradient over the width. */
void NMWndFooter::resizeEvent(QResizeEvent *)
{
    QImage img(Dict_qembed_findData("/pics/np1000/dict/deco_attrsbanner_bg.png"));
    if (img.isNull() || width() < 1)
        return;
    QPixmap pix;
    pix.convertFromImage(width() == 320 ? img : img.smoothScale(width(), img.height()));
    setBackgroundPixmap(pix);
}
#endif
