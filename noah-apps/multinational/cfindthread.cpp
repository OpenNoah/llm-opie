/*
 * cfindthread.cpp: CFindThread (see cfindthread.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qglobal.h>
#include "cfindthread.h"
#include "cdictlistwnd.h"

CFindThread::CFindThread(CDictListWnd *wnd)
{
    m_bUnused = FALSE;
    m_pWnd = wnd;
    m_bStop = FALSE;
}

CFindThread::~CFindThread()
{
}

void CFindThread::SuspendThread()
{
    CSysThread::SuspendThread();
}

void CFindThread::ResumeThread()
{
    CSysThread::ResumeThread();
}

void CFindThread::run()
{
    m_bStop = FALSE;
    m_pWnd->StartSearch();
    qDebug("CFindThread end!");
}

void CFindThread::wait(unsigned long ms)
{
    CSysThread::wait(ms);
}

void CFindThread::start()
{
    CSysThread::start();
}

void CFindThread::stop()
{
    qDebug("CFindThread func:stop!");
    m_bStop = TRUE;
    CSysThread::stop();
}
