/* vlccal.cpp: the interpreter of the experiments' programs (scripts). As in the other laboratories, but in
 * doubles.
 *
 * runcx runs the lines of a program: "判断<label>:(cond)" and "循环<label>:(cond)" evaluate cond with pd and, when
 * it is false, skip to the line that starts with "结束" + that label; "结束循环<label>" goes back to the loop's head.
 * Everything else is an assignment "name=expr" (nowzx). pd takes 和/或 apart, jdpd evaluates one comparison. pancal
 * puts the variables' values into the text, alltreecal takes it apart into myallcaltree and calculates that from
 * the end. The buffers have fixed sizes and are not checked, as in the vendor program. */

#include <iostream>
#include "vlallbl.h"
#include "vlcpub.h"
#include "vlcdata.h"
#include "vlcdefs.h"
#include "vlcmainwindow.h"
#include "vldeps.h"
#include "vlmath.h"

#include <math.h>
#include <qapplication.h>
#include <qcstring.h>
#include <qregexp.h>
#include <qstring.h>
#include <qtextcodec.h>
#include <stdlib.h>
#include <string.h>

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

caltree myallcaltree;
zx myzx;
extern int runbh;    /* vlcmodel.cpp */

int stotree(int n);
int allstotree(char* s);
int alltreecal(const char* str, double* result);
int pancal(const QString& st, double* result);
int sto01();
int nowzx(const QString& st);
int jdpd(char* str);
int pd(QString st);

/* Nobody calls it here; the name is VLM's. Deletes every space. */
void pantrim(char* s)
{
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

#ifdef NOAH_HOST_PORT
/* What the vendor does not check: the length of a text for the buffers, the
 * brackets, a text without the expected characters. Any of it ended in a hang
 * or a crash; here it is an error of the program's line. */
#include <time.h>
#define TEXT_MAX 480
#define LINE_BUF 1000

static bool exprOk(const char* s)
{
    int depth = 0, n = 0, ops = 0;
    for (; s[n] != 0; n++) {
        if (s[n] == '(')
            depth++;
        else if (s[n] == ')' && --depth < 0)
            return false;
        if (strchr("+-*/,(", s[n]))
            ops++;
    }
    return depth == 0 && n < TEXT_MAX && ops < 200;
}

/* A call whose arguments start at k: name(...) */
static bool callOk(const char* s, int k)
{
    const int n = strlen(s);
    return n > k && s[k - 1] == '(' && s[n - 1] == ')';
}

/* 判断1:(...), 循环1:(...) */
static bool headOk(const char* s)
{
    const char* p = strchr(s, ':');
    p = p ? strchr(p, '(') : 0;
    return p && strchr(p, ')');
}
#else
#define LINE_BUF 100
#endif

/* Does s start with head? */
bool sheadhave(const char* s, const char* head)
{
#ifdef NOAH_HOST_PORT
    if (s == 0)
        return false;
#endif
    int n = strlen(head);
    for (int i = 0; i < n; i++) {
        if (s[i] != head[i])
            return false;
    }
    return true;
}

/* Takes node n apart into nodes of the next level: at + and - outside of parentheses (not the sign of an exponent),
 * else at * and /, else a function call. Vendor quirks: the last parenthesis is dropped as the last character;
 * geta(a,b) enters its second argument twice. */
int stotree(int n)
{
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

/* Takes the expression s apart into myallcaltree. */
int allstotree(char* s)
{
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
#ifdef NOAH_HOST_PORT           /* room for all the parts of this node */
        int parts = 4;
        for (const char* p = myallcaltree.node[i].text; *p; p++)
            parts += strchr("+-*/", *p) != 0;
        if (myallcaltree.num + parts > 500)
            return -1;
#endif
        stotree(i);
    }
    return 0;
}

/* Splits myzx.stmt at the first = into lhs and rhs; 1 if lhs is a variable, then myzx.idx is its index. */
int sto01()
{
    int k = myzx.stmt.find('=');
    if (k >= 0) {
        myzx.lhs = myzx.stmt.left(k);
        myzx.rhs = myzx.stmt.right(myzx.stmt.length() - k - 1);
    } else {
        myzx.lhs = myzx.stmt;
        myzx.rhs = "";
    }
    k = myallbl.nametoindex(myzx.lhs);
    if (k >= 0) {
        myzx.idx = k;
        return 1;
    }
    return 0;
}

/* Nobody calls it; name ours, as in VLE. Renames an object's variables: the part before the '.' of every name. */
void renamebl(const QString& oldname, const QString& newname)
{
    int i, k;
    for (i = 1; i < myallbl.num; i++) {
        k = myallbl.b[i].name.find(QChar('.'), 0, TRUE);
        if (k != -1 && myallbl.b[i].name.left(k) == oldname)
            myallbl.b[i].name.replace(0, k, newname);
    }
}

/* Calculates the expression str; 0 if a function is not defined there. */
int alltreecal(const char* str, double* result)
{
    double v = 0;
    char s[1000];
    QString st;
    char tmp[1000];
    int i, j, k, lv, op;
    int parent = 0;

    try {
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

                        v = pow(v, st.toDouble());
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

/* Calculates an expression with variables. A negative value goes in as (0-x). Vendor quirk: log is found before
 * log10. */
int pancal(const QString& st, double* result)
{
    QString name, val;
    char nm[100];
    char s[1000];
    char rest[1000];
    int i, j, k;
    QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(st);
#ifdef NOAH_HOST_PORT
    if (cs.data() == 0 || !exprOk(cs.data()))
        return 0;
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
#ifdef NOAH_HOST_PORT           /* the value is not looked at again: "inf" can hold a
                                 * variable's name, for ever */
                if (strlen(s) >= TEXT_MAX)
                    return 0;
                if (k != -1)
                    i += (int)strlen(nm) - 1;
#endif
            }
#ifdef NOAH_HOST_PORT           /* a function's name at the end */
            if (i >= 0 && s[i] == 0)
                break;
#endif
        }
    }
    return alltreecal(s, result);
}

/* Executes the assignment st. A failure in log() is not an error. */
int nowzx(const QString& st)
{
    double v;
    myzx.stmt = st;
    if (!sto01())
        return 0;
    if (!pancal(myzx.rhs, &v)) {
        if (myzx.rhs.contains("log") > 0)
            return 1;
        return myzx.rhs.contains("log10") > 0;
    }
    myallbl.b[myzx.idx].value = QString::number(v);
    return 1;
}

/* One comparison: >= <= != > < = (= within 0.01); -1 if a side cannot be calculated. */
int jdpd(char* str)
{
    char s[LINE_BUF];
    char l[LINE_BUF];
    char r[LINE_BUF];
    double a, b;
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

/* A condition: comparisons joined by 和 (and) and 或 (or), from left to right; -1 for an error. */
int pd(QString st)
{
    char s[LINE_BUF];
    int i, r, j, depth, len, flag, res;
    QCString cs = QTextCodec::codecForName("GBK")->fromUnicode(st);
    char t[LINE_BUF];
#ifdef NOAH_HOST_PORT
    if (cs.data() == 0 || !exprOk(cs.data()))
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

    j = 0;
    res = 1;
    depth = 0;
    flag = 0;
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

/* Runs program p once; 0 and errortype etc. for an error. */
int runcx(int p)
{
    QString st;
    QCString cs;
    int k, r, i;
    char s[LINE_BUF];
    char lbl[LINE_BUF];
    char cond[LINE_BUF];
    char tmp[LINE_BUF];
    char head[LINE_BUF];

#ifdef NOAH_HOST_PORT
    const time_t start = time(0);
#endif
    runbh = p;
    i = 0;
    while (i < myallcx.c[p].n) {
        memset(s, 0, sizeof(s));
        try {
            st = myallcx.c[p].line[i];
            st.replace(QRegExp(" "), "");
            cs = QTextCodec::codecForName("GBK")->fromUnicode(st);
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
            if (st.length() == 0) {
                i++;
                continue;
            }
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
                        errortype = 31;
                        errorbh = p;
                        errorhs = i;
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
                        errorbh = p;
                        errorhs = i;
                        return 0;
                    }
                }
            } else if (sheadhave(s, "\xbd\xe1\xca\xf8\xc5\xd0\xb6\xcf")) {
                /* nothing */
            } else if (sheadhave(s, "\xbd\xe1\xca\xf8\xd1\xad\xbb\xb7")) {
                strcpy(head, s + 4);
#ifdef NOAH_HOST_PORT           /* a loop without an end */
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
            } else if (sheadhave(s, "//")) {
            } else if (sheadhave(s, "\xd7\xa2\xca\xcd")) {                   /* 注释 */
            } else if (sheadhave(s, "\xb2\xa5\xb7\xc5\xc9\xf9\xd2\xf4")) {   /* 播放声音 */
            } else if (sheadhave(s, "\xb4\xf2\xbf\xaa")) {                   /* 打开 */
            } else if (sheadhave(s, "\xc9\xc1\xd5\xd5")) {                   /* 闪照 */
            } else if (sheadhave(s, "\xbc\xf2\xb5\xa5\xb7\xa2\xc9\xf9")) {   /* 简单发声 */
            } else if (sheadhave(s, "\xd4\xdd\xcd\xa3")) {                   /* 暂停 */
                if (doing_key) {
                    if (g_pMainWindow)
                        g_pMainWindow->pause();
                    return 1;
                }
            } else if (sheadhave(s, "\xcd\xa3\xd6\xb9")) {                   /* 停止 */
                if (doing_key) {
                    if (g_pMainWindow)
                        g_pMainWindow->stop();
                    return 1;
                }
            } else if (sheadhave(s, "\xd4\xcb\xd0\xd0") ||
                       sheadhave(s, "\xbc\xcc\xd0\xf8\xd4\xcb\xd0\xd0")) {   /* 运行, 继续运行 */
                if (p != 0 && g_pMainWindow)
                    g_pMainWindow->play();
            } else if (sheadhave(s, "\xcd\xcb\xb3\xf6")) {                   /* 退出 */
                qApp->quit();
            } else {
                if (!nowzx(st)) {
                    errortype = 5;
                    errorbh = p;
                    errorhs = i;
                    return 0;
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
