/*
 * libSysThread.so: CSysThread, a minimal detached-pthread wrapper.
 *
 * Reconstructed from the vendor library (NP1501, g++ 4.1.2 -O2 -fPIC). The
 * thread state lives in four exported globals, not in the object, so every
 * CSysThread in a process shares them (vendor design, kept).
 */
#ifndef SYSTHREAD_H
#define SYSTHREAD_H

#include <pthread.h>

/* volatile: the vendor reloads both flags on every pass of SuspendThread's
   busy-wait loop (and the type is not part of the exported names). */
extern volatile bool bSuspend;
extern volatile bool stopped;
extern pthread_t id;
extern pthread_attr_t attr;     /* never used by the library */

/* Thread entry: calls p->run() (virtual) and returns 0. */
void *StartThread(void *p);

class CSysThread
{
public:
    CSysThread();
    virtual ~CSysThread();
    virtual void SuspendThread();
    virtual void ResumeThread();
    virtual void start();
    virtual void run();
    virtual void wait(unsigned long ms);
    virtual void stop();
};

#endif
