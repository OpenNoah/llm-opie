/*
 * studybutton.cpp: see studybutton.h. Reconstructed from the vendor library
 * (NP1501, g++ 4.1.2).
 */
#include <qpainter.h>
#include "studybutton.h"

StudyButton::StudyButton(const QString &normal, const QString &down, const QString &disabled,
                         QWidget *parent, const char *name)
    : QPushButton(parent, name)
{
    setFocusPolicy(ClickFocus);
    m_parent = parent;
    m_tag = 0;
    setPixmapPath(normal, down, disabled);
}

StudyButton::StudyButton(const QPixmap &normal, const QPixmap &down, const QPixmap &disabled,
                         QWidget *parent, const char *name)
    : QPushButton(parent, name)
{
    setFocusPolicy(ClickFocus);
    m_parent = parent;
    m_tag = 0;
    setPixmapData(normal, down, disabled);
}

StudyButton::~StudyButton()
{
}

void StudyButton::drawButton(QPainter *p)
{
    if (isEnabled()) {
        if (isDown())
            p->drawPixmap(0, 0, QPixmap(m_down));
        else
            p->drawPixmap(0, 0, QPixmap(m_normal));
    } else {
        p->drawPixmap(0, 0, QPixmap(m_disabled));
    }
}

/* The parent's background behind the button. */
void StudyButton::drawButtonBackground()
{
    QPixmap pixmap(width(), height());
    pixmap.fill(m_parent, x(), y());
    setBackgroundPixmap(pixmap);
}

void StudyButton::setPixmapPath(const QString &normal, const QString &down,
                                const QString &disabled)
{
    setNormalPixmapPath(normal);
    setDisablePixmapPath(disabled);
    setDownPixmapPath(down);
}

void StudyButton::setDownPixmapPath(const QString &path)
{
    m_down.load(path);
}

void StudyButton::setDisablePixmapPath(const QString &path)
{
    m_disabled.load(path);
}

void StudyButton::setNormalPixmapPath(const QString &path)
{
    m_normal.load(path);
}

void StudyButton::setPixmapData(const QPixmap &normal, const QPixmap &down,
                                const QPixmap &disabled)
{
    setDownPixmapData(down);
    setDisablePixmapData(disabled);
    setNormalPixmapData(normal);
}

void StudyButton::setDownPixmapData(const QPixmap &pixmap)
{
    m_down = pixmap;
}

void StudyButton::setDisablePixmapData(const QPixmap &pixmap)
{
    m_disabled = pixmap;
}

void StudyButton::setNormalPixmapData(const QPixmap &pixmap)
{
    m_normal = pixmap;
}

int StudyButton::getTag() const
{
    return m_tag;
}

void StudyButton::setTag(int tag)
{
    m_tag = tag;
}
