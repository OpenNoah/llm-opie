/*
 * libSysThread.so: CSysThread.
 *
 * The definition order below reproduces the vendor's function order
 * (C2 C1 SuspendThread ResumeThread run StartThread stop wait start D0 D1 D2).
 */
#include "systhread.h"
#include <stdio.h>
#include <unistd.h>

volatile bool bSuspend;
volatile bool stopped;
pthread_t id;
pthread_attr_t attr;

CSysThread::CSysThread()
{
    bSuspend = false;
    stopped = false;
}

/* Vendor quirk: the destructor only raises the global stop flag; it neither
   joins nor cancels the thread (which runs detached). */
CSysThread::~CSysThread()
{
    stopped = true;
}

/* Vendor quirk: "suspend" busy-waits in the calling thread until another
   thread calls ResumeThread() or stop(); it does not suspend the worker. */
void CSysThread::SuspendThread()
{
    if (!bSuspend) {
        bSuspend = true;
        while (bSuspend) {
            if (stopped)
                break;
        }
        bSuspend = false;
    }
}

void CSysThread::ResumeThread()
{
    bSuspend = false;
}

void CSysThread::run()
{
}

void *StartThread(void *p)
{
    ((CSysThread *)p)->run();
    return 0;
}

void CSysThread::stop()
{
    stopped = true;
}

/* The default attributes (NULL), not the exported attr. */
void CSysThread::start()
{
    if (pthread_create(&id, 0, StartThread, this) != 0)
        puts("Create thread error!\r");
    else
        pthread_detach(id);
}

/* (unsigned long)-1 means "do not wait". */
void CSysThread::wait(unsigned long ms)
{
    if (ms != (unsigned long)-1)
        usleep(ms * 1000);
}
