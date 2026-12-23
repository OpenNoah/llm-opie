/* noahgui.c - see noahgui.h (host builds only). */
#ifdef NOAH_HOST_PORT
#include <fcntl.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#include "noahgui.h"

typedef struct CALL {
    void (*func)(void *);
    void *arg;
    int state;                  /* 0 waiting, 1 being called, 2 done */
    struct CALL *next;
} CALL;

static struct {
    pthread_mutex_t mutex;      /* of this structure, held for moments only */
    pthread_cond_t freed;       /* depth is 0 */
    pthread_cond_t called;
    int on;
    pthread_t main;
    pthread_t owner;
    int depth;
    int waiting;                /* threads that wait for the lock */
    unsigned turn;              /* how often it was taken */
    int fd[2];
    int woken;                  /* a byte is in the pipe */
    CALL *calls;
} gui = { PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER, PTHREAD_COND_INITIALIZER,
          0, 0, 0, 0, 0, 0, { -1, -1 }, 0, 0 };

static void take(int depth)     /* with the mutex */
{
    gui.waiting++;
    while (gui.depth)
        pthread_cond_wait(&gui.freed, &gui.mutex);
    gui.waiting--;
    gui.turn++;
    gui.owner = pthread_self();
    gui.depth = depth;
    pthread_cond_broadcast(&gui.freed);         /* noahGuiYield() */
}

static int mine(void)
{
    return gui.depth && pthread_equal(gui.owner, pthread_self());
}

static void drop(void)
{
    gui.depth = 0;
    pthread_cond_broadcast(&gui.freed);
}

static void wake(void)
{
    if (!gui.woken && gui.fd[1] >= 0) {
        gui.woken = 1;
        if (write(gui.fd[1], "", 1) != 1)
            gui.woken = 0;
    }
}

void noahGuiInit(void)
{
    pthread_mutex_lock(&gui.mutex);
    if (gui.fd[0] < 0 && pipe(gui.fd) == 0) {
        fcntl(gui.fd[0], F_SETFD, FD_CLOEXEC);
        fcntl(gui.fd[1], F_SETFD, FD_CLOEXEC);
        fcntl(gui.fd[0], F_SETFL, O_NONBLOCK);
        fcntl(gui.fd[1], F_SETFL, O_NONBLOCK);
    }
    gui.main = pthread_self();
    gui.on = 1;
    if (!mine())
        take(1);
    pthread_mutex_unlock(&gui.mutex);
}

void noahGuiEnd(void)
{
    pthread_mutex_lock(&gui.mutex);
    gui.on = 0;
    if (mine())
        drop();
    pthread_cond_broadcast(&gui.called);
    pthread_mutex_unlock(&gui.mutex);
}

int noahGuiIsMain(void)
{
    return !gui.on || pthread_equal(gui.main, pthread_self());
}

void noahGuiLock(void)
{
    pthread_mutex_lock(&gui.mutex);
    if (mine())
        gui.depth++;
    else if (gui.on)
        take(1);
    pthread_mutex_unlock(&gui.mutex);
}

void noahGuiUnlock(void)
{
    pthread_mutex_lock(&gui.mutex);
    if (mine() && --gui.depth == 0)
        drop();
    pthread_mutex_unlock(&gui.mutex);
}

int noahGuiRelease(void)
{
    int depth = 0;
    pthread_mutex_lock(&gui.mutex);
    if (mine()) {
        depth = gui.depth;
        drop();
        /* what this thread has posted, and timers of its new widgets */
        if (gui.on && !pthread_equal(gui.main, pthread_self()))
            wake();
    }
    pthread_mutex_unlock(&gui.mutex);
    return depth;
}

void noahGuiRestore(int depth)
{
    if (!depth)
        return;
    pthread_mutex_lock(&gui.mutex);
    if (gui.on)
        take(depth);
    pthread_mutex_unlock(&gui.mutex);
}

void noahGuiYield(void)
{
    pthread_mutex_lock(&gui.mutex);
    if (mine() && gui.waiting) {
        const int depth = gui.depth;
        const unsigned turn = gui.turn;
        drop();
        while (gui.on && gui.waiting && gui.turn == turn)
            pthread_cond_wait(&gui.freed, &gui.mutex);
        if (gui.on)
            take(depth);
    }
    pthread_mutex_unlock(&gui.mutex);
}

void noahGuiSleep(unsigned long us)
{
    struct timespec t;
    const int depth = noahGuiRelease();
    t.tv_sec = us / 1000000;
    t.tv_nsec = us % 1000000 * 1000;
    nanosleep(&t, 0);
    noahGuiRestore(depth);
}

void noahGuiCall(void (*func)(void *), void *arg)
{
    CALL call, **p;
    int depth = 0;
    if (noahGuiIsMain()) {
        func(arg);
        return;
    }
    call.func = func;
    call.arg = arg;
    call.state = 0;
    call.next = 0;
    pthread_mutex_lock(&gui.mutex);
    for (p = &gui.calls; *p; p = &(*p)->next)
        ;
    *p = &call;
    wake();
    if (mine()) {
        depth = gui.depth;
        drop();
    }
    /* one being called is waited for in any case: it uses arg */
    while (call.state == 1 || (call.state == 0 && gui.on))
        pthread_cond_wait(&gui.called, &gui.mutex);
    for (p = &gui.calls; *p; p = &(*p)->next)
        if (*p == &call) {
            *p = call.next;
            break;
        }
    if (depth && gui.on)
        take(depth);
    pthread_mutex_unlock(&gui.mutex);
}

int noahGuiFd(void)
{
    return gui.fd[0];
}

void noahGuiServe(void)
{
    char buf[16];
    CALL *call;
    pthread_mutex_lock(&gui.mutex);
    while (read(gui.fd[0], buf, sizeof(buf)) > 0)
        ;
    gui.woken = 0;
    while ((call = gui.calls) != 0 && gui.on) {
        gui.calls = call->next;
        call->state = 1;
        pthread_mutex_unlock(&gui.mutex);
        call->func(call->arg);          /* may come here again */
        pthread_mutex_lock(&gui.mutex);
        call->state = 2;
        pthread_cond_broadcast(&gui.called);
    }
    pthread_mutex_unlock(&gui.mutex);
}

void noahGuiWake(void)
{
    pthread_mutex_lock(&gui.mutex);
    wake();
    pthread_mutex_unlock(&gui.mutex);
}
#endif
