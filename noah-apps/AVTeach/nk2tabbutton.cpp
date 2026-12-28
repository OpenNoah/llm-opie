/* nk2tabbutton.cpp -- NK2TabButton. */

#include "nk2tabbar.h"
#include <qevent.h>
#include <qpainter.h>
#include <qfont.h>

extern QPixmap nk2LoadPixmap(const QString&);

NK2TabButton::NK2TabButton(const QString& normal, const QString& clickedName,
                           const QString& gray, QWidget* parent,
                           const char* name)
    : QButton(parent, name, 0)
{
    setFocusPolicy(NoFocus);
    setBackgroundOrigin(ParentOrigin);
    if (clickedName == QString::null)
        m_imgClicked = QImage();
    else
        m_imgClicked = nk2LoadPixmap(clickedName);
    if (normal == QString::null)
        m_imgNormal = QImage();
    else {
        m_imgNormal = nk2LoadPixmap(normal);
        setFixedSize(m_imgNormal.width(), m_imgNormal.height());
    }
    m_imgGray = nk2LoadPixmap(gray);
}

void NK2TabButton::drawButton(QPainter* p)
{
    if (!isEnabled())
        p->drawImage((width() - m_imgGray.width()) / 2, (height() - m_imgGray.height()) / 2, m_imgGray);
    else if (isDown()) {
        if (!m_imgClicked.isNull())
            p->drawImage((width() - m_imgClicked.width()) / 2, (height() - m_imgClicked.height()) / 2, m_imgClicked);
        else
            QButton::drawButton(p);
    } else {
        if (!m_imgNormal.isNull())
            p->drawImage((width() - m_imgNormal.width()) / 2, (height() - m_imgNormal.height()) / 2, m_imgNormal);
        else
            QButton::drawButton(p);
    }
}
