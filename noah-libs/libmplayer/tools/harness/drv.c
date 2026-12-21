#define _GNU_SOURCE
/* drv.c: drive libmplayer.so like engspirit/vainteract, with a scenario (see README.md).
 * drv LIB FILE OFFSET LENGTH XOR [STEP...]
 *   OFFSET < 0: PlayMp4MediaFileA(FILE, rect, LENGTH) (LENGTH = display mode, XOR = rect
 *   "l,t,r,b" or 0 for 0,0,320,240), else PlayMp4MediaFile(FILE, OFFSET, LENGTH, rect, XOR)
 * steps (all times virtual):
 *   s MS        sleep            pos / len   print PlayerGetPosition / PlayerGetTimeLen
 *   seek P      PlayerSetPlayPos(P)            (1/10 s)
 *   posA M P X  PlayerSetPlayPosA(M, P, X)
 *   pause       PauseMp4Media     cont   ContinueMp4MediaPlay
 *   pauseA      PauseMp4MediaA    contA  ContinueMp4MediaPlayA
 *   qf / qb     Mp4_QuickForword / Mp4_QuickBackword
 *   mode M      ChangePlayMode(0, M)
 *   rect L T R B  ChangeValidRect     norect  ChangeValidRect(NULL)
 *   stop        StopMp4Media      wait   wait until idle
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dlfcn.h>

typedef struct { int x, y, w, h; } rect_t;
static void *h;
static void *f(const char *n)
{
    void *p = dlsym(h, n);
    if (!p) { printf("no symbol %s\n", n); exit(1); }
    return p;
}

int main(int argc, char **argv)
{
    void (*report)(void) = (void (*)(void))dlsym(RTLD_DEFAULT, "mph_report");
    rect_t r = { 0, 0, 320, 240 };
    int ret, n, i;
    h = dlopen(argv[1], RTLD_NOW | RTLD_GLOBAL);
    if (!h) { printf("dlopen: %s\n", dlerror()); return 1; }
    ((int (*)(int))f("InitMp4Media"))(0);
    if (atoi(argv[3]) < 0) {
        if (strchr(argv[5], ','))
            sscanf(argv[5], "%d,%d,%d,%d", &r.x, &r.y, &r.w, &r.h);
        ret = ((int (*)(char *, rect_t *, int))f("PlayMp4MediaFileA"))(argv[2], &r, atoi(argv[4]));
    }
    else
        ret = ((int (*)(char *, int, int, rect_t *, unsigned char))f("PlayMp4MediaFile"))
            (argv[2], atoi(argv[3]), atoi(argv[4]), &r, (unsigned char)atoi(argv[5]));
    printf("play -> %d\n", ret);
    for (i = 6; i < argc; i++) {
        char *c = argv[i];
        if (!strcmp(c, "s")) usleep(atoi(argv[++i]) * 1000);
        else if (!strcmp(c, "pos")) printf("pos -> %d\n", ((int (*)(void))f("PlayerGetPosition"))());
        else if (!strcmp(c, "len")) printf("len -> %d\n", ((int (*)(void))f("PlayerGetTimeLen"))());
        else if (!strcmp(c, "seek")) { int p = atoi(argv[++i]); printf("seek %d -> %d\n", p, ((int (*)(int))f("PlayerSetPlayPos"))(p)); }
        else if (!strcmp(c, "posA")) { int m = atoi(argv[i + 1]), p = atoi(argv[i + 2]), x = atoi(argv[i + 3]); i += 3;
            printf("posA %d %d %d -> %d\n", m, p, x, ((int (*)(int, int, int))f("PlayerSetPlayPosA"))(m, p, x)); }
        else if (!strcmp(c, "pause")) printf("pause -> %d\n", ((int (*)(void))f("PauseMp4Media"))());
        else if (!strcmp(c, "cont")) printf("cont -> %d\n", ((int (*)(void))f("ContinueMp4MediaPlay"))());
        else if (!strcmp(c, "pauseA")) { ((void (*)(void))f("PauseMp4MediaA"))(); puts("pauseA"); }
        else if (!strcmp(c, "contA")) { ((void (*)(void))f("ContinueMp4MediaPlayA"))(); puts("contA"); }
        else if (!strcmp(c, "qf")) { ((void (*)(void))f("Mp4_QuickForword"))(); puts("qf"); }
        else if (!strcmp(c, "qb")) { ((void (*)(void))f("Mp4_QuickBackword"))(); puts("qb"); }
        else if (!strcmp(c, "mode")) { int m = atoi(argv[++i]); printf("mode %d -> %d\n", m, ((int (*)(int, int))f("ChangePlayMode"))(0, m)); }
        else if (!strcmp(c, "rect")) { int q[4]; q[0] = atoi(argv[i + 1]); q[1] = atoi(argv[i + 2]); q[2] = atoi(argv[i + 3]); q[3] = atoi(argv[i + 4]); i += 4;
            ((void (*)(int *))f("ChangeValidRect"))(q); puts("rect"); }
        else if (!strcmp(c, "norect")) { ((void (*)(int *))f("ChangeValidRect"))(NULL); puts("norect"); }
        else if (!strcmp(c, "stop")) printf("stop -> %d\n", ((int (*)(void))f("StopMp4Media"))());
        else if (!strcmp(c, "wait")) ;
        else { printf("bad step %s\n", c); return 1; }
        fflush(stdout);
    }
    n = 0;
    while (!((int (*)(void))f("IsMp4OnIdle"))() && n++ < 6000)
        usleep(100000);
    printf("idle after %d polls\n", n);
    if (report) report();
    fflush(stdout);
    _exit(0);
}
