/*
 * wndcontroller.h: WndController, the one object that owns the app's windows
 * (created on first use) and knows the active one and the way back.
 *
 * Reconstructed from the vendor binary (48 bytes); member names are ours.
 */
#ifndef WNDCONTROLLER_H
#define WNDCONTROLLER_H

#include <qobject.h>
#include <qdict.h>
#include <qstack.h>
#include "wndglobal.h"
#include "abstractwnd.h"

class WndController : public QObject
{
    Q_OBJECT
public:
    /* external: started by a query message; not used. */
    static WndController *Instance(bool external);
    virtual ~WndController();

    AbstractWnd *GetWnd(T_WndFlag flag);
    AbstractWnd *GetActiveWnd();
    int SetActiveWnd(T_WndFlag flag, const BaseParameter *p);
    int SetActiveWndAndBackupSelf(T_WndFlag flag, const BaseParameter *p);
    void SetActiveWndAndBackup(T_WndFlag flag, const BaseParameter *p);
    int ReturnWnd();

protected slots:
    void finalize();

private:
    WndController(bool external);
    int InitApp();
    int InitWnds();

    T_WndFlag m_active;                 /* +0x24 */
    QDict<AbstractWnd> *m_pWnds;        /* +0x28 key: the flag as a decimal number */
    QStack<AbstractWnd> *m_pStack;      /* +0x2c the windows to go back to */
    static WndController *wndController;
};

#endif
