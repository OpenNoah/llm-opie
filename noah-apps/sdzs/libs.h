// libqview.so (questions) and libtutorship.so (menu, search): opened by the loader thread or,
// if that failed, when they are needed.

#ifndef LIBS_H
#define LIBS_H

#include <dlfcn.h>
#include <unistd.h>
#include "kpspublic.h"

/* The loader thread may still be at work (vendor: a loop without a pause) */
#define waitThread() \
    while (getThreadState() != SO_IDLE && getThreadState() != SO_END) \
        ;

typedef void (*SetTutorType)(int type);

static inline bool openQview()
{
    if (!qview_handle) {
        qview_handle = dlopen("libqview.so", RTLD_LAZY);
        if (qview_handle) {
            SetTutorType f = (SetTutorType)dlsym(qview_handle, "NK2_QV_SetQutorType");
            if (f)
                f(1);
        }
    }
    return qview_handle != 0;
}

static inline bool openTutorship()
{
    if (!tutorship_handle) {
        tutorship_handle = dlopen("libtutorship.so", RTLD_LAZY);
        if (tutorship_handle) {
            SetTutorType f = (SetTutorType)dlsym(tutorship_handle, "NK2_ST_SetQutorType");
            if (f)
                f(1);
        }
    }
    return tutorship_handle != 0;
}

#endif
