#ifndef CASFUNCTIONNAMES_H
#define CASFUNCTIONNAMES_H

#include <qstring.h>
#include <qtextcodec.h>

// The names of the functions in English and, in the same order, in Chinese: a question in Chinese is translated with
// them. A name that is a part of a later one goes first, so some are never found. Every unit has its own copy.
static const QString englishNames[] = {
    "abs", "append", "arcLen", "arg", "at", "ceil", "conj", "content", "curl", "denom", "divergence", "evalc",
    "evalf", "exact", "floor", "grad", "head", "identity", "idivis", "im", "intersect", "inverse", "fmax", "fmin",
    "map", "maxnorm", "minus", "newList", "normalize", "numer", "prevprime", "primpart", "rand", "rational", "re",
    "remove", "revlist", "round", "select", "size", "sort", "sqrt", "sum", "union", "ifft", "fft", "ilaplace",
    "laplace", "acos2asin", "acos2atan", "asin2acos", "asin2atan", "atan2acos", "atan2asin", "convert", "trig2exp",
    "halftan", "lnexpand", "simplify", "subst", "tcollect", "texpand", "tlin", "exp2trig", "trigcos", "trigsin",
    "trigtan", "divisors", "euler", "factorial", "gcd", "ichrem", "ifactor", "iquorem", "isprime", "lcm", "mod",
    "nextprime", "assume", "csolve", "exp", "max", "min", "fsolve", "indets", "ln", "log10", "logb", "sign", "dsolve",
    "solve", "lagrange", "canonical", "degree", "expand", "factor", "gauss", "gcd", "lcm", "lcoeff", "pcoeff",
    "quorem", "gbasis", "greduce", "resultant", "cross", "dot", "l1norm", "basis", "charpoly", "det", "egv",
    "eigenvals", "gaussjord", "jordan", "l2norm", "minpoly", "quadratic", "rank", "submat", "subsop", "sylvester",
    "trace", "tran", "acos", "acot", "acsc", "asec", "asin", "atan", "cos", "cot", "csc", "sec", "sin", "tan", "diff",
    "integrate", "limit", "taylor", "comb", "mean", "median", "perm", "rsolve",
};

#define GBK(s) QTextCodec::codecForName("GBK")->toUnicode(s)
static const QString chineseNames[] = {
    GBK("绝对值"), GBK("追加元素"), GBK("弧长"), GBK("复数辐角"), GBK("取元素"), GBK("天花板"), GBK("复数共轭"),
    GBK("系数最大公约数"), GBK("向量旋度"), GBK("化简后取分母"), GBK("向量散度"), GBK("复数转标准形式"),
    GBK("计算近似值"), GBK("小数化分数"), GBK("地板"), GBK("向量梯度"), GBK("向量首元素"), GBK("单位矩阵"),
    GBK("整数约数"), GBK("复数虚部"), GBK("集合求交"), GBK("逆矩阵"), GBK("函数最大值点"), GBK("函数最小值点"),
    GBK("映射"), GBK("最大范数"), GBK("集合求差"), GBK("建立向量"), GBK("规范化向量"), GBK("化简后取分子"),
    GBK("前一个素数"), GBK("多项式系数化简"), GBK("随机数"), GBK("通分"), GBK("复数实部"), GBK("移除元素"),
    GBK("向量逆序"), GBK("四舍五入"), GBK("元素选取"), GBK("元素个数"), GBK("向量升序排列"), GBK("平方根"),
    GBK("求和"), GBK("集合求并"), GBK("反傅立叶变换"), GBK("傅立叶变换"), GBK("反拉普拉斯变换"), GBK("拉普拉斯变换"),
    GBK("反余弦转反正弦"), GBK("反余弦转反正切"), GBK("反正弦转反余弦"), GBK("反正弦转反正切"), GBK("反正切转反余弦"),
    GBK("反正切转反正弦"), GBK("转换表达式"), GBK("欧拉公式的逆"), GBK("三角万能公式"), GBK("对数乘除转加减"),
    GBK("表达式化简"), GBK("代值计算"), GBK("正余弦和转余弦"), GBK("三角展开"), GBK("三角函数线性化"),
    GBK("欧拉公式"), GBK("转余弦形式"), GBK("转正弦形式"), GBK("转正切形式"), GBK("整数因子列表"), GBK("欧拉函数"),
    GBK("阶乘"), GBK("最大公约数"), GBK("中国剩余定理"), GBK("因数分解"), GBK("带余数除法"), GBK("判断素数"),
    GBK("最小公倍数"), GBK("求模"), GBK("下一个素数"), GBK("变量取值范围"), GBK("复数域解方程"), GBK("指数函数"),
    GBK("最大值"), GBK("最小值"), GBK("浮点解方程"), GBK("函数变量列表"), GBK("自然对数"), GBK("常用对数"),
    GBK("对数函数"), GBK("符号函数"), GBK("解微分方程"), GBK("解方程"), GBK("拉格朗日插值"), GBK("二次配方法"),
    GBK("多项式次数"), GBK("多项式展开"), GBK("因式分解"), GBK("二次型标准化"), GBK("最大公因式"), GBK("最小公倍式"),
    GBK("多项式首项系数"), GBK("知根求多项式"), GBK("多项式除法"), GBK("多项式组三角化"), GBK("约化"), GBK("结式"),
    GBK("向量叉积"), GBK("向量点积"), GBK("向量一范数"), GBK("向量基"), GBK("特征多项式"), GBK("矩阵行列式"),
    GBK("矩阵特征向量"), GBK("矩阵特征值"), GBK("高斯消元法"), GBK("矩阵若当型"), GBK("向量的模"), GBK("最小多项式"),
    GBK("二次型"), GBK("矩阵的秩"), GBK("取子矩阵"), GBK("替换矩阵元素"), GBK("希尔维斯特矩阵"), GBK("矩阵的迹"),
    GBK("矩阵转置"), GBK("反余弦"), GBK("反余切"), GBK("反余割"), GBK("反正割"), GBK("反正弦"), GBK("反正切"),
    GBK("余弦"), GBK("余切"), GBK("余割"), GBK("正割"), GBK("正弦"), GBK("正切"), GBK("求导"), GBK("积分"),
    GBK("极限"), GBK("泰勒展开"), GBK("组合数"), GBK("平均数"), GBK("中位数"), GBK("排列数"), GBK("求数列通项"),
};

#define FUNCTION_NAMES 145

#endif // CASFUNCTIONNAMES_H
