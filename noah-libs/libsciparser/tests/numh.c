/*
 * Differential harness for libsciparser numeric entry points. Loads one library with
 * dlopen() and prints, per call, the result bits and _CalcErr, so the vendor and the
 * reconstruction can be diffed (run under qemu-mipsel; see Makefile).
 *
 *   numh <lib.so> <case-file>
 *
 * Case-file lines (blank and '#' lines ignored):
 *   d1 <fn> <hex64>            double f(double)
 *   d2 <fn> <hex64> <hex64>    double f(double,double)
 *   d3 <fn> <hex64> <int> <int> double f(double,int,int)     (CalcFact)
 *   s  <fn> <text>             double f(const char*)          (CalcStr2Double, CalcParser)
 *   f  <fn> <hex64> <int>      void f(double, char *out) then prints the string (CalcDouble2Str)
 *   m  <fn> <int>              set a mode: CalcSetDispMode / CalcSetTrigMode / CalcSetSignif
 * Doubles are given as IEEE bit patterns so that NaN, infinity and -0 are exact.
 */
#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>

typedef double (*d1_t)(double);
typedef double (*d2_t)(double, double);
typedef double (*d3_t)(double, int, int);
typedef double (*s_t)(const char *);
typedef void (*f_t)(double, char *);
typedef void (*m_t)(unsigned char);

static double bits2d(const char *h)
{
    uint64_t u = strtoull(h, NULL, 16);
    double d;
    memcpy(&d, &u, 8);
    return d;
}

static void *sym(void *lib, const char *name)
{
    void *p = dlsym(lib, name);
    if (!p)
        fprintf(stderr, "missing %s\n", name);
    return p;
}

int main(int argc, char **argv)
{
    char line[512];
    void *lib;
    signed char *errc;
    FILE *fp;
    if (argc < 3)
        return 2;
    setvbuf(stdout, NULL, _IONBF, 0);
    lib = dlopen(argv[1], RTLD_LAZY | RTLD_GLOBAL);
    if (!lib) {
        printf("dlopen: %s\n", dlerror());
        return 1;
    }
    errc = sym(lib, "_CalcErr");
    fp = fopen(argv[2], "r");
    if (!fp)
        return 2;
    while (fgets(line, sizeof line, fp)) {
        pid_t pid;
        int st;
        /* one process per case, so a crash is reported and the run goes on; NOFORK=1 runs all
         * cases in one process (needed for state set by 'm' lines, e.g. the display mode) */
        pid = getenv("NOFORK") ? 0 : fork();
        if (pid < 0)
            return 3;
        if (pid > 0) {
            waitpid(pid, &st, 0);
            if (WIFSIGNALED(st))
                printf("CRASH signal %d for: %s", WTERMSIG(st), line);
            continue;
        }
        do {
        char kind[4], fn[64], a[256], b[256];
        alarm(10);   /* a case that loops (vendor intopost on an unmatched ')') is reported */
        int i1 = 0, i2 = 0, n;
        double r = 0.0;
        char out[128];
        char *nl = strchr(line, '\n');
        if (nl)
            *nl = 0;
        if (line[0] == 0 || line[0] == '#')
            continue;
        n = sscanf(line, "%3s %63s", kind, fn);
        if (n < 2)
            continue;
        if (kind[0] == 'd' && kind[1] == '1') {
            d1_t f = sym(lib, fn);
            sscanf(line, "%*s %*s %255s", a);
            if (!f) continue;
            *errc = 0;
            r = f(bits2d(a));
            printf("%s(%s) = %.17g [%016llx] err=%d\n", fn, a, r,
                   (unsigned long long)*(uint64_t *)&r, *errc);
        } else if (kind[0] == 'd' && kind[1] == '2') {
            d2_t f = sym(lib, fn);
            sscanf(line, "%*s %*s %255s %255s", a, b);
            if (!f) continue;
            *errc = 0;
            r = f(bits2d(a), bits2d(b));
            printf("%s(%s,%s) = %.17g [%016llx] err=%d\n", fn, a, b, r,
                   (unsigned long long)*(uint64_t *)&r, *errc);
        } else if (kind[0] == 'd' && kind[1] == '3') {
            d3_t f = sym(lib, fn);
            sscanf(line, "%*s %*s %255s %d %d", a, &i1, &i2);
            if (!f) continue;
            *errc = 0;
            r = f(bits2d(a), i1, i2);
            printf("%s(%s,%d,%d) = %.17g err=%d\n", fn, a, i1, i2, r, *errc);
        } else if (kind[0] == 's') {
            s_t f = sym(lib, fn);
            const char *text = line + strlen(kind) + 1 + strlen(fn);
            if (*text == ' ')
                text++;
            if (!f) continue;
            *errc = 0;
            r = f(text);
            printf("%s(\"%s\") = %.17g [%016llx] err=%d\n", fn, text, r,
                   (unsigned long long)*(uint64_t *)&r, *errc);
        } else if (kind[0] == 'f') {
            /* o32 hard-float: double in f12 takes the first two integer slots, so the
             * output pointer is $a2 (the same as the vendor's callers). */
            f_t f = sym(lib, fn);
            sscanf(line, "%*s %*s %255s", a);
            if (!f) continue;
            memset(out, 'Z', sizeof out);
            out[sizeof out - 1] = 0;
            *errc = 0;
            f(bits2d(a), out);
            printf("%s(%s) -> \"%s\" err=%d\n", fn, a, out, *errc);
        } else if (kind[0] == 'm') {
            m_t f = sym(lib, fn);
            sscanf(line, "%*s %*s %d", &i1);
            if (f)
                f((unsigned char)i1);
        }
        } while (0);
        if (pid == 0 && !getenv("NOFORK"))
            _exit(0);
    }
    fclose(fp);
    return 0;
}
