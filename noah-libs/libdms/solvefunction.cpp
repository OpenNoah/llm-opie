// Values, zeros and point lists of functions of x given as text, on top of the formula parser.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <qstring.h>

#include "cmathparser.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmshostinit.h"

#define EXP_LIMIT 1e100         // larger values count as infinite
#define VALUE_LIMIT 10000       // graphs: larger values are not drawn
#define SKIPPED 10001           // graphs: a step of floor, sgn or round lies before this point
#define OUTSIDE gOutside             // graphs: screen coordinate of "no point"

// a step of the function was met; index and values at the last points
int floorisFirst = 1;
int sgnisFirst = 1;
int roundisFirst = 1;
double STEP = 0.1;              // distance of the points of a graph
double PolarSTEP = 2 * M_PI / 100;
int functionskipPointLabel;
int floorskipPoint[20];
int sgnskipPoint[20];
int roundskipPoint[20];
int floorskipPointIndex;
int sgnskipPointIndex;
int roundskipPointIndex;

// The parser knows floor() as myfloor(). The result is allocated.
#define REPLACE_FLOOR(buf, func) { \
    const char *q; \
    int pos = 0; \
    int shift = 0; \
    while ((q = strstr(func + pos, "floor(")) != NULL) { \
        memcpy(buf + shift + pos, func + pos, q - func - pos); \
        memcpy(buf + shift + (q - func), "myfloor(", 8); \
        shift += 2; \
        pos = q - func + 6; \
    } \
    memcpy(buf + shift + pos, func + pos, strlen(func + pos) + 1); \
}

// 0 syntax error, 1 function, 2 number, 3 empty, 4 number out of range
int TestFunction(const char *func)
{
    QString s(func);
    if (s.stripWhiteSpace() == "")
        return 3;
    bool ok;
    int type;
    s.toDouble(&ok);
    if (ok)
        type = 2;
    else
        type = 1;
    char *buf = (char *)malloc(strlen(func) + 40);
    REPLACE_FLOOR(buf, func)
    CStrMap map;
    double x = 1, y HOST_ZERO;
    CMathParser parser;
    map.AddString("X", &x);
    parser.Parameters = &map;
    char *error = parser.Parse(buf, &y);
    if (error == NULL || strcmp(error, "#Infinity somewhere!") == 0) {
        if (y > -EXP_LIMIT && y < EXP_LIMIT) {
            if (type != 2)
                type = 1;
        } else if (type == 2) {
            type = 4;
        }
    } else {
        type = 0;
    }
    free(buf);
    return type;
}

double VariableFunctionValue(char *func, double x0, int *ok)
{
#ifndef __mips__
    if (!func) {        // no libdmsgiac or no result of it; the vendor reads through the null pointer
        *ok = 0;
        return EXP_LIMIT;
    }
#endif
    char *buf = (char *)malloc(strlen(func) + 40);
    REPLACE_FLOOR(buf, func)
    double x, y;
    CStrMap map;
    x = x0;
    CMathParser parser;
    map.AddString("X", &x);
    parser.Parameters = &map;
    if (!(parser.Parse(buf, &y) == NULL && y < EXP_LIMIT && y > -EXP_LIMIT)) {
        *ok = 0;
        y = EXP_LIMIT;
    } else {
        *ok = 1;
    }
    free(buf);
    return y;
}

// The graph over the width of the screen, or only between a and b, in screen coordinates
tag_CDMSPOLYGON FunctionCompute(char *func, int range, double a, double b)
{
    char *buf = (char *)malloc(strlen(func) + 40);
    REPLACE_FLOOR(buf, func)
    double y;
    CStrMap map;
    double var[3] = { 1, 0, 1 };
    CMathParser parser;
    map.AddString("X", &var[0]);
    map.AddString("Y", &var[1]);
    map.AddString("Z", &var[2]);
    parser.Parameters = &map;
    tag_CDMSPOLYGON *p = new tag_CDMSPOLYGON;
    p->count = 0;
    p->point = NULL;
    tag_CDMSPOLYGON result;
    double right = ScreenXtoX(gDrawWidth);
    double left = ScreenXtoX(0);
    double m, l, r;
    char *c;
    int i, n, empty = 0;
    if (range) {
        if (b <= left && right <= a) {      // never both with a < b (vendor); the test below finds the case
            empty = 1;
        } else {
            if (left < a)
                left = a;
            if (b < right)
                right = b;
        }
        if (right <= left || empty == 1) {
            p->count = 3;
            p->point = new tag_CDMSPOINT[3];
            p->point[0].x = p->point[0].y = OUTSIDE;
            p->point[1].x = p->point[1].y = OUTSIDE;
            p->point[2].x = p->point[2].y = OUTSIDE;
            goto end;
        }
    }
    for (c = buf; *c; c++)
        if (*c == 'x')
            break;
    if (*c) {
        n = PicLevelPresion * 107 + 107;
#ifdef NOAH_HOST_PORT
        n = n * gDrawWidth / gScreenWidth;
#endif
        STEP = (right - left) / (n - 2);
        p->point = new tag_CDMSPOINT[n];
        if (p->point == NULL)
            goto end;
        p->count = n;
        m = left;
        for (i = 0; i < n - 1; i++) {
            floorisFirst = 1;
            sgnisFirst = 1;
            roundisFirst = 1;
            functionskipPointLabel = 0;
            var[0] = m;
            map.Replace("X", &var[0]);
            if (parser.Parse(buf, &y) == NULL && y < VALUE_LIMIT && y > -VALUE_LIMIT) {
                p->point[i].y = y;
                p->point[i].x = m;
                if (functionskipPointLabel == 1 && i != 0)
                    p->point[i].x = p->point[i].y = SKIPPED;
            } else {
                p->point[i].x = p->point[i].y = VALUE_LIMIT;
            }
            m += STEP;
        }
        // where the graph begins or ends between two points, look for the end of the definition range
        for (i = 0; i < n - 2; i++) {
            if (p->point[i].x == VALUE_LIMIT && p->point[i + 1].x != VALUE_LIMIT) {
                r = p->point[i + 1].x;
                l = r - STEP;
                while (fabs(r - l) > 1e-6) {
                    m = (l + r) / 2;
                    var[0] = m;
                    map.Replace("X", &var[0]);
                    if (parser.Parse(buf, &y) == NULL && y < VALUE_LIMIT && y > -VALUE_LIMIT)
                        r = m;
                    else
                        l = m;
                }
                var[0] = r;
                map.Replace("X", &var[0]);
                parser.Parse(buf, &y);
                p->point[i + 1].x = r;
                p->point[i + 1].y = y;
            } else if (p->point[i].x != VALUE_LIMIT && p->point[i + 1].x == VALUE_LIMIT) {
                l = p->point[i].x;
                r = l + STEP;
                while (fabs(r - l) > 1e-6) {
                    m = (l + r) / 2;
                    var[0] = m;
                    map.Replace("X", &var[0]);
                    if (parser.Parse(buf, &y) == NULL && y < VALUE_LIMIT && y > -VALUE_LIMIT)
                        l = m;
                    else
                        r = m;
                }
                p->point[i].x = l;
                var[0] = l;
                map.Replace("X", &var[0]);
                parser.Parse(buf, &y);
                p->point[i].y = y;
            }
        }
        for (i = 0; i < n - 1; i++) {
            if (p->point[i].x >= 1000) {
                p->point[i].x = p->point[i].y = OUTSIDE;
            } else {
                p->point[i].x = XtoScreenX(p->point[i].x);
                p->point[i].y = YtoScreenY(p->point[i].y);
            }
        }
        p->point[n - 1].x = p->point[n - 1].y = OUTSIDE;
        goto end;
    }
    var[0] = left;
    map.Replace("X", &var[0]);
    if (parser.Parse(buf, &y) == NULL && y < VALUE_LIMIT && y > -VALUE_LIMIT) {
        p->count = 107;
        STEP = (right - left) / 105;
        p->point = new tag_CDMSPOINT[107];
        for (i = 0; i < 106; i++) {
            p->point[i].x = left;
            p->point[i].y = y;
            left += STEP;
        }
        for (i = 0; i < 106; i++) {
            p->point[i].x = XtoScreenX(p->point[i].x);
            p->point[i].y = YtoScreenY(p->point[i].y);
        }
        p->point[106].x = p->point[106].y = OUTSIDE;
    } else {
        p->count = 3;
        p->point = new tag_CDMSPOINT[3];
        p->point[0].x = p->point[0].y = OUTSIDE;
        p->point[1].x = p->point[1].y = OUTSIDE;
        p->point[2].x = p->point[2].y = OUTSIDE;
    }
end:
    memmove(&result, p, sizeof(tag_CDMSPOLYGON));
    delete p;
    free(buf);
    return result;
}

// The curve r(x), x = 0..2 pi, in screen coordinates; the points are allocated with new
tag_CDMSPOLYGON PolarFunctionCompute(char *func)
{
    char *buf = (char *)malloc(strlen(func) + 40);
    REPLACE_FLOOR(buf, func)
    double x, r, a;
    CStrMap map;
    x = 1;
    CMathParser parser;
    map.AddString("X", &x);
    parser.Parameters = &map;
    tag_CDMSPOLYGON *p = new tag_CDMSPOLYGON;
    p->count = 0;
    p->point = NULL;
    tag_CDMSPOLYGON result;
    char *c;
    int i, n;
    for (c = buf; *c; c++)
        if (*c == 'x')
            break;
    if (!(*c)) {
        n = PicLevelPresion * 100 + 100;
        PolarSTEP = 2 * M_PI / (n - 1);
        p->count = n;
        p->point = new tag_CDMSPOINT[n];
        x = 0;
        map.Replace("X", &x);
        if (parser.Parse(buf, &r) == NULL) {
            a = 0;
            for (i = 0; i < n; i++) {
                p->point[i].x = r * cos(a);
                p->point[i].y = r * sin(a);
                a += PolarSTEP;
            }
        }
        for (i = 0; i < n; i++) {
            p->point[i].x = XtoScreenX(p->point[i].x);
            p->point[i].y = YtoScreenY(p->point[i].y);
        }
        memmove(&result, p, sizeof(tag_CDMSPOLYGON));
        delete p;
        free(buf);
        return result;
    } else {
        n = PicLevelPresion * 100 + 100;
        PolarSTEP = 2 * M_PI / (n - 1);
        p->point = new tag_CDMSPOINT[n];
        p->count = n;
        a = 0;
        for (i = 0; i < n; i++) {
            floorisFirst = 1;
            sgnisFirst = 1;
            roundisFirst = 1;
            functionskipPointLabel = 0;
            x = a;
            map.Replace("X", &x);
            if (parser.Parse(buf, &r) == NULL && r < VALUE_LIMIT && r > -VALUE_LIMIT) {
                p->point[i].x = r * cos(a);
                p->point[i].y = r * sin(a);
                if (functionskipPointLabel == 1 && i != 0)
                    p->point[i].x = p->point[i].y = SKIPPED;
            } else {
                p->point[i].x = p->point[i].y = VALUE_LIMIT;
            }
            a += PolarSTEP;
        }
        for (i = 0; i < n; i++) {
            if (p->point[i].x >= 1000) {
                p->point[i].x = p->point[i].y = OUTSIDE;
            } else {
                p->point[i].x = XtoScreenX(p->point[i].x);
                p->point[i].y = YtoScreenY(p->point[i].y);
            }
        }
        for (i = 0; i < n; i++)
            if (fabs(p->point[i].x) > OUTSIDE || fabs(p->point[i].y) > OUTSIDE)
                p->point[i].x = p->point[i].y = OUTSIDE;
        memmove(&result, p, sizeof(tag_CDMSPOLYGON));
        free(buf);
        delete p;
        return result;
    }
}

// Value of a formula without variables (x is 1). *state: 0 good, 1 infinite, set to +-1e100
double FunctionValue(const char *func, int *state)
{
    char *buf = (char *)malloc(strlen(func) + 40);
    REPLACE_FLOOR(buf, func)
    CStrMap map;
    double x = 1;
    double y HOST_ZERO;     // a formula with an error: the vendor returns what is on the stack, the host version 0
    CMathParser parser;
    map.AddString("X", &x);
    parser.Parameters = &map;
    *state = 0;
    char *error = parser.Parse(buf, &y);
    free(buf);
    if (error != NULL && strcmp(error, "#Infinity somewhere!") == 0) {
        *state = 1;
        y = EXP_LIMIT;
    } else if (!(y > -EXP_LIMIT && y < EXP_LIMIT)) {
        *state = 2;
    }
#ifdef NOAH_HOST_PORT
    if (error != NULL && *state == 0 && *func)
        *state = 2;         // a formula with an error has no value
#endif
    if (fabs(y) >= EXP_LIMIT) {
        if (y > 0)
            y = EXP_LIMIT;
        else
            y = -EXP_LIMIT;
        *state = 1;
    }
    return y;
}

int DichotomySolveFounction(const char *func, double a, double b, double eps, tag_CDMSPOINT *root)
{
    double m, y1;
    char *buf = (char *)malloc(strlen(func) + 40);
    REPLACE_FLOOR(buf, func)
    double x, y;
    CStrMap map;
    x = a;
    CMathParser parser;
    map.AddString("X", &x);
    parser.Parameters = &map;
    if (parser.Parse(buf, &y) == NULL && y < EXP_LIMIT && y > -EXP_LIMIT) {
        if (fabs(y) <= eps) {
            root->x = a;
            root->y = y;
            free(buf);
            return 1;
        }
        y1 = y;
    } else {
        free(buf);
        return 0;
    }
    x = b;
    map.Replace("X", &x);
    if (parser.Parse(buf, &y) == NULL && y < EXP_LIMIT && y > -EXP_LIMIT) {
        if (fabs(y) <= eps) {
            root->x = b;
            root->y = y;
            free(buf);
            return 1;
        }
        if (y1 * y > 0) {
            free(buf);
            return 0;
        }
    } else {
        free(buf);
        return 0;
    }
    m = (a + b) / 2;
    x = m;
    map.Replace("X", &x);
    if (!(parser.Parse(buf, &y) == NULL && y < EXP_LIMIT && y > -EXP_LIMIT)) {
        free(buf);
        return 0;
    }
    while (fabs(y) > eps) {
        if (y1 * y > 0) {
            a = m;
            y1 = y;
        } else {
            b = m;
        }
        m = (a + b) / 2;
        x = m;
        map.Replace("X", &x);
        if (!(parser.Parse(buf, &y) == NULL && y < EXP_LIMIT && y > -EXP_LIMIT)) {
            free(buf);
            return 0;
        }
    }
    root->y = y;
    root->x = m;
    free(buf);
    return 1;
}

// Bisection between a and b; the points in *list as above.
int DichotomySolveFounctionProcess(const char *func, double a, double b, double eps, tag_CDMSPOINT *root,
                                   tag_CDMSPOINT **list, int *size, int *count)
{
    double m, y1;
    int n = 0;
    char *buf = (char *)malloc(strlen(func) + 40);
    *count = 0;
    REPLACE_FLOOR(buf, func)
    double x, y;
    CStrMap map;
    x = a;
    CMathParser parser;
    map.AddString("X", &x);
    parser.Parameters = &map;
    if (parser.Parse(buf, &y) == NULL && y < EXP_LIMIT && y > -EXP_LIMIT) {
        if (fabs(y) <= eps) {
            root->x = a;
            root->y = y;
            free(buf);
            return 1;
        }
        y1 = y;
    } else {
        free(buf);
        return 0;
    }
    x = b;
    map.Replace("X", &x);
    if (parser.Parse(buf, &y) == NULL && y < EXP_LIMIT && y > -EXP_LIMIT) {
        if (fabs(y) <= eps) {
            root->x = b;
            root->y = y;
            free(buf);
            return 1;
        }
        if (y1 * y > 0) {
            free(buf);
            return 0;
        }
    } else {
        free(buf);
        return 0;
    }
    m = (a + b) / 2;
    x = m;
    map.Replace("X", &x);
    if (parser.Parse(buf, &y) == NULL && y < EXP_LIMIT && y > -EXP_LIMIT) {
        if (*size <= n) {
            *size += 10;
            *list = (tag_CDMSPOINT *)realloc(*list, *size * sizeof(tag_CDMSPOINT));
        }
        (*list)[n].x = m;
        (*list)[n].y = y;
        n++;
        while (fabs(y) > eps) {
            if (y1 * y > 0) {
                a = m;
                y1 = y;
            } else {
                b = m;
            }
            m = (a + b) / 2;
            x = m;
            map.Replace("X", &x);
            if (parser.Parse(buf, &y) == NULL && y < EXP_LIMIT && y > -EXP_LIMIT) {
                if (*size <= n) {
                    *size += 10;
                    *list = (tag_CDMSPOINT *)realloc(*list, *size * sizeof(tag_CDMSPOINT));
                }
                (*list)[n].x = m;
                (*list)[n].y = y;
                n++;
            } else {
                free(buf);
                return 0;
            }
        }
        *count = n;
        root->x = m;
        root->y = y;
        free(buf);
        return 1;
    } else {
        free(buf);
        return 0;
    }
}

// The same with the points of the zigzag in *list (realloc, *size entries), *count without the last one.
int NewtonRaphsonMethodSolveFounctionProcess(char *func, char *derivative, double x0, double eps, int n, tag_CDMSPOINT *root,
                                             tag_CDMSPOINT **list, int *size, int *count)
{
    double x, y0, y;
    int i = 0;
    CStrMap map;
    x = x0;
    CMathParser parser;
    *count = 0;
    map.AddString("X", &x);
    parser.Parameters = &map;
    if (!(parser.Parse(func, &y) == NULL && y < EXP_LIMIT && y > -EXP_LIMIT)) {
        return 0;
    } else {
        while (fabs(y) >= eps) {
            if (i == n)
                return 0;
            y0 = y;
            if (i * 2 > *size - 4) {
                *size += 20;
                *list = (tag_CDMSPOINT *)realloc(*list, *size * sizeof(tag_CDMSPOINT));
            }
            (*list)[2 * i].x = x0;
            (*list)[2 * i].y = y;
            x = x0;
            map.Replace("X", &x);
            if (parser.Parse(derivative, &y) == NULL && EXP_LIMIT > y && y > -EXP_LIMIT && y != 0) {
                x0 += -y0 / y;
                (*list)[2 * i + 1].y = 0;
                (*list)[2 * i + 1].x = x0;
                x = x0;
                map.Replace("X", &x);
                if (parser.Parse(func, &y) == NULL && y < EXP_LIMIT && y > -EXP_LIMIT)
                    i++;
                else
                    return 0;
            } else {
                return 0;
            }
        }
        *count = 2 * i;
        root->x = x0;
        root->y = y;
        (*list)[2 * i].x = x0;
        (*list)[2 * i].y = y;
        return 1;
    }
}

int NewtonRaphsonMethodSolveFounction(char *func, char *derivative, double x0, double eps, int n, tag_CDMSPOINT *root)
{
    double x, y, y0;
    int i = 0;
    CStrMap map;
    x = x0;
    CMathParser parser;
    map.AddString("X", &x);
    parser.Parameters = &map;
    if (parser.Parse(func, &y) == NULL && y < EXP_LIMIT && y > -EXP_LIMIT) {
        while (fabs(y) >= eps) {
            if (i == n)
                return 0;
            y0 = y;
            x = x0;
            map.Replace("X", &x);
            if (parser.Parse(derivative, &y) == NULL && y < EXP_LIMIT && y > -EXP_LIMIT && y != 0) {
                x0 = x0 + -y0 / y;
                x = x0;
                map.Replace("X", &x);
                if (parser.Parse(func, &y) == NULL && y < EXP_LIMIT && y > -EXP_LIMIT)
                    i++;
                else
                    return 0;
            } else {
                return 0;
            }
        }
        root->x = x0;
        root->y = y;
        return 1;
    } else {
        return 0;
    }
}

// n values between a and b; 0 if one of them is not in +-10000
int getRectHight(char *func, double a, double b, double *value, int n)
{
    double r;
    CStrMap map;
    double var[3] = { 1, 0, 1 };
    CMathParser parser;
    map.AddString("X", &var[0]);
    map.AddString("Y", &var[1]);
    map.AddString("Z", &var[2]);
    parser.Parameters = &map;
    double step = (b - a) / (n - 1);
    for (int i = 0; i < n; i++) {
        var[0] = a;
        map.Replace("X", &var[0]);
        if (parser.Parse(func, &r) == NULL && r < VALUE_LIMIT && r > -VALUE_LIMIT)
            value[i] = r;
        else
            return 0;
        a += step;
    }
    return 1;
}
