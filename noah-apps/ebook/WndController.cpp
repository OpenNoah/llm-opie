/*
 * WndController.cpp: WndController (see WndController.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qapplication.h>
#include "WndController.h"
#include "WndFactory.h"

#ifdef NOAH_HOST_RESIZE
extern bool noah_qws_rootless();        // libqte
static QRect ebPlace;                   // of the window shown last

void AbstractWnd::showMaximized()
{
    if (!noah_qws_rootless() || (ebPlace.isNull() && !isVisible())) {
        NMQWidget::showMaximized();
        return;
    }
    if (!isVisible())
        setGeometry(ebPlace);
    show();
}
#endif

WndController *WndController::wndController = 0;
int WndController::SetActiveWndAndBackupSelf(E_WndFlag flag)
{
    if (flag >= WND_NONE)
        return 0;
#ifndef __mips__
    if (m_active < WND_NONE)
#endif
    m_back->append(m_wnds->at(m_active));
    SetActiveWnd(flag);
    return 1;
}

int WndController::returnWnd()
{
    if (m_back->isEmpty())
#ifdef __mips__
        return 0;
#else
        return qApp->quit(), 1;     // a book named on the command line: vendor calls a NULL window
#endif
    AbstractWnd *w = m_back->getLast();
    m_back->removeLast();
    SetActiveWnd(w->Flag());
    return 1;
}

int WndController::SetActiveWnd(E_WndFlag flag)
{
    if (flag >= WND_NONE)
        return 0;
#ifdef NOAH_HOST_RESIZE
    if (m_active < WND_NONE && m_wnds->at(m_active)->isVisible())
        ebPlace = m_wnds->at(m_active)->geometry();
#endif
    m_wnds->at(flag)->Activate();
    if (m_active < WND_NONE)
        m_wnds->at(m_active)->Unactivate();
    m_active = flag;
    return 0;
}


WndController::WndController()
{
    m_width = 0;
    m_height = 0;
    InitWnds();
}

WndController *WndController::Instance()
{
    if (!wndController)
        wndController = new WndController;
    return wndController;
}

int WndController::InitWnds()
{
    m_height = 200;
    m_width = 300;
    m_active = WND_NONE;
    m_wnds = new QList<AbstractWnd>;
    for (int i = 0; i < WND_NONE; i++) {
        AbstractWnd *w = WndFactory::CreateWnd((E_WndFlag)i);
        m_wnds->insert(w->Flag(), w);
    }
    qApp->setMainWidget(m_wnds->at(WND_FILESELECT));
    m_back = new QList<AbstractWnd>;
    return 0;
}

/* Closes the program */
WndController::~WndController()
{
    DestroyWnds();
    wndController = 0;
    qApp->quit();
}

int WndController::DestroyWnds()
{
    for (int i = 0; i < WND_NONE; i++) {
        AbstractWnd *w = m_wnds->at(i);
        if (w)
            delete w;
    }
    return 0;
}

AbstractWnd *WndController::GetWnd(E_WndFlag flag)
{
    return m_wnds->at(flag);
}

// Not called, the name is ours.
int WndController::UninitWnds()
{
    return 0;
}
