// Two lists with the names of functions of the computer algebra system.
// The first entry of a list is its title.

#include "primarycasfunction.h"

#include <iostream>
#include <qcombobox.h>
#include <qfont.h>
#include <qgroupbox.h>
#include <qlayout.h>
#include <string.h>

#define SEPARATOR "---------------"

static const QString calculatorName[] = {
    "计算", "ceil()", "evalf()", "exact()", "floor()", "max()", "mean()", "median()", "min()", "rational()",
    "round()", "sum()",
};
static const QString integerName[] = {
    "整数", "divisors()", "euler()", "gcd()", "ichrem()", "idivis()", "ifactor()", "iquorem()", "isprime()", "lcm()",
    " mod ", "nextprime()", "prevprime()",
};

PrimaryCASFunction::PrimaryCASFunction(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    setFont(QFont("times", 14));
    setFixedSize(225, 154);
    initUI();
}

void PrimaryCASFunction::initUI()
{
    m_box = new QGroupBox(tr(""), this);
    m_box->setGeometry(53, 3, 115, 146);
    m_box->setFont(QFont("times", 14));

    QFont f("Times", 16);
    int i;

    m_calculator = new QComboBox(FALSE, this);
    m_calculator->setFont(f);
    m_calculator->setFixedSize(105, 35);
    m_calculator->setEditable(FALSE);
    for (i = 0; i < 12; i++)
        m_calculator->insertItem(tr(calculatorName[i].latin1()), i);
    m_calculator->setCurrentItem(0);
    m_calculator->setMaxCount(11);

    m_integer = new QComboBox(FALSE, this);
    m_integer->setFont(f);
    m_integer->setFixedSize(105, 35);
    m_integer->setEditable(FALSE);
    for (i = 0; i < 13; i++)
        m_integer->insertItem(tr(integerName[i].latin1()), i);
    m_integer->setMaxCount(12);
    m_integer->setCurrentItem(0);

    QGridLayout *grid = new QGridLayout(this, 2, 1, 5);
    grid->addWidget(m_calculator, 0, 0);
    grid->addWidget(m_integer, 1, 0);

    connect(m_calculator, SIGNAL(activated(int)), this, SLOT(InputCalculator(int)));
    connect(m_integer, SIGNAL(activated(int)), this, SLOT(InputInteger(int)));
}

void PrimaryCASFunction::InputCalculator(int index)
{
    if (m_calculator->currentItem() != 0) {
        m_calculator->setCurrentItem(0);
        enterBtnClicked(tr(calculatorName[index].latin1()));
    }
}

void PrimaryCASFunction::InputInteger(int index)
{
    if (m_integer->currentItem() != 0) {
        m_integer->setCurrentItem(0);
        enterBtnClicked(tr(integerName[index].latin1()));
    }
}

void PrimaryCASFunction::enterBtnClicked(QString s)
{
    if (s != SEPARATOR) {
        strcpy(m_text, s.latin1());
        emit clickinput(s);
    }
}

PrimaryCASFunction::~PrimaryCASFunction()
{
    delete m_calculator;
    m_calculator = 0;
    delete m_integer;
    m_integer = 0;
}
