// Opens libdmsgiac.so and calls its functions by name.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <dlfcn.h>

#include <qpainter.h>
#include <qpixmap.h>
#include <qpushbutton.h>

#include "dmscirclegugan.h"
#include "dmsconstrainpoint.h"
#include "dmsfunction.h"
#include "dmsgeometry.h"
#include "dmsgiacfunction.h"
#include "dmsglobals.h"
#include "dmshandle.h"
#include "dmsparameterpoint.h"
#include "dmstext.h"
#include "dmstracepixmap.h"
#include "dmsvariables.h"
#include "dmathview.h"
#include "mainwindow.h"

#include "dmshostinit.h"
#include <qapplication.h>  // not needed; with it the compiler makes the same code as the vendor's

// Vendor: nothing catches the exceptions of Giac, so wrong input (x^2+ for a conic) ends the program. Elsewhere the call counts
// as one without a result: what the function returns without the library, or GIAC_FAILED(..).
#ifdef __mips__
#define TRY_GIAC
#define END_GIAC
#define GIAC_FAILED(result)
#else
#define TRY_GIAC try {
#define END_GIAC } catch (...) {}
#define GIAC_FAILED(result) } catch (...) { return result; }
#endif

void *DMSGiacFunction::m_pGiacHandle = 0;

bool DMSGiacFunction::loadso()
{
    if (!m_pGiacHandle) {
        m_pGiacHandle = dlopen("libdmsgiac.so", RTLD_LAZY);
        return m_pGiacHandle != 0;
    }
    return true;
}

tag_StatResult DMSGiacFunction::ComputeStatDistributing(int kind, double *x, QString a, QString b, double count)
{
    tag_StatResult result;
    bool loaded = loadso();
    if (loaded) {
        typedef tag_StatResult (*Function)(int, double *, QString, QString, double);
        Function function = (Function)dlsym(m_pGiacHandle, "ComputeStatDistributing");
        TRY_GIAC
        if (function)
            return function(kind, x, a, b, count);
        END_GIAC
    }
    return result;
}

tag_StatResult DMSGiacFunction::ComputeStatMix(double *x, double *y, QString a, QString b, QString c, QString d, QString e, double count)
{
    tag_StatResult result;
    if (loadso()) {
        typedef tag_StatResult (*Function)(double *, double *, QString, QString, QString, QString, QString, double);
        Function function = (Function)dlsym(m_pGiacHandle, "ComputeStatMix");
        TRY_GIAC
        if (function)
            return function(x, y, a, b, c, d, e, count);
        END_GIAC
    }
    return result;
}

tag_StatResult DMSGiacFunction::ComputeStat(int kind, double *x, double *y, double count)
{
    tag_StatResult result;
    if (loadso()) {
        typedef tag_StatResult (*Function)(int, double *, double *, double);
        Function function = (Function)dlsym(m_pGiacHandle, "ComputeStat");
        TRY_GIAC
        if (function)
            return function(kind, x, y, count);
        END_GIAC
    }
    return result;
}

QString DMSGiacFunction::vectorTransform(double *values, double count)
{
    QString result("");
    if (loadso()) {
        typedef QString (*Function)(double *, double);
        Function function = (Function)dlsym(m_pGiacHandle, "vectorTransform");
        TRY_GIAC
        if (function)
            return function(values, count);
        END_GIAC
    }
    return result;
}

QString DMSGiacFunction::ComputeStatCurrency(QString text)
{
    QString result;
    if (loadso()) {
        typedef QString (*Function)(QString);
        Function function = (Function)dlsym(m_pGiacHandle, "ComputeStatCurrency");
        TRY_GIAC
        if (function)
            return function(text);
        END_GIAC
    }
    return result;
}

QString DMSGiacFunction::ComputeStatFloatingPoint(QString text)
{
    QString result;
    if (loadso()) {
        typedef QString (*Function)(QString);
        Function function = (Function)dlsym(m_pGiacHandle, "ComputeStatFloatingPoint");
        TRY_GIAC
        if (function)
            return function(text);
        END_GIAC
    }
    return result;
}

QString DMSGiacFunction::ComputeStatEquationValue(QString text)
{
    QString result;
    if (loadso()) {
        typedef QString (*Function)(QString);
        Function function = (Function)dlsym(m_pGiacHandle, "ComputeStatEquationValue");
        TRY_GIAC
        if (function)
            return function(text);
        END_GIAC
    }
    return result;
}

QString DMSGiacFunction::LagrangePlot(tag_CDMSPOINT *points, int count, int kind)
{
    QString result("undef");
    if (loadso()) {
        typedef QString (*Function)(tag_CDMSPOINT *, int, int);
        Function function = (Function)dlsym(m_pGiacHandle, "LagrangePlot");
        TRY_GIAC
        if (function)
            return function(points, count, kind);
        END_GIAC
    }
    return result;
}

double DMSGiacFunction::GetFunctionIntegrateValue(std::string text, int *ok)
{
    double value = 0;
    if (loadso()) {
        typedef double (*Function)(std::string, int *);
        Function function = (Function)dlsym(m_pGiacHandle, "IntegrateCas");
#ifndef __mips__
        *ok = 0;
#endif
        TRY_GIAC
        if (function)
            value = function(text, ok);
        else
            *ok = 0;
        END_GIAC
    }
    return value;
}

int DMSGiacFunction::LinearPlanningCAS(tag_CDMSPOINT *a, tag_CDMSPOINT *b, double *c, double *d, std::string e, std::string f,
                                       std::string *g, std::string *h)
{
    if (loadso()) {
        typedef int (*Function)(tag_CDMSPOINT *, tag_CDMSPOINT *, double *, double *, std::string, std::string,
                                std::string *, std::string *);
        Function function = (Function)dlsym(m_pGiacHandle, "LinearPlanningCAS");
        TRY_GIAC
        if (function)
            return function(a, b, c, d, e, f, g, h);
        END_GIAC
    }
    return 0;
}

int DMSGiacFunction::GetExpRegression(std::string text, double *a, double *b)
{
    if (loadso()) {
        typedef int (*Function)(std::string, double *, double *);
        Function function = (Function)dlsym(m_pGiacHandle, "ExpRegression");
        TRY_GIAC
        if (function)
            return function(text, a, b);
        END_GIAC
    }
    return 0;
}

tag_CDMSPOINT * DMSGiacFunction::LinearRegionCAS(std::string text, int *count, int *kind)
{
    if (loadso()) {
        typedef tag_CDMSPOINT *(*Function)(std::string, int *, int *);
        Function function = (Function)dlsym(m_pGiacHandle, "LinearRegionCAS");
        TRY_GIAC
        if (function)
            return function(text, count, kind);
        GIAC_FAILED((*count = 1, (tag_CDMSPOINT *)0))     // *count is the error, 0 is none
    }
    return 0;
}

int DMSGiacFunction::JudgeFormula(std::string text, double *value)
{
    if (loadso()) {
        typedef int (*Function)(std::string, double *);
        Function function = (Function)dlsym(m_pGiacHandle, "JudgeFormula");
        TRY_GIAC
        if (function)
            return function(text, value);
        END_GIAC
    }
    return 0;
}

int DMSGiacFunction::GetLogRegression(std::string text, double *a, double *b)
{
    if (loadso()) {
        typedef int (*Function)(std::string, double *, double *);
        Function function = (Function)dlsym(m_pGiacHandle, "LogRegression");
        TRY_GIAC
        if (function)
            return function(text, a, b);
        END_GIAC
    }
    return 0;
}

int DMSGiacFunction::Fittingequation(tag_CDMSPOINT *points, int count, double *coef, int degree)
{
    if (loadso()) {
        typedef int (*Function)(tag_CDMSPOINT *, int, double *, int);
        Function function = (Function)dlsym(m_pGiacHandle, "Fittingequation");
        TRY_GIAC
        if (function)
            return function(points, count, coef, degree);
        END_GIAC
    }
    return 0;
}

QString DMSGiacFunction::DecimalFraction(double x)
{
    QString result("");
    if (loadso()) {
        typedef QString (*Function)(double);
        Function function = (Function)dlsym(m_pGiacHandle, "DecimalFraction");
        TRY_GIAC
        if (function)
            return function(x);
        END_GIAC
    }
    return result;
}

QString DMSGiacFunction::Derivative(char *text)
{
    if (loadso()) {
        typedef QString (*Function)(char *);
        Function function = (Function)dlsym(m_pGiacHandle, "Derivative");
        TRY_GIAC
        if (function)
            return function(text);
        GIAC_FAILED("")     // as for a function without a derivative
    }
    static char zero[] = "0";
    return zero;
}

QString DMSGiacFunction::Simplif(const char *text)
{
    if (loadso()) {
        typedef QString (*Function)(const char *);
        Function function = (Function)dlsym(m_pGiacHandle, "Simplif");
        TRY_GIAC
        if (function)
            return function(text);
        GIAC_FAILED(text)     // not simplified
    }
    static char zero[] = "0";
    return zero;
}

// Vendor: throws an exception without the library, the string is made from a null pointer.
std::string DMSGiacFunction::string2mathml(const char *text)
{
    if (loadso()) {
        typedef std::string (*Function)(const char *);
        Function function = (Function)dlsym(m_pGiacHandle, "string2mathml");
        TRY_GIAC
        if (function)
            return function(text);
        END_GIAC
    }
#ifdef __mips__
    return 0;
#else
    return "";
#endif
}

int DMSGiacFunction::TestFunctionConicStr(char *text)
{
    if (loadso()) {
        typedef int (*Function)(char *);
        Function function = (Function)dlsym(m_pGiacHandle, "TestFunctionConic");
        TRY_GIAC
        if (function)
            return function(text);
        END_GIAC
    }
    return 0;
}

void DMSGiacFunction::getFunctionConicCoeffStr(char *text, char **coef)
{
    if (loadso()) {
        typedef void (*Function)(char *, char **);
        Function function = (Function)dlsym(m_pGiacHandle, "FunctionConicCoeffStr");
        TRY_GIAC
        if (function) {
            function(text, coef);
            return;
        }
        END_GIAC
    }
    for (int i = 0; i < 6; i++) {
#ifndef __mips__
        free(coef[i]);      // set before an exception; the callers pass zeros
#endif
        coef[i] = 0;
    }
}

void DMSGiacFunction::getFunctionConicCoeff(char *text, char **coef)
{
    if (loadso()) {
        typedef void (*Function)(char *, char **);
        Function function = (Function)dlsym(m_pGiacHandle, "FunctionConicCoeff");
        TRY_GIAC
        if (function) {
            function(text, coef);
            return;
        }
        END_GIAC
    }
    for (int i = 0; i < 6; i++) {
#ifndef __mips__
        free(coef[i]);      // set before an exception; the callers pass zeros
#endif
        coef[i] = 0;
    }
}

int DMSGiacFunction::TestFunctionStruct(char *text)
{
    if (loadso()) {
        typedef int (*Function)(char *);
        Function function = (Function)dlsym(m_pGiacHandle, "TestFunctionStr");
        TRY_GIAC
        if (function)
            return function(text);
        END_GIAC
    }
    return 0;
}

void DMSGiacFunction::getFunctionLineCoeff(char *text, char **coef, int degree)
{
    if (loadso()) {
        typedef void (*Function)(char *, char **, int);
        Function function = (Function)dlsym(m_pGiacHandle, "FunctionLineCoeff");
        TRY_GIAC
        if (function) {
            function(text, coef, degree);
            return;
        }
        END_GIAC
    }
    for (int i = 0; i < degree + 1; i++) {
#ifndef __mips__
        free(coef[i]);      // set before an exception; the callers pass zeros
#endif
        coef[i] = 0;
    }
}

void DMSGiacFunction::unloadso()
{
    if (m_pGiacHandle)
        dlclose(m_pGiacHandle);
    m_pGiacHandle = 0;
}
