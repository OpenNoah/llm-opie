/*
 * timer.c: the software timers of libOSAL (see osal.h).
 *
 * One circular list, sorted by due time; each entry holds the time left after the
 * one before it. SIGALRM comes every 10 ms (setitimer), counts the first entry down
 * and wakes the timer thread, which calls the functions that are due.
 */
#ifdef NOAH_HOST_PORT
/* host builds: no signals, the timer thread makes the ticks itself */
#define NOAH_REAL_SLEEP
#include <time.h>
#endif
#include <signal.h>
#include <stdlib.h>
#include <sys/time.h>

#include "osal.h"

#define TICK_MS 10

typedef struct TIMER {
    NM_U32 period;
    NM_U32 left;            /* after the entry before */
    NM_U32 running;
    NM_TIMERPROC proc;
    void *arg;
    struct TIMER *prev;
    struct TIMER *next;
} TIMER;

static struct {
    NM_U32 count;           /* ms until the first timer is due, counted by the signal */
    NM_U32 armed;           /* value `count` was started with */
    NM_U32 due;
    TIMER *head;
    NM_SEMAPHORE countSem;
    NM_SEMAPHORE listSem;
    NM_SEMAPHORE dueSem;
    NM_SEMAPHORE wakeSem;
    NM_TASK task;
} timers;

static void timer_unlink_locked(TIMER *timer);
static void timer_link_locked(TIMER *timer, NM_U32 period);
static void timer_unlink(TIMER *timer);
static void timer_link(TIMER *timer, NM_U32 left);
static void timer_expire(void);
static void timer_arm(NM_U32 ms);
static void tick_start(void);
static void tick_stop(void);
static void tick_connect(void);
static void tick_disconnect(void);

#ifdef NOAH_HOST_PORT
static volatile int quit;
static void tick(int sig);

NM_U32 ListenTime(void *arg)
{
    struct timespec next, now;
    clock_gettime(CLOCK_MONOTONIC, &next);
    while (!quit) {
        noahGuiSleep(TICK_MS * 1000);
        clock_gettime(CLOCK_MONOTONIC, &now);
        /* the ticks since then; not those of a long stop */
        while (!quit && (next.tv_sec < now.tv_sec ||
                         (next.tv_sec == now.tv_sec && next.tv_nsec <= now.tv_nsec))) {
            if (now.tv_sec - next.tv_sec > 2)
                next = now;
            next.tv_nsec += TICK_MS * 1000000;
            if (next.tv_nsec >= 1000000000) {
                next.tv_nsec -= 1000000000;
                next.tv_sec++;
            }
            if (timers.head == NULL)
                continue;
            tick(0);
            if (timers.head != NULL && (int)timers.count <= 0)
                timer_expire();
        }
    }
    return NM_OK;
}
#else
NM_U32 ListenTime(void *arg)
{
    for (;;) {
        if (NM_Semaphore_Get(timers.wakeSem) == NM_OK)
            timer_expire();
    }
}
#endif

NM_U32 NM_TimerMNG_Init(void)
{
#ifdef NOAH_HOST_PORT
    quit = 0;
#endif
    timers.head = NULL;
    timers.count = 0;
    timers.armed = 0;
    timers.due = 0;
    NM_Semaphore_Create(&timers.countSem, 1, 1);
    NM_Semaphore_Create(&timers.listSem, 1, 1);
    NM_Semaphore_Create(&timers.dueSem, 1, 1);
    NM_Semaphore_Create(&timers.wakeSem, 0, 1);
    NM_Task_Create(&timers.task, 0, ListenTime, 0, 0, 80);
    tick_connect();
    tick_start();
    return NM_OK;
}

NM_U32 NM_TimerMNG_Terminate(void)
{
    TIMER *t = timers.head;
    TIMER *next;
#ifdef NOAH_HOST_PORT
    quit = 1;
    noahTasksWait(3000);
#else
    NM_Task_Delete(timers.task);
#endif
    tick_stop();
    tick_disconnect();
    NM_Semaphore_Close(timers.listSem);
    NM_Semaphore_Close(timers.countSem);
    NM_Semaphore_Close(timers.dueSem);
    NM_Semaphore_Close(timers.wakeSem);
    while (t != NULL) {
        if (t->next == t) {
            free(t);
            t = NULL;
            next = NULL;
        } else {
            t->next->prev = t->prev;
            t->prev->next = t->next;
            next = t->next;
            free(t);
            t = next;
        }
    }
    return NM_OK;
}

NM_U32 NM_Create_Timer(NM_TIMER *timer, NM_TIMERPROC proc, void *arg, NM_U32 period, NM_U32 start)
{
    TIMER *t;
    NM_U32 ret;
    if (timer == NULL)
        return NM_ERR_TIMER_NULL;
    t = (TIMER *)malloc(sizeof(TIMER));
    if (t == NULL)
        return NM_ERR_TIMER_MEMORY;
    t->period = period / TICK_MS * TICK_MS;
    t->left = t->period;
    t->running = 0;
    t->proc = proc;
    t->arg = arg;
    t->next = NULL;
    t->prev = NULL;
    if (start) {
        ret = NM_Control_Timer(t, 1);
        if (ret != NM_OK)
            return NM_ERR_TIMER_START;      /* vendor: t is lost */
    }
    *timer = t;
    return NM_OK;
}

NM_U32 NM_Delete_Timer(NM_TIMER timer)
{
    NM_U32 ret = NM_Control_Timer(timer, 0);
    if (ret != NM_OK)
        return NM_ERR_TIMER_DELETE_STOP;
    ret = NM_Free(&((TIMER *)timer)->period);   /* the timer: its first field */
    if (ret != NM_OK)
        return NM_ERR_TIMER_DELETE_FREE;
    return NM_OK;
}

NM_U32 NM_Control_Timer(NM_TIMER timer, NM_U32 start)
{
    TIMER *t = (TIMER *)timer;
    if (t == NULL)
        return NM_ERR_TIMER_CONTROL_NULL;
    if (t->running == start)
        return NM_OK;
    if (start == 0)
        timer_unlink_locked(t);
    else
        timer_link_locked(t, t->period);
    t->running = start;
    return NM_OK;
}

static void timer_unlink_locked(TIMER *timer)
{
    if (NM_Semaphore_Get(timers.listSem) == NM_OK)
        timer_unlink(timer);
    NM_Semaphore_Release(timers.listSem, 1, NULL);
}

static void timer_link_locked(TIMER *timer, NM_U32 period)
{
    if (NM_Semaphore_Get(timers.listSem) == NM_OK)
        timer_link(timer, period);
    NM_Semaphore_Release(timers.listSem, 1, NULL);
}

/* The new period is not rounded to 10 ms here; a period that is no multiple of 10
 * is never seen to be due (the tick compares with 0). */
NM_U32 NM_Reset_Timer(NM_TIMER timer, NM_TIMERPROC proc, void *arg, NM_U32 period, NM_U32 start)
{
    TIMER *t = (TIMER *)timer;
    NM_U32 ret = NM_Control_Timer(timer, 0);
    if (ret != NM_OK)
        return NM_ERR_TIMER_RESET_STOP;
    t->proc = proc;
    t->arg = arg;
    t->period = period;
    t->left = period;
    if (start) {
        ret = NM_Control_Timer(timer, 1);
        if (ret != NM_OK)
            return NM_ERR_TIMER_RESET_START;
    }
    return NM_OK;
}

/* resolution in microseconds */
NM_U32 NM_Obtain_Time(NM_U32 *resolution)
{
    *resolution = TICK_MS * 1000;
    return NM_OK;
}

/* SIGALRM. Goes on below 0 when no timer runs. */
static void tick(int sig)
{
    timers.count -= TICK_MS;
    if (timers.count == 0)
        timers.due = 1;
    if (timers.due == 1) {
        NM_Semaphore_Release(timers.wakeSem, 1, NULL);
        timers.due = 0;
    }
}

/* takes the place of tick() when the timers are shut down */
void NM_Timer_SoftIRQHandler1(int sig)
{
}

static void timer_arm(NM_U32 ms)
{
    if (NM_Semaphore_Get(timers.countSem) == NM_OK) {
        timers.count = ms;
        if (ms == 0) {
            NM_Semaphore_Get(timers.dueSem);
            timers.due = 1;
            NM_Semaphore_Release(timers.dueSem, 1, NULL);
        }
        NM_Semaphore_Release(timers.countSem, 1, NULL);
    }
}

static void tick_start(void)
{
#ifndef NOAH_HOST_PORT
    struct itimerval it;
    it.it_interval.tv_sec = 0;
    it.it_interval.tv_usec = TICK_MS * 1000;
    it.it_value.tv_sec = 0;
    it.it_value.tv_usec = TICK_MS * 1000;
    setitimer(ITIMER_REAL, &it, NULL);
#endif
}

static void tick_stop(void)
{
#ifndef NOAH_HOST_PORT
    struct itimerval it;
    it.it_interval.tv_sec = 0;
    it.it_interval.tv_usec = 0;
    it.it_value.tv_sec = 0;
    it.it_value.tv_usec = 0;
    setitimer(ITIMER_REAL, &it, NULL);
#endif
}

static void tick_connect(void)
{
#ifndef NOAH_HOST_PORT
    signal(SIGALRM, tick);
#endif
}

static void tick_disconnect(void)
{
#ifndef NOAH_HOST_PORT
    signal(SIGALRM, NM_Timer_SoftIRQHandler1);
#endif
}

/* Puts a timer into the list, `left` ms from now. */
static void timer_link(TIMER *timer, NM_U32 left)
{
    TIMER *t;
    NM_U32 passed;
    int done;
    if (timers.head == NULL) {
        timer->next = timer;
        timer->prev = timer;
        timers.head = timer;
        timers.armed = left;
        timer->left = left;
        timer_arm(timers.armed);
        tick_connect();
        return;
    }
    t = timers.head;
    NM_Semaphore_Get(timers.countSem);
    passed = timers.armed - timers.count;
    NM_Semaphore_Release(timers.countSem, 1, NULL);
    timers.armed -= passed;
    if (t->left > passed)
        t->left -= passed;
    else
        t->left = 0;
    done = 0;
    do {
        if (left < t->left) {
            t->left -= left;
            if (timers.head == t)
                timers.head = timer;
            done = 1;
        } else {
            left -= t->left;
            t = t->next;
            if (timers.head == t)
                done = 1;
        }
    } while (!done);
    timer->next = t;
    timer->prev = t->prev;
    t->prev->next = timer;
    t->prev = timer;
    timer->left = left;
    left = timers.head->left;
    if (left < timers.armed) {
        timers.armed = left;
        timer_arm(timers.armed);
    }
}

static void timer_unlink(TIMER *timer)
{
    if (timer->next != timers.head)
        timer->next->left += timer->left;
    if (timer->next == timer) {
        timers.head = NULL;
        tick_disconnect();
    } else {
        timer->prev->next = timer->next;
        timer->next->prev = timer->prev;
        if (timers.head == timer)
            timers.head = timer->next;
    }
    timer->next = NULL;
    timer->prev = NULL;
}

/* Timer thread: calls every timer that is due and puts it back into the list. */
static void timer_expire(void)
{
    TIMER *t, *next;
    int done = 0;
    if (NM_Semaphore_Get(timers.listSem) == NM_OK) {
        t = timers.head;
        if (t != NULL) {
            if (t->left > timers.armed)
                t->left -= timers.armed;
            else
                t->left = 0;
        } else {
            done = 1;
        }
        while (!done) {
            if (t != NULL && t->left == 0) {
                next = t->next;
                if (timers.head == next)
                    done = 1;
                t->proc(t->arg);
                timer_unlink(t);
                if (timers.head != NULL) {
                    timers.armed = timers.head->left;
                    timer_arm(timers.armed);
                }
                timer_link(t, t->period);
                t = next;
            } else {
                timers.armed = timers.head->left;
                timer_arm(timers.armed);
                done = 1;
            }
        }
        NM_Semaphore_Release(timers.listSem, 1, NULL);
    }
}
