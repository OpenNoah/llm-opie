/* vlcal.cpp: the expression evaluator and the interpreter for the user's
 * program. */
#include "nk2pub.h"
#include <qobject.h>
#include <qpopupmenu.h>
#include <qstring.h>
#include <qcstring.h>
#include <qtextcodec.h>
#include <qregexp.h>
#include <qapplication.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "nk2skinbutton.h"
#include "vlallbl.h"
#include "vlmath.h"
#ifdef NOAH_HOST_PORT
#define VL_INTERPRETER
#include "../vlhostcheck.h"
#else
#define LINE_BUF 100
#endif
#include "vlcanvasdata.h"


/* The TU's own copy of the shared file-scope picture directory
 * (unused here). Its init runs first in the TU's static init. */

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
    caltree() {}

    int         num;    /* +0 */
    int         level;  /* +4 */
    caltreenode node[500];
};

/* The statement nowzx is executing — 20 B. */
struct zx {
    zx() {}

    int     i0;
    int     idx;        /* +4  myallbl index of the assigned variable */
    QString stmt;       /* +8  "name=expr" */
    QString lhs;        /* +12 */
    QString rhs;        /* +16 */
};

int errortype;          /* @0x725BA0 — runcx's error code */
int errorbh;            /* @0x725BA4 — the failing program */
int errorhs;            /* @0x725BA8 — the failing line */
int runbh;              /* @0x725BAC — the program being run */
caltree myallcaltree;   /* @0x725BB0 (0x3F7A8 B) */
zx myzx;                /* @0x765358 */

int stotree(int n);
int allstotree(char* s);
int alltreecal(const char* str, float* result);
int pancal(QString st, float* result);
int sto01();
int nowzx(QString st);
int jdpd(char* str);
int pd(QString st);


void pantrim(char* s)
{
    /* @0x5A8DC0 (104 B): delete every space in place. */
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
    /* @0x5A8E28 (160 B): does s start with head? Copies strlen(head)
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
    /* @0x5A8EC8 (3732 B): split node n's text into child nodes.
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
    int start, k, cnt, op, depth, len, i, j;
    char buf[500];

    strcpy(s, myallcaltree.node[n].text);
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

    cnt = 0;
    op = '+';
    start = 0;
    depth = 0;
    for (i = 0; s[i] != 0; i++) {
        if (s[i] == '(')
            depth++;
        else if (s[i] == ')')
            depth--;
        else if (i > 0 && (s[i] == '+' || s[i] == '-') && (s[i - 1] == 'e' || s[i - 1] == 'E'))
            ;       /* the sign of an exponent */
        else if ((s[i] == '+' || s[i] == '-') && depth == 0) {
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
            buf[j - start] = 0;
            strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
            myallcaltree.node[myallcaltree.num - 1].op = op;
            op = s[i];
            start = i + 1;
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
        buf[j - start] = 0;
        myallcaltree.node[myallcaltree.num - 1].parent = n;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
        strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
        myallcaltree.node[myallcaltree.num - 1].op = op;
        return 1;
    }

    start = 0;
    depth = 0;
    cnt = 0;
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
            buf[j - start] = 0;
            strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
            myallcaltree.node[myallcaltree.num - 1].op = op;
            op = s[i];
            start = i + 1;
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
        buf[j - start] = 0;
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
        buf[j - 5] = 0;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
        strcpy(myallcaltree.node[myallcaltree.num - 1].text, buf);
        k = j + 1;
        myallcaltree.node[myallcaltree.num - 1].op = 200;
        for (j = k; s[j] != 0; j++)
            buf[j - k] = s[j];
#ifndef __mips__
        if (myallcaltree.num >= 500)
            return 0;
#endif
        myallcaltree.num++;
        myallcaltree.node[myallcaltree.num - 1].parent = n;
        buf[j - k - 1] = 0;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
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
        buf[j - k - 1] = 0;
        myallcaltree.node[myallcaltree.num - 1].level = myallcaltree.level - 1;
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
    /* @0x5A9D5C (156 B): parse s into myallcaltree: node 0 holds s,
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

void renamebl(const QString& oldname, const QString& newname)
{
    /* @0x5A9DF8 (516 B): rename an object's variables. For every
     * variable after "t" whose name has a '.', replace the part before
     * it with newname if it equals oldname. Nothing calls it, so the
     * vendor has no symbol for it; the name is ours. (The live
     * changeBlName @0x46BE60 is in vletablabel.cpp.) */
    int i, k;
    for (i = 1; i < myallbl.num; i++) {
        k = myallbl.b[i].name.find(QChar('.'), 0, TRUE);
        if (k != -1 && myallbl.b[i].name.left(k) == oldname)
            myallbl.b[i].name.replace(0, k, newname);
    }
}

int alltreecal(const char* str, float* result)
{
    /* @0x5A9FFC (3032 B): evaluate str. Walking the nodes from the
     * last one back, each group of consecutive same-level nodes is
     * folded left to right (the first node's value, then op value for
     * the rest; pow for 0x9d) after applying the first node's
     * function code, and the result is written as text into the
     * group's parent. Node 0's text is the answer. Text that is empty
     * or starts with '"' counts as 0. Returns 0 on a domain error:
     * acos/asin of |x| > 1, log/log10 of x <= 1e-100, sqrt of x < 0.
     * In float arithmetic, as in the vendor. The try/catch blocks are
     * the vendor's (its two __cxa_begin_catch pairs): an exception in
     * the calculation returns 0, and one in the toDouble of a group's
     * first node keeps the previous v. Nothing here throws in practice. */
    float v = 0;
    char s[1000];
    QString st;
    char tmp[1000];
    int i, j, k, lv, op;
    int parent = 0;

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
            while (myallcaltree.node[i].level == lv)
                i--;
            j = i + 1;
            for (k = j; myallcaltree.node[k].level == lv && k < myallcaltree.num; k++) {
                if (k == j) {
                    parent = myallcaltree.node[k].parent;
                    st = QTextCodec::codecForName("GBK")->toUnicode(myallcaltree.node[k].text);
                    QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(st);
                    strcpy(tmp, cs.data());
                    if (!(st == "") && tmp[0] != '"') {
                        try {
                            v = st.toDouble();
                        } catch (...) {
                        }
                    } else
                        v = 0;
                    op = myallcaltree.node[j].op;
                    if (op == 0xc9) {
                        /* clock: nothing */
                    } else if (op == 0x96) {
                        v = vlcos(v);
                    } else if (op == 0xa0) {
                        if (fabsf(v) > 1.0f)
                            return 0;
                        v = acosf(v);
                    } else if (op == 0x97) {
                        v = vlsin(v);
                    } else if (op == 0xa1) {
                        if (fabsf(v) > 1.0f)
                            return 0;
                        v = vlasin(v);
                    } else if (op == 0xa2) {
                        v = vltan(v);
                    } else if (op == 0xa3) {
                        v = atanf(v);
                    } else if (op == 0xa4) {
                        if (v == 0)
                            v = 0;
                        else if (v > 0)
                            v = 1;
                        else if (v < 0)
                            v = -1;
                    } else if (op == 0x98) {
                        v = expf(v);
                    } else if (op == 0x99) {
                        v = fabsf(v);
                    } else if (op == 0x9a) {
                        if (v > 1e-100)
                            v = logf(v);
                        else
                            return 0;
                    } else if (op == 0x9b) {
                        if (v > 1e-100)
                            v = log10f(v);
                        else
                            return 0;
                    } else if (op == 0x9e) {
                        v = random((int)v);
                    } else if (op == 0x9c) {
                        if (v >= 0)
                            v = sqrtf(v);
                        else
                            return 0;
                    }
                } else {
                    st = QTextCodec::codecForName("GBK")->toUnicode(myallcaltree.node[k].text);
                    op = myallcaltree.node[k].op;
                    if (op == '+')
                        v = v + st.toDouble();
                    else if (op == '-')
                        v = v - st.toDouble();
                    else if (op == '*')
                        v = v * st.toDouble();
                    else if (op == '/')
                        v = v / st.toDouble();
                    else if (op == 0x9d)
    {
                        float t = st.toDouble();
                        v = pow(v, t);
                    }
                }
            }
            st = QString::number(v);
            QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(st);
            strcpy(myallcaltree.node[parent].text, cs.data());
        }
        st = QTextCodec::codecForName("GBK")->toUnicode(myallcaltree.node[0].text);
        *result = st.toDouble();
        return 1;
    } catch (...) {
        return 0;
    }
}

int pancal(QString st, float* result)
{
    /* @0x5AABD4 (3644 B): evaluate an expression with variables. Each
     * identifier that is not a function name is replaced in the text
     * by its variable's value: |value| < 1e-8 becomes "0.0", and a
     * negative value is wrapped as "(0<value>)". Unknown names are
     * kept. Then alltreecal does the arithmetic. The try/catch around
     * the substitution and the per-branch named QCString are the
     * vendor's: the shared stack slot is what lets GCC merge the two
     * fromUnicode/strcpy tails, as in the vendor.
     *
     * Vendor quirk kept: "log" is tested before "log10". */
    QString name, val;
    char nm[100];
    char s[1000];
    char rest[1000];
    int i, j, k;
    QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(st);
#ifdef NOAH_HOST_PORT
    if (!exprOk(cs.data()))
        return 0;
#define sheadhave funcAt
#endif
#ifdef __mips__
    strcpy(s, cs.data());
#else
    strncpy(s, cs.data(), sizeof(s) - 1);
    s[sizeof(s) - 1] = 0;
#endif
#ifdef __mips__
    for (i = 0; s[i] != 0; i++) {
#else
    for (i = 0; i < (int)strlen(s); i++) {
#endif
        if (i > 0 && (s[i] == 'e' || s[i] == 'E') && (s[i - 1] >= '0' && s[i - 1] <= '9')
            && (s[i + 1] == '+' || s[i + 1] == '-'))
            continue;       /* the sign of an exponent */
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
                            QCString c = QTextCodec::codecForName("GBK")->fromUnicode(val);
                            strcpy(nm, c.data());
                        } else {
                            val = "(0" + val + ")";
                            QCString c = QTextCodec::codecForName("GBK")->fromUnicode(val);
                            strcpy(nm, c.data());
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

int sto01()
{
    /* @0x5ABA10 (832 B): split myzx.stmt at the first '=' into
     * myzx.lhs/rhs. Returns whether lhs names a variable; if so its
     * index goes to myzx.idx. */
    char s[LINE_BUF];
    char lhs[LINE_BUF];
    char rhs[LINE_BUF];
    int i;
    QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(myzx.stmt);
#ifdef NOAH_HOST_PORT
    if (cs.data() == 0 || cs.length() >= TEXT_MAX)
        return 0;
#endif
#ifdef __mips__
    strcpy(s, cs.data());
#else
    strncpy(s, cs.data(), sizeof(s) - 1);
    s[sizeof(s) - 1] = 0;
#endif
    for (i = 0; s[i] != '=' && s[i] != 0; i++)
        lhs[i] = s[i];
    lhs[i] = 0;
#ifdef NOAH_HOST_PORT
    if (s[i] == 0)
        rhs[0] = 0;
    else
#endif
    strcpy(rhs, s + i + 1);
    myzx.lhs = QTextCodec::codecForName("GBK")->toUnicode(lhs);
    myzx.rhs = QTextCodec::codecForName("GBK")->toUnicode(rhs);
    int k = myallbl.nametoindex(myzx.lhs);
    if (k >= 0) {
        myzx.idx = k;
        return 1;
    }
    return 0;
}

int nowzx(QString st)
{
    /* @0x5ABD50 (560 B): execute the assignment st. Returns 0 if the
     * target is not a variable or the expression fails. */
    float f;
    myzx.stmt = st;
    if (sto01()) {
        if (pancal(myzx.rhs, &f)) {
            myallbl.b[myzx.idx].value = QString::number(f);
            return 1;
        }
    }
    return 0;
}

int jdpd(char* str)
{
    /* @0x5ABF80 (1528 B): evaluate one comparison: >=, <=, != (two
     * chars) or >, <, = (one char; '=' means |a - b| < 0.01). Returns
     * 1 or 0, and -1 when a side fails to evaluate. With no operator
     * the result is 0. */
    char s[LINE_BUF];
    char l[LINE_BUF];
    char r[LINE_BUF];
    float a, b;
    int i, j, len, depth, op, ra, rb;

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
            break;
        }
        if (s[i] == '>' || s[i] == '<' || s[i] == '=') {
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
            break;
        }
    }
#ifdef NOAH_HOST_PORT
    if (op == 0)
        return -1;
#endif
    ra = pancal(QTextCodec::codecForName("GBK")->toUnicode(l), &a);
    if (ra == -1)
        return 0;
    if (ra == 0)
        return -1;
    rb = pancal(QTextCodec::codecForName("GBK")->toUnicode(r), &b);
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

int pd(QString st)
{
    /* @0x5AC578 (2224 B): evaluate a condition. Outer parentheses are
     * dropped; without a top-level 和 (and) or 或 (or) it is a
     * single comparison (jdpd). Otherwise the parts are evaluated
     * recursively and combined left to right with no precedence.
     * Returns -1 if any part fails. */
    char s[LINE_BUF];
    int res, j, depth, r, i, flag, len;
    QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(st);
    char t[LINE_BUF];
#ifdef NOAH_HOST_PORT
    if (!exprOk(cs.data()))
        return -1;
#endif
#ifdef __mips__
    strcpy(s, cs.data());
#else
    strncpy(s, cs.data(), sizeof(s) - 1);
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
                    r = pd(QTextCodec::codecForName("GBK")->toUnicode(t));
                    if (r == -1)
                        return -1;
                    res = res && r;
                } else if (flag == 1) {
                    r = pd(QTextCodec::codecForName("GBK")->toUnicode(t));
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
                    r = pd(QTextCodec::codecForName("GBK")->toUnicode(t));
                    if (r == -1)
                        return -1;
                    res = res && r;
                } else if (flag == 1) {
                    r = pd(QTextCodec::codecForName("GBK")->toUnicode(t));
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
        r = pd(QTextCodec::codecForName("GBK")->toUnicode(t));
        if (r == -1)
            return -1;
        res = res && r;
    } else if (flag == 1) {
        r = pd(QTextCodec::codecForName("GBK")->toUnicode(t));
        if (r == -1)
            return -1;
        res = res || r;
    }
    return res;
}

int runcx(int p)
{
    /* @0x5ACE28 (3672 B): run program p (myallcx.c[p]) once. Returns
     * 1, or 0 with errortype/errorbh/errorhs set: 1 = an exception
     * while running a line, 5 = a bad statement, 30/40 = a bad 判断/循环
     * condition, 31/41 = its end label is missing. The skip searches compare whitespace-stripped lines
     * against "结束" + the full label line prefix; the loop's jump back
     * searches unstripped lines for the label without "结束". */
    int k, r, i;
    char s[LINE_BUF];
    char lbl[LINE_BUF];
    char cond[LINE_BUF];
    char tmp[LINE_BUF];
    char head[LINE_BUF];
    QCString cs;

    runbh = p;
#ifdef NOAH_HOST_PORT
    const time_t start = time(0);
#endif
    i = 0;
    while (i < myallcx.c[p].n) {
        memset(s, 0, sizeof(s));
        try {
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
#ifdef __mips__
            strcpy(s, cs.data());
#else
            strncpy(s, cs.data(), sizeof(s) - 1);
            s[sizeof(s) - 1] = 0;
#endif
            pantrim(s);
            if (sheadhave(s, "\xc5\xd0\xb6\xcf")) {
#ifdef NOAH_HOST_PORT
                if (!headOk(s)) {
                    errortype = 30;
                    errorbh = p;
                    errorhs = i;
                    return 0;
                }
#endif
#ifdef __mips__
                for (k = 0; s[k] != ':'; k++)
#else
                for (k = 0; s[k] != ':' && s[k] != 0; k++)
#endif
                    lbl[k] = s[k];
                lbl[k] = 0;
                strcpy(tmp, lbl);
                strcpy(lbl, "\xbd\xe1\xca\xf8");
                strcat(lbl, tmp);
#ifdef __mips__
                while (s[k] != '(')
#else
                while (s[k] != '(' && s[k] != 0)
#endif
                    k++;
                strcpy(cond, s + k + 1);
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
                r = pd(QTextCodec::codecForName("GBK")->toUnicode(cond));
                if (r == -1) {
                    errortype = 30;
                    errorhs = i;
                    errorbh = p;
                    return 0;
                }
                if (r != 1) {
                    while (!sheadhave(QTextCodec::codecForName("GBK")->fromUnicode(
                                          myallcx.c[p].line[i].stripWhiteSpace()).data(), lbl)
                           && i < myallcx.c[p].n)
                        i++;
                    if (i >= myallcx.c[p].n) {
                        errortype = 31;
                        errorhs = i;
                        errorbh = p;
                        return 0;
                    }
                }
            } else if (sheadhave(s, "\xd1\xad\xbb\xb7")) {
#ifdef NOAH_HOST_PORT
                if (!headOk(s)) {
                    errortype = 40;
                    errorbh = p;
                    errorhs = i;
                    return 0;
                }
#endif
#ifdef __mips__
                for (k = 0; s[k] != ':'; k++)
#else
                for (k = 0; s[k] != ':' && s[k] != 0; k++)
#endif
                    lbl[k] = s[k];
                lbl[k] = 0;
                strcpy(tmp, lbl);
                strcpy(lbl, "\xbd\xe1\xca\xf8");
                strcat(lbl, tmp);
#ifdef __mips__
                while (s[k] != '(')
#else
                while (s[k] != '(' && s[k] != 0)
#endif
                    k++;
                strcpy(cond, s + k + 1);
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
                r = pd(QTextCodec::codecForName("GBK")->toUnicode(cond));
                if (r == -1) {
                    errortype = 40;
                    errorbh = p;
                    errorhs = i;
                    return 0;
                }
                if (r != 1) {
                    while (!sheadhave(QTextCodec::codecForName("GBK")->fromUnicode(
                                          myallcx.c[p].line[i].stripWhiteSpace()).data(), lbl)
                           && i < myallcx.c[p].n)
                        i++;
                    if (i >= myallcx.c[p].n) {
                        errortype = 41;
                        errorhs = i;
                        errorbh = p;
                        return 0;
                    }
                }
            } else if (sheadhave(s, "\xbd\xe1\xca\xf8\xc5\xd0\xb6\xcf")) {
                /* nothing */
            } else if (sheadhave(s, "\xbd\xe1\xca\xf8\xd1\xad\xbb\xb7")) {
                strcpy(head, s + 4);
#ifdef NOAH_HOST_PORT
                /* a loop without an end */
                if (time(0) - start > 2) {
                    errortype = 41;
                    errorbh = p;
                    errorhs = i;
                    return 0;
                }
#endif
#ifdef NOAH_HOST_PORT           /* also an indented one */
                while (!sheadhave(QTextCodec::codecForName("GBK")->fromUnicode(
                                      myallcx.c[p].line[i].stripWhiteSpace()).data(), head)
#else
                while (!sheadhave(QTextCodec::codecForName("GBK")->fromUnicode(
                                      myallcx.c[p].line[i]).data(), head)
#endif
                       && i >= 1)
                    i--;
                continue;
            } else {
                if (sheadhave(s, "//") ||
                    sheadhave(s, "\xd7\xa2\xca\xcd") ||
                    sheadhave(s, "\xb2\xa5\xb7\xc5\xc9\xf9\xd2\xf4") ||
                    sheadhave(s, "\xb4\xf2\xbf\xaa") ||
                    sheadhave(s, "\xc9\xc1\xd5\xd5") ||
                    sheadhave(s, "\xbc\xf2\xb5\xa5\xb7\xa2\xc9\xf9") ||
                    sheadhave(s, "\xd4\xdd\xcd\xa3") ||
                    sheadhave(s, "\xcd\xa3\xd6\xb9") ||
                    sheadhave(s, "\xd4\xcb\xd0\xd0") ||
                    sheadhave(s, "\xbc\xcc\xd0\xf8\xd4\xcb\xd0\xd0"))
                    ;
                else if (sheadhave(s, "\xcd\xcb\xb3\xf6")) {
                    qApp->quit();
                    i++;
                    continue;
                }
                else if (s[0] != 0) {
                    if (!nowzx(QTextCodec::codecForName("GBK")->toUnicode(s))) {
                        errortype = 5;
                        errorhs = i;
                        errorbh = p;
                        return 0;
                    }
                    }
            }
        } catch (...) {
            errortype = 1;
            errorbh = p;
            errorhs = i;
            return 0;
        }
        i++;
    }
    return 1;
}
