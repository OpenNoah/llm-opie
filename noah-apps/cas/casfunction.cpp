// Nine lists with the names of functions of the computer algebra system.
// The first entry of a list is its title.

#include "casfunction.h"

#include <iostream>
#include <qcombobox.h>
#include <qfont.h>
#include <qgroupbox.h>
#include <qlayout.h>
#include <string.h>

#define SEPARATOR "---------------"

static const QString calculatorName[] = {
    "计算", "ceil()", "evalf()", "exact()", "floor()", "max()", "mean()", "median()", "min()", "rational()",
    "round()", "sum()", SEPARATOR, "abs()", "denom()", "numer()", "rand()", "sqrt()", SEPARATOR,
    "arg()", "comb()", "conj()", "evalc()", "im()", " intersect ", " minus ", "perm()", "re()", " union ",
    SEPARATOR, "fft()", "ifft()", "ilaplace()", "laplace()",
};
static const QString simplifyName[] = {
    "化简", "convert()", "simplify()", "subst()", SEPARATOR, "acos2asin()", "acos2atan()", "asin2acos()",
    "asin2atan()", "atan2acos()", "atan2asin()", "exp2trig()", "halftan()", "lnexpand()", "tcollect()", "texpand()",
    "tlin()", "trig2exp()", "trigcos()", "trigsin()", "trigtan()",
};
static const QString integerName[] = {
    "整数", "divisors()", "euler()", "gcd()", "ichrem()", "idivis()", "ifactor()", "iquorem()", "isprime()", "lcm()",
    " mod ", "nextprime()", "prevprime()", SEPARATOR, "factorial()",
};
static const QString functionName[] = {
    "函数方程", "assume()", "fmax()", "fmin()", "solve()", SEPARATOR, "csolve()", "exp()", "fsolve()",
    "indets()", "ln()", "log10()", "logb()", "sign()", SEPARATOR, "dsolve()", "lagrange()",
};
static const QString mulitemName[] = {
    "多项式", "canonical()", "content()", "degree()", "expand()", "factor()", "gcd()", "lcm()", "lcoeff()",
    "pcoeff()", "primpart()", "quorem()", SEPARATOR, "gauss()", "gbasis()", "greduce()", "resultant()",
};
static const QString vectorName[] = {
    "矩阵向量", "cross()", "dot()", "l2norm()", "maxnorm()", "normalize()", SEPARATOR, "append()", "at()",
    "basis()", "charpoly()", "det()", "egv()", "eigenvals()", "gaussjord()", "head()", "identity()", "inverse()",
    "jordan()", "l1norm()", "map()", "minpoly()", "newList()", "quadratic()", "rank()", "remove()", "revlist()",
    "select()", "size()", "sort()", "submat()", "subsop()", "sylvester()", "trace()", "tran()",
};
static const QString triangleName[] = {
    "三角", "cos()", "sin()", "tan()", SEPARATOR, "acos()", "acot()", "acsc()", "asec()", "asin()", "atan()",
    "cot()", "csc()", "sec()",
};
static const QString calculusName[] = {
    "微积分", "diff()", "integrate()", "limit()", SEPARATOR, "arcLen()", "curl()", "divergence()", "grad()",
    "taylor()",
};
static const QString sequenceName[] = {
    "数列", "rsolve()", "sum()",
};

CASFunction::CASFunction(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    setFont(QFont("times", 14));
    setFixedSize(225, 154);
    initUI();
}

void CASFunction::initUI()
{
    m_box = new QGroupBox(tr(""), this);
    m_box->setGeometry(1, 1, 223, 152);
    m_box->setFont(QFont("times", 14));

    QFont f("Times", 16);
    int i;

    m_calculator = new QComboBox(FALSE, this);
    m_calculator->setFont(f);
    m_calculator->setFixedSize(105, 27);
    m_calculator->setEditable(FALSE);
    for (i = 0; i < 34; i++)
        m_calculator->insertItem(tr(calculatorName[i].latin1()), i);
    m_calculator->setCurrentItem(0);
    m_calculator->setMaxCount(33);

    m_integer = new QComboBox(FALSE, this);
    m_integer->setFont(f);
    m_integer->setFixedSize(105, 27);
    m_integer->setEditable(FALSE);
    for (i = 0; i < 15; i++)
        m_integer->insertItem(tr(integerName[i].latin1()), i);
    m_integer->setMaxCount(14);
    m_integer->setCurrentItem(0);

    m_mulitem = new QComboBox(FALSE, this);
    m_mulitem->setFont(f);
    m_mulitem->setFixedSize(105, 27);
    m_mulitem->setEditable(FALSE);
    for (i = 0; i < 17; i++)
        m_mulitem->insertItem(tr(mulitemName[i].latin1()), i);
    m_mulitem->setCurrentItem(0);
    m_mulitem->setMaxCount(16);

    m_triangle = new QComboBox(FALSE, this);
    m_triangle->setFont(f);
    m_triangle->setFixedSize(105, 27);
    m_triangle->setEditable(FALSE);
    for (i = 0; i < 14; i++)
        m_triangle->insertItem(tr(triangleName[i].latin1()), i);
    m_triangle->setCurrentItem(0);
    m_triangle->setMaxCount(13);

    m_calculus = new QComboBox(FALSE, this);
    m_calculus->setFont(f);
    m_calculus->setFixedSize(105, 27);
    m_calculus->setEditable(FALSE);
    for (i = 0; i < 10; i++)
        m_calculus->insertItem(tr(calculusName[i].latin1()), i);
    m_calculus->setCurrentItem(0);
    m_calculus->setMaxCount(9);

    m_simplify = new QComboBox(FALSE, this);
    m_simplify->setFont(f);
    m_simplify->setFixedSize(105, 27);
    m_simplify->setEditable(FALSE);
    for (i = 0; i < 21; i++)
        m_simplify->insertItem(tr(simplifyName[i].latin1()), i);
    m_simplify->setCurrentItem(0);
    m_simplify->setMaxCount(20);

    m_function = new QComboBox(FALSE, this);
    m_function->setFont(f);
    m_function->setFixedSize(105, 27);
    m_function->setEditable(FALSE);
    for (i = 0; i < 17; i++)
        m_function->insertItem(tr(functionName[i].latin1()), i);
    m_function->setCurrentItem(0);
    m_function->setMaxCount(16);

    m_vector = new QComboBox(FALSE, this);
    m_vector->setFont(f);
    m_vector->setFixedSize(105, 27);
    m_vector->setEditable(FALSE);
    for (i = 0; i < 35; i++)
        m_vector->insertItem(tr(vectorName[i].latin1()), i);
    m_vector->setCurrentItem(0);
    m_vector->setMaxCount(34);

    m_sequence = new QComboBox(FALSE, this);
    m_sequence->setFont(f);
    m_sequence->setFixedSize(105, 27);
    m_sequence->setEditable(FALSE);
    for (i = 0; i < 3; i++)
        m_sequence->insertItem(tr(sequenceName[i].latin1()), i);
    m_sequence->setCurrentItem(0);
    m_sequence->setMaxCount(2);

    QGridLayout *grid = new QGridLayout(this, 5, 2);
    grid->addWidget(m_calculator, 0, 0);
    grid->addWidget(m_simplify, 0, 1);
    grid->addWidget(m_integer, 1, 0);
    grid->addWidget(m_mulitem, 1, 1);
    grid->addWidget(m_function, 2, 0);
    grid->addWidget(m_calculus, 2, 1);
    grid->addWidget(m_vector, 3, 0);
    grid->addWidget(m_triangle, 3, 1);
    grid->addWidget(m_sequence, 4, 0);

    connect(m_calculator, SIGNAL(activated(int)), this, SLOT(InputCalculator(int)));
    connect(m_integer, SIGNAL(activated(int)), this, SLOT(InputInteger(int)));
    connect(m_mulitem, SIGNAL(activated(int)), this, SLOT(InputMulItem(int)));
    connect(m_calculus, SIGNAL(activated(int)), this, SLOT(InputCalculus(int)));
    connect(m_simplify, SIGNAL(activated(int)), this, SLOT(InputSimplify(int)));
    connect(m_function, SIGNAL(activated(int)), this, SLOT(InputFunction(int)));
    connect(m_vector, SIGNAL(activated(int)), this, SLOT(InputVector(int)));
    connect(m_triangle, SIGNAL(activated(int)), this, SLOT(InputTriangle(int)));
    connect(m_sequence, SIGNAL(activated(int)), this, SLOT(InputSequence(int)));
}

void CASFunction::InputCalculator(int index)
{
    if (m_calculator->currentItem() != 0) {
        m_calculator->setCurrentItem(0);
        enterBtnClicked(tr(calculatorName[index].latin1()));
    }
}

void CASFunction::InputMulItem(int index)
{
    if (m_mulitem->currentItem() != 0) {
        m_mulitem->setCurrentItem(0);
        enterBtnClicked(tr(mulitemName[index].latin1()));
    }
}

void CASFunction::InputInteger(int index)
{
    if (m_integer->currentItem() != 0) {
        m_integer->setCurrentItem(0);
        enterBtnClicked(tr(integerName[index].latin1()));
    }
}

void CASFunction::InputCalculus(int index)
{
    if (m_calculus->currentItem() != 0) {
        m_calculus->setCurrentItem(0);
        enterBtnClicked(tr(calculusName[index].latin1()));
    }
}

void CASFunction::InputSimplify(int index)
{
    if (m_simplify->currentItem() != 0) {
        m_simplify->setCurrentItem(0);
        enterBtnClicked(tr(simplifyName[index].latin1()));
    }
}

void CASFunction::InputFunction(int index)
{
    if (m_function->currentItem() != 0) {
        m_function->setCurrentItem(0);
        enterBtnClicked(tr(functionName[index].latin1()));
    }
}

void CASFunction::InputVector(int index)
{
    if (m_vector->currentItem() != 0) {
        m_vector->setCurrentItem(0);
        enterBtnClicked(tr(vectorName[index].latin1()));
    }
}

void CASFunction::InputTriangle(int index)
{
    if (m_triangle->currentItem() != 0) {
        m_triangle->setCurrentItem(0);
        enterBtnClicked(tr(triangleName[index].latin1()));
    }
}

void CASFunction::InputSequence(int index)
{
    if (m_sequence->currentItem() != 0) {
        m_sequence->setCurrentItem(0);
        enterBtnClicked(tr(sequenceName[index].latin1()));
    }
}

void CASFunction::enterBtnClicked(QString s)
{
    if (s != SEPARATOR) {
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
    delete m_calculus;
    m_calculus = 0;
    delete m_simplify;
    m_simplify = 0;
    delete m_function;
    m_function = 0;
    delete m_vector;
    m_vector = 0;
    delete m_triangle;
    m_triangle = 0;
    delete m_sequence;
    m_sequence = 0;
}
