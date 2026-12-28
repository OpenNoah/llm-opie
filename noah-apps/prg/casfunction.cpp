// Ten lists with names of functions of the computer algebra system. The first entry of a list is its title.

#include "casfunction.h"

#include <qcombobox.h>
#include <qfont.h>
#include <qgroupbox.h>
#include <qlayout.h>
#include <string.h>
#include <iostream>

// CASFUNCTION_V1: the state of libcas (V1.0): the special functions of a list stand behind a line, no words of a program
#ifdef CASFUNCTION_V1
#include <qtextcodec.h>
#define TEXT(s) QTextCodec::codecForName("GBK")->toUnicode(s)
#define SEPARATOR "---------------"
#else
#define TEXT(s) tr(s)
#endif
#define COUNT(list) int(sizeof(list) / sizeof(list[0]))

static const QString calculatorName[] = {
    "计算", "abs()", "ceil()", "conj()", "evalc()", "evalf()", "exact()", "floor()", "im()", " intersect ",
    "inverse()", "max()", "min()", " minus ", "rand()", "rational()", "re()", "round()", "sqrt()", "sum()", " union ",
};
static const QString simplifyName[] = {
    "化简", "acos2asin()", "acos2atan()", "asin2acos()", "asin2atan()", "atan2acos()", "atan2asin()", "convert()",
    "exp2trig()", "halftan()", "lnexpand()", "simplify()", "subst()", "tcollect()", "texpand()", "tlin()",
    "trig2exp()", "trigcos()", "trigsin()", "trigtan()",
};
static const QString integerName[] = {
    "整数", "divisors()", "euler()", "factorial()", "gcd()", "ichrem()", "ifactor()", "iquorem()", "isprime()",
    "lcm()", " mod ", "nextprime()",
};
static const QString functionName[] = {
#ifdef CASFUNCTION_V1
    "函数方程", "assume()", "csolve()", "exp()", "fmax()", "fmin()", "fsolve()", "indets()", "ln()", "log10()",
    "logb()", "sign()", "solve()", SEPARATOR, "dsolve()", "lagrange()",
#else
    "函数方程", "assume()", "csolve()", "dsolve()", "exp()", "fmax()", "fmin()", "fsolve()", "indets()", "lagrange()",
    "ln()", "log10()", "logb()", "preval()", "sign()", "solve()",
#endif
};
static const QString mulitemName[] = {
#ifdef CASFUNCTION_V1
    "多项式", "canonical()", "degree()", "expand()", "factor()", "gauss()", "gcd()", "lcm()", "lcoeff()", "pcoeff()",
    "quorem()", SEPARATOR, "gbasis()", "greduce()", "resultant()",
#else
    "多项式", "canonical()", "degree()", "expand()", "factor()", "gauss()", "gbasis()", "gcd()", "greduce()", "lcm()",
    "lcoeff()", "pcoeff()", "quorem()", "resultant()",
#endif
};
static const QString vectorName[] = {
#ifdef CASFUNCTION_V1
    "矩阵向量", "cross()", "dot()", "l1norm()", SEPARATOR, "basis()", "charpoly()", "det()", "egv()", "eigenvals()",
    "gaussjord()", "jordan()", "l2norm()", "minpoly()", "quadratic()", "rank()", "submat()", "subsop()",
    "sylvester()", "trace()", "tran()",
#else
    "矩阵向量", "basis()", "charpoly()", "cross()", "det()", "dot()", "egv()", "eigenvals()", "gaussjord()",
    "jordan()", "l1norm()", "l2norm()", "minpoly()", "quadratic()", "rank()", "submat()", "subsop()", "sylvester()",
    "trace()", "tran()",
#endif
};
static const QString triangleName[] = {
    "三角", "acos()", "acot()", "acsc()", "asec()", "asin()", "atan()", "cos()", "cot()", "csc()", "sec()", "sin()",
    "tan()",
};
static const QString calculusName[] = {
    "微积分", "diff()", "integrate()", "limit()", "taylor()",
};
static const QString statisticsName[] = {
#ifdef CASFUNCTION_V1
    "统计", "comb()", "mean()", "median()", "perm()", "stddev()", "variance()", SEPARATOR, "correlation()",
    "covariance()", "normald()",
#else
    "统计", "comb()", "correlation()", "covariance()", "mean()", "median()", "normald()", "perm()", "stddev()",
    "variance()",
#endif
};
static const QString otherName[] = {
#ifdef CASFUNCTION_V1
    "常量", "parfrac", "polynom",
#else
    "编程及常量", " (  ):={\n\n}", "local ", "if(  ){\n\n}", "else{\n\n}", "for(  ;  ;  ){\n\n}", "while(  ){\n\n}",
    "switch(  ){\n\n}", "case: ", "break;", "continue;", "default:", "return ", "print( )", "parfrac", "polynom",
#endif
};

CASFunction::CASFunction(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    setFont(QFont("times", 14));
    setFixedSize(210, 154);
    initUI();
}

void CASFunction::initUI()
{
    m_box = new QGroupBox(TEXT(""), this);
    m_box->setGeometry(1, 1, 208, 152);
    m_box->setFont(QFont("times", 14));

    m_calculator = new QComboBox(FALSE, this);
    m_calculator->setFixedSize(95, 27);
    m_calculator->setEditable(FALSE);
    int i;
    for (i = 0; i < COUNT(calculatorName); i++)
        m_calculator->insertItem(TEXT(calculatorName[i].latin1()), i);
    m_calculator->setCurrentItem(0);
    m_calculator->setMaxCount(COUNT(calculatorName) - 1);

    m_integer = new QComboBox(FALSE, this);
    m_integer->setFixedSize(95, 27);
    m_integer->setEditable(FALSE);
    for (i = 0; i < COUNT(integerName); i++)
        m_integer->insertItem(TEXT(integerName[i].latin1()), i);
    m_integer->setMaxCount(COUNT(integerName) - 1);
    m_integer->setCurrentItem(0);

    m_mulitem = new QComboBox(FALSE, this);
    m_mulitem->setFixedSize(95, 27);
    m_mulitem->setEditable(FALSE);
    for (i = 0; i < COUNT(mulitemName); i++)
        m_mulitem->insertItem(TEXT(mulitemName[i].latin1()), i);
    m_mulitem->setCurrentItem(0);
    m_mulitem->setMaxCount(COUNT(mulitemName) - 1);

    m_triangle = new QComboBox(FALSE, this);
    m_triangle->setFixedSize(95, 27);
    m_triangle->setEditable(FALSE);
    for (i = 0; i < COUNT(triangleName); i++)
        m_triangle->insertItem(TEXT(triangleName[i].latin1()), i);
    m_triangle->setCurrentItem(0);
    m_triangle->setMaxCount(COUNT(triangleName) - 1);

    m_calculus = new QComboBox(FALSE, this);
    m_calculus->setFixedSize(95, 27);
    m_calculus->setEditable(FALSE);
    for (i = 0; i < COUNT(calculusName); i++)
        m_calculus->insertItem(TEXT(calculusName[i].latin1()), i);
    m_calculus->setCurrentItem(0);
    m_calculus->setMaxCount(COUNT(calculusName) - 1);

    m_statistics = new QComboBox(FALSE, this);
    m_statistics->setFixedSize(95, 27);
    m_statistics->setEditable(FALSE);
    for (i = 0; i < COUNT(statisticsName); i++)
        m_statistics->insertItem(TEXT(statisticsName[i].latin1()), i);
    m_statistics->setCurrentItem(0);
    m_statistics->setMaxCount(COUNT(statisticsName) - 1);

    m_simplify = new QComboBox(FALSE, this);
    m_simplify->setFixedSize(95, 27);
    m_simplify->setEditable(FALSE);
    for (i = 0; i < COUNT(simplifyName); i++)
        m_simplify->insertItem(TEXT(simplifyName[i].latin1()), i);
    m_simplify->setCurrentItem(0);
    m_simplify->setMaxCount(COUNT(simplifyName) - 1);

    m_function = new QComboBox(FALSE, this);
    m_function->setFixedSize(95, 27);
    m_function->setEditable(FALSE);
    for (i = 0; i < COUNT(functionName); i++)
        m_function->insertItem(TEXT(functionName[i].latin1()), i);
    m_function->setCurrentItem(0);
    m_function->setMaxCount(COUNT(functionName) - 1);

    m_vector = new QComboBox(FALSE, this);
    m_vector->setFixedSize(95, 27);
    m_vector->setEditable(FALSE);
    for (i = 0; i < COUNT(vectorName); i++)
        m_vector->insertItem(TEXT(vectorName[i].latin1()), i);
    m_vector->setCurrentItem(0);
    m_vector->setMaxCount(COUNT(vectorName) - 1);

    m_other = new QComboBox(FALSE, this);
    m_other->setFixedSize(95, 27);
    m_other->setEditable(FALSE);
    for (i = 0; i < COUNT(otherName); i++)
        m_other->insertItem(TEXT(otherName[i].latin1()), i);
    m_other->setCurrentItem(0);
    m_other->setMaxCount(COUNT(otherName) - 1);

    QHBoxLayout *line1 = new QHBoxLayout;
    line1->addStretch();
    line1->addWidget(m_calculator);
    line1->addStretch();
    line1->addWidget(m_simplify);
    line1->addStretch();
    QHBoxLayout *line2 = new QHBoxLayout;
    line2->addStretch();
    line2->addWidget(m_integer);
    line2->addStretch();
    line2->addWidget(m_mulitem);
    line2->addStretch();
    QHBoxLayout *line3 = new QHBoxLayout;
    line3->addStretch();
    line3->addWidget(m_function);
    line3->addStretch();
    line3->addWidget(m_calculus);
    line3->addStretch();
    QHBoxLayout *line4 = new QHBoxLayout;
    line4->addStretch();
    line4->addWidget(m_vector);
    line4->addStretch();
    line4->addWidget(m_triangle);
    line4->addStretch();
    QHBoxLayout *line5 = new QHBoxLayout;
    line5->addStretch();
    line5->addWidget(m_statistics);
    line5->addStretch();
    line5->addWidget(m_other);
    line5->addStretch();
    QVBoxLayout *lines = new QVBoxLayout(this);
    lines->addLayout(line1);
    lines->addLayout(line2);
    lines->addLayout(line3);
    lines->addLayout(line4);
    lines->addLayout(line5);

    connect(m_calculator, SIGNAL(activated(int)), this, SLOT(InputCalculator(int)));
    connect(m_integer, SIGNAL(activated(int)), this, SLOT(InputInteger(int)));
    connect(m_mulitem, SIGNAL(activated(int)), this, SLOT(InputMulItem(int)));
    connect(m_calculus, SIGNAL(activated(int)), this, SLOT(InputCalculus(int)));
    connect(m_simplify, SIGNAL(activated(int)), this, SLOT(InputSimplify(int)));
    connect(m_function, SIGNAL(activated(int)), this, SLOT(InputFunction(int)));
    connect(m_vector, SIGNAL(activated(int)), this, SLOT(InputVector(int)));
    connect(m_triangle, SIGNAL(activated(int)), this, SLOT(InputTriangle(int)));
    connect(m_statistics, SIGNAL(activated(int)), this, SLOT(InputStatistics(int)));
    connect(m_other, SIGNAL(activated(int)), this, SLOT(InputOther(int)));
}

void CASFunction::InputCalculator(int index)
{
    if (m_calculator->currentItem() != 0) {
        m_calculator->setCurrentItem(0);
        enterBtnClicked(TEXT(calculatorName[index].latin1()));
    }
}

void CASFunction::InputMulItem(int index)
{
    if (m_mulitem->currentItem() != 0) {
        m_mulitem->setCurrentItem(0);
        enterBtnClicked(TEXT(mulitemName[index].latin1()));
    }
}

void CASFunction::InputInteger(int index)
{
    if (m_integer->currentItem() != 0) {
        m_integer->setCurrentItem(0);
        enterBtnClicked(TEXT(integerName[index].latin1()));
    }
}

void CASFunction::InputCalculus(int index)
{
    if (m_calculus->currentItem() != 0) {
        m_calculus->setCurrentItem(0);
        enterBtnClicked(TEXT(calculusName[index].latin1()));
    }
}

void CASFunction::InputSimplify(int index)
{
    if (m_simplify->currentItem() != 0) {
        m_simplify->setCurrentItem(0);
        enterBtnClicked(TEXT(simplifyName[index].latin1()));
    }
}

void CASFunction::InputFunction(int index)
{
    if (m_function->currentItem() != 0) {
        m_function->setCurrentItem(0);
        enterBtnClicked(TEXT(functionName[index].latin1()));
    }
}

void CASFunction::InputVector(int index)
{
    if (m_vector->currentItem() != 0) {
        m_vector->setCurrentItem(0);
        enterBtnClicked(TEXT(vectorName[index].latin1()));
    }
}

void CASFunction::InputTriangle(int index)
{
    if (m_triangle->currentItem() != 0) {
        m_triangle->setCurrentItem(0);
        enterBtnClicked(TEXT(triangleName[index].latin1()));
    }
}

void CASFunction::InputStatistics(int index)
{
    if (m_statistics->currentItem() != 0) {
        m_statistics->setCurrentItem(0);
        enterBtnClicked(TEXT(statisticsName[index].latin1()));
    }
}

void CASFunction::InputOther(int index)
{
    if (m_other->currentItem() != 0) {
        m_other->setCurrentItem(0);
        enterBtnClicked(TEXT(otherName[index].latin1()));
    }
}

void CASFunction::enterBtnClicked(QString s)
{
#ifdef CASFUNCTION_V1
    if (s != SEPARATOR)
#endif
    {
        strcpy(m_text, s.latin1());
        emit clickinput(s);
    }
}

CASFunction::~CASFunction()
{
    delete m_calculator;
    m_calculator = 0;
    delete m_integer;
    m_integer = 0;
    delete m_mulitem;
    m_mulitem = 0;
}
