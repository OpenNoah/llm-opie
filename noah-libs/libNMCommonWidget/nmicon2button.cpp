/*
 * nmicon2button.cpp: NMIcon2Button, a two-state icon button. Each click
 * toggles the state and emits clicked(flag, state).
 */
#include "nmicon2button.h"
#include "nmbuttonpics_p.h"

#include <qpixmap.h>
#include <qpainter.h>

int NMIcon2Button::CurrentState()
{
    return m_state;
}

NMIcon2Button::~NMIcon2Button()
{
    if (m_pix) {
        delete m_pix;
        m_pix = 0;
    }
    if (m_pixClk) {
        delete m_pixClk;
        m_pixClk = 0;
    }
}

void NMIcon2Button::mouseReleaseEvent(QMouseEvent *)
{
    if (m_state == 0)
        m_state = 1;
    else
        m_state = 0;
    emit clicked(m_flag, (E_ButtonClickState)m_state);
    update();
}

void NMIcon2Button::drawBackground(QPainter &p)
{
    QPixmap *pix;
    if (m_state == 0)
        pix = m_pix;
    else if (m_state == 1)
        pix = m_pixClk;
    else
        return;
    if (pix)
        p.drawPixmap((width() - pix->width()) / 2, (height() - pix->height()) / 2, *pix);
}

void NMIcon2Button::paintEvent(QPaintEvent *e)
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

NMIcon2Button::NMIcon2Button(QWidget *parent, E_ButtonFlag flag, const char *name, WFlags f)
    : QWidget(parent, name, f), m_state(0), m_unused1(24), m_unused2(24), m_pix(0), m_pixClk(0)
{
    if (flag < 1)
        setFixedSize(52, 18);
    else
        setFixedSize(32, 18);
    m_flag = flag;
    m_pix = new QPixmap(Dict_qembed_findData(picName(flag, 0)));
    m_pixClk = new QPixmap(Dict_qembed_findData(picName(m_flag, 1)));
}
