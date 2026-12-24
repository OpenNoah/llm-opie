#ifndef DMSGIACFUNCTION_H
#define DMSGIACFUNCTION_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmstypes.h"
#include "dmshostcanvas.h"
#include <qcanvas.h>
#include <qstring.h>
#include <string>

class DMSFunction;
class DMSIntervalStepGugan;
class DMSParameterPoint;
class QCanvasItem;
class QPushButton;

// The functions of libdmsgiac.so, which is opened with the first call. Without it they return 0 or an empty result.
class DMSGiacFunction
{
public:
    static tag_StatResult ComputeStatDistributing(int, double *, QString, QString, double);
    static tag_StatResult ComputeStatMix(double *, double *, QString, QString, QString, QString, QString, double);
    static tag_StatResult ComputeStat(int, double *, double *, double);
    static QString vectorTransform(double *, double);
    static QString ComputeStatCurrency(QString);
    static QString ComputeStatFloatingPoint(QString);
    static QString ComputeStatEquationValue(QString);
    static QString LagrangePlot(tag_CDMSPOINT *, int, int);
    static double GetFunctionIntegrateValue(std::string, int *);
    static int LinearPlanningCAS(tag_CDMSPOINT *, tag_CDMSPOINT *, double *, double *, std::string, std::string, std::string *, std::string *);
    static int GetExpRegression(std::string, double *, double *);
    static tag_CDMSPOINT *LinearRegionCAS(std::string, int *, int *);
    static int JudgeFormula(std::string, double *);
    static int GetLogRegression(std::string, double *, double *);
    static int Fittingequation(tag_CDMSPOINT *, int, double *, int);
    static QString DecimalFraction(double);
    static QString Derivative(char *);
    static QString Simplif(const char *);
    static std::string string2mathml(const char *);
    static int TestFunctionConicStr(char *);
    static void getFunctionConicCoeffStr(char *, char **);
    static void getFunctionConicCoeff(char *, char **);
    static int TestFunctionStruct(char *);
    static void getFunctionLineCoeff(char *, char **, int);
    static bool loadso();
    static void unloadso();

    static void *m_pGiacHandle;    // from dlopen()
};

class IterateNet : public DMSBaseAttribute, public QCanvasLine
{
    Q_OBJECT
public:
    IterateNet(QCanvas *);
    virtual ~IterateNet();
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual bool getModified() { compute(); return false; }
    virtual void compute();

private slots:
    void Exit();

public:
    int                     m_364;    // not seen in use
    double                  m_368;
    double                  m_376;
    QPushButton *           m_384;
    QCanvas *               m_388;
    DMSFunction *           m_392;
    DMSParameterPoint *     m_396;
    DMSIntervalStepGugan *  m_400;
    DMSIntervalStepGugan *  m_404;
    DMSIntervalStepGugan *  m_408;
    int                     m_412;    // not seen in use
    double                  m_416;
    double                  m_424[50];
    double                  m_824[50];
    bool                    m_1224;
    int                     m_1228;    // not seen in use
};

#endif
