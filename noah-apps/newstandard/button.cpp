/*
 * button.cpp: NKBButton, the picture button (see button.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpainter.h>
#include "button.h"

int NKBButton::getFlag()
{
    return m_flag;
}

void NKBButton::setFlag(int flag)
{
    m_flag = flag;
}

void NKBButton::setNormalPixmapData(const QPixmap &pix)
{
    m_normal = pix;
}

void NKBButton::setDisablePixmapData(const QPixmap &pix)
{
    m_disable = pix;
}

void NKBButton::setDownPixmapData(const QPixmap &pix)
{
    m_down = pix;
}

void NKBButton::setPixmapData(const QPixmap &normal, const QPixmap &down, const QPixmap &disable)
{
    setDownPixmapData(down);
    setDisablePixmapData(disable);
    setNormalPixmapData(normal);
}

void NKBButton::setNormalPixmapPath(const QString &path)
{
    m_normal.load(path);
}

void NKBButton::setDisablePixmapPath(const QString &path)
{
    m_disable.load(path);
}

void NKBButton::setDownPixmapPath(const QString &path)
{
    m_down.load(path);
}

void NKBButton::setPixmapPath(const QString &normal, const QString &down, const QString &disable)
{
    setNormalPixmapPath(normal);
    setDisablePixmapPath(disable);
    setDownPixmapPath(down);
}

/* The parent's background behind the button. */
void NKBButton::drawButtonBackground()
{
    QPixmap pix(width(), height());
    pix.fill(m_pParent, x(), y());
    setBackgroundPixmap(pix);
}

void NKBButton::drawButton(QPainter *p)
{
    if (isEnabled()) {
        if (isDown())
            p->drawPixmap(0, 0, QPixmap(m_down));
        else
            p->drawPixmap(0, 0, QPixmap(m_normal));
    } else {
        p->drawPixmap(0, 0, QPixmap(m_disable));
    }
}

NKBButton::~NKBButton()
{
}

NKBButton::NKBButton(const QPixmap &normal, const QPixmap &down, const QPixmap &disable,
                     QWidget *parent, const char *name)
    : QPushButton(parent, name)
{
    setFocusPolicy(QWidget::ClickFocus);
    m_pParent = parent;
    m_flag = 0;
    setPixmapData(normal, down, disable);
}

NKBButton::NKBButton(const QString &normal, const QString &down, const QString &disable,
                     QWidget *parent, const char *name)
    : QPushButton(parent, name)
{
    setFocusPolicy(QWidget::ClickFocus);
    m_pParent = parent;
    m_flag = 0;
    setPixmapPath(normal, down, disable);
}
