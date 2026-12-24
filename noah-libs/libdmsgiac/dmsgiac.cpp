// Calls into the computer algebra system Giac for libdms, which opens this library and takes the functions by name.
// Expressions come in as text and go out as text.
//
// Vendor: no function catches Giac's exceptions, and several use a text after it was freed (print().c_str()).

#include <math.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>

#include <qlist.h>      // not used
#include <qstring.h>

#include "dmsgiacprograms.h"
#include "dmstypes.h"
#include "giacdevice.h"

#ifdef __mips__
#define PRINTED(name, g) const char *name = (g).print().c_str()     // points to freed memory
#else
#define PRINTED(name, g) std::string name##Text = (g).print(); const char *name = name##Text.c_str()
#endif

using namespace std;
using namespace giac;

extern "C" {

// The value of an expression without variables; 0 if it is none.
int JudgeFormula(string text, double *value)
{
    gen g(text);
    gen result = _evalf(g, 0);
    int ok = 0;
    if (result.type == _INT_ || result.type == _ZINT || result.type == _DOUBLE_ || result.type == _FRAC) {
        *value = result._DOUBLE_val;
        ok = 1;
    }
    return ok;
}

// y = b * a^x; text: list of points.
int ExpRegression(string text, double *a, double *b)
{
    gen g(text);
    gen coef = _exponential_regression(g, 0);
    gen result = _evalf(coef, 0);
    int ok = 0;
    if ((*result._VECTptr)[0].type == _DOUBLE_ && (*result._VECTptr)[1].type == _DOUBLE_) {
        *a = (*result._VECTptr)[0]._DOUBLE_val;
        *b = (*result._VECTptr)[1]._DOUBLE_val;
        ok = 1;
    }
    return ok;
}

// y = a * ln(x) + b; text: list of points.
int LogRegression(string text, double *a, double *b)
{
    gen g(text);
    gen coef = _logarithmic_regression(g, 0);
    gen result = _evalf(coef, 0);
    int ok = 0;
    if ((*result._VECTptr)[0].type == _DOUBLE_ && (*result._VECTptr)[1].type == _DOUBLE_) {
        *a = (*result._VECTptr)[0]._DOUBLE_val;
        *b = (*result._VECTptr)[1]._DOUBLE_val;
        ok = 1;
    }
    return ok;
}

// text: "f,x,a,b". *ok = 0 if Giac leaves the integral as it is (its text begins with "integrate") or gives no number.
double IntegrateCas(string text, int *ok)
{
    gen g(text);
    gen result = _integrate(g, 0);
    string s = *_string(result)._STRNGptr;
    if (s[0] == 'i') {
        *ok = 0;
        return 0;
    }
    gen value = _evalf(result, 0);
    if (value.type == _DOUBLE_) {
        *ok = 1;
        return value._DOUBLE_val;
    }
    *ok = 0;
    return 0;
}

string string2mathml(const char *text)
{
    gen g = gen(string(text));
    return gen2mathml(g);
}

QString Simplif(const char *text)
{
    gen g = gen(string(text));
    g = recursive_normal(g, 0);
    return g.print().c_str();
}

QString Derivative(char *text)
{
    string s(text);
    gen g(s);
    gen result;
    result = _derive(g, 0);
    s = result.print().c_str();
    return s.c_str();
}

// The part behind the point of |x|, of its text with six digits.
QString DecimalFraction(double x)
{
    gen g;
    g = gen(string(QString::number(fabs(x)).latin1()));
    gen result = fPart(g, 0);
    return result.print().c_str();
}

// text: arguments of subst().
QString ComputeStatEquationValue(QString text)
{
    QString s;
    gen g = gen(string(text.latin1()));
    gen result = _subst(g);
    s = result.print().c_str();
    return s;
}

QString ComputeStatFloatingPoint(QString text)
{
    QString s;
    gen g = gen(string(text.latin1()));
    gen result = _evalf(g, 0);
    s = result.print().c_str();
    return s;
}

// Any command.
QString ComputeStatCurrency(QString text)
{
    QString s;
    gen g = gen(string(text.latin1()));
    gen result;
    int reading = 0;
    string filename;
    xcas::icas_eval(g, result, reading, filename, 0);
    s = result.print().c_str();
    return s;
}

// The coefficients of a line (degree 1) or parabola (2) in x, highest first. A coefficient that is 0 must not get lost:
// noahnoah is added to each and taken out of the results again.
void FunctionLineCoeff(char *text, char **coef, int degree)
{
    char *buffer;
    if (degree == 1) {
        buffer = (char *)malloc(strlen(text) + 25);
        strcpy(buffer, text);
        strcat(buffer, "+noahnoah*x+noahnoah");
    } else if (degree == 2) {
        buffer = (char *)malloc(strlen(text) + 38);
        strcpy(buffer, text);
        strcat(buffer, "+noahnoah*x*x+noahnoah*x+noahnoah");
    } else {
        return;
    }
    string s(buffer);
    gen g(s);
    vecteur args;
    args.push_back(g);
    string var("[x]");
    gen x(var);
    args.push_back(x);
    gen list(args);
    gen result = _coeff(list);
    for (int i = 0; i < degree + 1; i++) {
        PRINTED(c, (*result._VECTptr)[i]);
        coef[i] = (char *)malloc(strlen(c) + 2);
        strcpy(coef[i], c);
        char *p = strstr(coef[i], "noahnoah");
        if (p) {
            int j = 8;
            *p = '0';
            while (p[j]) {
                p[j - 7] = p[j];
                j++;
            }
            p[j - 7] = 0;
        }
    }
    free(buffer);
}

// 1: line, 2: parabola, -1: conic (the numerator of text + k*x has degree 2 in x), 0: something else.
// Vendor: x^2/2 counts as a conic, 0.5*x^2 as a parabola.
int TestFunctionStr(char *text)
{
    char buffer[1024];
    strcpy(buffer, text);
    strcat(buffer, "+noahnoah*x+noahnoah");
    string s(buffer);
    gen g(s);
    vecteur args;
    args.push_back(g);
    string var("[x]");
    gen x(var);
    args.push_back(x);
    gen list(args);
    gen result = _coeff(list);
    if (result._VECTptr->size() == 2) {
        bool ok = true;
        for (int i = 0; i < 2; i++) {
            PRINTED(c, (*result._VECTptr)[i]);
            if (strchr(c, 'x')) {
                ok = false;
                break;
                }
        }
        if (ok)
            return 1;
    } else {
        strcpy(buffer, text);
        strcat(buffer, "+noahnoah*x*x+noahnoah*x+noahnoah");
        string s(buffer);
        gen g(s);
        vecteur args;
        args.push_back(g);
        string var("[x]");
        gen x(var);
        args.push_back(x);
        gen list(args);
        gen result = _coeff(list);
        if (result._VECTptr->size() == 3) {
            bool ok = true;
            for (int i = 0; i < 3; i++) {
                PRINTED(c, (*result._VECTptr)[i]);
                if (strchr(c, 'x')) {
                    ok = false;
                    break;
                    }
            }
            if (ok)
                return 2;
        }
    }
    strcpy(buffer, text);
    strcat(buffer, "+noahnoahnoah*x");
    s = buffer;
    gen g2(s);
    vecteur args2;
    args2.push_back(g2);
    string var2("[x,y]");
    gen numerator;
    string command = "numer(" + s + ")";
    gen g3(command);
    int reading = 0;
    string filename;
    xcas::icas_eval(g3, numerator, reading, filename, 0);
    printf("abc=%s\n", numerator.print().c_str());
    strcpy(buffer, numerator.print().c_str());
    strcat(buffer, "+noahnoah*x*x+noahnoah*x+noahnoah");
    printf("function=%s\n", buffer);
    string s4(buffer);
    gen g4(s4);
    vecteur args4;
    args4.push_back(g4);
    string var4("[x]");
    gen x4(var4);
    args4.push_back(x4);
    gen list4(args4);
    gen result4 = _coeff(list4);
    if (result4._VECTptr->size() == 3) {
        for (int i = 0; i < 3; i++) {
            PRINTED(c, (*result4._VECTptr)[i]);
            if (strchr(c, 'x'))
                return 0;
        }
        return -1;
    }
    return 0;
}

// The interpolation polynomial through the points. Vendor: digits stays set after an undefined result.
QString LagrangePlot(tag_CDMSPOINT *points, int count, int digits)
{
    int saved = decimal_digits;
    set_decimal_digits(digits);
    vecteur args, xs, ys;
    for (int i = 0; i < count; i++) {
        vecteur v;
        v.push_back(points[i].x);
        xs.push_back(v);
    }
    args.push_back(xs);
    for (int i = 0; i < count; i++) {
        vecteur v;
        v.push_back(points[i].y);
        ys.push_back(v);
    }
    args.push_back(ys);
    gen list(args);
    gen result;
    result = _lagrange(list);
    string s = result.print();
    if (strstr(s.c_str(), "undef") || strstr(s.c_str(), "infinity"))
        return "undef";
    result = _simplify(result);
    string text = result.print();
    set_decimal_digits(saved);
    QString q(text.c_str());
    return q;
}

// The six coefficients of the conic that y = text is, in the order of coeff(): x^2, x*y, x, y^2, y, 1.
void FunctionConicCoeff(char *text, char **coef)
{
    printf("str=%s\n", text);
    char *buffer = (char *)malloc(strlen(text) + 90);
    strcpy(buffer, text);
    strcat(buffer, "-y");
    string s(buffer);
    gen g(s);
    vecteur args;
    args.push_back(g);
    string var("[x,y]");
    gen xy(var);
    gen numerator;
    string command = "numer(" + s + ")";
    gen g2(command);
    int reading = 0;
    string filename;
    xcas::icas_eval(g2, numerator, reading, filename, 0);
    puts("FunctionConicCoeff(char* str,char *coef[])11111111");
    strcpy(buffer, numerator.print().c_str());
    strcat(buffer, "+noahnoah*x^2+noahnoah*y^2+noahnoah*x*y+noahnoah*x+noahnoah*y+noahnoah");
    s = buffer;
    gen g3(s);
    vecteur args2;
    args2.push_back(g3);
    args2.push_back(xy);
    gen list(args2);
    string command2 = "coeff(" + list.print() + ")";
    gen result;
    gen g4(command2);
    xcas::icas_eval(g4, result, reading, filename, 0);
    puts("FunctionConicCoeff(char* str,char *coef[])222222222222");
    string texts[6];
    for (int i = 0; i < 6; i++) {
        PRINTED(c, (*result._VECTptr)[i]);
        coef[i] = (char *)malloc(strlen(c) + 2);
        strcpy(coef[i], c);
        char *p = strstr(coef[i], "noahnoah");
        if (p) {
            int j = 8;
            *p = '0';
            while (p[j]) {
                p[j - 7] = p[j];
                j++;
            }
            p[j - 7] = 0;
        }
    }
    puts("FunctionConicCoeff(char* str,char *coef[])3333333333333333");
    free(buffer);
}

// The numbers as a list.
QString vectorTransform(double *values, double count)
{
    vecteur v;
    for (int i = 0; i < count; i++)
        v.push_back(values[i]);
    gen g = gen(gen2string(v));
    return g.print().c_str();
}

// kind: 0 weighted mean, 1 linear, 3 logarithmic, 4 exponential, 5 power, 6 to 8 polynomial regression of degree 2 to 4,
// 2 quotient and remainder, 9 permutations, 10 combinations, 11 correlation, 12 covariance.
tag_StatResult ComputeStat(int kind, double *x, double *y, double count)
{
    tag_StatResult result;
    vecteur xs, ys, results, second, third;
    for (int i = 0; i < count; i++) {
        xs.push_back(x[i]);
        ys.push_back(y[i]);
        if (kind == 2) {
            QString s = QString::number(x[i]) + "," + QString::number(y[i]);
            gen g = gen(string(s.latin1()));
            gen v = _iquorem(g);
            results.push_back(v);
            second.push_back((*v._VECTptr)[0]);
            third.push_back((*v._VECTptr)[1]);
        } else if (kind == 9) {
            QString s = QString::number(x[i]) + "," + QString::number(y[i]);
            gen g = gen(string(s.latin1()));
            gen v = _perm(g);
            results.push_back(v);
        } else if (kind == 10) {
            QString s = QString::number(x[i]) + "," + QString::number(y[i]);
            gen g = gen(string(s.latin1()));
            gen v = _comb(g, 0);
            results.push_back(v);
        } else if (kind == 11) {
            QString s = "[" + QString::number(x[i]) + "," + QString::number(y[i]) + "]";
            gen g = gen(string(s.latin1()));
            results.push_back(g);
        } else if (kind == 12) {
            QString s = "[" + QString::number(x[i]) + "," + QString::number(y[i]) + "]";
            gen g = gen(string(s.latin1()));
            results.push_back(g);
        }
    }
    if (kind == 0) {
        gen g = gen(gen2string(xs) + "," + gen2string(ys));
        gen args(g);
        gen v = _mean(args);
        result.m_0 = v.print().c_str();
    } else if (kind == 1) {
        gen g = gen(gen2string(xs) + "," + gen2string(ys));
        gen args(g);
        gen v = _linear_regression(args, 0);
        result.m_0 = v.print().c_str();
        result.m_4 = (*v._VECTptr)[0].print().c_str();
        result.m_8 = (*v._VECTptr)[1].print().c_str();
    } else if (kind == 2) {
        gen a = gen(gen2string(results));
        gen b = gen(gen2string(second));
        gen c = gen(gen2string(third));
        result.m_0 = a.print().c_str();
        result.m_4 = b.print().c_str();
        result.m_8 = c.print().c_str();
    } else if (kind == 3) {
        gen g = gen(gen2string(xs) + "," + gen2string(ys));
        gen args(g);
        gen v = _logarithmic_regression(args, 0);
        result.m_0 = v.print().c_str();
        result.m_4 = (*v._VECTptr)[0].print().c_str();
        result.m_8 = (*v._VECTptr)[1].print().c_str();
    } else if (kind == 4) {
        gen g = gen(gen2string(xs) + "," + gen2string(ys));
        gen args(g);
        gen v = _exponential_regression(args, 0);
        result.m_0 = v.print().c_str();
        result.m_4 = (*v._VECTptr)[0].print().c_str();
        result.m_8 = (*v._VECTptr)[1].print().c_str();
    } else if (kind == 5) {
        gen g = gen(gen2string(xs) + "," + gen2string(ys));
        gen args(g);
        gen v = _power_regression(args, 0);
        result.m_0 = v.print().c_str();
        result.m_4 = (*v._VECTptr)[0].print().c_str();
        result.m_8 = (*v._VECTptr)[1].print().c_str();
    } else if (kind == 6) {
        gen g = gen(gen2string(xs) + "," + gen2string(ys) + ",2");
        gen args(g);
        gen v = _polynomial_regression(args, 0);
        result.m_0 = v.print().c_str();
        result.m_4 = (*v._VECTptr)[0].print().c_str();
        result.m_8 = (*v._VECTptr)[1].print().c_str();
        result.m_12 = (*v._VECTptr)[2].print().c_str();
    } else if (kind == 7) {
        gen g = gen(gen2string(xs) + "," + gen2string(ys) + ",3");
        gen args(g);
        gen v = _polynomial_regression(args, 0);
        result.m_0 = v.print().c_str();
        result.m_4 = (*v._VECTptr)[0].print().c_str();
        result.m_8 = (*v._VECTptr)[1].print().c_str();
        result.m_12 = (*v._VECTptr)[2].print().c_str();
        result.m_16 = (*v._VECTptr)[3].print().c_str();
    } else if (kind == 8) {
        gen g = gen(gen2string(xs) + "," + gen2string(ys) + ",4");
        gen args(g);
        gen v = _polynomial_regression(args, 0);
        result.m_0 = v.print().c_str();
        result.m_4 = (*v._VECTptr)[0].print().c_str();
        result.m_8 = (*v._VECTptr)[1].print().c_str();
        result.m_12 = (*v._VECTptr)[2].print().c_str();
        result.m_16 = (*v._VECTptr)[3].print().c_str();
        result.m_20 = (*v._VECTptr)[4].print().c_str();
    } else if (kind == 9) {
        gen g = gen(gen2string(results));
        result.m_0 = g.print().c_str();
    } else if (kind == 10) {
        gen g = gen(gen2string(results));
        result.m_0 = g.print().c_str();
    } else if (kind == 11) {
        gen g(results);
        gen v = _correlation(g, 0);
        result.m_0 = v.print().c_str();
    } else if (kind == 12) {
        gen g(results);
        gen v = _covariance(g, 0);
        result.m_0 = v.print().c_str();
    }
    return result;
}

// As FunctionConicCoeff() for a conic that is given as text = 0.
void FunctionConicCoeffStr(char *text, char **coef)
{
    char *buffer = (char *)malloc(strlen(text) + 75);
    strcpy(buffer, text);
    strcat(buffer, "+noahnoah*x^2+noahnoah*y^2+noahnoah*x*y+noahnoah*x+noahnoah*y+noahnoah");
    gen g = gen(string(buffer));
    g = recursive_normal(g, 0);
    PRINTED(normal, g);
    string s(normal);
    gen g2(s);
    vecteur args;
    args.push_back(g2);
    string var("[x,y]");
    gen xy(var);
    gen list(args);
    gen numerator;
    string command = "numer(" + s + ")";
    gen g3(command);
    int reading = 0;
    string filename;
    xcas::icas_eval(g3, numerator, reading, filename, 0);
    list = numerator;
    vecteur args2;
    args2.push_back(list);
    args2.push_back(xy);
    gen list2(args2);
    string command2 = "coeff(" + list2.print() + ")";
    gen result;
    gen g4(command2);
    xcas::icas_eval(g4, result, reading, filename, 0);
    string texts[6];
    for (int i = 0; i < 6; i++) {
        PRINTED(c, (*result._VECTptr)[i]);
        coef[i] = (char *)malloc(strlen(c) + 2);
        strcpy(coef[i], c);
        char *p = strstr(coef[i], "noahnoah");
        if (p) {
            int j = 8;
            *p = '0';
            while (p[j]) {
                p[j - 7] = p[j];
                j++;
            }
            p[j - 7] = 0;
        }
    }
    free(buffer);
}

// Vendor: always a line, degree is not used; returns nothing.
int Fittingequation(tag_CDMSPOINT *points, int count, double *coef, int degree)
{
    vecteur unused, list;
    for (int i = 0; i < count; i++) {
        vecteur v;
        v.push_back(points[i].x);
        v.push_back(points[i].y);
        list.push_back(v);
    }
    gen g(list);
    gen result;
    result = _linear_regression(g, 0);
    int n = result._VECTptr->size();
    for (int i = 0; i <= n - 1; i++) {
        if ((*result._VECTptr)[n - 1 - i].type == _INT_)
            coef[n - 1 - i] = (*result._VECTptr)[n - 1 - i].val;
        else if ((*result._VECTptr)[n - 1 - i].type == _DOUBLE_)
            coef[n - 1 - i] = (*result._VECTptr)[n - 1 - i]._DOUBLE_val;
        else
            coef[n - 1 - i] = 0;
    }
}

// Maximum (a, c, g) and minimum (b, d, h) of a linear program: point, value, value as text. e, f: arguments of dcx().
// 1: both, 2: only the minimum, 3: only the maximum, 4: none. Vendor: nothing is returned in other cases.
int LinearPlanningCAS(tag_CDMSPOINT *a, tag_CDMSPOINT *b, double *c, double *d, string e, string f, string *g, string *h)
{
    string program(DCX_PROGRAM);
    signal(SIGINT, ctrl_c_signal_handler);
    child_id = 1;
    secure_run = false;
    read_env(0, false);
    withsqrt(true, 0);
    gen g1 = gen(string(program.c_str()));
    gen r1;
    int reading = 0;
    string filename;
    xcas::icas_eval(g1, r1, reading, filename, 0);
    history_in.push_back(g1);
    history_out.push_back(r1);
    string command = "dcx(" + e + ")";
    gen g2 = gen(string(command.c_str()));
    gen r2;
    xcas::icas_eval(g2, r2, reading, filename, 0);
    history_in.push_back(g2);
    history_out.push_back(r2);
    if (r2.type == _VECT && (*r2._VECTptr)[2].val == 1) {
        gen point((*r2._VECTptr)[0]);
        gen x((*point._VECTptr)[0]);
        gen y((*point._VECTptr)[1]);
        if (x.type == _DOUBLE_)
            a->x = x._DOUBLE_val;
        if (y.type == _DOUBLE_)
            a->y = y._DOUBLE_val;
        if ((*r2._VECTptr)[1].type == _INT_)
            *c = (*r2._VECTptr)[1].val;
        if ((*r2._VECTptr)[1].type == _DOUBLE_)
            *c = (*r2._VECTptr)[1]._DOUBLE_val;
        gen text((*r2._VECTptr)[3]);
        *g = text.print();
    }
    gen first(r2);
    command.clear();
    command = "dcx(" + f + ")";
    gen g3 = gen(string(command.c_str()));
    xcas::icas_eval(g3, r2, reading, filename, 0);
    history_in.push_back(g3);
    history_out.push_back(r2);
    if (r2.type == _VECT && (*r2._VECTptr)[2].val == 1) {
        gen point((*r2._VECTptr)[0]);
        gen x((*point._VECTptr)[0]);
        gen y((*point._VECTptr)[1]);
        if (x.type == _DOUBLE_)
            b->x = x._DOUBLE_val;
        if (y.type == _DOUBLE_)
            b->y = y._DOUBLE_val;
        if ((*r2._VECTptr)[1].type == _DOUBLE_)
            *d = (*r2._VECTptr)[1]._DOUBLE_val;
        gen text((*r2._VECTptr)[3]);
        *h = text.print();
    }
    if ((*first._VECTptr)[2].val == 1 && (*r2._VECTptr)[2].val == 1)
        return 1;
    if ((*first._VECTptr)[2].val == 2 && (*r2._VECTptr)[2].val == 1)
        return 2;
    if ((*first._VECTptr)[2].val == 1 && (*r2._VECTptr)[2].val == 2)
        return 3;
    if ((*first._VECTptr)[2].val == 2 && (*r2._VECTptr)[2].val == 2)
        return 4;
}

// Values of a distribution. kind: 0 normal, 1 Poisson, 2 binomial.
tag_StatResult ComputeStatDistributing(int kind, double *x, QString a, QString b, double count)
{
    tag_StatResult result;
    vecteur xs, results;
    for (int i = 0; i < count; i++) {
        xs.push_back(x[i]);
        if (kind == 0) {
            QString s = a + "," + b + "," + QString::number(x[i]);
            gen g = gen(string(s.latin1()));
            gen v = _normald(g);
            results.push_back(v);
            QString t = v.print().c_str();
            result.m_32[i] = ComputeStatFloatingPoint(t).toDouble();
        } else if (kind == 1) {
            QString s = a + "," + QString::number(x[i]);
            gen g = gen(string(s.latin1()));
            gen v = _poisson(g);
            QString t = v.print().c_str();
            result.m_32[i] = ComputeStatFloatingPoint(t).toDouble();
            results.push_back(v);
        } else if (kind == 2) {
            QString s = a + "," + QString::number(x[i]) + "," + b;
            gen g = gen(string(s.latin1()));
            gen v = _binomial(g, 0);
            results.push_back(v);
            QString t = v.print().c_str();
            if (t == "undefined")
                result.m_32[i] = 0;
            else
                result.m_32[i] = ComputeStatFloatingPoint(t).toDouble();
        }
    }
    if (kind == 0) {
        gen g = gen(gen2string(results));
        result.m_0 = g.print().c_str();
    } else if (kind == 1) {
        gen g = gen(gen2string(results));
        result.m_0 = g.print().c_str();
    } else if (kind == 2) {
        gen g = gen(gen2string(results));
        result.m_0 = g.print().c_str();
    }
    return result;
}

// The crossings of lines, see pcompose(). *kind is its second result. Vendor: the pointer is not set if that is not 0.
tag_CDMSPOINT *LinearRegionCAS(string text, int *kind, int *count)
{
    string program(PCOMPOSE_PROGRAM);
    signal(SIGINT, ctrl_c_signal_handler);
    child_id = 1;
    secure_run = false;
    read_env(0, false);
    withsqrt(true, 0);
    gen g1 = gen(string(program.c_str()));
    gen r1;
    int reading = 0;
    string filename;
    xcas::icas_eval(g1, r1, reading, filename, 0);
    history_in.push_back(g1);
    history_out.push_back(r1);
    string command = "pcompose(" + text + ")";
    gen g2 = gen(string(command.c_str()));
    gen r2;
    xcas::icas_eval(g2, r2, reading, filename, 0);
    history_in.push_back(g2);
    history_out.push_back(r2);
    tag_CDMSPOINT *points;
    if (r2.type == _VECT && r2._VECTptr->size() == 2) {
        *kind = (*r2._VECTptr)[1].val;
        if ((*r2._VECTptr)[1].val == 0) {
            gen list((*r2._VECTptr)[0]);
            int n = list._VECTptr->size();
            points = (tag_CDMSPOINT *)malloc(n * sizeof(tag_CDMSPOINT));
            *count = n;
            for (int i = 0; i < n; i++) {
                gen p((*list._VECTptr)[i]);
                points[i].x = (*p._VECTptr)[0]._DOUBLE_val;
                points[i].y = (*p._VECTptr)[1]._DOUBLE_val;
            }
        }
    } else {
        points = 0;
        *count = 0;
    }
    return points;
}

// (x a d) b (y c e) for each pair: a, b, c are operators, d, e texts.
tag_StatResult ComputeStatMix(double *x, double *y, QString a, QString b, QString c, QString d, QString e, double count)
{
    tag_StatResult result;
    vecteur xs, ys, results;
    for (int i = 0; i < count; i++) {
        xs.push_back(x[i]);
        ys.push_back(y[i]);
        QString s = "(" + QString::number(x[i]) + a + d + ")" + b + "(" + QString::number(y[i]) + c + e + ")";
        gen g = gen(string(s.latin1()));
        gen v;
        int reading = 0;
        string filename;
        xcas::icas_eval(g, v, reading, filename, 0);
        results.push_back(v);
        QString t = v.print().c_str();
        result.m_32[i] = t.toDouble();
    }
    gen g = gen(gen2string(results));
    result.m_0 = g.print().c_str();
    return result;
}

// 1: text = 0 is a conic.
int TestFunctionConic(char *text)
{
    char *buffer = (char *)malloc(strlen(text) + 75);
    strcpy(buffer, text);
    strcat(buffer, "+noahnoah*x^2+noahnoah*y^2+noahnoah*x*y+noahnoah*x+noahnoah*y+noahnoah");
    gen g = gen(string(buffer));
    g = recursive_normal(g, 0);
    PRINTED(normal, g);
    string s(normal);
    gen g2(s);
    vecteur args;
    args.push_back(g2);
    string var("[x,y]");
    gen xy(var);
    gen list(args);
    gen numerator;
    string command = "numer(" + s + ")";
    gen g3(command);
    int reading = 0;
    string filename;
    xcas::icas_eval(g3, numerator, reading, filename, 0);
    list = numerator;
    vecteur args2;
    args2.push_back(list);
    args2.push_back(xy);
    gen list2(args2);
    gen result = _coeff(list2);
    free(buffer);
    if (result._VECTptr->size() == 6) {
        for (int i = 0; i < 6; i++) {
            PRINTED(c, (*result._VECTptr)[i]);
            if (strchr(c, 'x') || strchr(c, 'y'))
                return 0;
        }
        s = text;
        gen g4(s);
        g4 = recursive_normal(g4, 0);
        PRINTED(c, g4);
        return strstr(c, "x^2") || strstr(c, "y^2") || strstr(c, "x*y");
    }
    return 0;
}

}
