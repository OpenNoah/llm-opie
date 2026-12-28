// Nine lists with the Chinese names of functions of the computer algebra system.
// The first entry of a list is its title; the arrays ..Input have what goes into the input line.

#include "casfunctionchn.h"

#include <iostream>
#include <qcombobox.h>
#include <qfont.h>
#include <qgroupbox.h>
#include <qlayout.h>
#include <string.h>

#define SEPARATOR "---------------"

static const QString calculatorInput[] = {
    "计算", "ceil()", "evalf()", "exact()", "floor()", "max()", "mean()", "median()", "min()", "rational()",
    "round()", "sum()", SEPARATOR, "abs()", "denom()", "numer()", "rand()", "sqrt()", SEPARATOR,
    "arg()", "comb()", "conj()", "evalc()", "im()", " intersect ", " minus ", "perm()", "re()", " union ",
    SEPARATOR, "fft()", "ifft()", "ilaplace()", "laplace()",
};
static const QString calculatorName[] = {
    "计算", "天花板", "计算近似值", "小数化分数", "地板", "最大值", "平均数", "中位数", "最小值", "通分", "四舍五入",
    "求和", SEPARATOR, "绝对值", "化简后取分母", "化简后取分子", "随机数", "平方根", SEPARATOR,
    "复数辐角", "组合数", "复数共轭", "复数转标准形式", "复数虚部", "集合求交", "集合求差", "排列数", "复数实部",
    "集合求并", SEPARATOR, "傅立叶变换", "反傅立叶变换", "反拉普拉斯变换", "拉普拉斯变换",
};
static const QString simplifyInput[] = {
    "化简", "convert()", "simplify()", "subst()", SEPARATOR, "acos2asin()", "acos2atan()", "asin2acos()",
    "asin2atan()", "atan2acos()", "atan2asin()", "exp2trig()", "halftan()", "lnexpand()", "tcollect()", "texpand()",
    "tlin()", "trig2exp()", "trigcos()", "trigsin()", "trigtan()",
};
static const QString simplifyName[] = {
    "化简", "转换表达式", "表达式化简", "代值计算", SEPARATOR, "反余弦转反正弦", "反余弦转反正切",
    "反正弦转反余弦", "反正弦转反正切", "反正切转反余弦", "反正切转反正弦", "欧拉公式", "三角万能公式",
    "对数乘除转加减", "正余弦和转余弦", "三角展开", "三角函数线性化", "欧拉公式的逆", "转余弦形式", "转正弦形式",
    "转正切形式",
};
static const QString integerInput[] = {
    "整数", "divisors()", "euler()", "gcd()", "ichrem()", "idivis()", "ifactor()", "iquorem()", "isprime()", "lcm()",
    " mod ", "nextprime()", "prevprime()", SEPARATOR, "factorial()",
};
static const QString integerName[] = {
    "整数", "整数因子列表", "欧拉函数", "最大公约数", "中国剩余定理", "整数约数", "因数分解", "带余数除法",
    "判断素数", "最小公倍数", "求模", "下一个素数", "前一个素数", SEPARATOR, "阶乘",
};
static const QString functionInput[] = {
    "函数方程", "assume()", "fmax()", "fmin()", "solve()", SEPARATOR, "csolve()", "exp()", "fsolve()",
    "indets()", "ln()", "log10()", "logb()", "sign()", SEPARATOR, "dsolve()", "lagrange()",
};
static const QString functionName[] = {
    "函数方程", "变量取值范围", "函数最大值点", "函数最小值点", "解方程", SEPARATOR, "复数域解方程",
    "指数函数", "浮点解方程", "函数变量列表", "自然对数", "常用对数", "对数函数", "符号函数", SEPARATOR,
    "解微分方程", "拉格朗日插值",
};
static const QString mulitemInput[] = {
    "多项式", "canonical()", "content()", "degree()", "expand()", "factor()", "gcd()", "lcm()", "lcoeff()",
    "pcoeff()", "primpart()", "quorem()", SEPARATOR, "gauss()", "gbasis()", "greduce()", "resultant()",
};
static const QString mulitemName[] = {
    "多项式", "二次配方法", "系数最大公约数", "多项式次数", "多项式展开", "因式分解", "最大公因式", "最小公倍式",
    "多项式首项系数", "知根求多项式", "多项式系数化简", "多项式除法", SEPARATOR, "二次型标准化",
    "多项式组三角化", "约化", "结式",
};
static const QString vectorInput[] = {
    "矩阵向量", "cross()", "dot()", "l2norm()", "maxnorm()", "normalize()", SEPARATOR, "append()", "at()",
    "basis()", "charpoly()", "det()", "egv()", "eigenvals()", "gaussjord()", "head()", "identity()", "inverse()",
    "jordan()", "l1norm()", "map()", "minpoly()", "newList()", "quadratic()", "rank()", "remove()", "revlist()",
    "select()", "size()", "sort()", "submat()", "subsop()", "sylvester()", "trace()", "tran()",
};
static const QString vectorName[] = {
    "矩阵向量", "向量叉积", "向量点积", "向量的模", "最大范数", "规范化向量", SEPARATOR, "追加元素", "取元素",
    "向量基", "特征多项式", "矩阵行列式", "矩阵特征向量", "矩阵特征值", "高斯消元法", "向量首元素", "单位矩阵",
    "逆矩阵", "矩阵若当型", "向量一范数", "映射", "最小多项式", "建立向量", "二次型", "矩阵的秩", "移除元素",
    "向量逆序", "元素选取", "元素个数", "向量升序排列", "取子矩阵", "替换矩阵元素", "希尔维斯特矩阵", "矩阵的迹",
    "矩阵转置",
};
static const QString triangleInput[] = {
    "三角", "cos()", "sin()", "tan()", SEPARATOR, "acos()", "acot()", "acsc()", "asec()", "asin()", "atan()",
    "cot()", "csc()", "sec()",
};
static const QString triangleName[] = {
    "三角", "余弦", "正弦", "正切", SEPARATOR, "反余弦", "反余切", "反余割", "反正割", "反正弦", "反正切",
    "余切", "余割", "正割",
};
static const QString calculusInput[] = {
    "微积分", "diff()", "integrate()", "limit()", SEPARATOR, "arcLen()", "curl()", "divergence()", "grad()",
    "taylor()",
};
static const QString calculusName[] = {
    "微积分", "求导", "积分", "极限", SEPARATOR, "弧长", "向量旋度", "向量散度", "向量梯度", "泰勒展开",
};
static const QString sequenceInput[] = {
    "数列", "rsolve()", "sum()",
};
static const QString sequenceName[] = {
    "数列", "求数列通项", "求和",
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

    QFont f("Times", 15);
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

CASFunctionChn::~CASFunctionChn()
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

void CASFunctionChn::InputSequence(int index)
{
    if (m_sequence->currentItem() != 0) {
        m_sequence->setCurrentItem(0);
        enterBtnClicked(tr(sequenceInput[index].latin1()));
    }
}

void CASFunctionChn::enterBtnClicked(QString s)
{
    if (s != SEPARATOR) {
        m_text = s;
        emit clickinput(s);
    }
}
