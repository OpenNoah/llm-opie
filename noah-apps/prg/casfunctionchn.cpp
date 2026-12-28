// Ten lists with names of functions of the computer algebra system. The first entry of a list is its title;
// a second array has the Chinese names in the same order.

#include "casfunctionchn.h"

#include <qcombobox.h>
#include <qfont.h>
#include <qgroupbox.h>
#include <qlayout.h>
#include <string.h>
#include <iostream>

static const QString calculatorInput[] = {
    "计算", "abs()", "ceil()", "conj()", "evalc()", "evalf()", "exact()", "floor()", "im()", " intersect ", "max()",
    "min()", " minus ", "rand()", "rational()", "re()", "round()", "sqrt()", "sum()", " union ",
};
static const QString calculatorName[] = {
    "计算", "绝对值", "天花板", "复数共轭", "复数转标准形式", "计算近似值", "小数化分数", "地板", "复数虚部",
    "集合求交", "最大值", "最小值", "集合求差", "随机数", "通分", "复数实部", "四舍五入", "平方根", "求和",
    "集合求并",
};
static const QString simplifyInput[] = {
    "化简", "acos2asin()", "acos2atan()", "asin2acos()", "asin2atan()", "atan2acos()", "atan2asin()", "convert()",
    "exp2trig()", "halftan()", "lnexpand()", "simplify()", "subst()", "tcollect()", "texpand()", "tlin()",
    "trig2exp()", "trigcos()", "trigsin()", "trigtan()",
};
static const QString simplifyName[] = {
    "化简", "反余弦转反正弦", "反余弦转反正切", "反正弦转反余弦", "反正弦转反正切", "反正切转反余弦",
    "反正切转反正弦", "转换表达式", "欧拉公式", "三角万能公式", "对数乘除转加减", "表达式化简", "代值计算",
    "正余弦和转余弦", "三角展开", "三角函数线性化", "欧拉公式的逆", "转余弦形式", "转正弦形式", "转正切形式",
};
static const QString integerInput[] = {
    "整数", "divisors()", "euler()", "factorial()", "gcd()", "ichrem()", "ifactor()", "iquorem()", "isprime()",
    "lcm()", " mod ", "nextprime()",
};
static const QString integerName[] = {
    "整数", "整数因子列表", "欧拉函数", "阶乘", "最大公约数", "中国剩余定理", "因数分解", "带余数除法", "判断素数",
    "最小公倍数", "求模", "下一个素数",
};
static const QString functionInput[] = {
    "函数方程", "assume()", "csolve()", "dsolve()", "exp()", "fmax()", "fmin()", "fsolve()", "indets()", "lagrange()",
    "ln()", "log10()", "logb()", "preval()", "sign()", "solve()",
};
static const QString functionName[] = {
    "函数方程", "变量取值范围", "复数域解方程", "解微分方程", "指数函数", "函数最大值点", "函数最小值点",
    "浮点解方程", "函数变量列表", "拉格朗日插值", "自然对数", "常用对数", "对数函数", "函数区间值", "符号函数",
    "解方程",
};
static const QString mulitemInput[] = {
    "多项式", "canonical()", "degree()", "expand()", "factor()", "gauss()", "gbasis()", "gcd()", "greduce()", "lcm()",
    "lcoeff()", "pcoeff()", "quorem()", "resultant()",
};
static const QString mulitemName[] = {
    "多项式", "二次配方法", "多项式次数", "多项式展开", "因式分解", "二次型标准化", "多项式组三角化", "最大公因式",
    "约化", "最小公倍式", "多项式首项系数", "知根求多项式", "多项式除法", "结式",
};
static const QString vectorInput[] = {
    "矩阵向量", "basis()", "charpoly()", "cross()", "det()", "dot()", "egv()", "eigenvals()", "gaussjord()",
    "inverse()", "jordan()", "l1norm()", "l2norm()", "minpoly()", "quadratic()", "rank()", "submat()", "subsop()",
    "sylvester()", "trace()", "tran()",
};
static const QString vectorName[] = {
    "矩阵向量", "向量基", "特征多项式", "向量叉积", "矩阵行列式", "向量点积", "矩阵特征向量", "矩阵特征值",
    "高斯消元法", "逆矩阵", "矩阵若当型", "向量一范数", "向量的模", "最小多项式", "二次型", "矩阵的秩", "取子矩阵",
    "替换矩阵元素", "希尔维斯特矩阵", "矩阵的迹", "矩阵转置",
};
static const QString triangleInput[] = {
    "三角", "acos()", "acot()", "acsc()", "asec()", "asin()", "atan()", "cos()", "cot()", "csc()", "sec()", "sin()",
    "tan()",
};
static const QString triangleName[] = {
    "三角", "反余弦", "反余切", "反余割", "反正割", "反正弦", "反正切", "余弦", "余切", "余割", "正割", "正弦",
    "正切",
};
static const QString calculusInput[] = {
    "微积分", "diff()", "integrate()", "limit()", "taylor()",
};
static const QString calculusName[] = {
    "微积分", "求导", "积分", "极限", "泰勒展开",
};
static const QString statisticsInput[] = {
    "统计", "comb()", "correlation()", "covariance()", "mean()", "median()", "normald()", "perm()", "stddev()",
    "variance()",
};
static const QString statisticsName[] = {
    "统计", "组合数", "相关性", "协方差", "平均数", "中位数", "正态分布", "排列数", "标准差", "方差",
};
static const QString otherInput[] = {
    "编程及常量", " (  ):={\n\n}", "local ", "if(  ){\n\n}", "else{\n\n}", "for(  ;  ;  ){\n\n}", "while(  ){\n\n}",
    "switch(  ){\n\n}", "case: ", "break;", "continue;", "default:", "return ", "print( )", "parfrac", "polynom",
};
static const QString otherName[] = {
    "编程及常量", "函数定义", "局部变量", "如果", "否则", "for循环", "while循环", "分支", "情况", "中断", "继续",
    "默认情况", "返回", "打印输出", "分式", "多项式",
};

CASFunctionChn::CASFunctionChn(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    setFont(QFont("times", 10));
    setFixedSize(225, 154);
    initUI();
}

void CASFunctionChn::initUI()
{
    m_box = new QGroupBox(tr(""), this);
    m_box->setGeometry(1, 1, 223, 152);
    m_box->setFont(QFont("times", 14));

    m_calculator = new QComboBox(FALSE, this);
    m_calculator->setFixedSize(105, 27);
    m_calculator->setEditable(FALSE);
    int i;
    for (i = 0; i < 20; i++)
        m_calculator->insertItem(tr(calculatorName[i].latin1()), i);
    m_calculator->setCurrentItem(0);
    m_calculator->setMaxCount(19);

    m_integer = new QComboBox(FALSE, this);
    m_integer->setFixedSize(105, 27);
    m_integer->setEditable(FALSE);
    for (i = 0; i < 12; i++)
        m_integer->insertItem(tr(integerName[i].latin1()), i);
    m_integer->setMaxCount(11);
    m_integer->setCurrentItem(0);

    m_mulitem = new QComboBox(FALSE, this);
    m_mulitem->setFixedSize(105, 27);
    m_mulitem->setEditable(FALSE);
    for (i = 0; i < 14; i++)
        m_mulitem->insertItem(tr(mulitemName[i].latin1()), i);
    m_mulitem->setCurrentItem(0);
    m_mulitem->setMaxCount(13);

    m_triangle = new QComboBox(FALSE, this);
    m_triangle->setFixedSize(105, 27);
    m_triangle->setEditable(FALSE);
    for (i = 0; i < 13; i++)
        m_triangle->insertItem(tr(triangleName[i].latin1()), i);
    m_triangle->setCurrentItem(0);
    m_triangle->setMaxCount(12);

    m_calculus = new QComboBox(FALSE, this);
    m_calculus->setFixedSize(105, 27);
    m_calculus->setEditable(FALSE);
    for (i = 0; i < 5; i++)
        m_calculus->insertItem(tr(calculusName[i].latin1()), i);
    m_calculus->setCurrentItem(0);
    m_calculus->setMaxCount(4);

    m_statistics = new QComboBox(FALSE, this);
    m_statistics->setFixedSize(105, 27);
    m_statistics->setEditable(FALSE);
    for (i = 0; i < 10; i++)
        m_statistics->insertItem(tr(statisticsName[i].latin1()), i);
    m_statistics->setCurrentItem(0);
    m_statistics->setMaxCount(9);

    m_simplify = new QComboBox(FALSE, this);
    m_simplify->setFixedSize(105, 27);
    m_simplify->setEditable(FALSE);
    for (i = 0; i < 20; i++)
        m_simplify->insertItem(tr(simplifyName[i].latin1()), i);
    m_simplify->setCurrentItem(0);
    m_simplify->setMaxCount(19);

    m_function = new QComboBox(FALSE, this);
    m_function->setFixedSize(105, 27);
    m_function->setEditable(FALSE);
    for (i = 0; i < 16; i++)
        m_function->insertItem(tr(functionName[i].latin1()), i);
    m_function->setCurrentItem(0);
    m_function->setMaxCount(15);

    m_vector = new QComboBox(FALSE, this);
    m_vector->setFixedSize(105, 27);
    m_vector->setEditable(FALSE);
    for (i = 0; i < 21; i++)
        m_vector->insertItem(tr(vectorName[i].latin1()), i);
    m_vector->setCurrentItem(0);
    m_vector->setMaxCount(20);

    m_other = new QComboBox(FALSE, this);
    m_other->setFixedSize(105, 27);
    m_other->setEditable(FALSE);
    for (i = 0; i < 16; i++)
        m_other->insertItem(tr(otherName[i].latin1()), i);
    m_other->setCurrentItem(0);
    m_other->setMaxCount(15);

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

CASFunctionChn::~CASFunctionChn()
{
    delete m_calculator;
    m_calculator = 0;
    delete m_integer;
    m_integer = 0;
    delete m_mulitem;
    m_mulitem = 0;
}

void CASFunctionChn::InputCalculator(int index)
{
    if (m_calculator->currentItem() != 0) {
        m_calculator->setCurrentItem(0);
        enterBtnClicked(tr(calculatorInput[index].latin1()));
    }
}

void CASFunctionChn::InputMulItem(int index)
{
    if (m_mulitem->currentItem() != 0) {
        m_mulitem->setCurrentItem(0);
        enterBtnClicked(tr(mulitemInput[index].latin1()));
    }
}

void CASFunctionChn::InputInteger(int index)
{
    if (m_integer->currentItem() != 0) {
        m_integer->setCurrentItem(0);
        enterBtnClicked(tr(integerInput[index].latin1()));
    }
}

void CASFunctionChn::InputCalculus(int index)
{
    if (m_calculus->currentItem() != 0) {
        m_calculus->setCurrentItem(0);
        enterBtnClicked(tr(calculusInput[index].latin1()));
    }
}

void CASFunctionChn::InputSimplify(int index)
{
    if (m_simplify->currentItem() != 0) {
        m_simplify->setCurrentItem(0);
        enterBtnClicked(tr(simplifyInput[index].latin1()));
    }
}

void CASFunctionChn::InputFunction(int index)
{
    if (m_function->currentItem() != 0) {
        m_function->setCurrentItem(0);
        enterBtnClicked(tr(functionInput[index].latin1()));
    }
}

void CASFunctionChn::InputVector(int index)
{
    if (m_vector->currentItem() != 0) {
        m_vector->setCurrentItem(0);
        enterBtnClicked(tr(vectorInput[index].latin1()));
    }
}

void CASFunctionChn::InputTriangle(int index)
{
    if (m_triangle->currentItem() != 0) {
        m_triangle->setCurrentItem(0);
        enterBtnClicked(tr(triangleInput[index].latin1()));
    }
}

void CASFunctionChn::InputStatistics(int index)
{
    if (m_statistics->currentItem() != 0) {
        m_statistics->setCurrentItem(0);
        enterBtnClicked(tr(statisticsInput[index].latin1()));
    }
}

void CASFunctionChn::InputOther(int index)
{
    if (m_other->currentItem() != 0) {
        m_other->setCurrentItem(0);
        enterBtnClicked(tr(otherInput[index].latin1()));
    }
}

void CASFunctionChn::enterBtnClicked(QString s)
{
    m_text = s;
    emit clickinput(s);
}
