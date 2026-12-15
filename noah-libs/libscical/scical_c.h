/*
 * C-level SciCal interface of libscical.so (the vendor functions and data that are not
 * members of the NK2 classes). Plain vendor names have C linkage; the mangled vendor names
 * (exported as _Z...) have C++ linkage and are declared only for C++ translation units.
 */
#ifndef SCICAL_C_H
#define SCICAL_C_H

#include "../libsciparser/sciparser.h"

/* Parser operator block (RE: fields from CalParamInit and the operator handlers). */
struct CalOpCur {
    double val;
    int tagA;   /* operator code (0x16..0x2d; 0x2e = end/equal) */
    int tagB;   /* priority */
};

#ifdef __cplusplus
extern "C" {
#endif

extern struct CalOpCur sCalOp[5];       /* operator stack: 5 x 16 bytes (RE: depth) */
extern struct CalOpCur sCalCurOp;
extern int formula[360];                /* 72 token records of 20 bytes (RE: type, text, extra) */
extern char *tempBuffer;
extern char *pCalHelpData;

void CalParamInit(void);
void FormulaInit(void);
void FormulaButton(int key);
void InitDspBuf(double x);
double GetInput(void);
void CalButton(unsigned int key);
void CalDOpr(int prio, int op);
void CalSOpr(int p, int key);
void CalEqual(void);
int LastType(void);
short CalKeyTransC(int key);
short CalKeyTransS(int key);
double CalcStr2Double2(char *s);
double CalcStr2Double8(char *s);
double CalcStr2Double16(char *s);
/* Hard-float o32: x in $f12, $a0/$a1 unused, out in $a2 (callers pass 0, 0, out). */
void CalcDouble2Str2(double x, int unused_a0, int unused_a1, char *out);
void CalcDouble2Str8(double x, int unused_a0, int unused_a1, char *out);
void CalcDouble2Str16(double x, int unused_a0, int unused_a1, char *out);

void scical_set_TrigMode(void);
void scical_wm_create(void);
void scical_wm_create_init(void);
void scical_WM_NOTIFY_PARM_ID_MENU_NUM(int sort);
void wm_delete_process(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
/* C++ linkage (the vendor names are mangled; used by the Qt-side sources). */
void scical_key_process_program(int key);
void scical_wm_create_without_clrMr(void);
void scical_wm_keyup(void);
void scical_icon_display(void);
void wm_terminate_process(void);
void help_key_process(void);
void vk_escape_process(void);
void CalTry9588(void);
int ns_CalcSearch(char *a, char *b, char *c, char *d);
int ScicalProgram(int argc, char **argv);
#endif

#endif
