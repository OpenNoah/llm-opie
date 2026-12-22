/*
 * nmicon3button.cpp: NMIcon3Button, an icon button with normal, pressed and
 * disabled pictures. A release emits clicked(flag, BTN_PRESSED).
 */
#include "nmicon3button.h"
#include "nmbuttonpics_p.h"

#include <qpixmap.h>
#include <qpainter.h>

void NMIcon3Button::mousePressEvent(QMouseEvent *)
{
    m_state = 1;
    update();
}

NMIcon3Button::~NMIcon3Button()
{
    if (m_pix) {
        delete m_pix;
        m_pix = 0;
    }
    if (m_pixClk) {
        delete m_pixClk;
        m_pixClk = 0;
    }
    if (m_pixGry) {
        delete m_pixGry;
        m_pixGry = 0;
    }
}

void NMIcon3Button::mouseReleaseEvent(QMouseEvent *)
{
    m_state = 0;
    emit clicked(m_flag, BTN_PRESSED);
    update();
}

void NMIcon3Button::setEnabled(bool on)
{
    if (isEnabled() == on)
        return;
    QWidget::setEnabled(on);
    if (on)
        m_state = 0;
    else
        m_state = 2;
    update();
}

void NMIcon3Button::paintEvent(QPaintEvent *e)
{
    QRect r = e->rect();
    QPixmap pix(r.size());
    pix.fill(this, r.topLeft());
    QPainter p(&pix);
    p.translate(-r.x(), -r.y());
    drawBackground(p);
    p.end();
    bitBlt(this, r.x(), r.y(), &pix);
}

NMIcon3Button::NMIcon3Button(QWidget *parent, E_ButtonFlag flag, const char *name, WFlags f)
    : QWidget(parent, name, f), m_state(0), m_unused1(24), m_unused2(24), m_pix(0), m_pixClk(0),
      m_pixGry(0)
{
    if (flag < 1)
        setFixedSize(52, 18);
    else
        setFixedSize(32, 18);
    m_flag = flag;
    m_pix = new QPixmap(Dict_qembed_findData(picName(flag, 0)));
    m_pixClk = new QPixmap(Dict_qembed_findData(picName(m_flag, 1)));
    m_pixGry = new QPixmap(Dict_qembed_findData(picName(m_flag, 2)));
}

void NMIcon3Button::changeButtonFlag(E_ButtonFlag flag)
{
    m_flag = flag;
    /* Vendor quirk: the old pictures are deleted but the pointers are not
       cleared (they are overwritten right after). */
    if (m_pix)
        delete m_pix;
    if (m_pixClk)
        delete m_pixClk;
    if (m_pixGry)
        delete m_pixGry;
    m_pix = new QPixmap(Dict_qembed_findData(picName(m_flag, 0)));
    m_pixClk = new QPixmap(Dict_qembed_findData(picName(m_flag, 1)));
    m_pixGry = new QPixmap(Dict_qembed_findData(picName(m_flag, 2)));
    update();
}

void NMIcon3Button::drawBackground(QPainter &p)
{
    QPixmap *pix;
    if (m_state == 0)
        pix = m_pix;
    else if (m_state == 1)
        pix = m_pixClk;
    else if (m_state == 2)
        pix = m_pixGry;
    else
        return;
    if (pix)
        p.drawPixmap((width() - pix->width()) / 2, (height() - pix->height()) / 2, *pix);
}
