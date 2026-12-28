// Six lists with the Chinese names of functions of the computer algebra system, which are also what goes into the input line.
// The first entry of a list is its title; the arrays ..Input have what goes into the input line.

#include "juniorcasfunctionchnchn.h"

#include <iostream>
#include <qcombobox.h>
#include <qfont.h>
#include <qgroupbox.h>
#include <qlayout.h>
#include <string.h>

#define SEPARATOR "---------------"

static const QString calculatorInput[] = {
    "计算", "天花板()", "计算近似值()", "小数化分数()", "地板()", "最大值()", "平均数()", "中位数()", "最小值()",
    "通分()", "四舍五入()", "求和()", SEPARATOR, "绝对值()", "化简后取分母()", "化简后取分子()", "随机数()",
    "平方根()",
};
static const QString calculatorName[] = {
    "计算", "天花板", "计算近似值", "小数化分数", "地板", "最大值", "平均数", "中位数", "最小值", "通分", "四舍五入",
    "求和", SEPARATOR, "绝对值", "化简后取分母", "化简后取分子", "随机数", "平方根",
};
static const QString simplifyInput[] = {
    "化简", "转换表达式()", "表达式化简()", "代值计算()",
};
static const QString simplifyName[] = {
    "化简", "转换表达式", "表达式化简", "代值计算",
};
static const QString integerInput[] = {
    "整数", "整数因子列表()", "欧拉函数()", "最大公约数()", "中国剩余定理()", "整数约数()", "因数分解()",
    "带余数除法()", "判断素数()", "最小公倍数()", "求模()", "下一个素数()", "前一个素数()",
};
static const QString integerName[] = {
    "整数", "整数因子列表", "欧拉函数", "最大公约数", "中国剩余定理", "整数约数", "因数分解", "带余数除法",
    "判断素数", "最小公倍数", "求模", "下一个素数", "前一个素数",
};
static const QString functionInput[] = {
    "函数方程", "变量取值范围()", "函数最大值点()", "函数最小值点()", "解方程()",
};
static const QString functionName[] = {
    "函数方程", "变量取值范围", "函数最大值点", "函数最小值点", "解方程",
};
static const QString mulitemInput[] = {
    "多项式", "二次配方法()", "系数最大公约数()", "多项式次数()", "多项式展开()", "因式分解()", "最大公因式()",
    "最小公倍式()", "多项式首项系数()", "知根求多项式()", "多项式系数化简()", "多项式除法()",
};
static const QString mulitemName[] = {
    "多项式", "二次配方法", "系数最大公约数", "多项式次数", "多项式展开", "因式分解", "最大公因式", "最小公倍式",
    "多项式首项系数", "知根求多项式", "多项式系数化简", "多项式除法",
};
static const QString triangleInput[] = {
    "三角", "余弦()", "正弦()", "正切()",
};
static const QString triangleName[] = {
    "三角", "余弦", "正弦", "正切",
};

JuniorCASFunctionChnChn::JuniorCASFunctionChnChn(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    setFont(QFont("times", 10));
    setFixedSize(225, 154);
    initUI();
}

void JuniorCASFunctionChnChn::initUI()
{
    m_box = new QGroupBox(tr(""), this);
    m_box->setGeometry(1, 1, 223, 152);
    m_box->setFont(QFont("times", 14));

    QFont f("Times", 15);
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

JuniorCASFunctionChnChn::~JuniorCASFunctionChnChn()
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

void JuniorCASFunctionChnChn::InputCalculator(int index)
{
    if (m_calculator->currentItem() != 0) {
        m_calculator->setCurrentItem(0);
        enterBtnClicked(tr(calculatorInput[index].latin1()));
    }
}

void JuniorCASFunctionChnChn::InputMulItem(int index)
{
    if (m_mulitem->currentItem() != 0) {
        m_mulitem->setCurrentItem(0);
        enterBtnClicked(tr(mulitemInput[index].latin1()));
    }
}

void JuniorCASFunctionChnChn::InputInteger(int index)
{
    if (m_integer->currentItem() != 0) {
        m_integer->setCurrentItem(0);
        enterBtnClicked(tr(integerInput[index].latin1()));
    }
}

void JuniorCASFunctionChnChn::InputSimplify(int index)
{
    if (m_simplify->currentItem() != 0) {
        m_simplify->setCurrentItem(0);
        enterBtnClicked(tr(simplifyInput[index].latin1()));
    }
}

void JuniorCASFunctionChnChn::InputFunction(int index)
{
    if (m_function->currentItem() != 0) {
        m_function->setCurrentItem(0);
        enterBtnClicked(tr(functionInput[index].latin1()));
    }
}

void JuniorCASFunctionChnChn::InputTriangle(int index)
{
    if (m_triangle->currentItem() != 0) {
        m_triangle->setCurrentItem(0);
        enterBtnClicked(tr(triangleInput[index].latin1()));
    }
}

void JuniorCASFunctionChnChn::enterBtnClicked(QString s)
{
    if (s != SEPARATOR) {
        m_text = s;
        emit clickinput(s);
    }
}
