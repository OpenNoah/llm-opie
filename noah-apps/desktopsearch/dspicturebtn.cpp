// desktopsearch (np1501): a button of up to three pictures. np1501/notes/60-system-programs.md
#include <qpainter.h>
#include "dspicturebtn.h"

extern QString g_PicPath;

DSPictureBtn::DSPictureBtn(const QString &normal, const QString &down, const QString &disabled, QWidget *parent)
    : QPushButton(parent)
{
    setFocusPolicy(NoFocus);
    if (down == QString::null)
        m_down = QImage();
    else
        m_down = QImage(g_PicPath + down);
    if (normal == QString::null)
        m_normal = QImage();
    else
        m_normal = QImage(g_PicPath + normal);
    if (disabled == QString::null)
        m_disabled = QImage();
    else
        m_disabled = QImage(g_PicPath + disabled);
}

void DSPictureBtn::drawButton(QPainter *p)
{
    if (isEnabled()) {
        if (isDown()) {
            if (m_down.isNull())
                QButton::drawButton(p);
            else
                p->drawImage(0, 0, m_down);
        } else {
            if (m_normal.isNull())
                QButton::drawButton(p);
            else
                p->drawImage(0, 0, m_normal);
        }
    } else {
        if (m_disabled.isNull())
            QButton::drawButton(p);
        else
            p->drawImage(0, 0, m_disabled);
    }
}
