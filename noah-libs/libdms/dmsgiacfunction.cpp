// Opens libdmsgiac.so and calls its functions by name. IterateNet draws the iteration x = a * x * (1 - x).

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
#include "dmspublic.h"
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

void DMSGiacFunction::unloadso()
{
    if (m_pGiacHandle)
        dlclose(m_pGiacHandle);
    m_pGiacHandle = 0;
}

bool DMSGiacFunction::loadso()
{
    if (!m_pGiacHandle) {
        m_pGiacHandle = dlopen("libdmsgiac.so", RTLD_LAZY);
        return m_pGiacHandle != 0;
    }
    return true;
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

tag_StatResult DMSGiacFunction::ComputeStatDistributing(int kind, double *x, QString a, QString b, double count)
{
    tag_StatResult result;
    if (loadso()) {
        typedef tag_StatResult (*Function)(int, double *, QString, QString, double);
        Function function = (Function)dlsym(m_pGiacHandle, "ComputeStatDistributing");
        TRY_GIAC
        if (function)
            return function(kind, x, a, b, count);
        END_GIAC
    }
    return result;
}

void IterateNet::Exit()
{
    if (m_pDMathView)
        m_pDMathView->initialize();
}

IterateNet::~IterateNet()
{
    m_pMainWin->m_416 = true;
    if (m_400)
        delete m_400;
    if (m_404)
        delete m_404;
    if (m_408)
        delete m_408;
    if (m_396)
        delete m_396;
    if (m_384)
        delete m_384;
    if (m_392)
        delete m_392;
}

void IterateNet::compute()
{
    if (!m_pTracePixmap)
        return;
    m_pTracePixmap->getPixmap()->fill(Qt::white);
    m_pTracePixmap->m_60->repaintAxesAndGridNoUpdate();
    QPainter p(m_pTracePixmap->getPixmap());
    p.setPen(Qt::black);
    p.drawLine((int)DmsSysX, (int)DmsSysY, (int)(DmsSysX + DmsSysY), 0);
    m_376 = m_408->m_496;
    m_368 = m_400->m_496;
    m_416 = m_404->m_496;
    if (!m_1224) {
        m_396->setDetXY(180, 150);
        m_1224 = true;
    }
    m_424[0] = m_416;
    m_824[0] = 0;
    for (int i = 1; i < m_376; i++) {
#ifndef __mips__
        if (i >= 50)    // the vendor writes behind the arrays
            break;
#endif
        p.setPen(Qt::red);
        if (i & 1) {
            m_424[i] = m_424[i - 1];
            m_824[i] = m_424[i] * m_368 * (1 - m_424[i]);
        } else {
            m_824[i] = m_824[i - 1];
            m_424[i] = m_824[i];
        }
        p.drawLine(dmsPix(XtoScreenX(m_424[i - 1])), dmsPix(YtoScreenY(m_824[i - 1])), dmsPix(XtoScreenX(m_424[i])),
                   dmsPix(YtoScreenY(m_824[i])));
    }
}

IterateNet::IterateNet(QCanvas *canvas)
    : DMSBaseAttribute(canvas), QCanvasLine(canvas)
{
    m_388 = canvas;
    m_1224 = false;
    m_pMainWin->m_416 = false;
    m_400 = new DMSIntervalStepGugan(m_388);
    m_400->m_536 = 0;
    m_400->setDmsNameStr(allotName((NameType)1));
    m_400->setDmsHideName(false);
    m_400->setGugan(QPoint(200, 50), 0.1, 0.1, 4.1);
    m_400->setLength(3.2);
    m_400->show();
    m_404 = new DMSIntervalStepGugan(m_388);
    m_404->m_536 = 0;
    m_404->setDmsNameStr("x0");
    m_404->setDmsHideName(false);
    m_404->setGugan(QPoint(200, 90), 0.1, 0.1, 1);
    m_404->setLength(0.7);
    m_404->show();
    m_404->m_480->setDmsNameStr("初值");
    m_408 = new DMSIntervalStepGugan(m_388);
    m_408->m_536 = 0;
    m_408->setDmsNameStr("n");
    m_408->setDmsHideName(false);
    m_408->setGugan(QPoint(200, 130), 1, 1, 50);
    m_408->m_480->setDmsNameStr("迭代次数");
    m_408->setLength(26);
    m_408->show();
    m_392 = new DMSFunction(m_388);
    m_392->setDmsColor(Qt::black);
    m_392->m_460 = false;
    m_392->setExpress("a*x*(1-x)");
    m_392->setVisible(true);
    m_392->drawfunction();
    m_392->setDmsNameStr("a*x*(1-x)");
    m_392->setDmsHideName(false);
    m_392->m_448->setXY(50, 30);
    m_396 = new DMSParameterPoint(m_388);
    m_396->m_532 = false;
    m_396->setParameterX(m_404->m_484->variableName());
    m_396->setParameterY(0);
    m_396->setDmsHideName(true);
    m_396->setVisible(true);
    m_396->setDmsNameStr("x0");
    m_396->setExpShow(true);
    m_396->compute();
    if (m_388)
        m_388->update();
    m_396->setDetXY(180, 180);
    m_384 = new QPushButton(tr("退出"), m_pDMathView);
    m_384->move(250, 10);
    m_384->setFixedSize(40, 20);
    m_384->show();
    connect(m_384, SIGNAL(clicked()), this, SLOT(Exit()));
    if (m_388)
        m_388->update();
}
