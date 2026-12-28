#ifndef CASHELPTEXT_H
#define CASHELPTEXT_H

// The help texts of the calculators. prg shows all_help only. CASHELP_V1: the state of libcas, which shows the rest too.

// 4 * (number of the function + 1), not used
int shelpNum[150] = {
    4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60,
    64, 68, 72, 76, 80, 84, 88, 92, 96, 100, 104, 108, 112, 116, 120,
    124, 128, 132, 136, 140, 144, 148, 152, 156, 160, 164, 168, 172, 176, 180,
    184, 188, 192, 196, 200, 204, 208, 212, 216, 220, 224, 228, 232, 236, 240,
    244, 248, 252, 256, 260, 264, 268, 272, 276, 280, 284, 288, 292, 296, 300,
    304, 308, 312, 316, 320, 324, 328, 332, 336, 340, 344, 348, 352, 356, 360,
    364, 368, 372, 376, 380, 384, 388, 392, 396, 400, 404, 408, 412, 416, 420,
    424, 428, 432, 436, 440, 444, 448, 452, 456, 460, 464, 468, 472, 476, 480,
    484, 488, 492, 496, 500, 504, 508, 512, 516, 520, 524, 528, 532, 536, 540,
    544, 548, 552, 556, 560, 564, 568, 572, 576, 580, 584, 588, 592, 596, 600,
};

char *hanshu = "函数: ";
char *yongtu = "用途: ";
char *lizi = "例子: ";
char *changliang = "常量: ";

#ifdef CASHELP_V1
#include "casabout.h"            // the text about the algebra program
#else
char *all_help =
    "                函数编程  V2.0\n"
    "1 函数编程简介\n"
    "    和代数演算系统一样，函数编程也源自计\n"
    "算机代数系统CAS(Computer Algebra System)\n"
    "    函数编程支持简单类C、类B语言编程和\n"
    "《代数演算》中的所有基本函数，可以让学生\n"
    "把所学的理科知识简单快速地编成程序来实\n"
    "现，为培养学生的设计能力和想象能力开辟了\n"
    "又一片天地\n"
    "\n"
    "2 函数编程函数命令参数说明\n"
    "(1) Intg:整数\n"
    "(2) Expr:表达式\n"
    "(3) Var:单个变量\n"
    "(4) Mtrx:矩阵\n"
    "(5) Vect:向量\n"
    "(6) Real:实数\n"
    "(7) Str:字符(串)\n"
    "(8) Lst:列表\n"
    "(9) Poly:多项式\n"
    "(10) Cplx:复数\n"
    "(11) Fnc:函数形式\n"
    "(12) Cmd:命令形式\n"
    "(13) Eq:方程\n"
    "\n"
    "3 函数编程\n"
    "    函数编程整合了数百个常用的函数，可以\n"
    "看作在编程语言基础上增加了符号计算功能\n"
    "3.1 函数定义\n"
    "(1) 函数一般形式\n"
    "① 类C语言\n"
    "f(VarLst):={\n"
    "   local...\n"
    "   if...\n"
    "   for...\n"
    "   while...\n"
    "   return Var;\n"
    "}:;\n"
    "② 类B语言\n"
    "f(VarLst):=\n"
    "begin\n"
    "   local...\n"
    "   if...\n"
    "   for...\n"
    "   while...\n"
    "   return...\n"
    "end:;\n"
    "(2) local 定义局部变量\n"
    "(3)\n"
    "① 对类C编程方式: { } 表示函数定义分界\n"
    "符,\"{\"代表开始，\"}\"代表结束.\n"
    "② 对类B编程方式: begin...end 表示函数\n"
    "定义分界符,begin表示开始,end表示结束.\n"
    "(4) return 函数返回值命令.\n"
    "3.2 函数编程类C编程方式常用结构\n"
    "(1) 顺序结构:不包含分之语句和循环语句,\n"
    "程序由上至下依次执行每条语句\n"
    "(2) 条件判断结构\n"
    "① if单分支语句\n"
    "   if (condition){\n"
    "      true_action;\n"
    "   }\n"
    "② if-else双分支语句\n"
    "   if (condition){\n"
    "      true_action;\n"
    "   }\n"
    "   else{\n"
    "      false_action;\n"
    "   }\n"
    "例如:\n"
    "   a:=pi/3;\n"
    "   if(sin(a)>1/2){\n"
    "      print(a);\n"
    "   }\n"
    "   else{\n"
    "      print(simplify(pi-a));\n"
    "   }\n"
    "③ switch多分支语句\n"
    "   switch(variable){\n"
    "      case choice1: {bloc1;}\n"
    "      case choice2: {bloc2;}\n"
    "      ...\n"
    "      case choiceN: {blocN;}\n"
    "      default: {blocD;}\n"
    "   }\n"
    "例如:\n"
    "   switch(a){\n"
    "      case 0:{b:=1;break;}\n"
    "      case 1:{b:=3;break}\n"
    "      default:{b:=0;}\n"
    "   }\n"
    "(3)循环结构\n"
    "① while循环语句\n"
    "   while(condition is true){\n"
    "      ...\n"
    "   }\n"
    "例如:\n"
    "   while(b!=0){\n"
    "      r:=irem(a,b);\n"
    "      a:=b;\n"
    "      b:=r;\n"
    "   }\n"
    "② for循环语句\n"
    "   for(init; condition; increment){\n"
    "      ...\n"
    "   }\n"
    "例如:\n"
    "   n:=1;\n"
    "   for(j:=0;j<=10;j++){\n"
    "      n:=n*j+1;\n"
    "   }\n"
    "(4) 常用编程命令\n"
    "① 逻辑运算\n"
    "and 逻辑与\n"
    "or  逻辑或\n"
    "xor 逻辑异或\n"
    "not 逻辑非\n"
    "② := 赋值命令\n"
    "var:=(Var,(Real or Str))\n"
    "例如:a:=2\n"
    "③ += 自加\n"
    "   -= 自减\n"
    "   *= 自乘\n"
    "   /= 自除\n"
    "(5) 报错信息\n"
    "error(Str) 显示报错信息\n"
    "例如:error(\"Argument Wrong\")\n"
    "(6) 三元运算符\n"
    "① ifte(condition,expr1,expr2)\n"
    "即 if-else 的简化形式\n"
    "if(condition) return expr1;\n"
    "else return expr2;\n"
    "② condition?expr1:expr2\n"
    "即 ifte 的简化形式\n"
    "(7) 中断语句\n"
    "① continue \n"
    "跳出本次循环，继续下一次循环\n"
    "例如:\n"
    "   a:=10;\n"
    "   while(a>0){\n"
    "      a:=a-3;\n"
    "      if(a>0){continue;}\n"
    "        print(a);\n"
    "   }\n"
    "② break 跳出本层循环\n"
    "例如:\n"
    "   a:=10;\n"
    "   while(a>0){\n"
    "      a:=a-3;\n"
    "      if(a>0) break;\n"
    "      print(a);\n"
    "   }\n"
    "3.3 函数编程类B编程方式常用结构\n"
    "(1) 顺序结构:不包含分之语句和循环语句,\n"
    "程序由上至下依次执行每条语句\n"
    "(2) 条件判断结构\n"
    "① if单分支语句\n"
    "   if (condition) \n"
    "   begin\n"
    "      true_action;\n"
    "   end\n"
    "② if-else双分支语句\n"
    "   if (condition) \n"
    "   begin\n"
    "      true_action;\n"
    "   end\n"
    "   else\n"
    "   begin\n"
    "      false_action;\n"
    "   end\n"
    "例如:\n"
    "   a:=pi/3;\n"
    "   if(sin(a)>1/2) \n"
    "   begin\n"
    "       print(a);\n"
    "   end\n"
    "   else\n"
    "   begin\n"
    "       print(simplify(pi-a));\n"
    "   end\n"
    "③ switch多分支语句\n"
    "   switch(variable)\n"
    "   begin\n"
    "      case choice1: \n"
    "      begin\n"
    "         bloc1;\n"
    "      end\n"
    "      case choice2: \n"
    "      begin\n"
    "         bloc2;\n"
    "      end\n"
    "      ...\n"
    "      case choiceN: \n"
    "      begin\n"
    "         blocN;\n"
    "      end\n"
    "      default: \n"
    "      begin\n"
    "         blocD;\n"
    "      end\n"
    "   end\n"
    "例如:\n"
    "   switch(a)\n"
    "   begin   \n"
    "      case 0:\n"
    "      begin\n"
    "         b:=1;break;\n"
    "      end\n"
    "      case 1:\n"
    "      begin\n"
    "         b:=3;break\n"
    "      end\n"
    "      default:\n"
    "      begin\n"
    "         b:=0;\n"
    "      end\n"
    "   end\n"
    "(3)循环结构\n"
    "① while循环语句\n"
    "   while(condition is true)\n"
    "   begin   \n"
    "      ...\n"
    "   end\n"
    "例如:\n"
    "   while(b!=0)\n"
    "   begin\n"
    "      r:=irem(a,b);\n"
    "      a:=b;\n"
    "      b:=r;\n"
    "   end\n"
    "② for循环语句\n"
    "   for var from v1 to v2 by inc do\n"
    "      ...;\n"
    "   end_for\n"
    "例如:\n"
    "   n:=1;\n"
    "   for j from 0 to 10 by 1 do\n"
    "      n:=n*j+1;\n"
    "   end_for\n"
    "\n"
    "4 注意事项\n"
    "4.1 使用local定义局部变量,不能指定变量类\n"
    "型,系统会根据赋值来自动定义其类型\n"
    "4.2 编制程序时，不能与系统的保留字重复,\n"
    "例如不能将pi、i、e作为变量名\n"
    "4.3 定义函数时，建议都在末尾加上\";\"，以\n"
    "避免一个函数中定义的函数个数大于1时出错\n"
    "4.4 若在函数定义完之后的分界符\"}\"和分\n"
    "号\";\"之间带上冒号\":\",则不输出源程序编译\n"
    "后的结果,只输出编译成功与否的信息\n"
    "4.5 编制程序时,若包含return语句,则返回\n"
    "return语句中的信息,否则返回程序最后执行\n"
    "的那条语句的值\n"
    "4.6 变量赋值\":=\"与等值号\"=\"有区别,赋值不\n"
    "能用等值号\n"
    "4.7 若程序中使用了递归语句,递归次数不能\n"
    "超过50,否则需要重新进入函数编程界面,以恢\n"
    "复编程环境\n"
    "4.8 函数编程不能使用中文注释,只能使用英\n"
    "文注释\n"
    "\n"
    "5 编程范例\n"
    "5.1 例1:类C语言编程, 计算整数n的阶乘, \n"
    "且 n∈[0,50]\n"
    "factC(n):={\n"
    "  //判断参数是否为整数\n"
    "  if(type(n)!=2){\n"
    "    return(\"Wrong Argument!\");\n"
    "  }\n"
    "  if(n<0 or n>50){\n"
    "    return(\"Wrong Argument!\");\n"
    "  }\n"
    "  if(n==0){\n"
    "    return(1);\n"
    "  }\n"
    "  else{\n"
    "    return(factC(n-1)*n);  //递归调用\n"
    "  }\n"
    "}:;\n"
    "5.2 例2:类B语言编程,计算整数n的阶乘, \n"
    "且 n∈[0,50]\n"
    "factB(n):=\n"
    "begin\n"
    "  //判断参数是否为整数\n"
    "  if(type(n)!=2)\n"
    "  begin\n"
    "    return(\"Wrong Argument!\");\n"
    "  end\n"
    "  if(n<0 or n>50)\n"
    "  begin\n"
    "    return(\"Wrong Argument!\");\n"
    "  end\n"
    "  if(n==0)\n"
    "  begin\n"
    "    return(1);\n"
    "  end\n"
    "  else\n"
    "  begin\n"
    "    return(factB(n-1)*n);  //递归调用\n"
    "  end\n"
    "end:;\n"
    "5.3 例3:类C语言编程,计算1^2+2^2+...+n^2\n"
    "sumC(n):={\n"
    "\t local SUM,j;\n"
    "\t SUM:=0;\n"
    "\t if(n<=0){\n"
    "\t\t return(\"Wrong Argument!\");\n"
    "\t }\n"
    "\t for(j:=1;j<=n;j++){\n"
    "\t\t SUM:=SUM+j^2;  //求和\n"
    "\t }\n"
    "\t return(SUM);\n"
    "}:;\n"
    "5.4 例4:类B语言编程,计算1^2+2^2+...+n^2\n"
    "sumB(n):=\n"
    "begin\n"
    "\t local SUM,j;\n"
    "\t SUM:=0;\n"
    "\t if(n<=0)\n"
    "     begin\n"
    "\t   return(\"Wrong Argument!\");\n"
    "\t end\n"
    "\t for j from 1 to n do\n"
    "  \t   SUM:=SUM+j^2;  //求和\n"
    "\t end\n"
    "\t return(SUM);\n"
    "end:; ";
#endif

#ifdef CASHELP_V1
#define SHELP_SIGN "sgn"        // vendor: out of order for the search, and the lists have sign()
#else
#define SHELP_SIGN "sign"
#endif

char *shelp[150] = {
    "abcuv", "abs", "acos", "acos2asin", "acos2atan", "acot", "acsc", "asec", "asin", "asin2acos", "asin2atan",
    "assume", "atan", "atan2acos", "atan2asin", "basis", "beta", "canonical", "ceil", "charpoly", "chisquare",
    "chrem", "comb", "combine", "conj", "convert", "correlation", "cos", "cot", "covariance", "cross", "csc",
    "csolve", "curl", "degree", "det", "diff", "divergence", "divis", "divisors", "dot", "dsolve", "egv", "eigenvals",
    "euler", "eval", "evalc", "evalf", "exact", "exp", "exp2trig", "expand", "factor", "factorial", "floor", "fmax",
    "fmin", "frac", "fsolve", "gamma", "gauss", "gaussjord", "gbasis", "gcd", "grad", "greduce", "hadamard",
    "halftan", "iabcuv", "ichrem", "ifactor", "im", "indets", "integrate", "intersect", "inverse", "iquorem",
    "isprime", "jordan", "l1norm", "l2norm", "lagrange", "lcm", "lcoeff", "limit", "ln", "lnexpand", "log10", "logb",
    "max", "mean", "median", "min", "minpoly", "minus", "mod", "newtonSolver", "nextprime", "normald", "parfrac",
    "pcoeff", "perm", "poisson", "polynom", "preval", "quadratic", "quorem", "rand", "rank", "rational", "re", "ref",
    "resultant", "round", "sec", "series", SHELP_SIGN, "simplify", "sin", "sincos", "solve", "sqrt", "stddev", "student",
    "sturm", "submat", "subsop", "subst", "sum", "svd", "sylvester", "tan", "tan2cossin2", "tan2sincos",
    "tan2sincos2", "taylor", "tcollect", "texpand", "tlin", "trace", "tran", "trig", "trig2exp", "trigcos", "trigsin",
    "trigtan", "tsimplify", "union", "variance", "zzzzz",
};

// arguments, use, two examples
char *shelpExp[151][4] = {
    { "(Poly(a),Poly(b),Poly(c))",
      "构造多项式组合au+bv=c,返回u,v",
      "(x^2+2*x+1,x^2-1,x+1)",
      "(x^2+2*x+1,x^2-1,x^3+1)" },
    { "(Expr)",
      "计算表达式Expr的绝对值",
      "(-4)",
      "([-2,1+i,-4])" },
    { "(Expr)",
      "计算表达式Expr的反余弦值",
      "(0)",
      "(1/2)" },
    { "(Expr)",
      "将表达式Expr中的arccos(x)形式替换为\n"
      "      pi/2-arcsin(x)",
      "(acos(x)+asin(x))",
      "(2*acos(x))" },
    { "(Expr)",
      "将表达式Expr中的arccos(x)形式替换为\n"
      "      pi/2-arctan(x/sqrt(1-x^2))",
      "(2*acos(x))",
      "(acos(sqrt(1-x^2))+acos(x))" },
    { "(Expr)",
      "计算表达式Expr的反余切值",
      "(1)",
      "(0)" },
    { "(Expr)",
      "计算表达式Expr的反余割值",
      "(1)",
      "(2)" },
    { "(Expr)",
      "计算表达式Expr的反正割值",
      "(1)",
      "(2)" },
    { "(Expr)",
      "计算表达式Expr的反正弦值",
      "(0)",
      "(1)" },
    { "(Expr)",
      "将表达式Expr中的arcsin(x)形式替换为\n"
      "      pi/2-arccos(x)",
      "(acos(x)+asin(x))",
      "(2*asin(x))" },
    { "(Expr)",
      "将表达式Expr中的arcsin(x)形式替换为\n"
      "      arctan(x/sqrt(1-x^2))",
      "(2*asin(x))",
      "(asin(sqrt(1-x^2))+asin(x))" },
    { "(Expr)",
      "表达式Expr为(不)等式,用于指定变量的取值范\n"
      "      围,一般与fmax和fmin函数配合使用",
      "(a>=0)",
      "(x<=pi/2)" },
    { "(Expr)",
      "计算表达式Expr的反正切值",
      "(0)",
      "(1)" },
    { "(Expr)",
      "将表达式Expr中的arctan(x)形式替换为\n"
      "      pi/2-arccos(x/sqrt(1+x^2))",
      "(atan(x))",
      "(atan(x)*cos(x))" },
    { "(Expr)",
      "将表达式Expr中的arctan(x)形式替换为\n"
      "      arcsin(x/sqrt(1+x^2))",
      "(atan(x))",
      "(atan(x)*cos(x))" },
    { "(Lst(Vect1,..,Vectn))",
      "返回向量组Lst(Vect1,..,Vectn)的一组基向量",
      "([1,2,3],[4,5,6],[7,8,9],[10,11,12])",
      "([11,22,33],[40,15,6],[7,8,9],[10,11,12])" },
    { "(Expr, Expr)",
      "beta函数",
      "(x,y)",
      "(3,2)" },
    { "(a*x^2+b*x+c)",
      "将二次三项式a*x^2+b*x+c转化为规范形式,具\n"
      "      体公式参见例1",
      "(a*x^2+b*x+c)",
      "(4*x^2-20*x+1)" },
    { "(Expr)",
      "返回大于等于Expr的最小整数",
      "(-4.2)",
      "(4.3+2.4*i)" },
    { "(Mtrx)",
      "计算方阵Mtrx的特征多项式",
      "([[1,2],[3,4]])",
      "([[1,2,3],[1,3,6],[2,5,7]])" },
    { "(Intg(n),Real(x0))",
      "卡方分布",
      "(2,3.2)",
      "(4,10.5)" },
    { "([poly(1),Intg(1)],[poly(2),Intg(2)],...)",
      "多项式中国剩余定理,返回同余方程组\n"
      "      x≡poly(i) (mod Intg(i))的一般解",
      "([2,3],[7,5])",
      "([2*x+1,3],[4*x+2,5],[6*x-1,7],[x+1,11])" },
    { "(Intg(n),Intg(p))",
      "计算组合数C(n,p)",
      "(4,2)",
      "(6,2)" },
    { "(Expr(e),Fnc(f).)",
      "根据Fnc(f)指定的形式转化表达式",
      "(exp(x)*exp(y),exp)",
      "(sin(x)*cos(x),trig)" },
    { "(Cplx)",
      "返回复数Cplx的共轭",
      "(1+i)",
      "((1+2*i)^2)" },
    { "(Expr,Cmd)",
      "根据指定的形式Cmd来转化参数表达式Expr,形\n"
      "      式包括7种：sin、cos、tan、exp、ln、polynom、\n"
      "      parfrac",
      "(cos(x)^2+1,sin)",
      "(taylor(sin(x),x=0,6),polynom)" },
    { "(Mtrx[n*3])",
      "计算二维随机变量的相关系数,矩阵Mtrx的维数\n"
      "      为n*3,第一,二列分别表示随机变量X,Y,第三列\n"
      "      表示权重.若第三列为空,则不指定权重,默认都\n"
      "      为1",
      "([[1,2],[1,1],[4,7]])",
      "([[1,2,5],[4,7,6]])" },
    { "(Expr)",
      "计算表达式Expr的余弦值",
      "(0)",
      "(pi/6)" },
    { "(Expr)",
      "计算表达式Expr的余切值",
      "(pi/2)",
      "(pi/4)" },
    { "(Mtrx[n*3])",
      "计算二维随机变量的协方差,矩阵Mtrx的维数为\n"
      "      n*3,第一,二列分别表示随机变量X,Y,第三列表\n"
      "      示权重.若第三列为空,则不指定权重,默认都为\n"
      "      1",
      "([[1,2],[1,1],[4,7]])",
      "([[1,2],[4,7]])" },
    { "(Vect[3],Vect[3])",
      "计算三维向量的叉积,具体公式参见例1",
      "([a1,a2,a3],[b1,b2,b3])",
      "([1,2,3],[4,5,6])" },
    { "(Expr)",
      "计算表达式Expr的余割值",
      "(pi/2)",
      "(pi/3)" },
    { "(Eq1 [and Eq2 and...],LstVar)",
      "在复数域范围内求解方程(组)",
      "(x^4-1=0,x)",
      "([x^4-y^4=0,x+y=2],[x,y])" },
    { "(Lst(A,B,C),Lst(x,y,z))",
      "计算旋度dC/dy-dB/dz,dA/dz-dC/dx,dB/dx-dA/dy",
      "([2*x*y,x*z,y*z],[x,y,z])",
      "([2*x*y,10*x*z,3*y*z],[x,y,z])" },
    { "(Poly)",
      "返回多项式poly的最高次数",
      "([1,0,1,0])",
      "(x^3+x)" },
    { "(Mtrx)",
      "计算方阵Mtrx的行列式",
      "([[1,2],[3,4]])",
      "([[1,2,3],[1,3,6],[2,5,7]])" },
    { "(Expr,[Var])",
      "对表达式Expr关于变量Var求导",
      "(x^3-x)",
      "(x*y+z*y,y,z)" },
    { "(Lst(A,B,C),Lst(x,y,z))",
      "计算散度dA/dx+dB/dy+dC/dz",
      "([x^2+y,x+z+y,z^3+x^2],[x,y,z])",
      "([2*x*y,10*x*z,3*y*z],[x,y,z])" },
    { "(Poly or LstPoly)",
      "多项式分解的因子",
      "(x^2-1)",
      "(x^3-1)" },
    { "(Intg(n))",
      "返回正整数n分解得到的因数列表",
      "(36)",
      "(36,49)" },
    { "(Vect1,Vect2)",
      "计算向量数积,即两个向量对应元素的乘积之和",
      "([a1,a2,a3],[b1,b2,b3])",
      "([1,2],[3,4])" },
    { "(Eq,FncVar)",
      "求微分方程Eq的通解(特解)",
      "(y''+y=0,y)",
      "([y''+y=sin(x),y(0)=1,y'(0)=2],y)" },
    { "(Mtrx)",
      "计算方阵Mtrx的特征向量",
      "([[-2,-2,1],[-2,1,-2],[1,-2,-2]])",
      "([[1,1,3],[1,3,1],[3,1,1]])" },
    { "(Mtrx)",
      "计算方阵Mtrx的特征值",
      "([[-2,-2,1],[-2,1,-2],[1,-2,-2]])",
      "([[1,1,3],[1,3,1],[3,1,1]])" },
    { "(Intg(n))",
      "求欧拉函数,即小于正整数n并与n互质的正整数\n"
      "      个数",
      "(11)",
      "(6)" },
    { "(Expr)",
      "计算精确值",
      "(2*sin(pi))",
      "(2*sin(1))" },
    { "(Expr)",
      "把表达式Expr转化为re+i*im的形式",
      "(-3+4*i+exp(i))",
      "(1/(x+y*i))" },
    { "(Expr)",
      "计算表达式Expr的近似值",
      "(2*sin(1))",
      "(sqrt(2)+pi)" },
    { "(Expr)",
      "把表达式Expr化成分数形式",
      "(1.5)",
      "(1.4141)" },
    { "(Expr)",
      "计算表达式Expr以e为底的指数函数值",
      "(0)",
      "(e)" },
    { "(Expr)",
      "使用欧拉公式(见例1)把表达式Expr中的复指数\n"
      "      (e,i)形式转换成三角函数形式",
      "(exp(i*x))",
      "(exp(-i*x))" },
    { "(Expr)",
      "展开多项式Expr",
      "((x+y)*(z+1))",
      "((x+y+z)*(z^3+4)^2)" },
    { "(Expr)",
      "对多项式Expr因式分解",
      "(x^2-1)",
      "(x^2*y^2+y^2+4*x^2+4)" },
    { "(Intg(n))",
      "计算正整数n的阶乘",
      "(4)",
      "(50)" },
    { "(Expr)",
      "返回小于等于Expr的最大整数",
      "(-2.5)",
      "(2.5-4.2*i)" },
    { "(Expr,[Var])",
      "返回当函数Expr取得最大值时变量Var的取值,\n"
      "      可与assume函数配合使用限定变量的取值范围",
      "(-x^2+2*x+1,x)",
      "(-x^6+80*x+1,x)" },
    { "(Expr,[Var])",
      "返回当函数Expr取得最小值时变量Var的取值,\n"
      "      可与assume函数配合使用限定变量的取值范围",
      "(x^2-2*x+1,x)",
      "(x^4+2*x^3+5,x)" },
    { "(Real)",
      "返回Real的小数部分",
      "(1.2)",
      "([3.4,sqrt(2)])" },
    { "(Expr,[Var])",
      "插值解方程(组)",
      "(x^3+5*x-1=0)",
      "(cos(x)=x,x)" },
    { "(Real(x0))",
      "gamma函数",
      "(5)",
      "(1/2)" },
    { "(Expr,LstVar)",
      "将二次型表达式Expr转化成平方和或差形式,\n"
      "      LstVar为二次型的变量列表",
      "(x^2+2*a*x*y,[x,y])",
      "(3*x^2+5*x*y+a*y^2,[x,y])" },
    { "(Mtrx(M))",
      "将矩阵M=[A,B]通过初等行变换转化成[E,C]形\n"
      "      式,E为单位阵",
      "([[3,1,-2],[3,2,2]])",
      "([[2,1,1,-1],[1,1,2,-1],[1,2,1,-4]])" },
    { "(LstPoly,LstVar)",
      "多元高次方程组消元法",
      "([x^2-y^3,x+y^2],[x,y])",
      "([x1+x2+x3,x1*x2+x1*x3+x2*x3,x1*x2*x3-1],[x1,x2,x3])" },
    { "((Intg or Poly),(Intg or Poly))",
      "求两个整数的最大公因数或两个多项式的最大\n"
      "      公因式",
      "(45,75)",
      "(x^2-2*x+1,x^2+x-2)" },
    { "(Expr(expr),LstVar)",
      "返回多项式的梯度",
      "(2*x^2*y-x*z^3,[x,y,z])",
      "(2*x^2*y-x*z^3+5*y*z^2,[x,y,z])" },
    { "(Poly,LstPoly,LstVar)",
      "多项式约化",
      "(x*y-1,[x^2-y^2,2*x*y-y^2,y^3],[x,y])",
      "(x1^2*x3^2-x2,[x3^3-1,-x2^2-x2*x3-x3^2,x1+x2+x3],[x1,x2,x3])" },
    { "(Mtrx,Mtrx)",
      "矩阵元素的一一对应相乘",
      "([[1,2],[3,4]],[[3,4],[5,6]])",
      "([[1,2],[1,2]],[[6,6],[5,6]])" },
    { "(Expr)",
      "三角函数万能公式,将表达式Expr中的三角函数\n"
      "      形式转换成tan(x/2)的形式",
      "(cos(x))",
      "(tan(x))" },
    { "(Intg(a),Intg(b),Intg(c))",
      "构造整数组合au+bv=c,返回u,v",
      "(21,28,7)",
      "(21,28,14)" },
    { "([Intg(a1),Intg(b1)],\n"
      "      [Intg(a2),Intg(b2)],...)",
      "中国剩余定理,返回同余方程组x≡ai (mod bi)\n"
      "      的一般解",
      "([2,7],[3,5])",
      "([1,2],[3,4],[5,6])" },
    { "(Intg(n))",
      "将正整数n分解成质因数的乘积",
      "(9999)",
      "(1000058)" },
    { "(Cplx)",
      "返回复数Cplx的虚部",
      "(1+2*i)",
      "([1+2*i,(1+2*i)^2])" },
    { "(Expr)",
      "返回表达式Expr中所包含的变量列表",
      "(exp(x)*2*sin(y))",
      "(x*sin(z))" },
    { "(Expr,[Var(x)],[Real(a),Real(b)])",
      "求表达式Expr关于变量Var的(不)定积分,a为积\n"
      "      分下限,b为积分上限",
      "(1/(4+z^2),z)",
      "(1/(1-x^4),x,2,3)" },
    { "[格式:Vect1 intersect Vect2]",
      "求集合的交集",
      "[1,2,3] intersect [2,5,6]",
      "[2,3] intersect [2,5]" },
    { "(Expr)",
      "计算表达式Expr的倒数,若Expr为行列式不为0\n"
      "      的方阵,返回矩阵的逆矩阵",
      "(9/5)",
      "([[1,2],[3,18]])" },
    { "(Intg(a), Intg(b))",
      "返回整数带余除法的商数和余数",
      "(125,15)",
      "(125,41)" },
    { "(Intg(n))",
      "判断正整数n是否为素数,是则返回true,不是则\n"
      "      返回false",
      "(1999)",
      "(9856989898997)" },
    { "(Mtrx)",
      "计算方阵Mtrx的Jordan形式",
      "([[4,1],[-4,0]])",
      "([[-2,-2,1],[-2,1,-2],[1,-2,-2]])" },
    { "(Vect)",
#ifdef CASHELP_V1
      "向量一模,返回向量Vect中元素绝对值的最大数\n      与向量维数的乘积",
#else
      "向量一模,返回向量Vect中元素的绝对值之和",
#endif
      "([3,-4,2])",
      "([10,52,48,572])" },
    { "(Vect)",
      "向量的模,若Vect=[x1,x2,...,xn],返回\n"
      "      sqrt(x1^2+x2^2+...+xn^2)",
      "([x1,x2,x3,x4])",
      "([1,2,3,-4])" },
    { "(Lst_xk,Lst_yk)",
      "拉格朗日插值,向量Lst_xk、Lst_yk分别表示样\n"
      "      本点的横、纵坐标,返回值为插值得到的函数表\n"
      "      达式",
      "([x1,x2],[y1,y2])",
      "([1,2,3],[0,1,2])" },
    { "(Intg or Poly, Intg or Poly)",
      "求两个整数的最小公倍数或两个多项式的最小\n"
      "      公倍式",
      "(6,4)",
      "(3*x^2+1,3*x^3+6*x^2+x+2)" },
    { "(Poly or Lst)",
      "返回参数多项式中次数最高项的系数",
      "(-2*x^3+x^2+7*x)",
      "([-2,1,7,0])" },
    { "(Expr,Var,Value,[Dir])",
      "计算函数表达式Expr在变量Var趋近于点Value\n"
      "      时的极限.当Dir=1时,计算右极限;当Dir=-1时,计\n"
      "      算左极限;当Dir缺省时,计算极限",
      "(sin(x)/x,x,0)",
      "((2*x-1)/exp(1/(x-1)),x,+infinity)" },
    { "(Expr)",
      "自然对数,即以e为底的对数",
      "(1)",
      "(e)" },
    { "(Expr)",
      "根据公式ln(a*b)=ln(b)+ln(a),\n"
      "      ln(a/b)=ln(a)-ln(b)将表达式Expr中的对数乘\n"
      "      除形式化为加减形式",
      "(ln(3*x))",
      "(ln(5*x^2*y*z))" },
    { "(Expr)",
      "常用对数,即以10为底的对数",
      "(10)",
      "(1000)" },
    { "(Real(a),Real(b))",
      "计算以a为底b的对数,即b为真数,a为底数",
      "(5,3)",
      "(2,5)" },
    { "(LstReal)",
      "求列表LstReal中的最大值",
      "(25,35)",
      "(25,35,100,15,0,-5)" },
    { "(Lst1,[Lst2])",
      "求列表Lst1的平均数或加权平均数,Lst2代表\n"
      "      Lst1中各值的权重,缺省则默认都为1",
      "([1,2,3,4])",
      "([1,2,3],[1,2,3])" },
    { "(Lst)",
      "计算参数列表Lst的中位数",
      "([1,2,3,5,10,4])",
      "([3,10,1,2])" },
    { "(LstReal)",
      "求列表LstReal中的最小值",
      "(25,35)",
      "(1000,-85,100,15,0,-5)" },
    { "(Mtrx)",
      "求参数矩阵的最小多项式,即次数最低的首项系\n"
      "      数为1并以矩阵Mtrx为根的多项式",
      "([[1,0],[0,1]])",
      "([[1,2,3],[4,5,6],[7,8,1]])" },
    { "[格式:Vect minus Vect]",
      "求集合的差",
      "[1,2,3] minus [2,5,6]",
      "[23,12,24] minus [2,5]" },
    { "[格式:Intg(a) mod Intg(b)]",
      "求模运算",
      "15 mod 6",
      "100 mod 52" },
    { "[方法名]",
      "牛顿迭代法解方程",
      "fsolve(cos(x)=x,x,0,newtonSolver)",
      "fsolve([x^2+y-2,x+y^2-2],[x,y],[0,0],newtonSolver)" },
    { "(Intg(n))",
      "返回正整数n的下一个素数",
      "(9856989898990)",
      "(100)" },
    { "(Real(mu),Real(sigma),Real(x))",
      "计算正态分布N(mu,sigma)在点x的概率密度值,\n"
      "      具体计算公式参见例1",
      "(a,b,x)",
      "(1,2,3.5)" },
    { "[分式形式]",
      "指定参数表达式转化为分式形式",
      "convert(1/(x^4-1),parfrac)",
      "convert((x^2/y^2)*(1/x),parfrac)" },
    { "(Vect)",
      "求解以Vect中的数为零点集(根)的\n"
      "      多项式(方程)",
      "([1,0,0,0,1])",
      "([1,0,-2])" },
    { "(Intg(n),Intg(p))",
      "计算排列数P(n,p)",
      "(4,2)",
      "(100,2)" },
    { "(Real(mu),Intg(k))",
      "泊松分布",
      "(0.5,2)",
      "(4.0,2)" },
    { "[多项式形式]",
      "指定参数表达式转化为多项式形式",
      "convert(taylor(sin(x),x=0,6),polynom)",
      "convert(taylor(cos(x),x=0,6),polynom)" },
    { "(Expr(F(var)),Real(a),Real(b),[var])",
      "计算F(b)-F(a)",
      "(x^2-2,2,3)",
      "(y^2-2,2,3,y)" },
    { "(Mtrx,VectVar)",
      "返回矩阵Mtrx对应的二次型表达式,其变量形式\n"
      "      由第二个参数VectVar指定",
      "([[1,2],[4,4]],[x,y])",
      "([[1,3],[3,4]],[x,y])" },
    { "((Vect or Poly),(Vect or Poly),[Var])",
      "返回多项式带余除法的商式和余式",
      "(z^4-1,(z+1)^2,z)",
      "(x^3+2x^2+3x+4,-x+2)" },
    { "(Intg(a),Intg(b))",
      "返回一个位于区间(a,b)的随机数",
      "(4)",
      "(0,2)" },
    { "(Mtrx)",
      "求矩阵Mtrx的秩",
      "([[1,1,2],[2,1,3],[3,1,4]])",
      "([[1,1,2],[2,1,3],[3,1,5]])" },
    { "(Expr,[Var])",
      "对表达式Expr进行分母有理化或进行通分,并可\n"
      "      根据指定的变量Var对结果降幂排序",
      "(sqrt(1/5!))",
      "(3/sin(x)+pi/(y+1)^2+1,y)" },
    { "(Cplx)",
      "返回复数Cplx的实部",
      "((1+2*i)^2)",
      "([1+2*i,(1+2*i)^2])" },
    { "(Mtrx(M))",
      "线性方程组AX=b的增量矩阵化成梯形矩阵",
      "([[3,1,-2],[3,2,2]])",
      "([[2,1,1,-1],[1,1,2,-1],[1,2,1,-4]])" },
    { "(Poly,Poly,Var)",
      "两个多项式的Sylvester结式",
      "(x^2-1,x^3-1,x)",
      "(x^3-m*x+n,3*x^2+m,x)" },
    { "(Expr)",
      "将Expr进行四舍五入计算",
      "(2.5)",
      "(-2.5+i*2.4)" },
    { "(Expr)",
      "计算表达式Expr的正割值",
      "(pi/3)",
      "(pi/6)" },
    { "(Expr,Equal(var=limit_point),[Order])",
      "级数展开",
      "(sin(x)/x,x=0)",
      "((x^4+x+2)/(x^2+1),x=0,5)" },
    { "(Expr)",
      "符号函数,若参数大于0,则返回1;若参数等于0,\n"
      "      则返回0;若参数小于0,则返回-1",
      "(4)",
      "(-4.5)" },
    { "(Expr)",
      "按照系统特定规则对参数表达式Expr进行化简",
      "(4*atan(1/5)-atan(1/239))",
      "((cos(3*x)+cos(7*x))/cos(5*x))" },
    { "(Expr)",
      "计算表达式Expr的正弦值",
      "(0)",
      "(pi/6)" },
    { "(Expr)",
      "将复指数表达式转化为sin和cos形式",
      "(exp(i*x))",
      "(exp(-i*x))" },
    { "(Expr,[Var])",
      "求解方程(组)",
      "(x^2-3=1)",
      "([y-z=0,z-x=0,x-y=0,x-1+y+z=0],[x,y,z])" },
    { "(Expr)",
      "求表达式Expr的平方根",
      "(50)",
      "(x^2)" },
    { "(Lst1,[Lst2])",
      "计算列表Lst1的标准差,Lst2代表Lst1中各值的\n"
      "      权重,缺省则默认都为1",
      "([1,2,3])",
      "([1,2,3],[1,2,1])" },
    { "(Intg(n),Real(x0))",
      "学生分布",
      "(3,5.2)",
      "(10,20)" },
    { "(Poly,[Var],[Cplx(a),Cplx(b)])",
      "求多项式在指定区间上的实根个数",
      "(x^3-1,x)",
      "((x^5-x^3)/(x+2),x)" },
    { "(Mtrx,Intg(n1),Intg(n2),Intg(n3),\n"
      "      Intg(n4))",
      "返回参数矩阵Mtrx从n1到n3行,n2到n4列构成\n"
      "      的子矩阵",
      "([[1,2],[3,4],[5,6]],1,0,2,1)",
      "([[1,2],[3,4],[5,6]],0,0,1,1)" },
    { "(Lst or Mtrx,Intg(n)=Expr)",
      "根据索引用表达式Expr的值替换列表或矩阵中\n"
      "      指定的元素",
      "([0,1,2,3,4],2=sqrt(2)+1)",
      "([[1,2],[3,4]],[1,1]=5)" },
    { "(Expr,Var=value)",
      "将变量Var的值value代入表达式Expr进行计算",
      "(1/(4+x^2),x=2)",
      "((2+cos(x)*x^2),x=2)" },
    { "(Expr,Var,Var_min,Var_max)",
      "求和,当参数为矩阵时,返回其矩阵每一列元素\n"
      "      之和构成的向量;当Expr为序列时,求解步长\n"
      "      为1的序列和式",
      "(1/n^2,n,1,17)",
      "([[1,2,3,4],[1,2,3,4]])" },
    { "(Mtrx(A))",
      "返回矩阵U、S、Q，使得A=U*S*tran(Q)",
      "([[1,2],[3,4]])",
      "([[32,2],[33,22]])" },
    { "(Poly,Poly,Var)",
      "返回多项式的Sylvester矩阵",
      "(x^3-m*x+n,3*x^2+m,x)",
      "(x^2-1,x^3-2,x)" },
    { "(Expr)",
      "计算表达式Expr的正切值",
      "(0)",
      "(pi/4)" },
    { "(Expr)",
      "把tan转换成(1-cos(2*x))/sin(2*x)的形式",
      "(tan(x))",
      "(tan(x)/sin(x))" },
    { "(Expr)",
      "把tan转换成sin(x)/cos(x)的形式",
      "(tan(x))",
      "(tan(2*x)/cos(x))" },
    { "(Expr)",
      "把tan转换成sin(2*x)/(1+cos(2*x))的形式",
      "(tan(x))",
      "(tan(x)*cos(x))" },
    { "(Expr,[Var=point,Order])",
      "将表达式Expr在点Var=point处进行泰勒展开,\n"
      "      Order为展开的阶数",
      "(sin(x)/x,x=0,20)",
      "(ln(y+y^2)-ln(y),y)" },
    { "(Expr)",
      "依据公式\n"
      "      a*sin(μx)+b*cos(μx)=A*cos(μx+φ)将表达\n"
      "      式Expr中的正,余弦之和化为余弦形式,具体公\n"
      "      式参见例1",
      "(a*sin(m*x)+b*cos(m*x))",
      "(4*sin(x)+3*cos(x))" },
    { "(Expr)",
      "展开三角函数表达式Expr",
      "(sin(2*x)+exp(x+y))",
      "(cos(x+y))" },
    { "(Expr)",
      "将三角函数表达式Expr线性化,使其化为一次\n"
      "      三角函数的表达式",
      "(sin(x)^3)",
      "(cos(x)*cos(y))" },
    { "(Mtrx)",
      "计算矩阵Mtrx的迹,即矩阵的主对角线上的元素\n"
      "      之和",
      "([[1,2,3],[1,3,6],[2,5,7]])",
      "([[1+i,2,3],[1,3,6],[2,5,9-i]])" },
    { "(Mtrx(M))",
      "返回矩阵M的转置M',其元素M'[i,j]=M[j,i]",
      "([[1,2,3],[1,3,6],[2,5,7]])",
      "([[1+i,2,3],[1,3,6],[2,5,9-i]])" },
    { "[三角形式]",
      "指定参数表达式转化为三角形式",
      "combine(sin(x)*cos(x),trig)",
      "combine((sin(x))^2+(cos(x))^2,trig)" },
    { "(Expr)",
      "使用欧拉公式将表达式Expr中的三角函数形式\n"
      "      转化为复指数(e,i)的形式",
      "(sin(x))",
      "(cos(x))" },
    { "(Expr)",
      "依据公式\n"
      "      sin(x)^2+cos(x)^2=1\n"
      "      tan(x)=sin(x)/cos(x)\n"
      "      对表达式Expr化简,并优先化成余弦形式",
      "(sin(x)^4+sin(x)^2)",
      "(tan(x)+cot(x))" },
    { "(Expr)",
      "依据公式\n"
      "      sin(x)^2+cos(x)^2=1\n"
      "      tan(x)=sin(x)/cos(x)\n"
      "      对表达式Expr化简,并优先化成正弦形式",
      "(cos(x)^4+sin(x)^2)",
      "(tan(x)+cot(x))" },
    { "(Expr)",
      "依据公式\n"
      "      sin(x)^2+cos(x)^2=1\n"
      "      tan(x)=sin(x)/cos(x)\n"
      "      对表达式Expr化简,并优先化成正切形式",
      "(cos(x)^4+sin(x)^2)",
      "(sin(x)+cot(x))" },
    { "(Expr)",
      "化简",
      "(exp(2*x)+exp(x))",
      "(sin(2*x)*cos(2*x))" },
    { "[格式:Vect union Vect]",
      "求集合的并集",
      "[1,12,14] union [4,7]",
      "[1,2,3] union [2,5,6]" },
    { "(Lst1,[Lst2])",
      "计算列表Lst1的方差,Lst2代表Lst1中各值的权\n"
      "      重,缺省则默认都为1",
      "([3,4,2])",
      "([1,2,3],[5,6,7])" },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

#endif // CASHELPTEXT_H
