/*
 * semaphore.c: counting semaphores of libOSAL (see osal.h).
 */
#include <semaphore.h>
#include <stdlib.h>

#include "osal.h"

typedef struct {
    sem_t sem;
    NM_U32 max;
} SEMAPHORE;

NM_U32 NM_Semaphore_Create(NM_SEMAPHORE *sem, NM_U32 count, NM_U32 max)
{
    SEMAPHORE *s;
    if (sem == NULL)
        return NM_ERR_SEM_NULL;
    s = (SEMAPHORE *)malloc(sizeof(SEMAPHORE));
    if (sem_init(&s->sem, 0, count) != 0) {
        free(s);
        s = NULL;
        return NM_ERR_SEM_INIT;
    }
    s->max = max;
    *sem = s;
    return NM_OK;
}

NM_U32 NM_Semaphore_Close(NM_SEMAPHORE sem)
{
    SEMAPHORE *s = (SEMAPHORE *)sem;
    if (s == NULL || sem_destroy(&s->sem) != 0)
        return NM_ERR_SEM_CLOSE;
    free(s);
    s = NULL;
    return NM_OK;
}

NM_U32 NM_Semaphore_Get(NM_SEMAPHORE sem)
{
    SEMAPHORE *s = (SEMAPHORE *)sem;
    if (s == NULL)
        return NM_ERR_SEM_GET_NULL;
#ifdef NOAH_HOST_PORT
    if (sem_trywait(&s->sem) != 0) {
        int depth = noahGuiRelease();
        while (sem_wait(&s->sem) != 0)          /* a signal */
            ;
        noahGuiRestore(depth);
    }
    return NM_OK;
#endif
    sem_wait(&s->sem);
    return NM_OK;
}

NM_U32 NM_Semaphore_Release(NM_SEMAPHORE sem, NM_U32 count, NM_U32 *previous)
{
    int value;
    SEMAPHORE *s = (SEMAPHORE *)sem;
    if (s == NULL)
        return NM_ERR_SEM_RELEASE_NULL;
    sem_getvalue(&s->sem, &value);
    if (value + count > s->max)
        return NM_ERR_SEM_OVERFLOW;
    while (count != 0) {
        if (sem_post(&s->sem) != 0)
            return NM_ERR_SEM_OVERFLOW;
        count--;
    }
    return NM_OK;
}
