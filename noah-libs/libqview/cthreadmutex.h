// A lock for the search threads (libqview.so).
#ifndef CTHREADMUTEX_H
#define CTHREADMUTEX_H

#include <pthread.h>

class CThreadMutex
{
public:
    CThreadMutex();

    bool lock();
    bool trylock();             // up to ten times, with pauses
    bool unlock();

private:
    pthread_mutex_t mutex;
};

#endif
