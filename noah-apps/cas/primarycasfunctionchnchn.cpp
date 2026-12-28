// Two lists with the Chinese names of functions of the computer algebra system, which are also what goes into the input line.
// The first entry of a list is its title; the arrays ..Input have what goes into the input line.

#include "primarycasfunctionchnchn.h"

#include <iostream>
#include <qcombobox.h>
#include <qfont.h>
#include <qgroupbox.h>
#include <qlayout.h>
#include <string.h>

#define SEPARATOR "---------------"

static const QString calculatorInput[] = {
    "计算", "天花板()", "计算近似值()", "小数化分数()", "地板()", "最大值()", "平均数()", "中位数()", "最小值()",
    "通分()", "四舍五入()", "求和()",
};
static const QString calculatorName[] = {
    "计算", "天花板", "计算近似值", "小数化分数", "地板", "最大值", "平均数", "中位数", "最小值", "通分", "四舍五入",
    "求和",
};
static const QString integerInput[] = {
    "整数", "整数因子列表()", "欧拉函数()", "最大公约数()", "中国剩余定理()", "整数约数()", "因数分解()",
    "带余数除法()", "判断素数()", "最小公倍数()", "求模()", "下一个素数()", "前一个素数()",
};
static const QString integerName[] = {
    "整数", "整数因子列表", "欧拉函数", "最大公约数", "中国剩余定理", "整数约数", "因数分解", "带余数除法",
    "判断素数", "最小公倍数", "求模", "下一个素数", "前一个素数",
};

PrimaryCASFunctionChnChn::PrimaryCASFunctionChnChn(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    setFont(QFont("times", 10));
    setFixedSize(225, 154);
    initUI();
}

void PrimaryCASFunctionChnChn::initUI()
{
    m_box = new QGroupBox(tr(""), this);
    m_box->setGeometry(53, 3, 115, 146);
    m_box->setFont(QFont("times", 14));

    QFont f("Times", 15);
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

PrimaryCASFunctionChnChn::~PrimaryCASFunctionChnChn()
{
    delete m_calculator;
    m_calculator = 0;
    delete m_integer;
    m_integer = 0;
}

void PrimaryCASFunctionChnChn::InputCalculator(int index)
{
    if (m_calculator->currentItem() != 0) {
        m_calculator->setCurrentItem(0);
        enterBtnClicked(tr(calculatorInput[index].latin1()));
    }
}

void PrimaryCASFunctionChnChn::InputInteger(int index)
{
    if (m_integer->currentItem() != 0) {
        m_integer->setCurrentItem(0);
        enterBtnClicked(tr(integerInput[index].latin1()));
    }
}

void PrimaryCASFunctionChnChn::enterBtnClicked(QString s)
{
    if (s != SEPARATOR) {
        m_text = s;
        emit clickinput(s);
    }
}
