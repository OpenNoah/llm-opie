// A popup menu that can show a second menu beside one of its items.

#include "noahresize.h"
#include "dmspopupmenu.h"

DMSPopupMenu::DMSPopupMenu(QString name, QString text, QWidget *parent)
    : QPopupMenu(parent)
{
    m_252 = 0;
    m_256 = 0;
    m_244 = QPoint(0, 0);
    m_268 = name;
    m_272 = text;
}

DMSPopupMenu::DMSPopupMenu(QWidget *parent, QPoint pos, int id)
    : QPopupMenu(parent), m_252(0), m_256(0)
{
    m_244 = pos;
    m_264 = id;
    m_268 = "";
    m_272 = "";
}

void DMSPopupMenu::PopupMe()
{
#ifdef NOAH_HOST_RESIZE
    // The places are those on the screen. The menus of the title bar (y 27) follow its right side.
    QPoint pos = m_244 + noahWindowShift(parentWidget());
    if (m_244.y() == 27)
        pos.rx() += parentWidget()->topLevelWidget()->width() - 320;
    popup(pos);
#else
    popup(m_244);
#endif
    emit signalPopup(m_264);
    emit signalPopupName(m_268);
}

// Shows the child menu at the right of its item
void DMSPopupMenu::PopupChild(int id)
{
    if (!m_252)
        return;
    int index = indexOf(id);
    if (index == m_256) {
        QPoint p(x() + width(), y() + height() / count() * index + m_260);
        m_252->popup(p);
    } else {
        m_252->close();
    }
}

void DMSPopupMenu::emitPopup()
{
    emit signalPopup(m_264);
    emit signalPopupName(m_268);
}

void DMSPopupMenu::SetChildMenu(DMSPopupMenu *menu, int index, int offset)
{
    m_252 = menu;
    m_256 = index;
    m_260 = offset;
    connect(this, SIGNAL(highlighted(int)), this, SLOT(PopupChild(int)));
    connect(m_252, SIGNAL(activated(int)), this, SLOT(close()));
}

void DMSPopupMenu::emitHighlight(int id)
{
    emit highlighted(id);
}
