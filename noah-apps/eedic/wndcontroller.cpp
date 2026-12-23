/*
 * wndcontroller.cpp: WndController (see wndcontroller.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <qapplication.h>
#include "wndcontroller.h"
#include "wndfactory.h"

WndController *WndController::wndController = 0;

/* Opens flag; the active window keeps its parameter and is returned to. */
int WndController::SetActiveWndAndBackupSelf(T_WndFlag flag, const BaseParameter *p)
{
    if (m_pWnds->find(QString("%1").arg(m_active))) {
        m_pWnds->find(QString("%1").arg(m_active))->BackupCurrntParameter();
        m_pStack->push(m_pWnds->find(QString("%1").arg(m_active)));
        SetActiveWnd(flag, p);
        return 1;
    }
    return 0;
}

/* As SetActiveWndAndBackupSelf, but opens flag also when no window is
   active. Not used; the name is ours. */
void WndController::SetActiveWndAndBackup(T_WndFlag flag, const BaseParameter *p)
{
    if (m_pWnds->find(QString("%1").arg(m_active))) {
        m_pWnds->find(QString("%1").arg(m_active))->BackupCurrntParameter();
        m_pStack->push(m_pWnds->find(QString("%1").arg(m_active)));
    }
    SetActiveWnd(flag, p);
}

/* Back to the window before; without one the active window is closed for
   good and the controller goes. Two word lists in a row (opened from an
   entry's list) are left in one step. */
int WndController::ReturnWnd()
{
    if (m_pStack->count()) {
        AbstractWnd *cur = GetActiveWnd();
        AbstractWnd *prev = m_pStack->pop();
        SetActiveWnd(prev->Flag(), 0);
        if (cur->Flag() == WND_FOLLOWLIST) {
            if (prev->Flag() != WND_FOLLOWLIST)
                return 1;
            prev = m_pStack->pop();
            SetActiveWnd(prev->Flag(), 0);
        }
        return 1;
    }
    if (!m_pWnds->find(QString("%1").arg(m_active)))
        return 0;
    m_pWnds->find(QString("%1").arg(m_active))->close(FALSE);
    if (wndController)
        delete wndController;
    wndController = 0;
    return 0;
}

int WndController::SetActiveWnd(T_WndFlag flag, const BaseParameter *p)
{
    if (!m_pWnds->find(QString("%1").arg(flag)))
        m_pWnds->insert(QString("%1").arg(flag), WndFactory::CreateWnd(flag));
    if (m_pWnds->find(QString("%1").arg(flag))) {
        if (p)
            m_pWnds->find(QString("%1").arg(flag))->SetParameter(p);
        m_pWnds->find(QString("%1").arg(flag))->Activate();
        if (flag != m_active && m_active >= 0 && m_active < WND_NUM) {
            if (m_pWnds->find(QString("%1").arg(m_active)))
                m_pWnds->find(QString("%1").arg(m_active))->Unactivate();
        }
        m_active = flag;
    }
    return 0;
}

AbstractWnd *WndController::GetActiveWnd()
{
    return m_pWnds->find(QString("%1").arg(m_active));
}

AbstractWnd *WndController::GetWnd(T_WndFlag flag)
{
    if (!m_pWnds->find(QString("%1").arg(flag)))
        m_pWnds->insert(QString("%1").arg(flag), WndFactory::CreateWnd(flag));
    return m_pWnds->find(QString("%1").arg(flag));
}

WndController *WndController::Instance(bool external)
{
    if (!wndController)
        wndController = new WndController(external);
    return wndController;
}

WndController::WndController(bool)
    : QObject(0, 0), m_active(WND_NUM)
{
    InitApp();
    InitWnds();
}

WndController::~WndController()
{
    printf("~~leon~~calling %s~~11111111111~~\n", __PRETTY_FUNCTION__);
    m_pWnds->clear();
    if (m_pWnds) {
        delete m_pWnds;
        m_pWnds = 0;
    }
    if (m_pStack) {
        delete m_pStack;
        m_pStack = 0;
    }
    wndController = 0;
    printf("~~leon~~%s called~~11111111111~~\n", __PRETTY_FUNCTION__);
}

int WndController::InitApp()
{
    connect(qApp, SIGNAL(aboutToQuit ()), this, SLOT(finalize()));
    return 1;
}

int WndController::InitWnds()
{
    m_active = WND_NUM;
    m_pWnds = new QDict<AbstractWnd>;
    m_pWnds->setAutoDelete(TRUE);
    m_pStack = new QStack<AbstractWnd>;
    return 1;
}

/* qApp's aboutToQuit(). */
void WndController::finalize()
{
    delete this;
}
