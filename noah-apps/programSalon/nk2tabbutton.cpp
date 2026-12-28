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
    else
        m_imgNormal = nk2LoadPixmap(normal);
    m_imgGray = nk2LoadPixmap(gray);
}

void NK2TabButton::drawButton(QPainter* p)
{
    if (isEnabled()) {
        if (isDown()) {
            if (!m_imgClicked.isNull())
                p->drawImage(0, 2, m_imgClicked, 0, 0, -1, -1);
            else
                QButton::drawButton(p);
        } else {
            if (!m_imgNormal.isNull())
                p->drawImage(0, 2, m_imgNormal, 0, 0, -1, -1);
            else
                QButton::drawButton(p);
        }
    } else
        p->drawImage(0, 2, m_imgGray, 0, 0, -1, -1);
}
