/*
 * libsciparser.so reconstruction (NP1501, JZ4740, MIPS o32).
 *
 * Expression parser for the SciCal calculator:
 *   strtoin   text -> token list (numbers, operators, end marker tag 2)
 *   intopost  infix token list -> postfix token list (shunting yard)
 *   calpost   postfix evaluation (switch on the token code)
 * plus the number formatter CalcDouble2Str and the libm wrappers, which set _CalcErr.
 *
 * _CalcErr (signed char): 0 ok, -3 (0xfd) undefined or overflow, -7 (0xf9) not
 * parsed, -8 (0xf8) domain error.
 *
 * RE: marks behaviour recovered from Ghidra output and disassembly without a test
 * vector. Vendor quirks are kept and marked "RE: vendor".
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include "sciparser.h"

/* Globals of the calculator UI (exported, used by libscical). Types verified against
 * the vendor's symbol sizes (round 7); meanings per the vendor's use sites -- see
 * sciparser.h for the per-variable table. */
int iCalTm;
double fCalMNum;
int iShift;
int iCalOpIndex;
int iCalInv;
int iCalCurKey;
int iCalSort;
int iCalHyp;
int iCalState;
int iCalType;
char iCalMState;
double iResult;
int IsResult;
double fCalEquOpd;
char *pCalBufTmp;
char *pCalDspBuf;
char _CalcErr;

/* Display settings (not exported). Defaults from .data: disp mode 3, separator on. */
static unsigned char CalcTrigMode;     /* 0 deg, 1 rad, 2 grad */
static unsigned char CalcSignif;      /* significant digits, < 15 */
static unsigned char CalcDispMode = 3; /* 0 normal, 1 fixed, 2 sci, 3 eng */
static unsigned char CalcSepFlag = 1;  /* 0: apostrophe every three digits; 1: no grouping */

/* ---- token items and the operator stack ------------------------------- */

/* A token item is 16 bytes; a list node adds prev/next (24 bytes). RE: from pop/push. */
typedef struct CalcItem {
    int tag;
    int aux;
    double val;
} CalcItem;

/* Stack header: first and last node of a list whose head is a sentinel. */
#define HEAD(s) ((s)->head)
#define TAIL(s) ((s)->tail)

static void pushitem(CalcStack *s, const CalcItem *it)
{
    int w[4];
    memcpy(w, it, sizeof w);
    /* the double occupies words 2 and 3 */
    memcpy(w + 2, &it->val, 8);
    push(s, NULL, w[0], w[1], w[2], w[3]);
}

void stackinit(CalcStack *s)
{
    CalcNode *n = malloc(sizeof(CalcNode));
    s->head = n;
    s->tail = n;
    n->tag = 0;
    n->aux = 0;
    n->val = 0.0;
    n->prev = NULL;
    n->next = NULL;
}

void push(CalcStack *s, void *unused, int w0, int w1, int w2, int w3)
{
    CalcNode *n = malloc(sizeof(CalcNode));
    CalcNode *old = TAIL(s);
    old->next = n;
    n->tag = w0;
    n->aux = w1;
    memcpy(&n->val, (int[]){w2, w3}, 8);
    s->tail = n;
    n->prev = old;
    n->next = NULL;
    (void)unused;
}

/* Pops the front (FIFO) into out. RE: an empty list gives tag byte 0xff.
 * RE: vendor bug kept: when the popped node is the tail, the tail pointer is left
 * pointing at the freed node. */
CalcStack *pop_front(CalcStack *out_, CalcStack *s)
{
    CalcItem *out = (CalcItem *)out_;
    CalcNode *n = HEAD(s)->next;
    unsigned char tag = 0xff;
    if (n) {
        out->tag = n->tag;
        out->aux = n->aux;
        out->val = n->val;
        tag = (unsigned char)n->tag;
        if (n == TAIL(s)) {
            HEAD(s)->next = NULL;
        } else {
            HEAD(s)->next = n->next;
            HEAD(s)->next->prev = HEAD(s);
        }
        free(n);
    }
    *(unsigned char *)out = tag;
    return out_;
}

/* Pops the back (LIFO) into out. Empty list: tag byte 0xff, value 0. */
CalcStack *pop(CalcStack *out_, CalcStack *s)
{
    CalcItem *out = (CalcItem *)out_;
    CalcNode *n = TAIL(s);
    unsigned char tag = 0xff;
    out->val = 0.0;
    if (HEAD(s)->next) {
        out->tag = n->tag;
        out->aux = n->aux;
        out->val = n->val;
        TAIL(s) = n->prev;
        TAIL(s)->next = NULL;
        tag = (unsigned char)n->tag;
        free(n);
    }
    *(unsigned char *)out = tag;
    return out_;
}

/* RE: vendor. Frees the predecessor of each node after the head; the last node is not
 * freed, and free(NULL) is the final call. */
void stackdestroy(CalcStack *s)
{
    CalcNode *n;
    for (n = HEAD(s)->next; n; n = n->next)
        free(n->prev);
    free(NULL);
}

/* ---- trig / display settings ------------------------------------------ */

int CalcGetLastError(void)
{
    return (int)_CalcErr;
}

void CalcSetTrigMode(unsigned char m)
{
    unsigned char next;
    if (m != 3) {
        if ((unsigned char)CalcTrigMode < 3)
            CalcTrigMode = m;
        return;
    }
    next = 1;
    if (CalcTrigMode == 1) {
        next = 2;
    } else if (CalcTrigMode != 0) {
        CalcTrigMode = 0;
        return;
    }
    CalcTrigMode = next;
}

unsigned char CalcGetTrigMode(void)
{
    return CalcTrigMode;
}

void CalcSetDispMode(unsigned char m)
{
    unsigned char next;
    if (m != 4) {
        if ((unsigned char)CalcDispMode < 4)
            CalcDispMode = m;
        return;
    }
    next = 1;
    if (CalcDispMode == 1) {
        next = 2;
    } else if (CalcDispMode != 0) {
        if (CalcDispMode != 2) {
            CalcDispMode = 0;
            return;
        }
        next = 3;
    }
    CalcDispMode = next;
}

unsigned char CalcGetDispMode(void)
{
    return CalcDispMode;
}

void CalcSetSignif(unsigned char p)
{
    if (p < 0xf)
        CalcSignif = p;
}

unsigned char CalcGetSignif(void)
{
    return CalcSignif;
}

void CalcSetSep(unsigned char p)
{
    CalcSepFlag = (p != 0) ? 1 : 0;
}

/* Converts an angle between the trig mode and radians. RE: static helper. */
static void CalcAngle(double *x, char inverse)
{
    if (!inverse) {
        if (CalcTrigMode == 0) { *x = *x * 0.017453292519943295; return; }
        if (CalcTrigMode == 2) { *x = *x * 0.015707963267948967; return; }
    } else {
        if (CalcTrigMode == 0) { *x = *x * 57.29577951308232; return; }
        if (CalcTrigMode == 2) { *x = *x * 63.66197723675813; return; }
    }
}

/* ---- arithmetic -------------------------------------------------------- */

double CalcPercent(double x)
{
    return x / 100.0;
}

int CalcParamOk(double a, double b)
{
    if (a == a && !isinf(a)) {
        if (b == b)
            return !isinf(b);
    }
    return 0;
}

double CalcNeg(double x)
{
    if (x == 0.0)
        return 0.0;
    if (x == x && !isinf(x)) {
        _CalcErr = 0;
        return -x;
    }
    _CalcErr = -8;
    return 0.0;
}

double CalcInverse(double x)
{
    if (x != x || isinf(x)) {
        _CalcErr = -8;
        return 0.0;
    }
    if (x == 0.0) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    x = 1.0 / x;
    if (x != x || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    return x;
}

double CalcCube(double x)
{
    _CalcErr = 0;
    x = x * x * x;
    if (x != x || isinf(x)) {
        _CalcErr = -3;
        x = 0.0;
    }
    return x;
}

/* RE: the constant at .rodata 0x7690 is 3.1415926535898 (not the true pi; 0x7710 is). */
double CalcDeg(double x)
{
    double r = 0.0;
    if (!CalcParamOk(x, 0.0)) {
        _CalcErr = -8;
        return r;
    }
    _CalcErr = 0;
    r = (x / 3.1415926535898) * 180.0;
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcSquare(double x)
{
    double r = 0.0;
    if (!CalcParamOk(x, 0.0)) {
        _CalcErr = -8;
        return r;
    }
    r = x * x;
    _CalcErr = 0;
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcMod(double a, double b)
{
    if (!CalcParamOk(a, b)) {
        _CalcErr = -8;
    } else if (b == 0.0) {
        _CalcErr = -3;
    } else {
        double r;
        _CalcErr = 0;
        r = fmod(a, b);
        if (r == r && !isinf(r))
            return r;
        _CalcErr = -3;
    }
    return 0.0;
}

double CalcDivide(double a, double b)
{
    if (!CalcParamOk(a, b)) {
        _CalcErr = -8;
    } else if (b == 0.0) {
        _CalcErr = -3;
    } else {
        a = a / b;
        _CalcErr = 0;
        if (a == a && !isinf(a))
            return a;
        _CalcErr = -3;
    }
    return 0.0;
}

double CalcMultiply(double a, double b)
{
    if (a == 0.0 || b == 0.0)
        return 0.0;
    if (!CalcParamOk(a, b)) {
        _CalcErr = -8;
        return 0.0;
    }
    a = a * b;
    _CalcErr = 0;
    if (a == a && !isinf(a))
        return a;
    _CalcErr = -3;
    return 0.0;
}

/* Error exit of the sum: NaN or infinity gives -3 and 0; otherwise the raw sum. */
static double calcplus_bail(double s)
{
    if (s != s || isinf(s)) {
        _CalcErr = -3;
        return 0.0;
    }
    return s;
}

/* Sum with decimal alignment. FIXED (round 2) from the disassembly of the vendor CalcPlus
 * (0x358c..0x3a00; calls log10, floor, pow, isinf, modf):
 *   em = max(floor(log10|a|), floor(log10|b|))      (the larger decimal exponent)
 *   p  = 10^(em-14)                                  (the alignment scale)
 *   s  = a + b
 *   p NaN/inf -> bail; |s| < p -> 0; es = floor(log10|s|); es >= em -> bail
 *   q  = 10^(14-em); sc = s*q; sc NaN/inf -> s
 *   t  = sc + 0.5 (s > 0) or sc - 0.5 (s <= 0); t NaN/inf -> s
 *   result = p * trunc(t)                            (rounded to 14 digits below em)
 * Checked against the vendor under qemu (tests/cases-num.txt): 1 + (-1e-15) = 1 (es = -1 < em
 * is rounded), 1 + 1e-15 = 1.0000000000000011 (es = 0 >= em is returned as the raw sum). */
double CalcPlus(double a, double b)
{
    double s, p, q, sc, t, ip;
    int ea, eb, em, es;
    if (!CalcParamOk(a, b)) {
        _CalcErr = -8;
        return 0.0;
    }
    _CalcErr = 0;
    if (a == 0.0)
        return b;
    if (b == 0.0)
        return a;
    ea = (int)floor(log10(fabs(a)));
    eb = (int)floor(log10(fabs(b)));
    em = (ea < eb) ? eb : ea;
    s = a + b;
    p = pow(10.0, (double)(em - 14));
    if (p != p || isinf(p))
        return calcplus_bail(s);
    if (fabs(s) < p)
        return 0.0;
    es = (int)floor(log10(fabs(s)));
    if (es >= em)
        return calcplus_bail(s);
    q = pow(10.0, (double)(14 - em));
    if (q != q || isinf(q))
        return s;
    sc = s * q;
    if (sc != sc || isinf(sc))
        return s;
    t = (0.0 < s) ? sc + 0.5 : sc - 0.5;
    if (t != t || isinf(t))
        return s;
    modf(t, &ip);
    return p * ip;
}

double CalcMinus(double a, double b)
{
    if (b != 0.0)
        b = -b;
    return CalcPlus(a, b);
}

/* Round half away from zero: floor or ceil of |x| by the fraction, then the sign.
 * FIXED (round 2): the vendor keeps the sign (a negative x sets s0 and the result is
 * negated at the end, disassembly 0x1c10..0x1cf4; tested: CalcRound(-1.5) = -2). */
double CalcRound(double x)
{
    int neg = (x < 0.0);
    double a = neg ? -x : x;
    double frac = fmod(a, 1.0);
    double r = (0.5 <= frac) ? ceil(a) : floor(a);
    return neg ? -r : r;
}

double CalcExp(double x)
{
    double r;
    if (x != x || isinf(exp(x))) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = exp(x);
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcExp10(double x)
{
    double r;
    if (x != x || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = pow(10.0, x);
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcExpY(double a, double b)
{
    double r;
    if (!CalcParamOk(a, b)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = pow(a, b);
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

/* a to the power 1/b (the root of order b of a). FIXED (round 2) from the disassembly of
 * the vendor CalcExp1Y (0x31e0): the base is the first argument and the order the second;
 * for a < 0 the vendor tests fmod(b, 2) == 0 (error -3), then returns -pow(-a, 1/b).
 * Checked against the vendor under qemu (cases-num.txt). */
double CalcExp1Y(double a, double b)
{
    double r;
    if (b == 0.0 || (a == 0.0 && b <= 0.0) || (a < 0.0 && fmod(b, 2.0) == 0.0)) {
        _CalcErr = -3;
        return 0.0;
    }
    if (_CalcErr != 0)
        return 0.0;
    _CalcErr = 0;
    if (a < 0.0) {
        r = pow(-a, 1.0 / b);
        return -r;
    }
    return pow(a, 1.0 / b);
}

/* Factorial; integers below 21 by product, larger integers by Stirling's series
 * (constants 12, -360, 1260, -1680 from .rodata). RE: the decompile lost pow results;
 * the series and the sqrt(2*pi*x) * (x/e)^x form follow the constants. */
double CalcFact(double x, int u2, int u3)
{
    double ip, res, e1;
    (void)u2;
    (void)u3;
    if (x == 0.0)
        return 1.0;
    if (x < 0.0) {
        _CalcErr = -8;
        return 0.0;
    }
    _CalcErr = 0;
    modf(x, &ip);
    if (x - ip == 0.0) {
        if (ip < 21.0) {
            if (0 < (int)ip) {
                double p = 1.0;
                int i;
                for (i = 1; i <= (int)ip; i++)
                    p = p * (double)i;
                return p;
            }
            return 1.0;
        }
        e1 = (1.0 / ip) / 12.0;
        e1 = e1 + pow(ip, -3.0) / -360.0;
        e1 = e1 + pow(ip, -5.0) / 1260.0;
        e1 = e1 + pow(ip, -7.0) / -1680.0;
        if (e1 != e1 || isinf(e1)) {
            _CalcErr = -3;
            return 0.0;
        }
        res = exp(e1);
        res = res * pow(ip / 2.718281828459045, ip);
        res = res * pow(ip * 6.283185307179586, 0.5);
        if (res != res || isinf(res)) {
            _CalcErr = -3;
            return 0.0;
        }
        return res;
    }
    _CalcErr = -8;
    return 0.0;
}

int factorial(void)
{
    return 0;
}

double CalcCbrt(double x)
{
    _CalcErr = 0;
    return cbrt(x);
}

double CalcHypot(double a, double b)
{
    double r;
    if (!CalcParamOk(a, b)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = hypot(a, b);
    if (r == r && !isinf(r))
        return r;
    _CalcErr = -3;
    return 0.0;
}

double CalcLogY(double a, double b)
{
    _CalcErr = 0;
    return log(a) / log(b);
}

double CalcLog10(double x)
{
    double r = 0.0;
    if (_CalcErr == -3)
        return r;
    if (x == x && 0.0 < x && !isinf(x)) {
        _CalcErr = 0;
        r = log10(x);
        if (r != r || isinf(r)) {
            _CalcErr = -3;
            return 0.0;
        }
        return r;
    }
    _CalcErr = -3;
    return r;
}

double CalcLog(double x)
{
    double r;
    if (x == x && 0.0 < x && !isinf(x)) {
        _CalcErr = 0;
        r = log(x);
        if (r != r || isinf(r)) {
            _CalcErr = -3;
            return 0.0;
        }
        return r;
    }
    _CalcErr = -8;
    return 0.0;
}

double CalcAtanh(double x)
{
    double r;
    if (x <= -1.0 || 1.0 <= x || x != x || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = atanh(x);
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcAcosh(double x)
{
    double r;
    if (x < 1.0 || x != x || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = acosh(x);
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcAsinh(double x)
{
    double r;
    if (x != x || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = asinh(x);
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcTanh(double x)
{
    double r;
    if (x != x || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = tanh(x);
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcCosh(double x)
{
    double r;
    if (x != x || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = cosh(x);
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcSinh(double x)
{
    double r;
    if (x != x || isinf(x)) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = sinh(x);
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcAtan(double x)
{
    double r;
    if (x != x || isinf(x)) {
        _CalcErr = -8;
        return 0.0;
    }
    _CalcErr = 0;
    r = atan(x);
    CalcAngle(&r, 1);
    if (r == r && !isinf(r))
        return r;
    _CalcErr = -3;
    return 0.0;
}

double CalcAcos(double x)
{
    double r;
    if (x < -1.0 || 1.0 < x) {
        _CalcErr = -8;
        return 0.0;
    }
    _CalcErr = 0;
    r = acos(x);
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    CalcAngle(&r, 1);
    if (r == r && !isinf(r))
        return r;
    _CalcErr = -3;
    return 0.0;
}

double CalcAsin(double x)
{
    double r;
    if (x < -1.0 || 1.0 < x) {
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = 0;
    r = asin(x);
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    CalcAngle(&r, 1);
    if (r == r && !isinf(r))
        return r;
    _CalcErr = -3;
    return 0.0;
}

/* RE: the decompile lost the modf results that drive the pole checks; the pole checks
 * are kept as in the decompile (distance to pi/2 and to multiples of pi, 1e-14). */
double CalcTan(double x)
{
    double r = 0.0, ip, frac;
    if (!CalcParamOk(x, 0.0)) {
        _CalcErr = -8;
        return r;
    }
    _CalcErr = 0;
    CalcAngle(&x, 0);
    frac = modf(fabs(x - 1.5707963267948966) / 3.141592653589793, &ip);
    if (frac < 1e-14) {
        _CalcErr = -3;
        return r;
    }
    frac = modf(fabs(x) / 3.141592653589793, &ip);
    if (frac < 1e-14)
        return 0.0;
    r = tan(x);
    if (r == r && !isinf(r))
        return r;
    _CalcErr = -3;
    return 0.0;
}

/* FIXED (round 2): the vendor returns 0 at the poles x = pi/2 + k*pi (modf of
 * |x - pi/2|/pi below 1e-14, no error code); the test was missing here. Disassembly
 * 0x4d08..0x4e74; tested at 90 degrees (cases-num.txt). */
double CalcCos(double x)
{
    double r = 0.0, ip, frac;
    if (!CalcParamOk(x, 0.0)) {
        _CalcErr = -8;
        return r;
    }
    _CalcErr = 0;
    CalcAngle(&x, 0);
    frac = modf(fabs(x - 1.5707963267948966) / 3.141592653589793, &ip);
    if (frac < 1e-14)
        return 0.0;
    r = cos(x);
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

/* FIXED (round 2): zero at the multiples of pi (modf of |x|/pi below 1e-14), as the
 * vendor (disassembly 0x4e78..0x4fd4). */
double CalcSin(double x)
{
    double r = 0.0, ip, frac;
    if (!CalcParamOk(x, 0.0)) {
        _CalcErr = -8;
        return r;
    }
    _CalcErr = 0;
    CalcAngle(&x, 0);
    frac = modf(fabs(x) / 3.141592653589793, &ip);
    if (frac < 1e-14)
        return 0.0;
    r = sin(x);
    if (r != r || isinf(r)) {
        _CalcErr = -3;
        return 0.0;
    }
    return r;
}

double CalcSqrt(double x)
{
    if (!CalcParamOk(x, 0.0)) {
        _CalcErr = -8;
        return 0.0;
    }
    if (0.0 <= x) {
        double r;
        _CalcErr = 0;
        r = sqrt(x);
        if (r == r && !isinf(r))
            return r;
        _CalcErr = -3;
        return 0.0;
    }
    _CalcErr = -3;
    return 0.0;
}

/* ---- number formatting ------------------------------------------------- */

/* Decimal number to text. FIXED (round 3): transcribed instruction by instruction from the
 * vendor routine (disassembly 0x292c..0x31dc; delay slots followed) and checked against the
 * vendor machine code under qemu-mipsel (tests/vimg.c, tests/fmt-diff.sh).
 * ABI (checked, round 2): o32 hard-float passes x in $f12 and the double also takes the
 * first two integer slots, so (double x, char *out) puts out in $a2, which is where the
 * vendor reads it (InitDspBuf tail-calls it with a2 = buffer).
 * Settings: CalcDispMode 0 normal, 1 fixed (CalcSignif decimals), 2 scientific,
 * 3 engineering; CalcSepFlag 0 inserts an apostrophe every three digits (both sides of the
 * point, and as the '+' of a positive exponent); CalcSignif 0 means 14 significant digits
 * and no zero padding. */
static int div3_rem0(int v)
{
    return v == 3 * (v / 3);
}

void CalcDouble2Str(double x, char *out)
{
    double a, f12, f22, f2, ip;
    int mode = (unsigned char)CalcDispMode; /* s5 at entry */
    int e, cnt, sig, nd, i, eneg, mode_eff, lead, ex, exneg, pos, ndig, fidx, k;
    char dig[32];

    _CalcErr = 0;
    if (x != x) {
        out[1] = 'a';
        out[2] = 'N';
        out[3] = '\0';
        out[0] = 'N';
        return;
    }
    if (isinf(x)) {
        out[0] = 'I';
        out[1] = 'n';
        out[2] = 'f';
        out[3] = '\0';
        return;
    }
    if (x == 0.0) {
        out[0] = '0';
        out[1] = '\0';
        return;
    }
    a = fabs(x);
    e = (int)floor(log10(a));
    /* normalise to [1, 10): one division (or multiplication) by 10 per step */
    cnt = e < 0 ? -e : e;
    while (cnt != 0) {
        if (e > 0)
            a = a / 10.0;
        else
            a = a * 10.0;
        cnt--;
    }
    sig = (unsigned char)CalcSignif;
    if ((unsigned char)CalcDispMode == 1)
        sig = sig + e + 1;
    if ((unsigned int)(sig - 1) >= 14)
        sig = 14;
    f22 = 10.0;
    f2 = 5.0;
    for (i = sig; i > 0; i--) {
        f2 = f2 / 10.0;
        f22 = f22 / 10.0;
    }
    f12 = f2 + a;
    if (10.0 <= f12) {
        f12 = f12 / 10.0;
        e = e + 1;
    }
    eneg = e < 0; /* s8 */
    nd = 0;       /* s2: digits produced */
    if (sig > 0 && f22 < f12) {
        for (;;) {
            f12 = modf(f12, &ip);
            nd++;
            dig[nd - 1] = (char)((int)ip + '0');
            dig[nd] = '\0';
            if (nd == sig)
                break;
            f12 = f12 * 10.0;
            f22 = f22 * 10.0;
            if (!(f22 < f12))
                break;
        }
    }

    /* layout: lead = index of the last integer digit (s6/a3), ex = exponent (t7) */
    mode_eff = mode; /* t6 */
    if (mode < 2) {
        int sci = 0;
        if (!eneg) {
            if (!(e < sig))
                sci = 1;
        } else if (mode == 0) {
            if (!(nd - e - sig < 5) || e < -6)
                sci = 1;
        }
        if (sci) {
            mode_eff = 2;
            lead = 0;
            ex = e;
        } else {
            lead = e;
            ex = 0;
        }
    } else if (mode == 3) {
        int r = (e < 0 ? -e : e) % 3;
        if (eneg && r != 0)
            r = 3 - r;
        lead = r;
        ex = e - r;
    } else {
        lead = 0;
        ex = e;
    }
    exneg = ex < 0; /* s5 */

    pos = 0; /* t1 */
    if (x < 0.0)
        out[pos++] = '-';

    if (lead < 0) {
        /* "0." then -lead-1 zeros, then the digits */
        out[pos++] = '0';
        out[pos++] = '.';
        fidx = 1; /* t4: fraction position, for the grouping */
        if (lead < -1) {
            int sep = (unsigned char)CalcSepFlag;
            int sg = (unsigned char)CalcSignif;
            k = -1;
            for (;;) {
                out[pos++] = '0';
                if (!sep && div3_rem0(fidx))
                    out[pos++] = '\'';
                if (mode_eff == 1 && !(fidx < (sg ? sg : 14))) {
                    out[pos] = '\0';
                    return;
                }
                k--;
                fidx++;
                if (k == lead)
                    break;
            }
        }
        ndig = 0; /* a2 */
    } else {
        int sep = (unsigned char)CalcSepFlag;
        int left = lead;
        for (i = 0;; i++, left--) {
            out[pos++] = (i < nd) ? dig[i] : '0';
            if (left == 0)
                break;
            if (!sep && div3_rem0(left))
                out[pos++] = '\'';
        }
        ndig = lead + 1;
        fidx = 1;
        if (!(ndig < nd)) {
            int dot = 0;
            if (ndig < sig) {
                if (mode_eff == 1)
                    dot = 1;
                else if ((unsigned char)CalcSignif != 0 && (unsigned char)CalcDispMode != 0)
                    dot = 1;
            }
            if (dot)
                out[pos++] = '.';
            goto pad;
        }
        out[pos++] = '.';
    }
    /* fraction digits ndig .. nd-1 */
    if (ndig < nd) {
        int sep = (unsigned char)CalcSepFlag;
        int n = nd - ndig;
        for (i = 0; i < n; i++) {
            out[pos++] = dig[ndig + i];
            if (!sep && div3_rem0(fidx + i))
                out[pos++] = '\'';
        }
        ndig += n;
        fidx += n;
    }
pad:
    if (mode_eff == 1 ||
        ((unsigned char)CalcSignif != 0 && (unsigned char)CalcDispMode != 0)) {
        if (ndig < sig) {
            int sep = (unsigned char)CalcSepFlag;
            int n = sig - ndig;
            for (i = 0; i < n; i++) {
                out[pos++] = '0';
                if (!sep && div3_rem0(fidx))
                    out[pos++] = '\'';
                fidx++;
            }
        }
    }
    if (ex != 0 || mode_eff == 3 || mode_eff == 2) {
        int sep = (unsigned char)CalcSepFlag;
        out[pos++] = 'E';
        if (exneg) {
            out[pos++] = '-';
            ex = -ex;
        } else if (!sep) {
            out[pos++] = '\'';
        }
        if (ex >= 100) {
            out[pos++] = (char)(ex / 100 + '0');
            ex -= ex / 100 * 100;
        }
        out[pos++] = (char)(ex / 10 + '0');
        out[pos++] = (char)(ex - ex / 10 * 10 + '0');
    }
    out[pos] = '\0';
    if (out[0] == '0' && out[1] == 'E') {
        out[1] = '.';
        out[2] = '\0';
    }
}

/* Decimal text to double. FIXED (round 2) from the disassembly of the vendor
 * CalcStr2Double (0x1cf8..0x204c, 852 bytes, a character-class jump table) and checked
 * against the vendor under qemu-mipsel (tests/numh.c, cases in tests/):
 *   - states: 0 start, 1 integer digits, 2 fraction digits (after '.' or ','),
 *     3 after 'e', 4 exponent digits. Spaces are skipped everywhere.
 *   - a sign is accepted at the start and right after 'e' (once each); 'e' is accepted
 *     after digits, after '.', or after a sign; other signs give -4, a second '.' or any
 *     '.' in the exponent gives -5, 'e' without a mantissa gives -6, any other character -7.
 *   - the value is accumulated as the vendor does, not with strtod: integer digits by
 *     Horner (f = 10 f + d), the k-th fraction digit as d divided by 10 k times and added,
 *     the sign (only for a nonzero value), then the exponent count applied as repeated
 *     multiplication (or division for a negative exponent). Results differ from strtod by
 *     a few ulps for about a third of random decimals; the vendor's values are kept.
 *   - a result that is NaN or infinite gives -3 and 0. Empty text gives 0 with no error.
 * The exponent loop stops early when the value is 0 or infinite (same result, no time
 * spent on huge exponents). */
double CalcStr2Double(const char *s)
{
    int st = 0, sseen = 0, neg = 0, esseen = 0, eneg = 0, nfrac = 0;
    long ex = 0;
    double f = 0.0;
    const char *p;
    _CalcErr = 0;
    if (*s == '\0')
        return 0.0;
    for (p = s; *p; p++) {
        int c = (unsigned char)*p;
        if (c == ' ')
            continue;
        if (c == '+' || c == '-') {
            if (st == 0 && !sseen) {
                sseen = 1;
                neg = (c == '-');
                continue;
            }
            if (st == 3 && !esseen) {
                esseen = 1;
                eneg = (c == '-');
                continue;
            }
            _CalcErr = -4;
            return 0.0;
        }
        if (c >= '0' && c <= '9') {
            int d = c - '0';
            if (st == 0 || st == 1) {
                st = 1;
                f = f * 10.0 + (double)d;
            } else if (st == 2) {
                double t = (double)d;
                int k;
                nfrac++;
                for (k = 0; k < nfrac; k++)
                    t = t / 10.0;
                f = f + t;
            } else {
                st = 4;
                if (ex < 100000000L)
                    ex = ex * 10 + d;
            }
            continue;
        }
        if (c == '.' || c == ',') {
            if (st == 0 || st == 1) {
                st = 2;
                continue;
            }
            _CalcErr = -5;
            return 0.0;
        }
        if (c == 'e' || c == 'E') {
            if (st == 1 || st == 2 || (st == 0 && sseen)) {
                st = 3;
                continue;
            }
            _CalcErr = -6;
            return 0.0;
        }
        _CalcErr = -7;
        return 0.0;
    }
    if (neg && f != 0.0)
        f = -f;
    {
        long k;
        for (k = 0; k < ex; k++) {
            if (f == 0.0 || isinf(f))
                break;
            f = eneg ? f / 10.0 : f * 10.0;
        }
    }
    if (f != f || isinf(f)) {
        _CalcErr = -3;
        return 0.0;
    }
    return f;
}

/* ---- string tokens ----------------------------------------------------- */

/* SciConverSort: copies the expression into out, replacing the GBK pi (0xa6 0xd0) by
 * its digits and "e" (not before x or g) by the digits of e. The decompile shows the
 * replacement strings at .rodata 0x7724 and 0x773c (22 characters each). */
void SciConverSort(char *in, char *out)
{
    char *p = in, *o = out;
    char c;
    for (;;) {
        char *q;
        c = *p;
        q = p;
        for (;;) {
            if (c == '\0') {
                *o = '\0';
                strcpy(in, out);
                return;
            }
            p = q + 1;
            if (!((unsigned char)(c + 0xbf) <= 5) && !((unsigned char)(c - 0x30) <= 9))
                break;
            while (1) {
                c = *p;
                if ((unsigned char)(c + 0xbf) <= 5 || (unsigned char)(c - 0x30) <= 9)
                    p++;
                else
                    break;
            }
            *p = '\0';
            strcpy(o, q);
            o += strlen(o);
            *p = c;
            c = *p;
            q = p;
        }
        if (c == (char)0xa6 && q[1] == (char)0xd0) {
            p = q + 2;
            memcpy(o, "3.14159265358979323846", 23);
            o += 22;
            c = *p;
            continue;
        }
        if (c == 'e') {
            p = q + 1;
            if (*p != 'x' && *p != 'g') {
                memcpy(o, "2.71828182845904523535", 23);
                o += 22;
                continue;
            }
        }
        p = q + 1;
        *o = c;
        o++;
    }
}

/* Operator names (RE: .rodata at 0x7750..0x7830; codes from calpost). */
/* Reads one token at s; *consumed is advanced by its length. Returns the token code
 * (0 when no name matches before the end of the text).
 * Vendor 0x51a4, reproduced literally: the 5-letter names, then the 4-letter names,
 * then the token grows one character at a time (strncpy into a 100-byte malloc'd
 * buffer, *consumed advanced each step) and is compared with each name in this
 * order. The first exact match is the shortest name that is a prefix of s. The buffer
 * is never freed (a vendor leak of 100 bytes per call, reproduced). The short
 * strcmp() calls are expanded inline by glibc's string2.h, as in the vendor. */
int strtoop(const char *s, const char **consumed)
{
    char *buf = (char *)malloc(100);
    int len, i;
    memset(buf, 0, 100);
    len = strlen(s);
    if (len >= 5) {
        if (!memcmp(s, "acosh", 5)) { *consumed += 5; return 8; }
        if (!memcmp(s, "asinh", 5)) { *consumed += 5; return 12; }
        if (!memcmp(s, "atanh", 5)) { *consumed += 5; return 16; }
        if (!memcmp(s, "round", 5)) { *consumed += 5; return 40; }
    }
    if (len >= 4) {
        if (!memcmp(s, "cosh", 4)) { *consumed += 4; return 10; }
        if (!memcmp(s, "sinh", 4)) { *consumed += 4; return 14; }
        if (!memcmp(s, "tanh", 4)) { *consumed += 4; return 18; }
    }
    for (i = 0; s[i]; ) {
        i++;
        strncpy(buf, s, i);
        (*consumed)++;
        if (!strcmp(buf, "-")) return 4;
        if (!strcmp(buf, "+")) return 3;
        if (!strcmp(buf, "(")) return 1;
        if (!strcmp(buf, ")")) return 2;
        if (!strcmp(buf, "*")) return 5;
        if (!strcmp(buf, "x")) return 5;
        if (!strcmp(buf, "/")) return 6;
        if (!strcmp(buf, "acos")) return 7;
        if (!strcmp(buf, "cos")) return 9;
        if (!strcmp(buf, "asin")) return 11;
        if (!strcmp(buf, "sin")) return 13;
        if (!strcmp(buf, "atan")) return 15;
        if (!strcmp(buf, "tan")) return 17;
        if (!strcmp(buf, "exp")) return 20;
        if (!strcmp(buf, "abs")) return 21;
        if (!strcmp(buf, "mod")) return 22;
        if (!strcmp(buf, "ceil")) return 27;
        if (!strcmp(buf, "floor")) return 28;
        if (!strcmp(buf, "ln")) return 30;
        if (!strcmp(buf, "log")) return 31;
        if (!strcmp(buf, "sqrt")) return 32;
        if (!strcmp(buf, "inv")) return 33;
        if (!strcmp(buf, "^")) return 34;
        if (!strcmp(buf, "neg")) return 35;
        if (!strcmp(buf, "!")) return 29;
        if (!strcmp(buf, "int")) return 37;
        if (!strcmp(buf, "\xa1\xcc")) return 36;
        if (!strcmp(buf, "%")) return 39;
        if (!strcmp(buf, "or")) return 23;
        if (!strcmp(buf, "and")) return 24;
        if (!strcmp(buf, "xor")) return 25;
        if (!strcmp(buf, "not")) return 38;
        if (!strcmp(buf, "lsh")) return 26;
        if (!strcmp(buf, "deg")) return 19;
    }
    return 0;
}

/* Text to token list. RE: the vendor's layout of the list is the 2-word header with
 * an initial '(' item (tag 1) and a final end item (tag 2). */
CalcStack *strtoin(CalcStack *out, const char *text)
{
    CalcStack st;
    CalcItem it;
    const char *cur = text;
    stackinit(&st);
    if (!(*cur == '-' && cur[1] == '\0')) {
        /* RE: the implicit '(' sentinel (vendor 0x5cd0) -- the bottom-of-stack guard
         * that makes intopost's pop-until-'(' loops terminate; a lone "-" yields an
         * empty token list (vendor jumps to the epilogue, no sentinel). The vendor's
         * sentinel leaves aux uninitialized; 0 here (unobservable). */
        it.tag = 1; it.aux = 0; it.val = 0.0;
        pushitem(&st, &it);
        if (*cur == '-') {
            it.val = strtod(cur, (char **)&cur);
            it.tag = 0;
            pushitem(&st, &it);
        }
        while (*cur != '\0') {
            const char *tok;
            int c;
            while (*cur == ' ')
                cur++;
            tok = cur;
            c = (unsigned char)*cur;
            if (c == '-') {
                int prev = (cur > text) ? (unsigned char)cur[-1] : 0;
                if (!isdigit(prev) && prev != ')' && prev != '!') {
                    it.val = strtod(tok, (char **)&cur);
                    it.tag = 0;
                    pushitem(&st, &it);
                    continue;
                }
                it.tag = strtoop(tok, &cur);
                it.val = 0.0;
                pushitem(&st, &it);
                continue;
            }
            if (isdigit(c) || c == '.') {
                it.val = strtod(tok, (char **)&cur);
                it.tag = 0;
                pushitem(&st, &it);
                continue;
            }
            it.tag = strtoop(tok, &cur);
            it.val = 0.0;
            pushitem(&st, &it);
        }
        it.tag = 2; it.aux = 0; it.val = 0.0;
        pushitem(&st, &it);
    }
    *out = st;
    return out;
}

/* Infix to postfix (shunting yard). RE: from the decompile; the right-associative
 * '^' (34) is not popped against '^'. */
CalcStack *intopost(CalcStack *out, CalcStack *in)
{
    CalcStack res, ops;
    CalcNode *cur = HEAD(in)->next;
    CalcItem top, it;
    stackinit(&res);
    stackinit(&ops);
    for (; cur; cur = cur->next) {
        signed char tag = (signed char)cur->tag;
        it.tag = cur->tag;
        it.aux = cur->aux;
        it.val = cur->val;
        if (tag == 2) {
            pop((CalcStack *)&top, &ops);
            while ((signed char)top.tag != 1) {
                /* RE (round 7, decoded + runtime-verified): strtoin pushes an implicit
                 * '(' (tag 1) sentinel first (vendor 0x5cd0, mirrored above), and the
                 * END marker shares tag 2 with ')'. The sentinel is what makes this
                 * loop terminate on balanced input: the final END flushes the operators
                 * down to the sentinel and stops. The vendor's loop (intopost
                 * 0x7098..0x7100) has NO empty-stack check -- unlike the operator
                 * branch's inner loop, which tests tag == -1 and goes to push_cur
                 * (0x6f7c) -- so an unmatched ')' pops the sentinel off the operator
                 * stack and the NEXT tag-2 token (another ')' or the END marker)
                 * underflows: the vendor keeps popping tag -1 and pushing the garbage
                 * item {tag:-1, val:0} onto the output stack, 24 malloc bytes per
                 * iteration, until malloc fails; push (0x50cc) never checks malloc's
                 * return and the store at 0x511c writes through the NULL node.
                 * Verified with qemu -strace on "1+2)": mmap storm -> ENOMEM ->
                 * SIGSEGV si_addr=NULL. The reconstruction stops here instead and
                 * CalcParser returns calpost's 3. Deviation kept: the vendor
                 * behaviour is an OOM crash, not behaviour worth replicating. */
                if ((signed char)top.tag == -1)
                    break;
                pushitem(&res, &top);
                pop((CalcStack *)&top, &ops);
            }
            continue;
        } else if (tag != 1) {
            if (tag == 0) {
                pushitem(&res, &it);
                continue;
            }
            pop((CalcStack *)&top, &ops);
            if ((signed char)top.tag != -1) {
                int ct = (signed char)cur->tag;
                if (ct - (signed char)top.tag < 1 && (signed char)top.tag != 1) {
                    while (!(ct == 0x22 && (signed char)top.tag == 0x22)) {
                        pushitem(&res, &top);
                        pop((CalcStack *)&top, &ops);
                        if ((signed char)top.tag == -1)
                            goto push_cur;
                        ct = (signed char)cur->tag;
                        if (0 < ct - (signed char)top.tag || (signed char)top.tag == 1)
                            break;
                    }
                }
                pushitem(&ops, &top);
            }
        }
push_cur:
        pushitem(&ops, &it);
    }
    stackdestroy(&ops);
    *out = res;
    return out;
}

/* Postfix evaluation. RE: from the decompile; the operands are popped top first, as
 * the vendor does (CalcMinus and CalcDivide take the second-popped operand first).
 * The bitwise operators (or, and, xor, lsh, not; vendor 0x6ad8..0x6de4) convert with
 * plain (int) casts, which truncate toward zero (cvt.w.d in round-to-zero mode).
 * lsh shifts the FIRST-popped operand: "x lsh y" is (int)y << (int)x, with sllv's
 * 5-bit count. (Fixed 2026-12-18: we used floor() and shifted the other operand;
 * negative non-integers and lsh gave different results.)
 * Stops at the first error. Returns the top of the result stack. */
double calpost(CalcStack *s)
{
    CalcStack st;
    CalcItem it, a, b, cur;
    double res;
    stackinit(&st);
    _CalcErr = 0;
    while (HEAD(s)->next != NULL) {
        pop_front((CalcStack *)&it, s);
        cur = it;
        {
            double v = cur.val;
            signed char op = (signed char)cur.tag;
            double r = 0.0;
            int handled = 1;
            switch (op) {
            case 3:  pop((CalcStack *)&a, &st); pop((CalcStack *)&b, &st); r = CalcPlus(a.val, b.val); break;
            case 4:  pop((CalcStack *)&a, &st); pop((CalcStack *)&b, &st); r = CalcMinus(b.val, a.val); break;
            case 5:  pop((CalcStack *)&a, &st); pop((CalcStack *)&b, &st); r = CalcMultiply(a.val, b.val); break;
            case 6:  pop((CalcStack *)&a, &st); pop((CalcStack *)&b, &st); r = CalcDivide(b.val, a.val); break;
            case 7:  pop((CalcStack *)&a, &st); r = CalcAcos(a.val); break;
            case 8:  pop((CalcStack *)&a, &st); r = CalcAcosh(a.val); break;
            case 9:  pop((CalcStack *)&a, &st); r = CalcCos(a.val); break;
            case 10: pop((CalcStack *)&a, &st); r = CalcCosh(a.val); break;
            case 11: pop((CalcStack *)&a, &st); r = CalcAsin(a.val); break;
            case 12: pop((CalcStack *)&a, &st); r = CalcAsinh(a.val); break;
            case 13: pop((CalcStack *)&a, &st); r = CalcSin(a.val); break;
            case 14: pop((CalcStack *)&a, &st); r = CalcSinh(a.val); break;
            case 15: pop((CalcStack *)&a, &st); r = CalcAtan(a.val); break;
            case 16: pop((CalcStack *)&a, &st); r = CalcAtanh(a.val); break;
            case 17: pop((CalcStack *)&a, &st); r = CalcTan(a.val); break;
            case 18: pop((CalcStack *)&a, &st); r = CalcTanh(a.val); break;
            case 19: pop((CalcStack *)&a, &st); r = CalcDeg(a.val); break;
            case 20: pop((CalcStack *)&a, &st); r = CalcExp(a.val); break;
            case 21: pop((CalcStack *)&a, &st); r = fabs(a.val); break;
            case 22: pop((CalcStack *)&a, &st); pop((CalcStack *)&b, &st); r = CalcMod(b.val, a.val); break;
            case 23: pop((CalcStack *)&a, &st); pop((CalcStack *)&b, &st);
                     r = (double)((int)a.val | (int)b.val); break;
            case 24: pop((CalcStack *)&a, &st); pop((CalcStack *)&b, &st);
                     r = (double)((int)a.val & (int)b.val); break;
            case 25: pop((CalcStack *)&a, &st); pop((CalcStack *)&b, &st);
                     r = (double)((int)a.val ^ (int)b.val); break;
            case 26: pop((CalcStack *)&a, &st); pop((CalcStack *)&b, &st);
                     r = (double)((int)a.val << (int)b.val); break;
            case 27: pop((CalcStack *)&a, &st); r = ceil(a.val); break;
            case 28: pop((CalcStack *)&a, &st); r = floor(a.val); break;
            case 29: pop((CalcStack *)&a, &st); r = CalcFact(a.val, 0, 0); break;
            case 30: pop((CalcStack *)&a, &st); r = CalcLog10(a.val) / CalcLog10(2.718281828459045); break;
            case 31: pop((CalcStack *)&a, &st); r = CalcLog10(a.val); break;
            case 32: pop((CalcStack *)&a, &st); r = CalcSqrt(a.val); break;
            case 33: pop((CalcStack *)&a, &st); r = CalcInverse(a.val); break;
            case 34: pop((CalcStack *)&a, &st); pop((CalcStack *)&b, &st); r = CalcExpY(b.val, a.val); break;
            case 35: pop((CalcStack *)&a, &st); r = CalcNeg(a.val); break;
            case 36: pop((CalcStack *)&a, &st); pop((CalcStack *)&b, &st); r = CalcExp1Y(a.val, b.val); break;
            case 37: pop((CalcStack *)&a, &st); { double ip; modf(a.val, &ip); r = ip; } break;
            case 38: pop((CalcStack *)&a, &st); r = (double)~(int)a.val; break;
            case 39: pop((CalcStack *)&a, &st); r = CalcDivide(a.val, 100.0); break;
            case 40: pop((CalcStack *)&a, &st); r = CalcRound(a.val); break;
            default:
                handled = 0;
                break;
            }
            if (handled) {
                pushitem(&st, &(CalcItem){0, 0, r});
            } else {
                pushitem(&st, &(CalcItem){cur.tag, cur.aux, v});
            }
        }
        if ((signed char)_CalcErr < 0)
            break;
    }
    pop((CalcStack *)&it, &st);
    res = it.val;
    stackdestroy(&st);
    return res;
}

double CalcParser(const char *s)
{
    CalcStack a, b;
    double r;
    strtoin(&a, s);
    intopost(&b, &a);
    r = calpost(&b);
    stackdestroy(&a);
    stackdestroy(&b);
    return r;
}

double FormulationCalcParser(const char *s)
{
    CalcStack a, b;
    double r;
    char *in = (char *)s;
    pCalDspBuf = malloc(0x400);
    pCalBufTmp = malloc(0x400);
    SciConverSort(in, pCalBufTmp);
    strtoin(&a, s);
    intopost(&b, &a);
    r = calpost(&b);
    stackdestroy(&a);
    stackdestroy(&b);
    free(pCalDspBuf);
    free(pCalBufTmp);
    return r;
}
