/*
 * CImageButton.cpp: CImageButton (see CImageButton.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpainter.h>
#include "CImageButton.h"
/* The button was pressed or released */
void CImageButton::Compound()
{
    if (m_pressed) {
        m_picture->load(m_down);
        repaint();
    } else {
        if (!m_stays) {
            m_picture->load(m_normal);
            repaint();
        }
        emit clicked();
    }
}


CImageButton::CImageButton(QWidget *parent, const QString &text, const QString &normal, const QString &down, bool stays)
    : QWidget(parent), m_text(text), m_normal(normal), m_down(down)
{
    m_stays = stays;
    m_pressed = FALSE;
    m_picture = new QPixmap;
    m_picture->load(m_normal);
}

CImageButton::~CImageButton()
{
    if (m_picture)
        delete m_picture;
    m_picture = 0;
}

void CImageButton::PopUp()
{
    if (m_stays) {
        m_picture->load(m_normal);
        repaint();
    }
}

void CImageButton::PopDown()
{
    if (m_stays) {
        m_picture->load(m_down);
        repaint();
    }
}

void CImageButton::mouseReleaseEvent(QMouseEvent *)
{
    if (m_pressed) {
        m_pressed = FALSE;
        Compound();
    }
}

void CImageButton::mousePressEvent(QMouseEvent *)
{
    m_pressed = TRUE;
    Compound();
}

void CImageButton::mouseDoubleClickEvent(QMouseEvent *e)
{
    mousePressEvent(e);
}

void CImageButton::mouseMoveEvent(QMouseEvent *)
{
}

void CImageButton::keyPressEvent(QKeyEvent *)
{
}

void CImageButton::paintEvent(QPaintEvent *)
{
    QPainter p(m_picture);
    p.setFont(QFont("times", 12));
    p.setPen(QPen(colorGroup().foreground()));
    p.drawText(13, 14, m_text);
    bitBlt(this, 0, 0, m_picture);
}
