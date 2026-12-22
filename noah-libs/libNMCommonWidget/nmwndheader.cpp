/*
 * nmwndheader.cpp: NMWndHeader. The icon is centred in the first 24x24
 * pixels, the caption follows; buttons are inserted at the front of a
 * right-aligned layout.
 */
#include "nmwndheader.h"

#include <qpixmap.h>
#include <qpainter.h>
#include <qlayout.h>
#include <stdlib.h>

void NMWndHeader::setHeaderIcon(const QPixmap &pm)
{
    setIcon(pm);
}

void NMWndHeader::setHeaderCaption(const QString &text)
{
    setCaption(text);
}

NMWndHeader::~NMWndHeader()
{
    if (m_layout) {
        delete m_layout;
        m_layout = 0;
    }
}

void NMWndHeader::addButton(QWidget *button)
{
    m_layout->insertWidget(0, button);
}

void NMWndHeader::drawBackground(QPainter &p)
{
    const QPixmap *pm = icon();
    if (pm)
        p.drawPixmap((24 - pm->width()) / 2, (24 - pm->height()) / 2, *pm);
    QFontMetrics fm(p.font());
    p.drawText(24, (fm.height() + 24) / 2, caption());
}

void NMWndHeader::paintEvent(QPaintEvent *e)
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

NMWndHeader::NMWndHeader(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    setFixedSize(320, 24);
    setBackgroundPixmap(QPixmap(QString(getenv("OPIEDIR"))
                                .append("/pics/np1000/dict/TITLEBAR_BG.png")));
    m_layout = new QHBoxLayout(this);
    m_layout->setAlignment(AlignRight);
}
