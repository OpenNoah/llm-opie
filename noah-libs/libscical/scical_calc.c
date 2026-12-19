/*
 * libscical.so: the pure C-level SciCal logic (no Qt): number conversion for the bases, the
 * display buffer, the parser state, the key translation tables, the token classifier, the
 * operator and button handlers (FormulaButton, CalButton, CalEqual, CalDOpr, CalSOpr).
 *
 * Reconstructed from the vendor disassembly (mipsel-linux-objdump); the jump-table targets are
 * decoded from the binary. This file is plain C so that the logic can be built and tested for
 * MIPS without the Qt stack (see the test notes). RE: marked where the reconstruction is
 * approximate.
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "scical_c.h"

/* ---- data (vendor .data/.bss; the formula table is the vendor's token table) ---- */
#include "scical_formula.inc"

struct CalOpCur sCalOp[5];          /* operator stack: 5 x 16 bytes (RE: depth) */
struct CalOpCur sCalCurOp;
char *tempBuffer;
char *pCalHelpData;

/* ---- number formatting for the bases 2, 8 and 16 (vendor CalcDouble2Str2/8/16) ----
 *
 * Each step: ip = integer part of x (modf); digit = trunc(fmod(ip, base)); x = ip * scale.
 * The loop stops when x < 1.0. Up to 15 digits are accepted (fewer than 15 when x < 1.0
 * stops the loop); the 32nd digit is an error (CalcErr = 0xfd, output empty).
 * Rounding: the vendor sets the FPU to round-toward-zero before cvt.w.d (C int cast).
 */
static void scical_double2str_base(double x, char *out, double base, double scale, int upper)
{
    char dig[32];
    int n = 0;
    double ax = fabs(x);

    /* FIXED (round 2): NaN gives "0" with no error (vendor; tested on 1272 values). */
    if (x != x) {
        out[0] = '0';
        out[1] = 0;
        return;
    }
    for (;;) {
        if (ax < 1.0) {
            if (n < 15) {
                if (n == 0) {
                    out[0] = '0';
                    out[1] = 0;
                    return;
                }
                int neg = (x < 0.0);
                if (neg)
                    out[0] = '-';
                for (int i = n - 1, p = neg; i >= 0; i--)
                    out[p++] = dig[i];
                out[neg + n] = 0;
                return;
            }
            break;                      /* too many digits: error below */
        }
        double ip;
        modf(ax, &ip);
        double r = fmod(ip, base);
        int d = (int)r;
        if (upper && d >= 10)
            dig[n++] = (char)(d + 0x37);    /* 'A'..'F' (vendor: +'7') */
        else
            dig[n++] = (char)(d + 0x30);
        ax = ip * scale;
        if (n == 0x20)
            break;
    }
    /* error: vendor sets CalcErr = 0xfd (-3) and an empty string */
    _CalcErr = (char)0xfd;
    out[0] = 0;
}

void CalcDouble2Str2(double x, char *out)
{
    scical_double2str_base(x, out, 2.0, 0.5, 0);
}

void CalcDouble2Str8(double x, char *out)
{
    scical_double2str_base(x, out, 8.0, 0.125, 0);
}

void CalcDouble2Str16(double x, char *out)
{
    scical_double2str_base(x, out, 16.0, 0.0625, 1);
}

/* ---- number parsing for the bases 2, 8 and 16 (vendor CalcStr2Double2/8/16) ----
 * An optional leading '-' gives sign -1.0; the digits accumulate as v = v*base + d. A bad
 * digit sets CalcErr = 0xf9 and returns 0.0.
 */
/* Each base is written out separately in the vendor (no shared helper): an
 * unsigned short index, unsigned bytes, and the first bad digit sets
 * CalcErr = 0xf9 (-7) and returns 0.0 at once. */
double CalcStr2Double2(char *str)
{
    unsigned char *s = (unsigned char *)str;
    double v = 0.0;
    double sign;
    unsigned short i;
    unsigned int d;

    if (s[0] == 0x2d) {
        sign = -1.0;
        i = 1;
    } else {
        sign = 1.0;
        i = 0;
    }
    for (; i < strlen(str); i++) {
        d = s[i] - 0x30;
        if (d < 2) {
            v = v * 2.0 + (int)d;
        } else {
            _CalcErr = -7;
            return 0.0;
        }
    }
    return v * sign;
}

double CalcStr2Double8(char *str)
{
    unsigned char *s = (unsigned char *)str;
    double v = 0.0;
    double sign;
    unsigned short i;
    unsigned int d;

    if (s[0] == 0x2d) {
        sign = -1.0;
        i = 1;
    } else {
        sign = 1.0;
        i = 0;
    }
    for (; i < strlen(str); i++) {
        d = s[i] - 0x30;
        if (d < 8) {
            v = v * 8.0 + (int)d;
        } else {
            _CalcErr = -7;
            return 0.0;
        }
    }
    return v * sign;
}

double CalcStr2Double16(char *str)
{
    unsigned char *s = (unsigned char *)str;
    double v = 0.0;
    double sign;
    unsigned short i;
    unsigned char c;

    if (s[0] == 0x2d) {
        sign = -1.0;
        i = 1;
    } else {
        sign = 1.0;
        i = 0;
    }
    for (; i < strlen(str); i++) {
        c = s[i];
        if (c < 0x30)
            goto bad;
        if (c < 0x3a)
            v = v * 16.0 + (int)(c - 0x30);
        else if ((unsigned int)(c - 0x41) > 5)
            goto bad;
        else
            v = v * 16.0 + (int)(c - 0x37);
    }
    return v * sign;
bad:
    _CalcErr = -7;
    return 0.0;
}

/* ---- display buffer (vendor InitDspBuf) ----
 * Clears the 1024-byte display buffer, then (when there is no pending error) formats x by
 * the number base iCalSort: 1 decimal, 0 hex, 2 octal, 3 binary.
 */
void InitDspBuf(double x)
{
    memset(pCalDspBuf, 0, 0x400);
    if ((signed char)_CalcErr >= 0) {
        switch (iCalSort) {
        case 1:  CalcDouble2Str(x, pCalDspBuf); break;
        case 0:  CalcDouble2Str16(x, pCalDspBuf); break;
        case 2:  CalcDouble2Str8(x, pCalDspBuf); break;
        case 3:  CalcDouble2Str2(x, pCalDspBuf); break;
        default: break;
        }
    }
}

/* Parses the display buffer back to a value by the number base (vendor GetInput). */
double GetInput(void)
{
    switch (iCalSort) {
    case 1:  return CalcStr2Double(pCalDspBuf);
    case 0:  return CalcStr2Double16(pCalDspBuf);
    case 2:  return CalcStr2Double8(pCalDspBuf);
    case 3:  return CalcStr2Double2(pCalDspBuf);
    default: return 0.0;
    }
}

/* ---- parser state ---- */

/* Operator and current-operator blocks are defined in scical_keys.cpp (the vendor storage:
 * sCalOp 0x50 bytes, sCalCurOp 16 bytes; layout RE, from CalParamInit). */

/* Resets the parser state (vendor CalParamInit). sCalCurOp starts at {-1.0, -1, -1} (the
 * vendor copies the rodata pair -1.0 as two words). */
void CalParamInit(void)
{
    _CalcErr = 0;
    iCalCurKey = -1;
    memset(sCalOp, 0, sizeof(sCalOp));   /* 0x50 bytes */
    iCalState = 1;
    iShift = -1;
    sCalCurOp.val = -1.0;
    sCalCurOp.tagA = -1;
    sCalCurOp.tagB = -1;
    iCalOpIndex = -1;
    iCalType = 0;
    iCalInv = -1;
    iCalHyp = -1;
    IsResult = 0;
    InitDspBuf(0.0);
}

/* Parser input init: type 1, state 3, clears the display buffer (vendor FormulaInit). */
void FormulaInit(void)
{
    iCalState = 3;
    iCalType = 1;
    iShift = -1;
    _CalcErr = 0;
    iCalCurKey = -1;
    iCalInv = -1;
    iCalHyp = -1;
    memset(pCalDspBuf, 0, 0x400);
    iCalOpIndex = 0;
}


/* key translation tables (scical_keytab.inc, generated from the vendor binary) */
static const int kKeyTransCondSort3 = 3;
#include "scical_keytab.inc"


/* ---- the key translation (vendor CalKeyTransC, CalKeyTransS) ---- */

/* CalKeyTransC: 0x10 toggles the shift state and returns 0x35; otherwise the key maps through
 * the table (a result of -1 when out of range or when the entry is disabled by iCalSort == 3).
 * The vendor clears iShift on every key. */
short CalKeyTransC(int key)
{
    if (key == 0x10) {
        iShift = (iShift == -1) ? 1 : -1;
        return 0x35;
    }
    if (iShift > 0)
        iShift = -1;
    unsigned int i = (unsigned int)(key - 0x20);
    if (i < 143) {
        if (kKeyTransCond[i] && iCalSort == kKeyTransCondSort3)
            return -1;
        return kKeyTransC[i];
    }
    return -1;
}

short CalKeyTransS(int key)
{
    unsigned int i = (unsigned int)(key - 0x30);
    if (i < 127)
        return kKeyTransS[i];
    return -1;
}

/* ---- the last token of the display (vendor LastType) ----
 * Returns the token code of the text at the end of pCalDspBuf: the longest token of the
 * table (6, 5, 4, 3, 2 characters) that the text ends with, then the single character.
 * Returns -1 when there is none. The literals are the vendor rodata strings (GBK bytes
 * kept as escapes). */
struct TokEntry {
    const char *s;
    int len;
    int code;
};

static int scical_tail_match(const char *tail, int len, const struct TokEntry *tab, int n)
{
    for (int i = 0; i < n; i++)
        if (memcmp(tail, tab[i].s, len) == 0)
            return tab[i].code;
    return -1000;                       /* no match */
}

static const struct TokEntry kTok6[] = {
    { "acosh(", 6, 0x3d }, { "asinh(", 6, 0x3a }, { "atanh(", 6, 0x40 }, { "round(", 6, 0x47 },
};
static const struct TokEntry kTok5[] = {
    { "acos(", 5, 0x3c }, { "asin(", 5, 0x39 }, { "atan(", 5, 0x3f }, { "cosh(", 5, 0x3b },
    { "sinh(", 5, 0x38 }, { "tanh(", 5, 0x3e }, { "sqrt(", 5, 0x17 },
};
static const struct TokEntry kTok4[] = {
    { "exp(", 4, 0x12 }, { "inv(", 4, 0x1d }, { "log(", 4, 0x1b }, { "sin(", 4, 0x13 },
    { "cos(", 4, 0x14 }, { "tan(", 4, 0x15 }, { "int(", 4, 0x2f }, { "deg(", 4, 0x45 },
    { "10^(", 4, 0x42 },
};
static const struct TokEntry kTok3[] = {
    { "ln(", 3, 0x1a }, { "mod", 3, 0x23 }, { "xor", 3, 0x27 }, { "and", 3, 0x24 },
    { "lsh", 3, 0x29 }, { "not", 3, 0x2a },
};

/* one-character table: the last character and its code (vendor chain order) */
static const struct { char c; int code; } kTok1[] = {
    { '(', 0x36 }, { ')', 0x37 }, { '0', 0x00 }, { '1', 0x01 }, { '2', 0x02 }, { '3', 0x03 },
    { '4', 0x04 }, { '5', 0x05 }, { '6', 0x06 }, { '7', 0x07 }, { '8', 0x08 }, { '9', 0x09 },
    { '%', 0x43 }, { '*', 0x25 }, { 'x', 0x25 }, { '+', 0x2d }, { '/', 0x22 }, { '!', 0x1c },
    { '.', 0x2c }, { 'A', 0x0b }, { 'B', 0x0c }, { 'C', 0x0d }, { 'D', 0x0e }, { 'E', 0x0f },
    { 'F', 0x10 }, { 'e', 0x44 },
};

static int scical_last_1char(const char *s, int n)
{
    char c = s[n - 1];
    for (unsigned i = 0; i < sizeof(kTok1) / sizeof(kTok1[0]); i++)
        if (kTok1[i].c == c)
            return kTok1[i].code;
    /* '-': the vendor returns 0x2b (or 0x28/0x2b by the previous character) */
    if (c == '-') {
        if (n == 1)
            return 0x2b;
        char p = s[n - 2];
        if (p == ')')
            return 0x28;
        if (p >= '0' && p <= '9')
            return 0x28;
        if (p == '!')
            return 0x28;
        return 0x2b;
    }
    return -1;
}

int LastType(void)
{
    const char *s = pCalDspBuf;
    int n = (int)strlen(s);
    int r;
    if (n == 0)
        return -1;

    /* longest-first token match on the tail */
    if (n >= 6) {
        r = scical_tail_match(s + n - 6, 6, kTok6, sizeof(kTok6) / sizeof(kTok6[0]));
        if (r != -1000) return r;
    }
    if (n >= 5) {
        r = scical_tail_match(s + n - 5, 5, kTok5, sizeof(kTok5) / sizeof(kTok5[0]));
        if (r != -1000) return r;
    }
    if (n >= 4) {
        r = scical_tail_match(s + n - 4, 4, kTok4, sizeof(kTok4) / sizeof(kTok4[0]));
        if (r != -1000) return r;
    }
    if (n >= 3) {
        r = scical_tail_match(s + n - 3, 3, kTok3, sizeof(kTok3) / sizeof(kTok3[0]));
        if (r != -1000) return r;
    }
    if (n >= 2) {
        const char *t = s + n - 2;
        if (memcmp(t, "\xa1\xcc", 2) == 0) return 0x16;   /* vendor 2-char: first entry */
        if (memcmp(t, "\xa6\xd0", 2) == 0) return 0x11;
        if (memcmp(t, "or", 2) == 0) return 0x26;
        if (memcmp(t, "^(", 2) == 0) return 0x16;
        if (memcmp(t, "^2", 2) == 0) return 0x19;
    }
    return scical_last_1char(s, n);
}

/* ---- formula helpers used by FormulaButton (defined with it, below) ---- */

/* ---- operators (shared by CalEqual and CalDOpr) ----
 * The vendor dispatches on op - 0x16 (a 24-entry table, the same in both functions):
 *   0x16 CalcExp1Y   0x18 CalcExpY   0x22 CalcDivide   0x23 CalcMod   0x24 AND (int)
 *   0x25 CalcMultiply  0x26 OR (int)  0x27 XOR (int)  0x28 CalcMinus  0x29 LSH (int)
 *   0x2d CalcPlus
 * The other entries (1, 3..11, 20..22) leave the operand unchanged.
 * The integer operators convert both operands by truncation (MIPS cvt.w.d with round-toward-
 * zero) and convert the result back to double. RE: the out-of-range conversion is clamped
 * (the FPU's 0x7fffffff / 0x80000000 result).
 */
static int scical_d2i(double x)
{
    if (x >= 2147483647.0)
        return 0x7fffffff;
    if (x <= -2147483648.0)
        return (int)0x80000000u;
    return (int)x;
}

static int scical_apply_op(int op, double a, double b, double *out)
{
    int ia, ib;
    switch (op - 0x16) {
    case 0:  *out = CalcExp1Y(a, b); return 1;
    case 2:  *out = CalcExpY(a, b); return 1;
    case 12: *out = CalcDivide(a, b); return 1;
    case 13: *out = CalcMod(a, b); return 1;
    case 14:
        ia = scical_d2i(a); ib = scical_d2i(b);
        *out = (double)(ia & ib);
        return 1;
    case 15: *out = CalcMultiply(a, b); return 1;
    case 16:
        ia = scical_d2i(a); ib = scical_d2i(b);
        *out = (double)(ia | ib);
        return 1;
    case 17:
        ia = scical_d2i(a); ib = scical_d2i(b);
        *out = (double)(ia ^ ib);
        return 1;
    case 18: *out = CalcMinus(a, b); return 1;
    case 19:
        ia = scical_d2i(a); ib = scical_d2i(b);
        *out = (double)(int)((unsigned int)ia << ((unsigned int)ib & 31));
        return 1;
    case 23: *out = CalcPlus(a, b); return 1;
    default: return 0;
    }
}

/* ---- CalEqual: the '=' key (vendor CalEqual) ----
 * In the state 1 (a result is shown) the operand is moved to the stack bottom, or the
 * remembered operand is restored for a repeated '='. Otherwise the pending operator is
 * pushed with the current operand and the display is read. Then the stack is reduced while
 * the top priority is not lower than the current priority. */
void CalEqual(void)
{
    int idx = iCalOpIndex;
    if (idx < 0)
        return;

    if (iCalState == 1) {
        if (idx == 0) {
            if (sCalCurOp.tagA == 0x2e) {
                double old = sCalCurOp.val;
                sCalCurOp.val = fCalEquOpd;
                sCalOp[0].val = old;
            } else {
                sCalOp[0].val = sCalCurOp.val;
                sCalOp[0].tagA = sCalCurOp.tagA;
                sCalOp[0].tagB = sCalCurOp.tagB;
            }
        } else {
            sCalCurOp.val = sCalOp[0].val;
        }
        idx = 0;
        sCalCurOp.tagA = 0x2e;
        sCalCurOp.tagB = 0;
        iCalOpIndex = 0;
    } else {
        sCalOp[idx].val = sCalCurOp.val;
        sCalOp[idx].tagA = sCalCurOp.tagA;
        sCalOp[idx].tagB = sCalCurOp.tagB;
        sCalCurOp.val = GetInput();
        sCalCurOp.tagA = 0x2e;
        sCalCurOp.tagB = 0;
    }

    if (sCalOp[idx].tagB >= 0) {
        do {
            if (idx == 0)
                fCalEquOpd = sCalCurOp.val;
            double r;
            if (scical_apply_op(sCalOp[idx].tagA, sCalOp[idx].val, sCalCurOp.val, &r))
                sCalCurOp.val = r;
            idx = iCalOpIndex - 1;
            iCalOpIndex = idx;
        } while (idx >= 0 && sCalCurOp.tagB <= sCalOp[idx].tagB);
    }

    InitDspBuf(sCalCurOp.val);
    IsResult = 1;
    iCalState = 1;
    iCalOpIndex = 0;
}

/* ---- CalDOpr: a binary operator key (vendor CalDOpr; prio, op) ---- */
void CalDOpr(int prio, int op)
{
    IsResult = 0;
    int idx = iCalOpIndex;
    if (idx < 0) {
        double x = GetInput();
        sCalCurOp.tagB = prio;
        iCalState = 1;
        sCalCurOp.val = x;
        sCalCurOp.tagA = op;
        iCalOpIndex = 0;
        return;
    }

    if (iCalState == 1) {
        sCalCurOp.tagA = op;
        sCalCurOp.tagB = prio;
        if (idx == 0)
            return;
        iCalOpIndex = idx - 1;
    } else {
        sCalOp[idx].val = sCalCurOp.val;
        sCalOp[idx].tagA = sCalCurOp.tagA;
        sCalOp[idx].tagB = sCalCurOp.tagB;
        sCalCurOp.val = GetInput();
        sCalCurOp.tagA = op;
        sCalCurOp.tagB = prio;
    }

    if (sCalCurOp.tagB <= sCalOp[iCalOpIndex].tagB) {
        if (iCalOpIndex >= 0) {
            do {
                double r;
                if (scical_apply_op(sCalOp[iCalOpIndex].tagA, sCalOp[iCalOpIndex].val, sCalCurOp.val, &r))
                    sCalCurOp.val = r;
                iCalOpIndex = iCalOpIndex - 1;
            } while (iCalOpIndex >= 0 && sCalCurOp.tagB <= sCalOp[iCalOpIndex].tagB);
        }
        InitDspBuf(sCalCurOp.val);
    }
    iCalOpIndex = iCalOpIndex + 1;
    iCalState = 1;
}

/* ---- CalSOpr: the single-operand keys (vendor CalSOpr(p, key)) ----
 * The key index is key - 0x11 (51 entries). The value is GetInput() (the display
 * value); RE round 4: the vendor parameter p is dead -- (double)p is stored on the
 * stack (0x16924) but overwritten by the GetInput result (0x1693c) before the
 * dispatch, and every handler works on f0 (the GetInput result). The result of the
 * operation replaces the value, then the display is shown and the state is 2.
 * Entries (RE from the vendor table): 0x11 pi; 0x12 exp; 0x13 sin family; 0x14 cos family;
 * 0x15 tan family; 0x17 sqrt; 0x19 square; 0x1a ln; 0x1b log10; 0x1c factorial; 0x1d 1/x;
 * 0x2a bitwise not (int); 0x2f integer part; 0x43 percent (x / 100); the rest keep x.
 * The trig family uses iCalInv (-1 normal, +1 inverse) and iCalHyp (-1 plain, +1 hyperbolic):
 * the result is by the pair; afterwards both flags are reset to -1.
 */
static void scical_trig_family(double *r, double x, double (*plain)(double), double (*hyp)(double),
                               double (*inv)(double), double (*invhyp)(double))
{
    if (iCalInv == 0) {
        iCalHyp = -1;
        iCalInv = -1;
        return;
    }
    int inverse = (iCalInv > 0);
    if (iCalHyp < 0) {
        *r = inverse ? inv(x) : plain(x);
    } else if (iCalHyp > 0) {
        *r = inverse ? invhyp(x) : hyp(x);
    } else {
        /* RE (round 4): the vendor's iCalHyp == 0 no-op path resets BOTH flags to -1
         * (the "li v0,-1" in the blez delay slot feeds the shared store block at
         * 0x169cc); the earlier 0/0 reconstruction was wrong. */
        iCalHyp = -1;
        iCalInv = -1;
        return;
    }
    iCalHyp = -1;
    iCalInv = -1;
}

void CalSOpr(int p, int key)
{
    (void)p;                            /* RE: dead in the vendor (see above) */
    IsResult = 0;
    double x = GetInput();
    double r = x;

    unsigned idx = (unsigned)(key - 0x11);
    if (idx < 51) {
        switch (idx) {
        case 0:  r = 3.141592653589793; break;                          /* pi */
        case 1:  r = CalcExp(x); break;
        case 2:  scical_trig_family(&r, x, CalcSin, CalcSinh, CalcAsin, CalcAsinh); break;
        case 3:  scical_trig_family(&r, x, CalcCos, CalcCosh, CalcAcos, CalcAcosh); break;
        case 4:  scical_trig_family(&r, x, CalcTan, CalcTanh, CalcAtan, CalcAtanh); break;
        case 6:  r = CalcSqrt(x); break;
        case 8:  r = CalcSquare(x); break;
        case 9:  r = CalcLog(x); break;
        case 10: r = CalcLog10(x); break;
        case 11: r = CalcFact(x, 0, 0); break;
        case 12: r = CalcInverse(x); break;
        case 25: r = (double)(~scical_d2i(x)); break;
        case 30: { double ip; modf(x, &ip); r = ip; break; }
        case 50: r = CalcDivide(x, 100.0); break;
        default: break;
        }
    }
    InitDspBuf(r);
    iCalState = 2;
}

/* ---- CalButton: the digit entry by number base, then the table of the other keys ----
 * The base is iCalSort: 1 decimal (digits and the point 0x2c), 0 hex (digits and 0x0b..0x10
 * as A..F), 2 octal, 3 binary. The display is edited in place (up to 13 characters before the
 * point). Other keys (10..67) go to the dispatch table below. iCalCurKey is set to the key by
 * each action (vendor: the handlers store through the iCalCurKey pointer).
 */
static void scical_disp_key(unsigned int key, int sort)
{
    iCalCurKey = (int)key;
    if (iCalState != 0) {
        memset(pCalDspBuf, 0, 0x400);
        iCalState = 0;
    }
    char *buf = pCalDspBuf;
    int len = 0;
    for (;;) {
        if (buf[len] == 0)
            break;
        len++;
        if (len == 0x20)
            return;
    }
    if (len > 0xd)
        return;

    if (sort == 1 && key == 0x2c) {
        /* decimal point: "0." when empty; nothing when a point is already present */
        if (len < 1) {
            if (len == 0) {
                len = 1;
                buf[0] = '0';
            }
        } else {
            for (int i = 0; i < len; i++)
                if (buf[i] == '.')
                    return;
        }
        buf[len] = '.';
        return;
    }

    if (len == 1) {
        buf[buf[0] != '0'] = (char)(key > 9 ? key + '6' : key + '0');
        return;
    }
    buf[len] = (char)(key > 9 ? key + '6' : key + '0');
}

void CalButton(unsigned int key)
{
    int sort = iCalSort;
    iCalCurKey = -1;

    if (sort == 1) {
        if (key < 10 || key == 0x2c) {
            scical_disp_key(key, 1);
            return;
        }
    } else if (sort == 0) {
        if (key < 10 || key - 0xb < 6) {
            scical_disp_key(key, 0);
            return;
        }
    } else if (sort == 2) {
        if ((int)key >= 0 && (int)key < 8) {
            scical_disp_key(key, 2);
            return;
        }
    } else if (sort == 3) {
        if ((int)key >= 0 && (int)key < 2) {
            scical_disp_key(key, 3);
            return;
        }
    }

    unsigned int idx = key - 10;
    if (idx >= 58)
        return;

    int k = (int)key;
    switch (idx) {
    case 0: {                                       /* key 10 */
        /* RE round 6: the vendor's "iCalCurKey = 10" store sits in the delay slot of
         * the "iCalState != 0" branch (0x17254/0x17258) -- it is UNCONDITIONAL. The
         * display edit that follows runs only when iCalState == 0 (0x1725c..0x172b4):
         * with pos = the display length (the count loop stops at 32), a length of
         * 0 or 1 becomes "0", a length of 2..31 keeps its first pos-1 characters
         * (the last one is replaced by NUL), and a full 32-character buffer is
         * truncated to 31.  Note the loop's exit increment (0x17288) is in the
         * branch delay slot and runs on the NUL exit too -- that is why the keep
         * length is pos-1 and not pos-2. */
        iCalCurKey = 10;
        if (iCalState == 0) {
            char *buf = pCalDspBuf;
            int pos = 0;
            while (pos != 32 && buf[pos] != 0)
                pos++;
            if (pos >= 32)
                buf[31] = 0;
            else if (pos >= 2)
                buf[pos - 1] = 0;
            else
                buf[0] = '0';
        }
        break;
    }
    case 7: case 8: case 9: case 10: case 11: case 13:   /* 17..21, 23: single operand, decimal */
        if (sort == 1) {
            iCalCurKey = k;
            CalSOpr(5, k);
        }
        break;
    case 15: case 16: case 17: case 18: case 19:         /* 25..29 */
    case 32: case 37: case 57:                           /* 42, 47, 67 */
        iCalCurKey = k;
        CalSOpr(5, k);
        break;
    case 12:                                             /* 22: exp(1) */
        iCalCurKey = k;
        CalDOpr(4, k);
        break;
    case 14:                                             /* 24: exp(y) decimal */
        if (sort == 1) {
            iCalCurKey = k;
            CalDOpr(4, k);
        }
        break;
    case 20:                                             /* 30: MC */
        iCalCurKey = 30;
        fCalMNum = 0.0;
        iCalMState = 0;
        break;
    case 21:                                             /* 31: MR */
        iCalCurKey = 31;
        InitDspBuf(fCalMNum);
        break;
    case 22: {                                           /* 32: M- */
        iCalCurKey = 32;
        double m = fCalMNum;
        double x = GetInput();
        fCalMNum = CalcMinus(m, x);
        iCalMState = 1;
        break;
    }
    case 23: {                                           /* 33: M+ */
        iCalCurKey = 33;
        double m = fCalMNum;
        double x = GetInput();
        fCalMNum = CalcPlus(m, x);
        iCalMState = 1;
        break;
    }
    case 24: case 25: case 27: case 31:                  /* 34, 35, 37, 41: * / mod shl */
        iCalCurKey = k;
        CalDOpr(3, k);
        break;
    case 26: case 28: case 29:                           /* 36, 38, 39: and or xor */
        iCalCurKey = k;
        CalDOpr(1, k);
        break;
    case 30: case 35:                                    /* 40, 45: - + */
        iCalCurKey = k;
        CalDOpr(2, k);
        break;
    case 33:                                             /* 43: sign */
        iCalCurKey = 43;
        if (iCalState != 1 || IsResult == 1) {
            double x = GetInput();
            InitDspBuf(CalcNeg(x));
            if (IsResult == 1)
                sCalCurOp.val = GetInput();
        } else {
            IsResult = 0;
            iCalState = 0;
            InitDspBuf(0.0);
        }
        break;
    case 36:                                             /* 46: = */
        iCalCurKey = 46;
        CalEqual();
        break;
    case 38:                                             /* 48: AC */
        CalParamInit();
        iCalCurKey = 48;
        break;
    case 55:                                             /* 65 */
        CalParamInit();
        iCalCurKey = 65;
        break;
    default:
        break;
    }
}


/* ---- FormulaButton (vendor FormulaButton, 0x15278): one key in the formula mode ----
 *
 * The formula record of the key (formula[param], 20 bytes: type, text, extra) decides the
 * path: type <= 0 uses table A (the control keys, indexed by param - 10); type > 0 uses table
 * B (the formula editing, indexed by iCalOpIndex) when the display is shorter than 1015.
 * The labels follow the vendor addresses (L15xxx) so that each block can be compared with
 * the disassembly. RE: the block-level notes are in the comments; see the test notes.
 */
#define FB_TYPE(r)  (formula[(r) * 5])
#define FB_TEXT(r)  ((char *)&formula[(r) * 5 + 1])

static void fb_tokenize_eval(char *disp, int len);

/* the flag variants of the trig tokens (sin 19 / cos 20 / tan 21): the token to insert
 * depends on iCalInv (-1 normal, +1 inverse) and iCalHyp (-1 plain, +1 hyperbolic). The
 * non-positive hyperbolic exits set both flags to -1 (the vendor delay slots). */
static void fb_flags_exit(int v0)
{
    /* vendor L1562c / L15630: iCalHyp and iCalInv take the value v0 */
    iCalHyp = v0;
    iCalInv = v0;
}

void FormulaButton(int param)
{
    char *disp;
    int len;
    int a1;             /* type of the key record */
    int s1;             /* token index used by table B (initially param) */
    int v0;

    iCalCurKey = -1;
    disp = pCalDspBuf;
    len = (int)strlen(disp);
    s1 = param;
    a1 = FB_TYPE(param);
    if (a1 <= 0) {
        /* table A: 0x15380..0x153a8 */
        unsigned int v = (unsigned int)(param - 10);
        if (v >= 61)
            return;
        switch (v) {
        case 0:  goto L15674;
        case 36: case 60: goto L15784;
        case 38: goto L156f4;
        case 41: goto L15720;
        case 42: goto L1573c;
        case 43: goto L15758;
        case 55: goto L15764;
        default: return;
        }
    }
    if (len >= 1015)
        return;
    iCalCurKey = param;
    if ((unsigned int)iCalOpIndex >= 10)
        return;
    /* table B, indexed by iCalOpIndex (0x15358) */
    switch (iCalOpIndex) {
    case 0: case 1: case 4: goto LB0;
    case 2: case 6: goto LB2;
    case 3: case 9: goto LB3;
    case 5: goto LB5;
    case 7: goto LB7;
    case 8: goto LB8;
    default: return;
    }

/* ===== table A ===== */
L15674:
    /* 15674: iCalCurKey = 10; t = LastType(); strip the last token; re-read the last token */
    iCalCurKey = 10;
    v0 = LastType();
    if (v0 < 0)
        goto L15980;
    {
        int tlen = (int)strlen(FB_TEXT(v0));
        disp[len - tlen] = 0;
    }
    v0 = LastType();
    if (v0 < 0)
        goto L15980;
    iCalOpIndex = FB_TYPE(v0);
    return;

L15980:
    /* 15980: iCalOpIndex = 0 */
    iCalOpIndex = 0;
    return;

L15784:
    /* 15784: iCalCurKey = param; ')' and '=' (param 46 / 70): check the token and the brackets */
    {
        int depth = 0;
        int i;
        int tok;
        int ty;
        iCalCurKey = param;
        (void)strlen(disp);
        tok = LastType();
        if (tok < 0)
            goto L1599c;
        ty = FB_TYPE(tok);
        if (ty == 1 || ty == 4 || ty == 7 || ty == 8)
            goto L15848;
        if (ty == 5 && tok != 25)
            goto L15848;
        /* 157f8: the bracket scan over the display (s0 = len) */
        if (len <= 0)
            goto L1599c;
        for (i = 0; i != len; i++) {
            char c = disp[i];
            if (c == '(')
                depth++;
            else if (c == ')')
                depth--;
        }
        if (depth != 0)
            goto L15848;
        goto L1599c;
    }

L15848:
    /* 15848: CalErr = -10 (error) */
    _CalcErr = (char)-10;
    return;

L156f4:
    /* 156f4: *iCalMState = 0; fCalMNum = 0; FormulaInit(); iCalCurKey = 48 */
    iCalMState = 0;
    fCalMNum = 0.0;
    FormulaInit();
    iCalCurKey = 48;
    return;

L15720:
    /* 15720: iCalCurKey = 51; iCalHyp = -iCalHyp */
    iCalCurKey = 51;
    iCalHyp = -iCalHyp;
    return;

L1573c:
    /* 1573c: iCalInv = -iCalInv */
    iCalInv = -iCalInv;
    return;

L15758:
    /* 15758: iCalCurKey = 53 */
    iCalCurKey = 53;
    return;

L15764:
    /* 15764: FormulaInit(); iCalCurKey = 65 */
    FormulaInit();
    iCalCurKey = 65;
    return;

/* ===== the tokenizer and the evaluation (0x1599c..0x15b40) ===== */
L1599c:
    fb_tokenize_eval(disp, len);
    return;

/* ===== table B (iCalOpIndex 0..9) ===== */
LB0:
    /* 153b0: the types 1, 3, 4, 7, 8, 9 are inserted at the start of a new formula */
    if (!(a1 == 1 || a1 == 3 || a1 == 4 || a1 == 7 || a1 == 8 || a1 == 9))
        return;
    if (iCalOpIndex == 0)
        memset(disp, 0, 1024);
    iCalOpIndex = FB_TYPE(param);
    goto L155a4;

LB2:
    /* 15584: the types 2, 5, 6 */
    if (!(a1 == 2 || a1 == 5 || a1 == 6))
        return;
    iCalOpIndex = a1;
    goto L155a4;

LB5:
    /* 15638: the types 1, 3, 4, 7, 8 and 9 (the last one by 1566c) */
    if (!(a1 == 1 || a1 == 3 || a1 == 4 || a1 == 7 || a1 == 8 || a1 == 9))
        return;
    iCalOpIndex = a1;
    goto L155a4;

LB3:
    /* 15400: the types 2, 3 (-2..-1), 5, 6 and 8 (point and digits) */
    if (a1 == 2 || a1 == 3 || a1 == 5 || a1 == 6) {
        iCalOpIndex = a1;
        goto L155a4;
    }
    if (a1 != 8)
        return;
    {
        int idx = 0;
        int a1x = len - 1;     /* a1 = len - 1 */
        char c;
        /* 15428: when the last character is a digit, scan the digit run backwards from len-2 */
        if (a1x >= 0 && disp[len - 1] >= '0' && disp[len - 1] <= '9') {
            char *p = disp + len - 2;
            a1x = len - 2;     /* 15478: the first step decrements a1 */
            while (a1x != -1) {
                c = *p;
                if (c < '0' || c > '9')
                    break;
                p--;
                a1x--;
            }
        }
        /* 15484..15498: the character at the start of the digit run */
        if (len > 0) {
            if (a1x == -1)
                idx = 0;
            else if (a1x < 0)
                return;
            else
                idx = a1x;
        } else {
            if (a1x < 0)
                return;
            idx = a1x;
        }
        c = (idx >= 0) ? disp[idx] : 0;     /* RE: the vendor reads disp[-1] when idx < 0 */
        if (c == '.')
            return;
        iCalOpIndex = 8;
        goto L154c8;
    }

LB7:
    /* 1554c: the types 3, 8, 9 and 7 */
    if (a1 == 3 || a1 == 8 || a1 == 9) {
        iCalOpIndex = a1;
        goto L155a4;
    }
    if (a1 != 7)
        return;
    /* 1556c: remove the last character; with a single character the index becomes 0 */
    disp[len - 1] = 0;
    if (len == 1) {
        iCalOpIndex = 0;
        return;
    }
    v0 = LastType();
    /* RE: a negative result makes the vendor read the word before the table; 0 is used */
    iCalOpIndex = (v0 >= 0) ? FB_TYPE(v0) : 0;
    return;

LB8:
    /* 154b8: type 3 */
    if (a1 != 3)
        return;
    iCalOpIndex = 3;
    goto L154c8;

/* ===== common continuation of table B: 0x155a4 ===== */
L155a4:
    {
        int a0 = FB_TYPE(s1);
        if (a0 != 4)
            goto L154c8;
        /* the function tokens with the inverse and hyperbolic flags */
        iCalOpIndex = 1;
        if (s1 == 19)
            goto L158b8;
        if (s1 == 20)
            goto L15930;
        if (s1 != 21)
            goto L154c8;
        /* 155dc: tan (21) */
        if (iCalInv < 0)
            goto L15c58;
        if (iCalInv == 0)
            goto L15908;
        if (iCalHyp < 0) {
            s1 = 63;
            goto L15cd0;
        }
        if (iCalHyp <= 0) {
            fb_flags_exit(-1);   /* the delay slot "addiu v0,-1" of the blez */
            goto L154c8;
        }
        s1 = 64;
        iCalHyp = -1;
        iCalInv = -1;
        goto L154c8;
    }

L15908:
    /* 15908: flags reset (both -1) */
    fb_flags_exit(-1);
    goto L154c8;

L158b8:
    /* sin (19) */
    if (iCalInv < 0)
        goto L15b5c;
    if (iCalInv == 0)
        goto L15908;
    if (iCalHyp < 0) {
        s1 = 57;
        iCalHyp = -1;
        iCalInv = -1;
        goto L154c8;
    }
    if (iCalHyp <= 0) {
        fb_flags_exit(-1);   /* the delay slot "addiu v0,-1" of the blez */
        goto L154c8;
    }
    s1 = 58;
    iCalHyp = -1;
    iCalInv = -1;
    goto L154c8;

L15b5c:
    /* sin, inverse off: hyperbolic 56 */
    if (iCalHyp <= 0) {
        fb_flags_exit(-1);   /* the delay slot "addiu v0,-1" of the blez */
        goto L154c8;
    }
    s1 = 56;
    iCalHyp = -1;
    iCalInv = -1;
    goto L154c8;

L15930:
    /* cos (20) */
    if (iCalInv < 0)
        goto L15bbc;
    if (iCalInv == 0)
        goto L15908;
    if (iCalHyp < 0) {
        s1 = 60;
        iCalHyp = -1;
        iCalInv = -1;
        goto L154c8;
    }
    if (iCalHyp <= 0) {
        fb_flags_exit(-1);   /* the delay slot "addiu v0,-1" of the blez */
        goto L154c8;
    }
    s1 = 61;
    iCalHyp = -1;
    iCalInv = -1;
    goto L154c8;

L15bbc:
    /* cos, inverse off: hyperbolic 59 */
    if (iCalHyp <= 0) {
        fb_flags_exit(-1);   /* the delay slot "addiu v0,-1" of the blez */
        goto L154c8;
    }
    s1 = 59;
    iCalHyp = -1;
    iCalInv = -1;
    goto L154c8;

L15c58:
    /* tan, inverse off: hyperbolic 62 */
    if (iCalHyp <= 0) {
        fb_flags_exit(-1);   /* the delay slot "addiu v0,-1" of the blez */
        goto L154c8;
    }
    s1 = 62;
    iCalHyp = -1;
    iCalInv = -1;
    goto L154c8;

L15cd0:
    /* tan, inverse on, hyperbolic off: atan 63 */
    s1 = 63;
    iCalHyp = -1;
    iCalInv = -1;
    goto L154c8;

L154c8:
    /* 154c8: the number base and the number formatting of the inserted token */
    {
        int sort = iCalSort;
        if (sort == 3) {
            v0 = 25;
            goto L15500;
        }
        v0 = 25;
        if (len > 0 && FB_TYPE(s1) == 3) {
            /* 15860: a number token: a lone or trailing zero is replaced */
            char *a1p = disp;
            if (a1p[len - 1] != '0')
                goto L15500;
            if (len == 1) {
                disp[0] = 0;
                v0 = 25;
                goto L15500;
            }
            {
                char c2 = disp[len - 2];
                if (c2 >= '0' && c2 <= '9')
                    goto L15500;
                if (c2 == '.')
                    goto L15500;
                disp[len - 1] = 0;
                goto L15500;
            }
        }
    }
    v0 = 25;
L15500:
    /* 15500: for the token 25 the state is set to 3 (the delay slot "li v0,3" of the beq at
     * 15500 runs before the store at 15858); the token text is appended in every case */
    if (s1 == 25) {
        iCalOpIndex = 3;
    }
    strcat(disp, FB_TEXT(s1));
    return;
}

/* The tokenizer and the evaluation of the formula (vendor 0x1599c..0x15b40). The display is
 * read by numbers and characters: a hex, octal or binary number is converted to decimal text
 * in the temporary buffer; "pi" and "e" are expanded; the result is evaluated by CalcParser.
 * RE: the vendor cursor s5 is not set on this path (see the notes); the display start is used.
 */
static void fb_tokenize_eval(char *disp, int len)
{
    char *tmp = pCalBufTmp;
    char *s2 = tmp;
    char *s5 = disp;
    (void)len;
    for (;;) {
        char c = *s5;
        char *end;
        char saved;
        if (c == 0)
            break;
        if ((unsigned char)(c - 'A') < 6 || (unsigned char)(c - '0') < 10) {
            /* a number run: digits and A..F */
            end = s5 + 1;
            while (1) {
                char c2 = *end;
                if (!(((unsigned char)(c2 - 'A') < 6) || ((unsigned char)(c2 - '0') < 10)))
                    break;
                end++;
            }
            saved = *end;
            *end = 0;
            if (iCalSort == 0 || iCalSort == 2 || iCalSort == 3) {
                double d;
                if (iCalSort == 0)
                    d = CalcStr2Double16(s5);
                else if (iCalSort == 2)
                    d = CalcStr2Double8(s5);
                else
                    d = CalcStr2Double2(s5);
                CalcDouble2Str(d, s2);
            } else {
                strcpy(s2, s5);
            }
            s2 += strlen(s2);
            s5 = end;
            *end = saved;
            continue;
        }
        /* other characters: 0x15a7c */
        if (memcmp(s5, "\xa6\xd0", 2) == 0) {
            memcpy(s2, "3.14159265358979323846", 22);
            s2 += 22;
            s5 += 2;
            continue;
        }
        if (c == 'e') {
            s5 += 1;
            /* 15c9c: the compare uses v0 = 'x' (the delay slot of 15aa0); 'g' at 15ca4 */
            if (*s5 == 'x' || *s5 == 'g') {
                *s2++ = 'e';
                continue;
            }
            memcpy(s2, "2.71828182845904523535", 22);
            s2 += 22;
            continue;
        }
        *s2++ = c;
        s5 += 1;
    }
    *s2 = 0;
    strcpy(disp, tmp);
    iResult = CalcParser(pCalDspBuf);
    InitDspBuf(iResult);
    iCalOpIndex = 3;
}
