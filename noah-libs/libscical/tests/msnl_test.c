/*
 * msnl_test.c -- runtime differential test of MySelfNewLineClass's word-wrap
 * constructor, (char *, unsigned int), VENDOR libscical.so vs the reconstruction.
 *
 *   ./msnl_test <vendor-libscical.so> <our-libscical.so>
 *
 * Both libraries are dlopen'd (RTLD_LOCAL) and export the same mangled ctor
 * (_ZN18MySelfNewLineClassC1EPcj).  The class has no members beyond its QString
 * base (QString = one QStringData* pointer), so the test allocates a small
 * buffer, calls the ctor through a function pointer and reads the result
 * straight out of the QStringData block -- no QString methods needed, and the
 * wrap logic (the only nontrivial code in the class) is compared byte for byte.
 *
 * Run under qemu-mipsel with the device's Qt/Opie libraries on LD_LIBRARY_PATH
 * (see the Makefile "run-msnl" rule); both libraries then share ONE libqte
 * instance, so the only difference between the two runs is the libscical code
 * itself.  Two environment quirks, both documented in the Makefile rule: the
 * test links with g++ (the vendor libqte needs __cxa_guard_acquire from
 * libstdc++) and the device libfreetype is LD_PRELOADed (the vendor libqte
 * calls FT_* without a DT_NEEDED for it).
 *
 * qemu-mipsel stores the QChars byte-swapped (0x6100 for 'a' -- the vendor
 * libqte's ascii->unicode conversion mis-executes under qemu-user).  That is
 * COMMON-MODE: both libraries call the SAME libqte QString code, so the len
 * field and the raw buffer bytes compared below are apples-to-apples.  A
 * decoded spot-check (2026-12-15) confirmed the wrapped texts: "abcdef"/w=3 ->
 * "abc def", "supercalifragilistic"/w=5 -> "super calif ragil istic",
 * "word "/w=3 -> "wor d ".
 *
 * The (unsigned char *, unsigned) ctor only delegates to this one (it builds a
 * temporary and discards it, as the vendor does) and the (QString, unsigned)
 * ctor is a strcpy+delegate wrapper -- both are size-identical (212 B / 396 B);
 * the uchar* result is spot-checked below (must stay the empty null string).
 */
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef void (*ctor_t)(void *, const char *, unsigned);
typedef void (*uctor_t)(void *, const unsigned char *, unsigned);

/* QString = { QStringData *d; }.  QStringData : QShared { ref@0; QChar
 * *unicode@4; char *ascii@8; uint len@12; uint maxl@16; ... } (qstring.h). */
static void dump_result(void *obj, char *out, unsigned outsz)
{
    void *dptr;
    unsigned *w;
    unsigned i, len, n;
    int k;

    n = 0;
    out[0] = 0;
    dptr = *(void **)obj;
    if (dptr == 0) {
        snprintf(out, outsz, "d=null");
        return;
    }
    w = (unsigned *)dptr;
    len = w[3];
    k = snprintf(out + n, outsz - n, "len=%u:", len);
    n += k;
    if (w[1]) {                    /* unicode buffer: len QChar (2-byte) units */
        unsigned short *q = (unsigned short *)w[1];
        for (i = 0; i < len && n + 4 < outsz; i++)
            n += snprintf(out + n, outsz - n, "%04x", q[i]);
    } else if (w[2]) {             /* ascii buffer: len bytes */
        const unsigned char *a = (const unsigned char *)w[2];
        for (i = 0; i < len && n + 2 < outsz; i++)
            n += snprintf(out + n, outsz - n, "%02x", a[i]);
    } else {
        snprintf(out + n, outsz - n, "(nobuf)");
    }
}

int main(int argc, char **argv)
{
    static const char *names[] = {
        "empty-str", "a", "abc", "abcdef", "ab-cd", "ab-cd-ef", "abc-def",
        "a-b-c-d-e-f", "trailing-sp", "leading-sp", "double-sp", "tab",
        "newline", "crlf", "cr-end", "gbk", "x200", "fox", "dots-in-word",
        "case-bounds", "digit-dash", "upper-brace", "upper-case", "longword",
        "mixed-len", "nl-chain", "limit-space", "aa-bb", "a-b", "cr-chain",
        "dots-only", "mixed-case", "digits", "ten-a", "a-b2", "final-case"
    };
    static const char *strings[] = {
        "", "a", "abc", "abcdef", "ab cd", "ab cd ef", "abc def",
        "a b c d e f", "word ", " lead", "a  b", "a\tb",
        "line1\nline2", "crlf\r\nx", "end\r", "\xa1\xcc\xb7\xfb",
        "x200", "The quick brown fox jumps over the lazy dog", "a.b cd.ef",
        "Za9.q W8", "0123456789.-", "XY[\\]^`", "AB CD",
        "supercalifragilistic", "a bcdefghij klmnop", "x\ny\nz",
        "trailing space at limit test", "aaaaaaaa bbbbbbbb", "a b",
        "\r\r\r", " ....", "MiXeD CaSe TeXt WiTh SpAcEs", "0123456789",
        "aaaaaaaaaa", "a b", "final case string here"
    };
    static const unsigned widths[] = { 0, 1, 2, 3, 5, 7, 11, 64 };
    const unsigned NSTR = sizeof(strings) / sizeof(strings[0]);
    const unsigned NW = sizeof(widths) / sizeof(widths[0]);
    char big[201];
    void *hv, *ho;
    ctor_t cv, co;
    uctor_t uv, uo;
    unsigned ci, wi;
    int mismatches = 0, total = 0;
    char objv[16], objo[16];
    char pv[512], po[512];

    if (argc < 3) {
        fprintf(stderr, "usage: %s <vendor-libscical.so> <our-libscical.so>\n", argv[0]);
        return 2;
    }
    hv = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    if (!hv) { fprintf(stderr, "vendor dlopen: %s\n", dlerror()); return 2; }
    ho = dlopen(argv[2], RTLD_NOW | RTLD_LOCAL);
    if (!ho) { fprintf(stderr, "ours dlopen: %s\n", dlerror()); return 2; }
    cv = (ctor_t)dlsym(hv, "_ZN18MySelfNewLineClassC1EPcj");
    co = (ctor_t)dlsym(ho, "_ZN18MySelfNewLineClassC1EPcj");
    uv = (uctor_t)dlsym(hv, "_ZN18MySelfNewLineClassC1EPhj");
    uo = (uctor_t)dlsym(ho, "_ZN18MySelfNewLineClassC1EPhj");
    if (!cv || !co || !uv || !uo) {
        fprintf(stderr, "dlsym: %s\n", dlerror());
        return 2;
    }
    memset(big, 'x', sizeof(big) - 1);
    big[200] = 0;

    for (ci = 0; ci < NSTR; ci++) {
        const char *s = (ci == 16) ? big : strings[ci];   /* the 200-x run */
        for (wi = 0; wi < NW; wi++) {
            unsigned w = widths[wi];
            memset(objv, 0, sizeof(objv));
            memset(objo, 0, sizeof(objo));
            cv(objv, s, w);
            co(objo, s, w);
            total++;
            dump_result(objv, pv, sizeof(pv));
            dump_result(objo, po, sizeof(po));
            if (strcmp(pv, po) != 0) {
                mismatches++;
                printf("MISMATCH case=%s w=%u\n  V=%s\n  O=%s\n",
                       names[ci], w, pv, po);
            }
        }
    }
    /* the (unsigned char*, unsigned) ctor: both must leave the null string */
    memset(objv, 0, sizeof(objv));
    memset(objo, 0, sizeof(objo));
    uv(objv, (const unsigned char *)"abc def", 3);
    uo(objo, (const unsigned char *)"abc def", 3);
    total++;
    dump_result(objv, pv, sizeof(pv));
    dump_result(objo, po, sizeof(po));
    if (strcmp(pv, po) != 0) {
        mismatches++;
        printf("MISMATCH uchar-ctor V=%s O=%s\n", pv, po);
    }
    printf("%d cases, %d mismatches\n", total, mismatches);
    return mismatches != 0;
}