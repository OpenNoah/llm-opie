/*
 * task.c: threads of libOSAL (see osal.h).
 */
#include <pthread.h>
#include <sched.h>
#include <stdlib.h>

#include "osal.h"

typedef struct {
    NM_TASKPROC proc;
    void *arg;
} TASK_START;

typedef struct {
    TASK_START *start;
    pthread_attr_t *attr;
    NM_U32 flags;
    pthread_t thread;
    NM_U32 running;
} TASK;

/* The thread itself: frees the handle when the thread's function returns, so a
 * handle is dead from then on (the owner is not told). */
static void *task_main(void *arg)
{
    TASK *task = (TASK *)arg;
    TASK_START *start = task->start;
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);
    start->proc(start->arg);
    free(start);
    start = NULL;
    free(task->attr);
    task->attr = NULL;
    free(task);
    task = NULL;
    return NULL;
}

NM_U32 NM_Task_Create(NM_TASK *task, const char *name, NM_TASKPROC proc, void *arg,
                      NM_U32 flags, NM_U32 priority)
{
    struct sched_param param;
    TASK_START *start;
    pthread_attr_t *attr;
    TASK *t;
    if (task == NULL)
        return NM_ERR_TASK_CREATE;
    start = (TASK_START *)malloc(sizeof(TASK_START));
    start->proc = proc;
    start->arg = arg;
    attr = (pthread_attr_t *)malloc(sizeof(pthread_attr_t));
    pthread_attr_init(attr);
    pthread_attr_setschedpolicy(attr, SCHED_RR);
    pthread_attr_getschedparam(attr, &param);
    param.sched_priority = 1;
    pthread_attr_setschedparam(attr, &param);
    t = (TASK *)malloc(sizeof(TASK));
    t->flags = flags;
    t->attr = attr;
    t->start = start;
    if (flags == 0) {
#ifdef __mips__
        pthread_create(&t->thread, attr, task_main, t);
        t->running = 1;     /* vendor: after a short thread this writes to freed memory */
#else
        t->running = 1;
        pthread_create(&t->thread, attr, task_main, t);
#endif
        *task = t;
    } else if (flags == NM_TASK_SUSPENDED) {
        t->running = 0;
        *task = t;
    } else {
        free(attr);
        attr = NULL;
        free(start);
        start = NULL;
        free(t);
        t = NULL;
        return NM_ERR_TASK_CREATE;
    }
    return NM_OK;
}

NM_U32 NM_Task_Delete(NM_TASK task)
{
    TASK *t = (TASK *)task;
    if (t == NULL)
        return NM_ERR_TASK_NULL;
    if (t->running == 0) {
        free(t->start);
        free(t->attr);
        free(t);
        t = NULL;
    } else {
        pthread_cancel(t->thread);      /* vendor: the handle is not freed */
    }
    return NM_OK;
}

NM_U32 NM_Task_GetPriority(NM_TASK task, NM_U32 *priority)
{
    struct sched_param param;
    TASK *t;
    NM_U32 ret = 0;
    if (task == NULL || priority == NULL)
        return NM_ERR_TASK_PRIORITY;
    t = (TASK *)task;
    if (t->attr == NULL)
        return NM_ERR_TASK_PRIORITY;
    ret = pthread_attr_getschedparam(t->attr, &param);
    *priority = param.sched_priority;
    return ret;
}

NM_U32 NM_Task_SetPriority(NM_TASK task, NM_U32 priority)
{
    struct sched_param param;
    TASK *t;
    NM_U32 ret = 0;
    if (task == NULL || (priority != 0 && priority < 100))   /* vendor: the test is inverted */
        return NM_ERR_TASK_PRIORITY;
    t = (TASK *)task;
    if (t->attr == NULL)
        return NM_ERR_TASK_PRIORITY;
    param.sched_priority = priority;
    sched_setscheduler(t->thread, SCHED_RR, &param);    /* vendor: a pthread_t for a pid */
    return ret;
}

NM_U32 NM_Task_Suspend(NM_TASK task)
{
    return NM_OK;
}

NM_U32 NM_Task_Resume(NM_TASK task)
{
    return NM_OK;
}
