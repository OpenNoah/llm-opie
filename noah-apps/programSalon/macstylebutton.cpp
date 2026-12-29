#include <qpainter.h>
#include <qpixmap.h>

#include "macstylebutton.h"
MacStyleButton::~MacStyleButton()
{
    if (m_image) {
        delete m_image;
        m_image = 0;
    }
}

void MacStyleButton::drawButtonLabel(QPainter *p)
{
    if (text() != QString::null) {
        QRect r = rect();
        r.setTop(isDown() ? 2 : 0);
        QPen pen = p->pen();
        if (!isEnabled())
            p->setPen(Qt::gray);
        else if (hasFocus())
            p->setPen(Qt::blue);
        p->drawText(r, AlignCenter, m_text);
        p->setPen(pen);
    }
}

MacStyleButton::MacStyleButton(QString &text, QWidget *parent, const char *name)
    : QButton(parent, name)
{
    init();
    setText(text);
}

MacStyleButton::MacStyleButton(QWidget *parent, const char *name)
    : QButton(parent, name)
{
    init();
}

void MacStyleButton::drawButton(QPainter *p)
{
#ifndef MACSTYLE_OWN_BACKGROUND
    if (parentWidget()) {
        QPixmap pm(size());
        pm.fill(parentWidget(), x(), y());
        p->drawPixmap(QPoint(0, 0), pm);
    }
#endif
#ifdef MACSTYLE_OWN_BACKGROUND
    if (m_image)
#else
    if (m_image && !m_image->isNull())
#endif
        p->drawImage(0, 0, m_image->smoothScale(width(), height()));
    drawButtonLabel(p);
}

void MacStyleButton::keyReleaseEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter) {
        setDown(FALSE);
        emit clicked();
    } else
        QButton::keyReleaseEvent(e);
}

void MacStyleButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    drawButton(&p);
}

void MacStyleButton::setStyleImage(const QImage &img)
{
    if (m_image) {
        delete m_image;
        m_image = 0;
    }
    m_image = new QImage(img);
}

void MacStyleButton::init()
{
    setFocusPolicy(StrongFocus);
    m_text = QString::null;
    m_image = 0;
#ifdef MACSTYLE_OWN_BACKGROUND            /* NoahRTX */
    setBackgroundMode(PaletteButton);
#else
    setBackgroundMode(NoBackground);
#endif
}

void MacStyleButton::setText(QString &text)
{
    m_text = text;
}

QString MacStyleButton::text()
{
    return m_text;
}

void MacStyleButton::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter) {
        setDown(TRUE);
        e->ignore();
    } else
        QButton::keyPressEvent(e);
}
