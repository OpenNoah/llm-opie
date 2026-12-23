// Runs searches with libbtsoft.so on a book pack and prints everything it returns, to compare
// the vendor's library, ours and the x86-64 build:
//
//   qemu-mipsel -L <rootfs> tests/btsearch.mips <libbtsoft.so> <pack.ssl> < tests/queries.txt
//   tests/btsearch.host host/libbtsoft.so <pack.ssl> < tests/queries.txt
//
// Each input line is "MODE TYPE TEXT" (UTF-8). A third argument: one engine for all lines
// (the vendor's code crashes then, the callers make a new one for each search).
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Engine {
    virtual unsigned long Search(char *file, wchar_t *text, unsigned long mode, int type, int *status) = 0;
    virtual int NextResult(int *offset, int *size) = 0;
    virtual ~Engine() {}
};
static int utf8(const char *s, wchar_t *w)
{
    int n = 0;
    while (*s) {
        unsigned char c = *s++;
        int v = c, k = 0;
        if (c >= 0xf0) v = c & 7, k = 3;
        else if (c >= 0xe0) v = c & 15, k = 2;
        else if (c >= 0xc0) v = c & 31, k = 1;
        while (k-- > 0) v = v << 6 | (*s++ & 63);
        w[n++] = v;
    }
    w[n] = 0;
    return n;
}
int main(int argc, char **argv)
{
    void *l = dlopen(argv[1], RTLD_NOW);
    if (!l) { puts(dlerror()); return 1; }
    void (*ctor)(void *) = (void (*)(void *))dlsym(l, "_ZN8read_zipC1Ev");
    void (*destroy)(void *) = (void (*)(void *))dlsym(l, "destroy");
    bool one = argc > 3;
    static char line[20000];
    static wchar_t text[20000];
    Engine *e = 0;
    while (fgets(line, sizeof(line), stdin)) {
        line[strcspn(line, "\n")] = 0;
        int mode, type, pos = 0;
        char t;
        if (sscanf(line, "%d %c%n", &mode, &t, &pos) < 2) continue;
        type = t;
        utf8(line[pos] ? line + pos + 1 : "", text);
        if (!e) { 
#ifdef __mips__
            // not create(): that has the device check
            e = (Engine *)calloc(1, 8192); ctor(e);
#else
            e = ((Engine *(*)())dlsym(l, "create"))();
#endif
        }
        int status = -1;
        long n = -1;
        try { n = e->Search(argv[2], text, mode, type, &status); }
        catch (...) { puts("exception"); }
        printf("%d %c [%.60s] n=%ld status=%d\n", mode, t, line + pos, n, status);
        int off, size, k = 0;
        try {
        while (e->NextResult(&off, &size)) { printf(" %d+%d", off, size); if (++k % 8 == 0) puts(""); }
        } catch (...) { puts("exception"); }
        printf("\n k=%d\n", k);
        fflush(stdout);
        if (!one) { destroy(e); e = 0; }
    }
    if (e) destroy(e);
    return 0;
}
