/* noahgui.h - neplayer's threads on a host, for host-native builds
 * (noah-qws; compiled with -DNOAH_HOST_PORT).
 *
 * The player runs a movie in a thread of its own, which draws, makes widgets
 * and sends events to the window while the program's main thread does the
 * same: Qt 2 allows none of that, it only went well on the device's one slow
 * core.  Here one lock covers it all.  The main thread has it whenever it
 * is not waiting for events, the others (movie, timers) whenever they are
 * not waiting for something: usleep() and sleep() in these libraries and
 * NM_Semaphore_Get() let it go meanwhile.  Events that the movie's thread
 * sends to the window are handled in the main thread, while it waits: a
 * dialog opened there must run its loop there. */
#ifndef NOAHGUI_H
#define NOAHGUI_H

#ifdef __cplusplus
extern "C" {
#endif

/* By the main thread, which has the lock from then on until noahGuiEnd(). */
void noahGuiInit(void);
void noahGuiEnd(void);
int noahGuiIsMain(void);                /* also without noahGuiInit() */

void noahGuiLock(void);                 /* may be nested */
void noahGuiUnlock(void);
/* Lets go of the lock altogether; returns what noahGuiRestore() takes. */
int noahGuiRelease(void);
void noahGuiRestore(int depth);
/* For loops without a wait: others waiting for the lock get a turn. */
void noahGuiYield(void);
void noahGuiSleep(unsigned long us);

/* Has the main thread call func(arg) and waits for it. Without a main
 * thread that listens (at the end of the program) nothing is called. */
void noahGuiCall(void (*func)(void *), void *arg);
/* Main thread: this descriptor is readable when noahGuiServe() has something
 * to do, or when it has to look at Qt's queues again. */
int noahGuiFd(void);
void noahGuiServe(void);
void noahGuiWake(void);

#ifdef __cplusplus
}
#endif

#endif
