/*
 * fmtdiff: differential test of CalcDouble2Str. The vendor routine runs from the vendor
 * image (loader of vimg.c, its own GOT and globals); the reconstruction (../sciparser.c) is
 * linked in. Both get the same settings (CalcSetDispMode, CalcSetSignif, CalcSetSep) and
 * the same values.
 *
 *   fmtdiff <vendor libsciparser.so> [nrandom]   compare (MIPS build, under qemu-mipsel)
 *   fmtdiff -dump [nrandom]                      print every reconstruction output
 *
 * The host build (-DHOST) prints the same dump, so the qemu run of the reconstruction can
 * be checked against a native run of the same C code (see fmt-diff.sh).
 * Values: fixed edge cases plus a deterministic pseudo-random set (decimal-looking
 * numbers, rounding boundaries, random bit patterns of every magnitude).
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef HOST
/* The reconstruction linked in makes the executable import isinf, log10, ... through MIPS
 * stubs; dlsym(RTLD_DEFAULT) would return those stubs, which need the executable's gp.
 * RTLD_NEXT skips the executable and gives the libc/libm definitions. */
#undef RTLD_DEFAULT
#define RTLD_DEFAULT RTLD_NEXT
#define main vimg_main
#include "vimg.c"
#undef main
#endif
void CalcDouble2Str(double, char *);
void CalcSetDispMode(unsigned char);
void CalcSetSignif(unsigned char);
void CalcSetSep(unsigned char);

typedef void (*f_t)(double, char *);
typedef void (*u_t)(unsigned char);

static uint32_t rs = 12345;
static uint32_t rnd(void)
{
    rs = rs * 1103515245u + 12345u;
    return rs >> 8;
}

/* 10^n by repeated multiplication or division: IEEE-exact steps, so the MIPS and host
 * builds generate the same values (pow() differs by ulps between the C libraries) */
static double p10(int n)
{
    double r = 1.0;
    for (; n > 0; n--)
        r *= 10.0;
    for (; n < 0; n++)
        r /= 10.0;
    return r;
}

static double *vals;
static int nvals;

static void add(double v)
{
    vals[nvals++] = v;
}

static void gen(int nrandom)
{
    static const double fixed[] = {
        2.5, -2.5, 0.0, -0.0, 1.0, 123456.789, 1e-5, 1e20, 0.1, 1.0 / 3, 1e100, -1e-100,
        7.0, 1000.0, 0.5, 255.0, 1e15, 3.141592653589793, 9.9999999999, 9.99999999999999,
        0.099999999999, 999.9999999, 1e14, 99999999999999.0, 999999999999999.0, 1e-7,
        1e-6, 0.000123456, 0.0012345, 0.012345, 0.12345, 1234567890123.0, 12345678901234.0,
        1e-300, 1e300, 1.7976931348623157e308, 4.9e-324, 2.2250738585072014e-308, 1e-310,
        5e-10, 0.05, 0.005, 9.5, 99.5, 0.95, 0.0095, 1e-99, 1e-100, 1e99, 1e-101, 123.0,
        12.0, 1234.0, 12345.0, 0.001, 0.01, 1e3, 1e6, 1e9, 1e12, 1e13, 2.0 / 3, 22.0 / 7,
        -1.0, -0.1, -123456.789, 1e-15, 1e-14, 1e-13, 5e-15, 4.99999999999999e-15,
    };
    int i, j;
    vals = malloc(sizeof(double) * (nrandom + 400));
    for (i = 0; i < (int)(sizeof fixed / sizeof fixed[0]); i++)
        add(fixed[i]);
    {
        uint64_t b;
        double d;
        b = 0x7ff8000000000000ull; memcpy(&d, &b, 8); add(d);
        b = 0x7ff0000000000000ull; memcpy(&d, &b, 8); add(d);
        b = 0xfff0000000000000ull; memcpy(&d, &b, 8); add(d);
    }
    for (j = -20; j <= 20; j++) {
        add(p10(j));
        add(-p10(j) * 1.5);
    }
    for (i = 0; i < nrandom; i++) {
        /* one rnd() per statement: the order of calls inside one expression is
         * unspecified and differs between the compilers */
        uint32_t k = rnd() % 5, r1 = rnd(), r2 = rnd(), r3 = rnd();
        double v;
        if (k == 0) {
            /* random bit pattern, finite */
            uint64_t b = ((uint64_t)r1 << 40) ^ ((uint64_t)r2 << 20) ^ r3;
            b &= 0x7fffffffffffffffull;
            if ((b >> 52) == 0x7ff)
                b ^= 0x4000000000000000ull;
            memcpy(&v, &b, 8);
        } else if (k == 1) {
            /* decimal-looking: integer / 10^n */
            v = (double)(r1 % 100000000) / p10((int)(r2 % 16));
        } else if (k == 2) {
            /* uniform mantissa, exponent in [-20, 20] */
            /* volatile: gcc 4.1.2 rewrites (1 + a) * p as a * p + p, which rounds
             * differently from the host build */
            volatile double m = 1.0 + (r1 % 9000000) / 1e6;
            v = m * p10((int)(r2 % 41) - 20);
        } else if (k == 3) {
            /* rounding boundary: d.ddd5 / d.ddd4999 at some position */
            int p = 1 + r3 % 14;
            volatile double m = (double)(r1 % 1000 + 1) + 5.0 * p10(-p);
            m = m - ((r3 >> 4) & 1) * 1e-15;
            v = m * p10((int)(r2 % 21) - 10);
        } else {
            /* near 10^n (carry) */
            int p = 1 + r3 % 15;
            volatile double m = 10.0 - p10(-p) * (1 + r1 % 9);
            v = m * p10((int)(r2 % 31) - 15);
        }
        if (rnd() & 1)
            v = -v;
        add(v);
    }
}

int main(int argc, char **argv)
{
    int dump = argc > 1 && !strcmp(argv[1], "-dump");
    int nrandom, m, s, e, i, total = 0, bad = 0, shown = 0;
    f_t vf = 0, of;
    u_t vm = 0, vs = 0, ve = 0, om, os, oe;
    char vo[256], oo[256];
    nrandom = argc > 2 ? atoi(argv[2]) : 2000;
    of = CalcDouble2Str; om = CalcSetDispMode; os = CalcSetSignif; oe = CalcSetSep;
#ifdef HOST
    dump = 1;
#else
    if (argc < 2)
        return 2;
    if (!dump) {
        load(argv[1]);
        vf = (f_t)(vbase + defined_va("CalcDouble2Str"));
        vm = (u_t)(vbase + defined_va("CalcSetDispMode"));
        vs = (u_t)(vbase + defined_va("CalcSetSignif"));
        ve = (u_t)(vbase + defined_va("CalcSetSep"));
    }
#endif
    gen(nrandom);
    for (m = 0; m < 4; m++)
        for (s = 0; s <= 15; s++)
            for (e = 0; e < 2; e++) {
                om(m); os(s); oe(e);
                if (vf) { vm(m); vs(s); ve(e); }
                for (i = 0; i < nvals; i++) {
                    uint64_t b;
                    memcpy(&b, &vals[i], 8);
                    memset(oo, 'Z', sizeof oo); oo[255] = 0;
                    of(vals[i], oo);
                    if (dump) {
                        printf("%d %d %d %016llx %s\n", m, s, e, (unsigned long long)b, oo);
                        continue;
                    }
                    memset(vo, 'Z', sizeof vo); vo[255] = 0;
                    vf(vals[i], vo);
                    total++;
                    if (strcmp(vo, oo)) {
                        bad++;
                        if (shown++ < 40)
                            printf("DIFF mode %d signif %d sep %d x %016llx (%.17g): vendor \"%s\" ours \"%s\"\n",
                                   m, s, e, (unsigned long long)b, vals[i], vo, oo);
                    }
                }
            }
    if (!dump)
        printf("%d cases, %d mismatches\n", total, bad);
    return bad != 0;
}
