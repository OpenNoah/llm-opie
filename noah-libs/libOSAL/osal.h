/*
 * osal.h: libOSAL, the "operating system abstraction layer" of the vendor's
 * animation player (neplayer): threads, semaphores, memory and a software timer
 * list on top of pthreads and setitimer().
 *
 * Handles are opaque. All functions but NM_Malloc and NM_Task_GetPriority return
 * NM_OK or one of the codes below, each used at one place only.
 */
#ifndef OSAL_H
#define OSAL_H

#ifdef __cplusplus
extern "C" {
#endif

/* 32 bits on every host; the vendor's type is unsigned long */
#if defined(__LP64__) || defined(_WIN64)
typedef unsigned int NM_U32;
#else
typedef unsigned long NM_U32;
#endif

typedef void *NM_TASK;
typedef void *NM_SEMAPHORE;
typedef void *NM_TIMER;
typedef NM_U32 (*NM_TASKPROC)(void *arg);
typedef void (*NM_TIMERPROC)(void *arg);

enum {
    NM_OK = 0,
    NM_ERR_SEM_RELEASE_NULL = 1,
    NM_ERR_SEM_INIT = 9,
    NM_ERR_SEM_NULL = 10,
    NM_ERR_SEM_CLOSE = 12,
    NM_ERR_SEM_GET_NULL = 13,
    NM_ERR_SEM_OVERFLOW = 16,
    NM_ERR_TASK_CREATE = 19,
    NM_ERR_TASK_NULL = 22,
    NM_ERR_TASK_PRIORITY = 24,
    NM_ERR_TIMER_NULL = 32,
    NM_ERR_TIMER_MEMORY = 33,
    NM_ERR_TIMER_START = 34,
    NM_ERR_TIMER_CONTROL_NULL = 37,
    NM_ERR_TIMER_DELETE_STOP = 40,
    NM_ERR_TIMER_DELETE_FREE = 41,
    NM_ERR_TIMER_RESET_STOP = 45,
    NM_ERR_TIMER_RESET_START = 46,
    NM_ERR_ADAPTER_INIT = 48,
    NM_ERR_ADAPTER_TERMINATE = 50
};

/* flags of NM_Task_Create: 0 starts the thread, NM_TASK_SUSPENDED only makes the
 * handle (nothing can start it later: NM_Task_Resume does nothing) */
#define NM_TASK_SUSPENDED ((NM_U32)-1)

/* `name` is not used by the vendor's code; `priority` neither */
NM_U32 NM_Task_Create(NM_TASK *task, const char *name, NM_TASKPROC proc, void *arg,
                      NM_U32 flags, NM_U32 priority);
NM_U32 NM_Task_Delete(NM_TASK task);
NM_U32 NM_Task_GetPriority(NM_TASK task, NM_U32 *priority);
NM_U32 NM_Task_SetPriority(NM_TASK task, NM_U32 priority);
NM_U32 NM_Task_Suspend(NM_TASK task);
NM_U32 NM_Task_Resume(NM_TASK task);

NM_U32 NM_Semaphore_Create(NM_SEMAPHORE *sem, NM_U32 count, NM_U32 max);
NM_U32 NM_Semaphore_Close(NM_SEMAPHORE sem);
/* waits without limit; every caller passes the semaphore only */
NM_U32 NM_Semaphore_Get(NM_SEMAPHORE sem);
NM_U32 NM_Semaphore_Release(NM_SEMAPHORE sem, NM_U32 count, NM_U32 *previous);

void *NM_Malloc(NM_U32 size);
NM_U32 NM_Free(void *p);

/* Timers: `period` in milliseconds, rounded down to 10. `proc` runs in the timer
 * thread, again and again until the timer is stopped. */
NM_U32 ListenTime(void *arg);
NM_U32 NM_TimerMNG_Init(void);
NM_U32 NM_TimerMNG_Terminate(void);
NM_U32 NM_Create_Timer(NM_TIMER *timer, NM_TIMERPROC proc, void *arg, NM_U32 period, NM_U32 start);
NM_U32 NM_Delete_Timer(NM_TIMER timer);
NM_U32 NM_Control_Timer(NM_TIMER timer, NM_U32 start);
NM_U32 NM_Reset_Timer(NM_TIMER timer, NM_TIMERPROC proc, void *arg, NM_U32 period, NM_U32 start);
NM_U32 NM_Obtain_Time(NM_U32 *resolution);
void NM_Timer_SoftIRQHandler1(int sig);

NM_U32 NM_OS_Adapter_Init(void *arg);
NM_U32 NM_OS_Adapter_Terminate(void *arg);

#ifdef NOAH_HOST_PORT
/* host builds: the threads share one lock (noahgui.h) */
#include <unistd.h>
#include "noahgui.h"
#ifndef NOAH_REAL_SLEEP
#define usleep(us) noahGuiSleep(us)
#define sleep(s) noahGuiSleep((s) * 1000000UL)
#endif
/* waits up to ms for the threads to end; their number then */
int noahTasksWait(int ms);
#endif

#ifdef __cplusplus
}
#endif

#endif
