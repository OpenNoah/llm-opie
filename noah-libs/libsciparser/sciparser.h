/*
 * libsciparser.so: SciCal expression parser and number formatter (NP1501).
 *
 * Exported globals are used by libscical.so (NEEDED libsciparser.so, unversioned).
 * Names and types follow the vendor's use from libscical; "RE:" marks a guess.
 */
#ifndef SCIPARSER_H
#define SCIPARSER_H

#ifdef __cplusplus
extern "C" {
#endif

/* Calculator state shared with the UI (libscical). RE: meanings from the UI code. */
extern int iCalTm;
extern double fCalMNum;
extern int iShift;
extern int iCalOpIndex;
extern int iCalInv;
extern int iCalCurKey;
extern int iCalSort;
extern int iCalHyp;
extern int iCalState;
extern int iCalType;
extern char iCalMState;
extern double iResult;
extern int IsResult;
extern double fCalEquOpd;
extern char *pCalBufTmp;
extern char *pCalDspBuf;
extern char _CalcErr;

/* Operator stack (linked list). RE: layout from push/pop/stackinit. */
typedef struct CalcNode {
    int tag;
    int aux;
    double val;
    struct CalcNode *prev;
    struct CalcNode *next;
} CalcNode;

typedef struct CalcStack {
    CalcNode *head;
    CalcNode *tail;
} CalcStack;

void push(CalcStack *s, void *unused, int w0, int w1, int w2, int w3);
CalcStack *pop(CalcStack *out, CalcStack *s);
CalcStack *pop_front(CalcStack *out, CalcStack *s);
void stackinit(CalcStack *s);
void stackdestroy(CalcStack *s);
int strtoop(const char *s, const char **consumed);
CalcStack *strtoin(CalcStack *out, const char *s);
double calpost(CalcStack *s);
CalcStack *intopost(CalcStack *out, CalcStack *in);
double CalcParser(const char *s);
double FormulationCalcParser(const char *s);
void SciConverSort(char *in, char *out);
int CalcGetLastError(void);

void CalcSetTrigMode(char m);
char CalcGetTrigMode(void);
void CalcSetDispMode(char m);
char CalcGetDispMode(void);
void CalcSetSignif(unsigned char p);
char CalcGetSignif(void);
void CalcSetSep(char p);
/* Hard-float o32: x is in $f12; $a0 and $a1 are ignored by the vendor; out is in $a2 (the
 * third integer argument). Callers pass (x, 0, 0, out). */
void CalcDouble2Str(double x, int unused_a0, int unused_a1, char *out);
double CalcStr2Double(const char *s);

double CalcPercent(double x);
double CalcRound(double x);
double CalcNeg(double x);
double CalcInverse(double x);
double CalcCube(double x);
int CalcParamOk(double a, double b);
double CalcDeg(double x);
double CalcSquare(double x);
double CalcMod(double a, double b);
double CalcDivide(double a, double b);
double CalcMultiply(double a, double b);
double CalcPlus(double a, double b);
double CalcMinus(double a, double b);
double CalcLog10(double x);
double CalcLog(double x);
double CalcLogY(double a, double b);
double CalcExp(double x);
double CalcExp10(double x);
double CalcExpY(double a, double b);
double CalcExp1Y(double a, double b);
double CalcFact(double x, int u2, int u3);
int factorial(void);
double CalcCbrt(double x);
double CalcHypot(double a, double b);
double CalcAtanh(double x);
double CalcAcosh(double x);
double CalcAsinh(double x);
double CalcTanh(double x);
double CalcCosh(double x);
double CalcSinh(double x);
double CalcAtan(double x);
double CalcAcos(double x);
double CalcAsin(double x);
double CalcTan(double x);
double CalcCos(double x);
double CalcSin(double x);
double CalcSqrt(double x);

#ifdef __cplusplus
}
#endif

#endif
