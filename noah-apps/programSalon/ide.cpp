// The C compiler with its editor (libide.so), loaded when it is needed
#include <stdio.h>
#include <string.h>
#include <dlfcn.h>

#include "programsalon.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif

typedef int (*IDE_FUNC)(int argc, char **argv);

static void *s_handle = 0;
static IDE_FUNC s_ide = 0;

class IDELib
{
public:
    ~IDELib()
    {
        if (s_handle) {
            dlclose(s_handle);
            s_handle = 0;
        }
        s_ide = 0;
    }
};

static IDELib s_lib;

// path 0: without a file; mode 0: path is a project (.bdp), else a source file
void execIDE(const char *path, int mode)
{
#ifdef NOAH_HOST_PORT           // libide has no source yet
    noahNotSupported();
    return;
#endif
    if (!s_handle) {
        s_handle = dlopen("libide.so", RTLD_LAZY);
        if (s_handle) {
            s_ide = (IDE_FUNC)dlsym(s_handle, "ide");
            if (!s_ide) {
                printf("[%s:%d]Error: dlsym ide failed\n", "ide/ide.cpp", 66);
                return;
            }
        } else {
            printf("[%s:%d]Error: dlopen libide.so failed\n", "ide/ide.cpp", 72);
            return;
        }
    }

#ifdef __mips__
#define ARG_SIZE 256        // a longer path writes behind the end
#else
    // The library was found the time before, but not the function
    if (!s_ide)
        return;
    const size_t ARG_SIZE = path && strlen(path) >= 256 ? strlen(path) + 1 : 256;
#endif
    char *argv[3];
    for (int i = 0; i < 3; i++) {
        argv[i] = new char[ARG_SIZE];
        memset(argv[i], 0, ARG_SIZE);
    }
    if (path) {
        if (mode == 0) {
            strcpy(argv[0], "ide");
            strcpy(argv[1], "-p");
            strcpy(argv[2], path);
            s_ide(3, argv);
        } else {
            strcpy(argv[0], "ide");
            strcpy(argv[1], path);
            s_ide(2, argv);
        }
    } else {
        strcpy(argv[0], "ide");
        s_ide(1, argv);
    }
    for (int i = 0; i < 3; i++) {
        if (argv[i])
            delete[] argv[i];
    }
}
