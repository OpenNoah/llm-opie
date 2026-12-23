#ifndef DMSGIACFUNCTION_H
#define DMSGIACFUNCTION_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmstypes.h"
#include <qcanvas.h>
#include <qstring.h>

class DMSFunction;
class DMSIntervalStepGugan;
class DMSParameterPoint;
class QCanvasItem;
class QPushButton;

class DMSGiacFunction
{
public:
    void ComputeStatDistributing(int, double *, QString, QString, double);
    void ComputeStatMix(double *, double *, QString, QString, QString, QString, QString, double);
    int ComputeStat(int, double *, double *, double);
    double *vectorTransform(double *, double);
    void ComputeStatCurrency(QString);
    void ComputeStatFloatingPoint(QString);
    void ComputeStatEquationValue(QString);
    void LagrangePlot(tag_CDMSPOINT *, int, int);
    double GetFunctionIntegrateValue(std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
                                     int *);
    void LinearPlanningCAS(tag_CDMSPOINT *, tag_CDMSPOINT *, double *, double *,
                           std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
                           std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
                           std::basic_string<char, std::char_traits<char>, std::allocator<char> > *,
                           std::basic_string<char, std::char_traits<char>, std::allocator<char> > *);
    void GetExpRegression(std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
                          double *, double *);
    void LinearRegionCAS(std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
                         int *, int *);
    int JudgeFormula(std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
                     double *);
    void GetLogRegression(std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
                          double *, double *);
    void Fittingequation(tag_CDMSPOINT *, int, double *, int);
    void DecimalFraction(double);
    DMSGiacFunction *Derivative(char *);
    DMSGiacFunction *Simplif(const char *);
    DMSGiacFunction *string2mathml(const char *);
    int TestFunctionConicStr(char *);
    void getFunctionConicCoeffStr(char *, char **);
    void getFunctionConicCoeff(char *, char **);
    int TestFunctionStruct(char *);
    void getFunctionLineCoeff(char *, char **, int);
    bool loadso();
    void unloadso();

    static int m_pGiacHandle;    // 4 bytes

public:
    int                     m_0;    // not seen in use
    QString                 m_4;
    QString                 m_8;
    QString                 m_12;
    QString                 m_16;
    QString                 m_20;
    double                  m_24;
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
    double                  m_424;
    int                     m_432[98];    // not seen in use
    int                     m_824;
    int                     m_828;
    int                     m_832[98];    // not seen in use
    bool                    m_1224;
    int                     m_1228;    // not seen in use
};

#endif
