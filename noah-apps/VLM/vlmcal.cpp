/*
 * vlmcal.cpp — VLM's program interpreter translation unit.
 *
 * The vendor TU at 0x6150c0..0x619b40 holds, in this order: pantrim,
 * sheadhave, stotree, allstotree, alltreecal, change_name_in_mybl,
 * sto01, pancal(const char*), jdpd, pd, pancal(QString), nowzx and
 * runcx, followed by its static init/fini. It is VLE's interpreter
 * (VLE's vlcal.cpp, which this file started from) moved to doubles and
 * char buffers: alltreecal reads node texts with atof and writes the
 * values back with QString::number, pd/jdpd/pancal take the GBK bytes,
 * and runcx works on a copy of the program's lines and also knows the
 * 暂停/停止/运行/继续运行 statements, which drive the main window.
 * VLM's str_bl_to_str is in vlmdraw.cpp, and there is no dingyibl.
 *
 * How a program runs (runcx): each line, stripped of spaces, is
 * dispatched on its keyword. "判断<label>:(cond)" and "循环<label>:(cond)"
 * evaluate cond with pd and, when it is false, skip to the line starting
 * "结束" + the label; "结束循环<label>" jumps back to the loop head.
 * Anything else is an assignment "name=expr" (nowzx). pd splits on 和/或
 * and hands each comparison to jdpd, which evaluates both sides with
 * pancal. pancal substitutes variable values into the text and evaluates
 * it with alltreecal, which parses it into myallcaltree (allstotree/
 * stotree) and folds the tree bottom-up.
 *
 * The string buffers are fixed-size and unchecked, as in the vendor.
 */
#include <qobject.h>
#include <qstring.h>
#include <qcstring.h>
#include <qtextcodec.h>
#include <qapplication.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "vlmkernel.h"
#include "vlmmainwindow.h"
#include "vldeps.h"            /* g_pMainWindow */
#include "vlmath.h"
#ifdef NOAH_HOST_PORT
#define VL_INTERPRETER
#include "../vlhostcheck.h"
#else
#define LINE_BUF 100
#endif

/* The TU's own copy of the shared file-scope picture directory
 * (0x72a68c, unused here). Its init runs first in the TU's static init. */

/* One parsed sub-expression — 520 B. */
struct caltreenode {
    int  i0;            /* +0  (unused) */
    int  parent;        /* +4  the node whose text receives this
                         *     group's value */
    int  level;         /* +8  nesting depth; a group is a run of
                         *     consecutive nodes on one level */
    int  op;            /* +12 '+', '-', '*', '/', or a function code:
                         *     0x96..0xa4, 0xc9 (clock), 200 (geta) */
    int  i16;           /* +16 (unused) */
    char text[500];     /* +20 */
};

struct caltree {
    int         num;    /* +0 */
    int         level;  /* +4 */
    caltreenode node[500];
};

/* The statement nowzx is executing — 20 B. */
struct zx {
    int     i0;
    int     idx;        /* +4  myallbl index of the assigned variable */
    QString stmt;       /* +8  "name=expr" */
    QString lhs;        /* +12 */
    QString rhs;        /* +16 */
};

char maincx[500][VL_LINE_BYTES];  /* @0x6deb70 — program 0's lines, GBK */
int errortype;          /* @0x6eaec0 — runcx's error code */
int errorbh;            /* the failing program */
int errorhs;            /* the failing line */
int runbh;              /* the program being run */
caltree myallcaltree;
zx myzx;

int stotree(int n);
int allstotree(char* s);
int alltreecal(const char* str, double* result);
int pancal(const char* str, double* result);
int pancal(QString st, double* result);
int sto01();
int nowzx(QString st);
int jdpd(char* str);
int pd(const char* str);

void pantrim(char* s)
{
    /* @0x6150c0 (104 B): delete every space in place. */
    int i = 0, j;
    while (s[i] != 0) {
        if (s[i] == ' ') {
            for (j = i; s[j] != 0; j++)
                s[j] = s[j + 1];
        } else {
            i++;
        }
    }
}

bool sheadhave(const char* s, const char* head)
{
    /* @0x615128 (160 B): does s start with head? Copies strlen(head)
     * chars of s into a 20-byte buffer (unchecked) and compares. */
#ifdef NOAH_HOST_PORT           /* s can be shorter than head */
    return s && strncmp(s, head, strlen(head)) == 0;
#endif
    char buf[20];
    int n = strlen(head), i;
    for (i = 0; i < n; i++)
        buf[i] = s[i];
    buf[i] = 0;
    return strcmp(head, buf) == 0;
}

int stotree(int n)
{
    /* @0x6151c8 (3728 B): split node n's text into child nodes.
     * Outer parentheses around the whole text are dropped first. Then
     * the text is split at top-level '+'/'-' (not after 'e'/'E'), or
     * else at top-level '*'/'/': each operand becomes a node on the
     * next level whose op is the operator before it ('+' or '*' for
     * the first). Otherwise a function call "name(arg)" becomes one
     * node holding arg with the function's code; geta(a,b) and
     * pow(a,b) give two nodes. Returns 1 if node n was split.
     *
     * Vendor quirks kept: the closing ')' is dropped by cutting the
     * last char, and an empty argument writes buf[-1]; geta has no
     * return, so it falls into the one-argument tail and adds its
     * second argument once more, as a third node. */
    char s[500];
    char buf[500];
    int len, depth, i, j, k, cnt, start, op;

    strcpy(s, myallcaltree.node[n].text);
    len = strlen(s) - 1;
    if (s[0] == '(' && s[len] == ')') {
        depth = 1;
        for (i = 1; s[i] != 0; i++) {
            if (s[i] == '(')
                depth++;
            else if (s[i] == ')')
                depth--;
            if (depth == 0)
                break;
        }
        if (i == len) {
            for (j = 1; j < i; j++)
                s[j - 1] = s[j];
            s[j - 1] = 0;
        }
    }

    cnt = 0;
    depth = 0;
    start = 0;
    op = '+';
    for (i = 0; s[i] != 0; i++) {
        if (s[i] == '(')
            depth++;
        else if (s[i] == ')')
            depth--;
        else if ((i < 1 || ((s[i] == '+' || s[i] == '-') && s[i - 1] != 'e' && s[i - 1] != 'E'))
                 && (s[i] == '+' || s[i] == '-') && depth == 0) {
            cnt++;
            for (j = start; j < i; j++)
                buf[j - start] = s[j];
#ifndef __mips__
            if (myallcaltree.num >= 500)
                return 0;
#endif
            myallcaltree.num++;
            if (cnt == 1)
                myallcaltree.level++;
            myallcaltree.node[myallcaltree.num - 1].parent = n;
            myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
            buf[i - start] = 0;
            strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
            myallcaltree.node[myallcaltree.num - 1].op = op;
            start = i + 1;
            op = s[i];
        }
    }
    if (cnt > 0) {
        for (j = start; j < i; j++)
            buf[j - start] = s[j];
#ifndef __mips__
        if (myallcaltree.num >= 500)
            return 0;
#endif
        myallcaltree.num++;
        myallcaltree.node[myallcaltree.num - 1].parent = n;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
        buf[i - start] = 0;
        strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
        myallcaltree.node[myallcaltree.num - 1].op = op;
        return 1;
    }

    cnt = 0;
    depth = 0;
    start = 0;
    op = '*';
    for (i = 0; s[i] != 0; i++) {
        if (s[i] == '(')
            depth++;
        else if (s[i] == ')')
            depth--;
        else if ((s[i] == '*' || s[i] == '/') && depth == 0) {
            cnt++;
            for (j = start; j < i; j++)
                buf[j - start] = s[j];
#ifndef __mips__
            if (myallcaltree.num >= 500)
                return 0;
#endif
            myallcaltree.num++;
            if (cnt == 1)
                myallcaltree.level++;
            myallcaltree.node[myallcaltree.num - 1].parent = n;
            myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
            buf[i - start] = 0;
            strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
            myallcaltree.node[myallcaltree.num - 1].op = op;
            start = i + 1;
            op = s[i];
        }
    }
    if (cnt > 0) {
        for (j = start; j < i; j++)
            buf[j - start] = s[j];
#ifndef __mips__
        if (myallcaltree.num >= 500)
            return 0;
#endif
        myallcaltree.num++;
        myallcaltree.node[myallcaltree.num - 1].parent = n;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
        buf[i - start] = 0;
        strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
        myallcaltree.node[myallcaltree.num - 1].op = op;
        return 1;
    }

    if (sheadhave(s, "clock")) {
        k = 6; op = 0xc9;
    } else if (sheadhave(s, "geta")) {
#ifdef NOAH_HOST_PORT
        if (!callOk(s, 5) || !strchr(s, ','))
            return 0;
#endif
        myallcaltree.level++;
        for (j = 5; s[j] != ',' && s[j] != 0; j++)
            buf[j - 5] = s[j];
#ifndef __mips__
        if (myallcaltree.num >= 500)
            return 0;
#endif
        myallcaltree.num++;
        myallcaltree.node[myallcaltree.num - 1].parent = n;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
        buf[j - 5] = 0;
        strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
        myallcaltree.node[myallcaltree.num - 1].op = 200;
        k = j + 1;
        for (j = k; s[j] != 0; j++)
            buf[j - k] = s[j];
#ifndef __mips__
        if (myallcaltree.num >= 500)
            return 0;
#endif
        myallcaltree.num++;
        myallcaltree.node[myallcaltree.num - 1].parent = n;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
        buf[j - k - 1] = 0;
        strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
        myallcaltree.node[myallcaltree.num - 1].op = 200;
        op = 200;
    } else if (sheadhave(s, "cos")) {
        k = 4; op = 0x96;
    } else if (sheadhave(s, "acos")) {
        k = 5; op = 0xa0;
    } else if (sheadhave(s, "arccos")) {
        k = 7; op = 0xa0;
    } else if (sheadhave(s, "sin")) {
        k = 4; op = 0x97;
    } else if (sheadhave(s, "asin")) {
        k = 5; op = 0xa1;
    } else if (sheadhave(s, "arcsin")) {
        k = 7; op = 0xa1;
    } else if (sheadhave(s, "tan")) {
        k = 4; op = 0xa2;
    } else if (sheadhave(s, "tg")) {
        k = 3; op = 0xa2;
    } else if (sheadhave(s, "atan")) {
        k = 5; op = 0xa3;
    } else if (sheadhave(s, "arctan")) {
        k = 7; op = 0xa3;
    } else if (sheadhave(s, "signum")) {
        k = 7; op = 0xa4;
    } else if (sheadhave(s, "fd")) {
        k = 3; op = 0xa4;
    } else if (sheadhave(s, "exp")) {
        k = 4; op = 0x98;
    } else if (sheadhave(s, "fabs")) {
        k = 5; op = 0x99;
    } else if (sheadhave(s, "abs")) {
        k = 4; op = 0x99;
    } else if (sheadhave(s, "log10")) {
        k = 6; op = 0x9b;
    } else if (sheadhave(s, "log")) {
        k = 4; op = 0x9a;
    } else if (sheadhave(s, "random")) {
        k = 7; op = 0x9e;
    } else if (sheadhave(s, "sqrt")) {
        k = 5; op = 0x9c;
    } else if (sheadhave(s, "pow")) {
#ifdef NOAH_HOST_PORT
        if (!callOk(s, 4) || !strchr(s, ','))
            return 0;
#endif
        myallcaltree.level++;
        for (j = 4; s[j] != ',' && s[j] != 0; j++)
            buf[j - 4] = s[j];
#ifndef __mips__
        if (myallcaltree.num >= 500)
            return 0;
#endif
        myallcaltree.num++;
        myallcaltree.node[myallcaltree.num - 1].parent = n;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
        buf[j - 4] = 0;
        strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
        myallcaltree.node[myallcaltree.num - 1].op = 0x9d;
        k = j + 1;
        for (j = k; s[j] != 0; j++)
            buf[j - k] = s[j];
#ifndef __mips__
        if (myallcaltree.num >= 500)
            return 0;
#endif
        myallcaltree.num++;
        myallcaltree.node[myallcaltree.num - 1].parent = n;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
        buf[j - k - 1] = 0;
        strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
        myallcaltree.node[myallcaltree.num - 1].op = 0x9d;
        return 1;
    } else {
        return 0;
    }
#ifdef NOAH_HOST_PORT
    if (op != 200 && !callOk(s, k))
        return 0;
#endif
#ifndef __mips__
    if (k >= (int)strlen(s))
        return 0;
#endif
    myallcaltree.level++;
    for (j = k; s[j] != 0; j++)
        buf[j - k] = s[j];
#ifndef __mips__
    if (myallcaltree.num >= 500)
        return 0;
#endif
    myallcaltree.num++;
    myallcaltree.node[myallcaltree.num - 1].parent = n;
    myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
    buf[j - k - 1] = 0;
    strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
    myallcaltree.node[myallcaltree.num - 1].op = op;
    return 1;
}

int allstotree(char* s)
{
    /* @0x616058 (156 B): parse s into myallcaltree: node 0 holds s,
     * and every node (including the ones stotree appends) is split
     * in turn. */
    int i;
    myallcaltree.num = 0;
    myallcaltree.level = 0;
#ifdef __mips__
    strcpy(myallcaltree.node[0].text, s);
#else
    strncpy(myallcaltree.node[0].text, s, sizeof(myallcaltree.node[0].text) - 1);
#endif
    myallcaltree.level = 1;
    myallcaltree.num++;
    for (i = 0; i < myallcaltree.num; i++) {
#ifdef NOAH_HOST_PORT
        /* room for all the parts of this node */
        int parts = 4;
        for (const char* q = myallcaltree.node[i].text; *q; q++)
            parts += strchr("+-*/", *q) != 0;
        if (myallcaltree.num + parts > 500)
            return -1;
#endif
        stotree(i);
    }
    return 0;
}

int alltreecal(const char* str, double* result)
{
    /* @0x6160f4 (2064 B): evaluate str. Walking the nodes from the
     * last one back, each group of consecutive same-level nodes is
     * folded left to right (the first node's value, then op value for
     * the rest; pow for 0x9d) after applying the first node's
     * function code, and the result is written as text (6 significant
     * digits) into the group's parent. Node 0's text is the answer.
     * The texts are read with atof. Returns 0 on a domain error:
     * acos/asin of |x| > 1, log/log10 of x <= 1e-100, sqrt of x < 0,
     * division by 0. The try/catch is the vendor's (an exception in
     * the calculation returns 0); nothing here throws in practice. */
    QString st;
    char s[1000];
    double v = 0;
    int parent = 0;
    int i, j, k, lv, op;

#ifdef NOAH_HOST_PORT
    if (!exprOk(str))
        return 0;
    strcpy(s, str);
    if (allstotree(s) != 0)
        return 0;
#else
#ifdef __mips__
    strcpy(s, str);
#else
    strncpy(s, str, sizeof(s) - 1);
    s[sizeof(s) - 1] = 0;
#endif
    allstotree(s);
#endif
    try {
        i = myallcaltree.num - 1;
        while (i > 0) {
            lv = myallcaltree.node[i].level;
            do
                i--;
            while (myallcaltree.node[i].level == lv);
            j = i + 1;
            for (k = j; myallcaltree.node[k].level == lv && k < myallcaltree.num; k++) {
                if (k == j) {
                    parent = myallcaltree.node[k].parent;
                    v = atof(myallcaltree.node[k].text);
                    op = myallcaltree.node[j].op;
                    if (op == 0xc9) {
                        /* clock: nothing */
                    } else if (op == 0x96) {
                        v = vlcos(v);
                    } else if (op == 0xa0) {
                        if (fabs(v) > 1.0)
                            return 0;
                        v = acos(v);
                    } else if (op == 0x97) {
                        v = vlsin(v);
                    } else if (op == 0xa1) {
                        if (fabs(v) > 1.0)
                            return 0;
                        v = vlasin(v);
                    } else if (op == 0xa2) {
                        v = vltan(v);
                    } else if (op == 0xa3) {
                        v = atan(v);
                    } else if (op == 0xa4) {
                        if (v == 0)
                            v = 0;
                        else if (v > 0)
                            v = 1;
                        else if (v < 0)
                            v = -1;
                    } else if (op == 0x98) {
                        v = exp(v);
                    } else if (op == 0x99) {
                        v = fabs(v);
                    } else if (op == 0x9a) {
                        if (v > 1e-100)
                            v = log(v);
                        else
                            return 0;
                    } else if (op == 0x9b) {
                        if (v > 1e-100)
                            v = log10(v);
                        else
                            return 0;
                    } else if (op == 0x9e) {
                        v = random((int)v);
                    } else if (op == 0x9c) {
                        if (v >= 0)
                            v = sqrt(v);
                        else
                            return 0;
                    }
                } else {
                    double w = atof(myallcaltree.node[k].text);
                    op = myallcaltree.node[k].op;
                    if (op == '+')
                        v = v + w;
                    else if (op == '-')
                        v = v - w;
                    else if (op == '*')
                        v = v * w;
                    else if (op == '/') {
                        if (w == 0)
                            return 0;
                        v = v / w;
                    } else if (op == 0x9d)
                        v = pow(v, w);
                }
            }
            st = QString::number(v);
            strcpy(myallcaltree.node[parent].text, st.latin1());
        }
        *result = atof(myallcaltree.node[0].text);
        return 1;
    } catch (...) {
        return 0;
    }
}

void change_name_in_mybl(QString& oldname, QString& newname)
{
    /* @0x616904 (516 B): rename an object's variables. For every
     * variable after "t" whose name has a '.', replace the part before
     * it with newname if it equals oldname. */
    int i, k;
    for (i = 1; i < myallbl.num; i++) {
        k = myallbl.b[i].name.find(QChar('.'), 0, TRUE);
        if (k != -1 && myallbl.b[i].name.left(k) == oldname)
            myallbl.b[i].name.replace(0, k, newname);
    }
}

int sto01()
{
    /* @0x616b08 (900 B): split myzx.stmt at the first '=' into
     * myzx.lhs/rhs (with no '=', all of it is lhs). Returns whether lhs
     * names a variable; if so its index goes to myzx.idx. */
    int k = myzx.stmt.find(QChar('='), 0, TRUE);
    if (k < 0) {
        myzx.lhs = myzx.stmt;
        myzx.rhs = "";
    } else if (k == 0) {
        myzx.lhs = "";
        myzx.rhs = myzx.stmt;
    } else {
        myzx.lhs = myzx.stmt.left(k);
        myzx.rhs = myzx.stmt.right(myzx.stmt.length() - k - 1);
    }
    k = myallbl.nametoindex(myzx.lhs);
    if (k >= 0) {
        myzx.idx = k;
        return 1;
    }
    return 0;
}

int pancal(const char* str, double* result)
{
    /* @0x616e8c (3660 B): evaluate an expression with variables. Each
     * identifier that is not a function name is replaced in the text
     * by its variable's value: |value| < 1e-8 becomes "0.0", and a
     * negative value is wrapped as "(0<value>)". Unknown names are
     * kept. Then alltreecal does the arithmetic. The try/catch around
     * the substitution is the vendor's.
     *
     * Vendor quirk kept: "log" is tested before "log10". */
    QString name, val;
    char nm[100];
    char s[1000];
    char rest[1000];
    int i, j, k;
#ifdef NOAH_HOST_PORT
    if (!exprOk(str))
        return 0;
#define sheadhave funcAt
#endif
#ifdef __mips__
    strcpy(s, str);
#else
    strncpy(s, str, sizeof(s) - 1);
    s[sizeof(s) - 1] = 0;
#endif
#ifdef __mips__
    for (i = 0; s[i] != 0; i++) {
#else
    for (i = 0; i < (int)strlen(s); i++) {
#endif
        if (i > 0 && (s[i] == 'e' || s[i] == 'E') && (s[i - 1] >= '0' && s[i - 1] <= '9')
            && (s[i + 1] == '+' || s[i + 1] == '-'))
            i++;
        if (!(s[i] >= '0' && s[i] <= '9') && s[i] != '>' && s[i] != '<' && s[i] != '='
            && s[i] != ',' && s[i] != '.' && s[i] != '+' && s[i] != '-' && s[i] != '*'
            && s[i] != '/' && s[i] != '(' && s[i] != ')' && s[i] != ' ') {
            if (sheadhave(s + i, "clock")) i += 5;
            else if (sheadhave(s + i, "geta")) i += 4;
            else if (sheadhave(s + i, "cos")) i += 3;
            else if (sheadhave(s + i, "acos")) i += 4;
            else if (sheadhave(s + i, "arccos")) i += 6;
            else if (sheadhave(s + i, "sin")) i += 3;
            else if (sheadhave(s + i, "asin")) i += 4;
            else if (sheadhave(s + i, "arcsin")) i += 6;
            else if (sheadhave(s + i, "tan")) i += 3;
            else if (sheadhave(s + i, "tg")) i += 2;
            else if (sheadhave(s + i, "atan")) i += 4;
            else if (sheadhave(s + i, "arctan")) i += 6;
            else if (sheadhave(s + i, "signum")) i += 6;
            else if (sheadhave(s + i, "fd")) i += 2;
            else if (sheadhave(s + i, "pd")) i += 2;
            else if (sheadhave(s + i, "exp")) i += 3;
            else if (sheadhave(s + i, "fabs")) i += 4;
            else if (sheadhave(s + i, "abs")) i += 3;
            else if (sheadhave(s + i, "log")) i += 3;
            else if (sheadhave(s + i, "log10")) i += 5;
            else if (sheadhave(s + i, "random")) i += 6;
            else if (sheadhave(s + i, "sqrt")) i += 4;
            else if (sheadhave(s + i, "pow")) i += 3;
            else {
                for (j = 0; s[i + j] != '>' && s[i + j] != '<' && s[i + j] != '='
                     && s[i + j] != ',' && s[i + j] != '+' && s[i + j] != '-'
                     && s[i + j] != '*' && s[i + j] != '/' && s[i + j] != '('
#ifdef __mips__
                     && s[i + j] != ')' && s[i + j] != ' ' && s[i + j] != 0; j++)
#else
                     && s[i + j] != ')' && s[i + j] != ' ' && s[i + j] != 0 &&  j < 99; j++)
#endif
                    nm[j] = s[i + j];
                nm[j] = 0;
                name = QTextCodec::codecForName("GBK")->toUnicode(nm);
                k = myallbl.nametoindex(name);
                if (k != -1) {
                    val = myallbl.b[k].value;
#ifdef NOAH_HOST_PORT
                    if (val.length() > 40)
                        return 0;
#endif
                    try {
                        if (fabs(val.toDouble()) < 1e-08)
                            val = "0.0";
                        if (val.toDouble() >= 0) {
                            strcpy(nm, val.latin1());
                        } else {        /* (vendor: also for NaN) */
                            val = "(0" + val + ")";
                            strcpy(nm, val.latin1());
                        }
                    } catch (...) {
                    }
                }
                strcpy(rest, s + i + j);
                s[i] = 0;
                strcat(s, nm);
                strcat(s, rest);
#ifdef NOAH_HOST_PORT
                /* go on behind the value: "inf" can hold a variable's name,
                 * for ever; and a part of an unknown name is no variable */
                if (strlen(s) >= TEXT_MAX)
                    return 0;
                i += (int)strlen(nm) - 1;
#endif
            }
        }
    }
#ifdef NOAH_HOST_PORT
#undef sheadhave
#endif
    return alltreecal(s, result);
}

int jdpd(char* str)
{
    /* @0x617cd8 (1200 B): evaluate one comparison: >=, <=, != (two
     * chars) or >, <, = (one char; '=' means |a - b| < 0.01). Returns
     * 1 or 0, and -1 when a side fails to evaluate. With no operator
     * the result is 0. */
    char s[LINE_BUF];
    char l[LINE_BUF];
    char r[LINE_BUF];
    double a, b;
    int len, depth, i, j, op, ra, rb;

#ifdef NOAH_HOST_PORT
    if (!exprOk(str))
        return -1;
#endif
#ifdef __mips__
    strcpy(s, str);
#else
    strncpy(s, str, sizeof(s) - 1);
    s[sizeof(s) - 1] = 0;
#endif
    len = strlen(s);
    if (s[0] == '(' && s[len - 1] == ')') {
        depth = 1;
        for (i = 1; s[i] != 0; i++) {
            if (s[i] == '(')
                depth++;
            else if (s[i] == ')')
                depth--;
            if (depth == 0)
                break;
        }
        if (i == len - 1) {
            for (j = 1; j < i; j++)
                s[j - 1] = s[j];
            s[j - 1] = 0;
        }
    }
    op = 0;
    for (i = 0; s[i] != 0; i++) {
        if (s[i + 1] == '=' && (s[i] == '>' || s[i] == '<' || s[i] == '!')) {
            for (j = 0; j < i; j++)
                l[j] = s[j];
            l[j] = 0;
            strcpy(r, s + i + 2);
            if (s[i] == '>')
                op = 4;
            else if (s[i] == '<')
                op = 5;
            else if (s[i] == '!')
                op = 6;
            else
                op = 0;
            break;
        } else if (s[i] == '>' || s[i] == '<' || s[i] == '=') {
            for (j = 0; j < i; j++)
                l[j] = s[j];
            l[j] = 0;
            for (j = i + 1; s[j] != 0; j++)
                r[j - i - 1] = s[j];
            r[j - i - 1] = 0;
            if (s[i] == '>')
                op = 1;
            else if (s[i] == '<')
                op = 2;
            else if (s[i] == '=')
                op = 3;
            else
                op = 0;
            break;
        }
    }
#ifdef NOAH_HOST_PORT
    if (op == 0)
        return -1;
#endif
    ra = pancal(l, &a);
    if (ra == -1)
        return 0;
    if (ra == 0)
        return -1;
    rb = pancal(r, &b);
    if (rb == -1)
        return 0;
    if (rb == 0)
        return -1;
    if (op == 1)
        return a > b;
    if (op == 2)
        return a < b;
    if (op == 3)
        return fabs(a - b) < 0.01;
    if (op == 4)
        return a >= b;
    if (op == 5)
        return a <= b;
    if (op == 6)
        return a != b;
    return 0;
}

int pd(const char* str)
{
    /* @0x618188 (1116 B): evaluate a condition. Outer parentheses are
     * dropped; without a top-level 和 (and) or 或 (or) it is a
     * single comparison (jdpd). Otherwise the parts are evaluated
     * recursively and combined left to right with no precedence.
     * Returns -1 if any part fails. */
    char s[LINE_BUF];
    char t[LINE_BUF];
    int len, depth, i, j, res, r, flag;
#ifdef NOAH_HOST_PORT
    if (!exprOk(str))
        return -1;
#endif
#ifdef __mips__
    strcpy(s, str);
#else
    strncpy(s, str, sizeof(s) - 1);
    s[sizeof(s) - 1] = 0;
#endif
    len = strlen(s);
    if (s[0] == '(' && s[len - 1] == ')') {
        depth = 1;
        for (i = 1; s[i] != 0; i++) {
            if (s[i] == '(')
                depth++;
            else if (s[i] == ')')
                depth--;
            if (depth == 0)
                break;
        }
        if (i == len - 1) {
            for (j = 1; j < i; j++)
                s[j - 1] = s[j];
            s[j - 1] = 0;
        }
    }
    for (i = 0; s[i] != 0; i++)
        if (sheadhave(s + i, "\xba\xcd") || sheadhave(s + i, "\xbb\xf2"))
            break;
    if (s[i] == 0)
        return jdpd(s);

    res = 1;
    flag = 0;
    depth = 0;
    j = 0;
    for (i = 0; s[i] != 0; i++) {
        if (s[i] == '(')
            depth++;
        else if (s[i] == ')')
            depth--;
        t[j++] = s[i];
        if (depth == 0) {
            if (sheadhave(s + i, "\xba\xcd")) {
                t[j - 1] = 0;
                if (flag == 0) {
                    r = pd(t);
                    if (r == -1)
                        return -1;
                    res = res && r;
                } else if (flag == 1) {
                    r = pd(t);
                    if (r == -1)
                        return -1;
                    res = res || r;
                }
                i++;
                j = 0;
                flag = 0;
            }
            if (sheadhave(s + i, "\xbb\xf2")) {
                t[j - 1] = 0;
                if (flag == 0) {
                    r = pd(t);
                    if (r == -1)
                        return -1;
                    res = res && r;
                } else if (flag == 1) {
                    r = pd(t);
                    if (r == -1)
                        return -1;
                    res = res || r;
                }
                i++;
                j = 0;
                flag = 1;
            }
        }
    }
    t[j] = 0;
    if (flag == 0) {
        r = pd(t);
        if (r == -1)
            return -1;
        res = res && r;
    } else if (flag == 1) {
        r = pd(t);
        if (r == -1)
            return -1;
        res = res || r;
    }
    return res;
}

int pancal(QString st, double* result)
{
    /* @0x6185e4 (244 B): pancal on the GBK bytes of st. */
    return pancal(QTextCodec::codecForName("GBK")->fromUnicode(st).data(), result);
}

int nowzx(QString st)
{
    /* @0x6186d8 (552 B): execute the assignment st. Returns 0 if the
     * target is not a variable or the expression fails. */
    double f;
    myzx.stmt = st;
    if (sto01()) {
        if (pancal(myzx.rhs, &f)) {
            myallbl.b[myzx.idx].value = QString::number(f);
            return 1;
        }
    }
    return 0;
}

int runcx(int p)
{
    /* @0x618900 (3268 B): run program p (myallcx.c[p]) once, on a copy
     * of its lines (program 0's GBK lines are kept in maincx). Returns
     * 1, or 0 with errortype/errorbh/errorhs set: 1 = an exception, 5 =
     * a bad statement, 30/40 = a bad 判断/循环 condition, 31/41 = its end
     * label is missing. Each line is stripped of spaces when it is
     * reached; the skip compares lines against "结束" + the label part
     * of the line, and 结束循环 jumps back to the line starting with the
     * rest of its own text. 暂停 and 停止 (while running) pause or stop
     * the experiment and end the program; 运行/继续运行 start it (not
     * from program 0); 退出 quits the application.
     *
     * Vendor quirk kept: 判断 hands its condition to pd with the closing
     * ')' still on it (循环 cuts it off); atof stops at it, so a plain
     * comparison still works. */
    char lbl[LINE_BUF];
    char cond[LINE_BUF];
    char tmp[LINE_BUF];
    char head[LINE_BUF];
#ifdef NOAH_HOST_PORT
    static char lines[500][LINE_BUF];
#else
    char lines[500][100];
#endif
    int i, k, r;

    errortype = 0;
    if (myallcx.c[p].n < 1)
        return 1;
#ifdef NOAH_HOST_PORT
    if (myallcx.c[p].n > 500)
        myallcx.c[p].n = 500;
#endif
    QCString cs;
    runbh = p;
#ifdef NOAH_HOST_PORT
    const time_t start = time(0);
#endif
    try {
        if (p == 0) {
#ifdef NOAH_HOST_PORT
            memcpy(lines, maincx, sizeof lines[0] * myallcx.c[p].n);
#else
            memcpy(lines, maincx, sizeof lines);
#endif
        } else {
            for (i = 0; i < myallcx.c[p].n; i++) {
                memset(lines[i], 0, sizeof lines[i]);
                cs = QTextCodec::codecForName("GBK")->fromUnicode(myallcx.c[p].line[i]);
#ifdef NOAH_HOST_PORT
                if (cs.length() >= TEXT_MAX) {
                    errortype = 5;
                    errorbh = p;
                    errorhs = i;
                    return 0;
                }
                if (cs.data())
#endif
                strcpy(lines[i], cs.data());
            }
        }
        i = 0;
        while (i < myallcx.c[p].n) {
            pantrim(lines[i]);
            if (sheadhave(lines[i], "\xc5\xd0\xb6\xcf")) {                 /* 判断 */
#ifdef NOAH_HOST_PORT
                if (!headOk(lines[i])) {
                    errortype = 30;
                    errorbh = p;
                    errorhs = i;
                    return 0;
                }
#endif
                for (k = 0; lines[i][k] != ':'; k++)
                    lbl[k] = lines[i][k];
                lbl[k] = 0;
                strcpy(tmp, lbl);
                strcpy(lbl, "\xbd\xe1\xca\xf8");                    /* 结束 */
                strcat(lbl, tmp);
                while (lines[i][k] != '(')
                    k++;
                strcpy(cond, lines[i] + k + 1);
                for (k = 0; cond[k] != 0; k++)
                    ;
                do {
                    cond[k] = 0;
                    k--;
#ifdef __mips__
                } while (cond[k] != ')');
#else
                } while (k > 0 && cond[k] != ')');
                if (k < 0)
                    k = 0;
#endif
#ifdef NOAH_HOST_PORT
                cond[k] = 0;            /* the closing bracket, as in the loop below */
#endif
                r = pd(cond);
                if (r == -1) {
                    errortype = 30;
                    errorbh = p;
                    errorhs = i;
                    return 0;
                }
                if (r != 1) {
                    while (!sheadhave(lines[i], lbl)) {
                        i++;
                        if (i >= myallcx.c[p].n)
                            break;
                    }
                    if (i >= myallcx.c[p].n) {
                        errortype = 31;
                        errorbh = p;
                        errorhs = i;
                        return 0;
                    }
                }
            } else if (sheadhave(lines[i], "\xd1\xad\xbb\xb7")) {          /* 循环 */
#ifdef NOAH_HOST_PORT
                if (!headOk(lines[i])) {
                    errortype = 40;
                    errorbh = p;
                    errorhs = i;
                    return 0;
                }
#endif
                for (k = 0; lines[i][k] != ':'; k++)
                    lbl[k] = lines[i][k];
                lbl[k] = 0;
                strcpy(tmp, lbl);
                strcpy(lbl, "\xbd\xe1\xca\xf8");
                strcat(lbl, tmp);
                while (lines[i][k] != '(')
                    k++;
                strcpy(cond, lines[i] + k + 1);
                for (k = 0; cond[k] != 0; k++)
                    ;
                do {
                    cond[k] = 0;
                    k--;
#ifdef __mips__
                } while (cond[k] != ')');
#else
                } while (k > 0 && cond[k] != ')');
                if (k < 0)
                    k = 0;
#endif
                cond[k] = 0;
                r = pd(cond);
                if (r == -1) {
                    errortype = 40;
                    errorbh = p;
                    errorhs = i;
                    return 0;
                }
                if (r != 1) {
                    while (!sheadhave(lines[i], lbl)) {
                        i++;
                        if (i >= myallcx.c[p].n)
                            break;
                    }
                    if (i >= myallcx.c[p].n) {
                        errortype = 41;
                        errorbh = p;
                        errorhs = i;
                        return 0;
                    }
                }
            } else if (sheadhave(lines[i], "\xbd\xe1\xca\xf8\xc5\xd0\xb6\xcf")) {   /* 结束判断 */
                /* nothing */
            } else if (sheadhave(lines[i], "\xbd\xe1\xca\xf8\xd1\xad\xbb\xb7")) {   /* 结束循环 */
                strcpy(head, lines[i] + 4);
#ifdef NOAH_HOST_PORT
                /* a loop without an end */
                if (time(0) - start > 2) {
                    errortype = 41;
                    errorbh = p;
                    errorhs = i;
                    return 0;
                }
#endif
                while (!sheadhave(lines[i], head) && i > 0)
                    i--;
                continue;
            } else if (sheadhave(lines[i], "//")) {
                /* a comment */
            } else if (sheadhave(lines[i], "\xd4\xdd\xcd\xa3")) {          /* 暂停 */
                if (start_key) {
                    if (g_pMainWindow)
                        g_pMainWindow->pause();
                    return 1;
                }
            } else if (sheadhave(lines[i], "\xcd\xa3\xd6\xb9")) {          /* 停止 */
                if (start_key) {
                    if (g_pMainWindow)
                        g_pMainWindow->stop();
                    return 1;
                }
            } else if (sheadhave(lines[i], "\xd4\xcb\xd0\xd0")                /* 运行 */
                       || sheadhave(lines[i], "\xbc\xcc\xd0\xf8\xd4\xcb\xd0\xd0")) {   /* 继续运行 */
                if (p != 0 && g_pMainWindow)
                    g_pMainWindow->play();
            } else if (sheadhave(lines[i], "\xcd\xcb\xb3\xf6")) {          /* 退出 */
                qApp->quit();
            } else if (lines[i][0] != 0) {
                if (!nowzx(QTextCodec::codecForName("GBK")->toUnicode(lines[i]))) {
                    errortype = 5;
                    errorbh = p;
                    errorhs = i;
                    return 0;
                }
            }
            i++;
        }
    } catch (...) {
        errortype = 1;
        errorbh = p;
        errorhs = i;
        return 0;
    }
    return 1;
}
