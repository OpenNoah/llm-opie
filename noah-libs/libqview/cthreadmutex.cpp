// CThreadMutex: a lock for the search threads (libqview.so).
#include "cthreadmutex.h"

#include <unistd.h>

CThreadMutex::CThreadMutex()
{
    pthread_mutex_init(&mutex, NULL);
}

bool CThreadMutex::trylock()
{
    for (int i = 0; i < 10; i++) {
        if (pthread_mutex_trylock(&mutex) == 0)
            return true;
        usleep(100);
    }
    return false;
}

bool CThreadMutex::lock()
{
    return pthread_mutex_lock(&mutex) == 0;
}

bool CThreadMutex::unlock()
{
    return pthread_mutex_unlock(&mutex) == 0;
}
