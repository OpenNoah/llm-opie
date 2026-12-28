// Six lists with the names of functions of the computer algebra system.
// The first entry of a list is its title.

#include "juniorcasfunction.h"

#include <iostream>
#include <qcombobox.h>
#include <qfont.h>
#include <qgroupbox.h>
#include <qlayout.h>
#include <string.h>

#define SEPARATOR "---------------"

static const QString calculatorName[] = {
    "计算", "ceil()", "evalf()", "exact()", "floor()", "max()", "mean()", "median()", "min()", "rational()",
    "round()", "sum()", SEPARATOR, "abs()", "denom()", "numer()", "rand()", "sqrt()",
};
static const QString simplifyName[] = {
    "化简", "convert()", "simplify()", "subst()",
};
static const QString integerName[] = {
    "整数", "divisors()", "euler()", "gcd()", "ichrem()", "idivis()", "ifactor()", "iquorem()", "isprime()", "lcm()",
    " mod ", "nextprime()", "prevprime()",
};
static const QString functionName[] = {
    "函数方程", "assume()", "fmax()", "fmin()", "solve()",
};
static const QString mulitemName[] = {
    "多项式", "canonical()", "content()", "degree()", "expand()", "factor()", "gcd()", "lcm()", "lcoeff()",
    "pcoeff()", "primpart()", "quorem()",
};
static const QString triangleName[] = {
    "三角", "cos()", "sin()", "tan()",
};

JuniorCASFunction::JuniorCASFunction(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    setFont(QFont("times", 10));
    setFixedSize(225, 154);
    initUI();
}

void JuniorCASFunction::initUI()
{
    m_box = new QGroupBox(tr(""), this);
    m_box->setGeometry(1, 1, 223, 152);
    m_box->setFont(QFont("times", 14));

    QFont f("Times", 16);
    int i;

    m_calculator = new QComboBox(FALSE, this);
    m_calculator->setFont(f);
    m_calculator->setFixedSize(105, 30);
    m_calculator->setEditable(FALSE);
    for (i = 0; i < 18; i++)
        m_calculator->insertItem(tr(calculatorName[i].latin1()), i);
    m_calculator->setCurrentItem(0);
    m_calculator->setMaxCount(17);

    m_integer = new QComboBox(FALSE, this);
    m_integer->setFont(f);
    m_integer->setFixedSize(105, 30);
    m_integer->setEditable(FALSE);
    for (i = 0; i < 13; i++)
        m_integer->insertItem(tr(integerName[i].latin1()), i);
    m_integer->setMaxCount(12);
    m_integer->setCurrentItem(0);

    m_mulitem = new QComboBox(FALSE, this);
    m_mulitem->setFont(f);
    m_mulitem->setFixedSize(105, 30);
    m_mulitem->setEditable(FALSE);
    for (i = 0; i < 12; i++)
        m_mulitem->insertItem(tr(mulitemName[i].latin1()), i);
    m_mulitem->setCurrentItem(0);
    m_mulitem->setMaxCount(11);

    m_triangle = new QComboBox(FALSE, this);
    m_triangle->setFont(f);
    m_triangle->setFixedSize(105, 30);
    m_triangle->setEditable(FALSE);
    for (i = 0; i < 4; i++)
        m_triangle->insertItem(tr(triangleName[i].latin1()), i);
    m_triangle->setCurrentItem(0);
    m_triangle->setMaxCount(3);

    m_simplify = new QComboBox(FALSE, this);
    m_simplify->setFont(f);
    m_simplify->setFixedSize(105, 30);
    m_simplify->setEditable(FALSE);
    for (i = 0; i < 4; i++)
        m_simplify->insertItem(tr(simplifyName[i].latin1()), i);
    m_simplify->setCurrentItem(0);
    m_simplify->setMaxCount(3);

    m_function = new QComboBox(FALSE, this);
    m_function->setFont(f);
    m_function->setFixedSize(105, 30);
    m_function->setEditable(FALSE);
    for (i = 0; i < 5; i++)
        m_function->insertItem(tr(functionName[i].latin1()), i);
    m_function->setCurrentItem(0);
    m_function->setMaxCount(4);

    QGridLayout *grid = new QGridLayout(this, 3, 2, 5);
    grid->addWidget(m_calculator, 0, 0);
    grid->addWidget(m_simplify, 0, 1);
    grid->addWidget(m_integer, 1, 0);
    grid->addWidget(m_mulitem, 1, 1);
    grid->addWidget(m_function, 2, 0);
    grid->addWidget(m_triangle, 2, 1);

    connect(m_calculator, SIGNAL(activated(int)), this, SLOT(InputCalculator(int)));
    connect(m_integer, SIGNAL(activated(int)), this, SLOT(InputInteger(int)));
    connect(m_mulitem, SIGNAL(activated(int)), this, SLOT(InputMulItem(int)));
    connect(m_simplify, SIGNAL(activated(int)), this, SLOT(InputSimplify(int)));
    connect(m_function, SIGNAL(activated(int)), this, SLOT(InputFunction(int)));
    connect(m_triangle, SIGNAL(activated(int)), this, SLOT(InputTriangle(int)));
}

void JuniorCASFunction::InputCalculator(int index)
{
    if (m_calculator->currentItem() != 0) {
        m_calculator->setCurrentItem(0);
        enterBtnClicked(tr(calculatorName[index].latin1()));
    }
}

void JuniorCASFunction::InputMulItem(int index)
{
    if (m_mulitem->currentItem() != 0) {
        m_mulitem->setCurrentItem(0);
        enterBtnClicked(tr(mulitemName[index].latin1()));
    }
}

void JuniorCASFunction::InputInteger(int index)
{
    if (m_integer->currentItem() != 0) {
        m_integer->setCurrentItem(0);
        enterBtnClicked(tr(integerName[index].latin1()));
    }
}

void JuniorCASFunction::InputSimplify(int index)
{
    if (m_simplify->currentItem() != 0) {
        m_simplify->setCurrentItem(0);
        enterBtnClicked(tr(simplifyName[index].latin1()));
    }
}

void JuniorCASFunction::InputFunction(int index)
{
    if (m_function->currentItem() != 0) {
        m_function->setCurrentItem(0);
        enterBtnClicked(tr(functionName[index].latin1()));
    }
}

void JuniorCASFunction::InputTriangle(int index)
{
    if (m_triangle->currentItem() != 0) {
        m_triangle->setCurrentItem(0);
        enterBtnClicked(tr(triangleName[index].latin1()));
    }
}

void JuniorCASFunction::enterBtnClicked(QString s)
{
    if (s != SEPARATOR) {
        strcpy(m_text, s.latin1());
        emit clickinput(s);
    }
}

JuniorCASFunction::~JuniorCASFunction()
{
    delete m_calculator;
    m_calculator = 0;
    delete m_integer;
    m_integer = 0;
    delete m_mulitem;
    m_mulitem = 0;
    delete m_simplify;
    m_simplify = 0;
    delete m_function;
    m_function = 0;
    delete m_triangle;
    m_triangle = 0;
}
