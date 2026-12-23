/* vlallbl.h: the program variables (allbl) and programs (allcx). VLE's, with 300 variables. */
#ifndef VLALLBL_H
#define VLALLBL_H

#include <qstring.h>

/* one program variable — 68 B */
struct bl {
    int     i0;         /* +0 */
    int     i4;         /* +4  (file field 1) */
    int     i8;         /* +8  (file field 2) */
    int     i12;        /* +12 */
    int     i16, i20, i24, i28, i32, i36, i40, i44, i48;
    QString name;       /* +52 — nametoindex's key; "" ends the list */
    QString text;       /* +56 — b[0]: tr("时间变量") */
    QString value;      /* +60 — "0" after clear and after loading */
    QString s64;        /* +64 — "0" after clear */
};

class allbl {
public:
    void deletebl(int i)          /* -1: none */
    {
        if (i != -1) {
            for (int j = i; j < 299; j++)
                b[j] = b[j + 1];
            num--;
        }
    }
    int  nametoindex(QString name)     /* -1: no such variable */
    {
        for (int i = 0; i < num; i++) {
            if (b[i].name == "")
                return -1;
            if (b[i].name == name)
                return i;
        }
        return -1;
    }
    void clear()
    {
        for (int i = 0; i < 300; i++) {
            b[i].name = "";
            b[i].value = "0";
            b[i].s64 = "0";
            b[i].text = "";
        }
        b[0].name = "t";
        b[0].text = "\xca\xb1\xbc\xe4\xb1\xe4\xc1\xbf";   /* 时间变量 */
        num = 1;
    }

    int num;            /* +0 */
    bl  b[300];       /* +4 */
};

/* one program — 2016 B */
struct cx {
    int     n;          /* +0 — the line count */
    int     i4;
    int     i8;
    int     i12;
    QString line[500];  /* +16 */
};

class allcx {
public:
    void clear()
    {
        num = 1;
        for (int i = 0; i < 110; i++)
            c[i].n = 0;
        c[0].i4 = 3;
    }
    void deletecx(int i)
    {
        for (int j = i; j < num - 1; j++)
            c[j] = c[j + 1];
        num--;
    }

    int num;            /* +0 */
    cx  c[110];         /* +4 */
};

extern allbl myallbl;   /* */
extern allbl tmp_myallbl;      /* vlcCaseAttr's copy */
extern allcx myallcx;   /* */

#endif /* VLALLBL_H */
