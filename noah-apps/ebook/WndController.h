/*
 * WndController.h: WndController, the owner of ebook's windows (created on first use),
 * with the way back.
 *
 * Reconstructed from the vendor binary (20 bytes); member names are ours.
 */
#ifndef WNDCONTROLLER_H
#define WNDCONTROLLER_H

#include <qlist.h>
#include "AbstractWnd.h"

class WndController
{
public:
    static WndController *Instance();
    ~WndController();
    AbstractWnd *GetWnd(E_WndFlag flag);
    int SetActiveWnd(E_WndFlag flag);
    int SetActiveWndAndBackupSelf(E_WndFlag flag);
    int returnWnd();

private:
    WndController();
    int InitWnds();
    int UninitWnds();
    int DestroyWnds();

    int m_width;
    int m_height;
    E_WndFlag m_active;
    QList<AbstractWnd> *m_wnds;
    QList<AbstractWnd> *m_back;         /* the windows to go back to */
    static WndController *wndController;
};

#endif
