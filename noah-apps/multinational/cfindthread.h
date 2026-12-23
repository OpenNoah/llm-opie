/*
 * cfindthread.h: CFindThread, a thread that searches the dictionaries for
 * CDictListWnd. Not used by the program (vendor): the window searches in the
 * GUI thread, from a timer.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 12); names are ours.
 */
#ifndef CFINDTHREAD_H
#define CFINDTHREAD_H

#include "systhread.h"

class CDictListWnd;

class CFindThread : public CSysThread
{
public:
    CFindThread(CDictListWnd *wnd);
    virtual ~CFindThread();
    virtual void SuspendThread();
    virtual void ResumeThread();
    virtual void start();
    virtual void run();
    virtual void wait(unsigned long ms);
    virtual void stop();

private:
    CDictListWnd *m_pWnd;           /* +0x4 */
    volatile bool m_bUnused;        /* +0x8 never read (vendor) */
    volatile bool m_bStop;          /* +0x9 never read (vendor) */
};

#endif
