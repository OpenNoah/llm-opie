/*
 * Base-2/8/16 test driver for the reconstruction (scical_calc.c), run under qemu-mipsel.
 * Lines of the case file (see gen-base-cases.py):
 *   f CalcDouble2Str2|8|16 <hex64>    formatter: prints the text and _CalcErr
 *   s CalcStr2Double2|8|16 <text>     parser: prints the value bits and _CalcErr
 * Build (dynamic libm: the toolchain's static libm is soft-float and gives wrong results):
 *   mipsel-linux-gcc -O1 -w -o basetest basetest.c ../scical_calc.c mkstubs.o -lm -DQWS -std=gnu99
 * mkstubs.py writes the stubs for the libsciparser symbols that scical_calc.c references.
 * The vendor side is the vendor libscical.so loaded by dlopen (numh of libsciparser tests).
 */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "../scical_c.h"

int main(int argc, char **argv)
{
    char line[512];
    FILE *fp;
    if (argc < 2)
        return 2;
    fp = fopen(argv[1], "r");
    if (!fp)
        return 2;
    setvbuf(stdout, NULL, _IONBF, 0);
    while (fgets(line, sizeof line, fp)) {
        char kind, fn[64], text[300];
        char *nl = strchr(line, '\n');
        if (nl)
            *nl = 0;
        if (sscanf(line, "%c %63s", &kind, fn) != 2)
            continue;
        if (kind == 'f') {
            uint64_t u;
            double x;
            char out[256];
            char hex[64];
            sscanf(line, "%*s %*s %63s", hex);
            u = strtoull(hex, NULL, 16);
            memcpy(&x, &u, 8);
            memset(out, 0, sizeof out);
            _CalcErr = 0;
            if (!strcmp(fn, "CalcDouble2Str2"))
                CalcDouble2Str2(x, out);
            else if (!strcmp(fn, "CalcDouble2Str8"))
                CalcDouble2Str8(x, out);
            else
                CalcDouble2Str16(x, out);
            printf("%s(%s) -> \"%s\" err=%d\n", fn, hex, out, (int)_CalcErr);
        } else if (kind == 's') {
            const char *t = line + 2 + strlen(fn);
            double r;
            uint64_t bits;
            if (*t == ' ')
                t++;
            strncpy(text, t, sizeof text - 1);
            text[sizeof text - 1] = 0;
            _CalcErr = 0;
            if (!strcmp(fn, "CalcStr2Double2"))
                r = CalcStr2Double2(text);
            else if (!strcmp(fn, "CalcStr2Double8"))
                r = CalcStr2Double8(text);
            else
                r = CalcStr2Double16(text);
            memcpy(&bits, &r, 8);
            printf("%s(\"%s\") = %.17g [%016llx] err=%d\n", fn, text, r,
                   (unsigned long long)bits, (int)_CalcErr);
        }
    }
    fclose(fp);
    return 0;
}
