// Message box with one, two or three buttons.

#define DMSPUBLIC_NO_COLORS
#include "dmspublic.h"

#include <qlayout.h>
#include <qtextview.h>

#include "dmsglobals.h"
#include "dmsmessagebox.h"
#include "mainwindow.h"
#include "nmqdialog.h"

bool DMSMessageBox::s_bInitialed = true;
int DMSMessageBox::s_iIntersectType;
int DMSMessageBox::s_iAreaType;
int DMSMessageBox::s_iPerimeterType;
int DMSMessageBox::s_iTangentLineType;
int DMSMessageBox::s_iRadiusType;

DMSMessageBox::~DMSMessageBox()
{
}

DMSMessageBox::DMSMessageBox(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true, 0, true)
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("算法显示"));
    setFont(QFont("times", 12, 50));
    SetCustomButtons(0);
    m_212 = new QTextView(this, "textView");
    m_212->setText("");
    (new QVBoxLayout(this))->addWidget(m_212);
}

void DMSMessageBox::setArithmetic(int n2)
{
    switch (n2) {
    case 2560:
        MainWindow::s_strGlobalStr = tr("移动点\n  改变已知点的坐标，使新坐标=原坐标+偏移量.");
        return;
    case 2579:
        MainWindow::s_strGlobalStr = tr("移动对象\n  对选定的对象进行平移操作.");
        return;
    case 2578:
        MainWindow::s_strGlobalStr = tr("复制\n  生成一个与原对象完全一样的新对象，并实现移动功能.");
        return;
    case 262:
        switch (s_iIntersectType) {
        case 15:
        case 51:
            MainWindow::s_strGlobalStr = tr("直线和二次曲线的交点 \n  直线方程：a1*x+b1*y+c1=0,\n  二次曲线方程：\n  a2*x^2+b2*x*y+c2*y^2+d*x+e*y+f=0.\n  交点算法：\n  1).根据直线方程,利用代入消元法消去未知数x将二次曲线方程转化为一元二次方程.\n  2).解出一元二次方程的根代入表达式.\n  3).化简即得解.");
            return;
        case 11:
            MainWindow::s_strGlobalStr = tr("两直线交点\n  直线方程为：\n  a1*x+b1*y+c1=0，\n  a2*x+b2*y+c2=0.\n  交点：\n  x=(b1*c2-c1*b2)/(a1*b2-a2*b1),\n  y=(a1*c2-a2*c1)/(a2*b1-a1*b2).");
            return;
        case 12:
        case 21:
            MainWindow::s_strGlobalStr = tr("直线和圆的交点 \n  直线方程：a*x+b*y+c=0,\n  圆方程：(x-x0)^2+(y-y0)^2=r^2.\n  交点算法：\n  1).根据直线方程,利用代入消元法消去未知数x将圆的方程转化为一元二次方程形式.\n  2).解出一元二次方程的根代入表达式.\n  3).化简即得解.");
            return;
        case 22:
            MainWindow::s_strGlobalStr = tr("两个圆的交点 \n  圆方程为：\n   (x-x1)^2+(y-y1)^2=r1^2，\n  (x-x2)^2+(y-y2)^2=r2^2.\n  交点算法：\n  1).根据其中一个圆的方程,利用代入消元法消去未知数x将另一圆的方程转化为一元二次方程.\n  2).解出一元二次方程的根代入表达式.\n  3).化简即得解.");
            return;
        case 25:
        case 52:
            MainWindow::s_strGlobalStr = tr("圆和二次曲线的交点 \n  圆方程：(x-x1)^2+(y-y1)^2=r1^2,\n  二次曲线方程：\n  a2*x^2+b2*x*y+c2*y^2+d*x+e*y+f=0.\n  交点算法：\n  转化为两个二次曲线求交点.");
            return;
        case 55:
            MainWindow::s_strGlobalStr = tr("两条二次曲线的交点 \n  二次曲线方程为：\n   a1*x^2+b1*x*y+c1*y^2+d1*x+e1*y+f1=0,\n  a2*x^2+b2*x*y+c2*y^2+d2*x+e2*y+f2=0.\n  交点算法：\n  1).如果某一条二次曲线由两条线构成，则转化为分别求两条线与二次曲线的交点.\n  2).否则由已知的两条二次曲线方程,将它们合并构造一个新的二次曲线方程.\n  3).此时如果有交点，则新构造的二次曲线方程必能分解为两条直线方程的乘积，联立两条直线方程求出的交点即为二次曲线的交点.");
            return;
        case 13:
        case 31:
            MainWindow::s_strGlobalStr = tr("直线和函数图像的交点\n  直线方程为：\n  a1*x+b1*y+c1=0，\n  交点算法：\n  1).如果函数图象是一次函数，则转化为求两直线交点.\n  2).如果函数图象是二次函数，则转化为求直线和二次曲线的交点.\n  3).如果函数图像是高次函数，且直线为x轴，则以第二次点触的点为初始点，由牛顿迭代法可解.\n  4).如果函数图像是高次函数，且直线非x轴，则不可求交点.");
            return;
        case 23:
        case 32:
            MainWindow::s_strGlobalStr = tr("圆和函数图像的交点\n  交点算法：\n  1).如果函数图象是一次函数，则转化为求直线与圆的交点.\n  2).如果函数图象是二次函数，则转化为圆和二次曲线的交点.\n  3).如果函数图像是高次函数，则不可求交点.");
            return;
        case 35:
        case 53:
            MainWindow::s_strGlobalStr = tr("二次曲线和函数图像的交点\n  二次曲线方程：\n  a2*x^2+b2*x*y+c2*y^2+d*x+e*y+f=0.\n  交点算法：\n  1).如果函数图象是一次函数，则转化为求直线与二次曲线的交点.\n  2).如果函数图象是二次函数，则转化为求两条二次曲线的交点.\n  3).如果函数图像是高次函数，则不可求交点.");
            return;
        case 33:
            MainWindow::s_strGlobalStr = tr("两条函数图像的交点\n  交点算法：\n  1).如果某一个函数图象是一次函数且另一个函数图像为一次或二次函数，则转化为求直线与函数图像的交点.\n  2).如果某一个函数图象是二次函数且另一个函数图像为一次或二次函数，则转化为求二次曲线和函数图像的交点.\n  3).如果某个函数图像是高次函数，则两条函数图像不可求交点.");
            return;
        default:
            return;
        }
        break;
    case 260:
        MainWindow::s_strGlobalStr = tr("中点\n  两个点的坐标为(x1,y1)，(x2,y2)；\n   中点坐标为：((x1+x2)/2,(y1+y2)/2).");
        return;
    case 259:
        MainWindow::s_strGlobalStr = tr("定比分点\n  两个点的坐标为(x1,y1)，(x2,y2)；\n   定比分点坐标为：\n  ((x1+t*x2)/(1+t),(y1+t*y2)/(1+t)),t是定比.");
        return;
    case 2581:
        MainWindow::s_strGlobalStr = tr("函数拟合\n  算法：\n  根据一组已知点的坐标.\n  选取适当的拟合类型(线性回归、对数拟合、指数拟合、多项式拟合)进行计算可以得到一个恰当的方程式，使这组坐标点最大可能的近似位于该方程式表示的函数曲线上.");
        return;
    case 2590:
        MainWindow::s_strGlobalStr = tr("二分法解方程 \n  计算条件：\n  表达式的值在区间端点处异号且只有一个解.\n  1).判断[x1,x2]闭区间内有无一个实根.如果f(x1)和f(x2)符号相反,说明[x1,x2]之间有一个实根.\n  2).取x1,x2的中点x,检查f(x)与f(x1)是否同符号,如果不同号,说明实根在[x1,x]区间,否则说明实根在[x,x2]区间,这样就已经将寻找根的范围减少了一半了.\n  3).同理再重新选取新区间的中点值和新区间的两个端点值进行比较,进一步缩小范围.\n  4).用这个办法不断缩小范围,直到区间小于起始设定好的允许误差为止.");
        return;
    case 2591:
        MainWindow::s_strGlobalStr = tr("牛顿迭代法解方程\n   用牛顿迭代法求f(x)=0在x0附近的一个实根的方法是：\n  1).选一个接近于x的真实根的近似根x1;\n  2).通过x1求出f(x1).在几何上就是作平行于y轴的直线 x=x1,交f(x)于f(x1);\n  3).过点(x1,f(x1))作f(x)的切线,交x轴于x2.可以用公式求出x2.\n  4).通过x2求出f(x2).\n  5).再过(x2,f(x2))作f(x)的切线交x轴于x2.\n  6).再通过x3求出f(x3),…一直求下去,直到接近真正的根.当两次求出的根之差|x(n+1)-x(n)|≤ε就认为 x(n+1)足够接近于真实根，其中ε是起始设定的允许误差.\n    牛顿迭代公式：x(n+1)=x(n)－f(x(n))/f'(x(n)).");
        return;
    case 2592:
        MainWindow::s_strGlobalStr = tr("定积分 \n  1).把区间[a,b]等分成N个小区间\n  2).对每一个小区间，求出其左侧(或右侧)端点函数值来近似代替同一个小区间上其他所有点的函数值，并可作出一个小矩形\n  3).根据矩形的面积公式，即可求出N个小矩形的面积之和\n  4).当N趋近于正无穷大时，N个小矩形的面积之和即可无限趋近于整个曲边梯形的面积，即为所求定积分.");
        return;
    case 520:
        MainWindow::s_strGlobalStr = tr("垂线 \n  已知点P坐标：(x0,y0)，直线L方程：a*x+b*y+c=0.\n  过点P作出直线L的垂线\n  1)若直线L斜率不存在，垂线方程为：y=y0;\n  2)若直线L斜率为0，垂线方程为：x=x0；\n  3)若直线L斜率存在且不为0，垂线方程为：b*x - a*y - b*x0 + y0 = 0.");
        return;
    case 521:
        MainWindow::s_strGlobalStr = tr("中垂线 \n  已知直线L方程为：A*x + B*y + C = 0；\n  直线L上两点：P(x1,y1),Q(x2,y2)\n  1).线段PQ中点为：((x1+x2)/2,(y1+y2)/2)\n  2).过PQ中点作出直线L的的垂线.");
        return;
    case 518:
        MainWindow::s_strGlobalStr = tr("平行线 \n  已知点P坐标：(x0,y0)，直线L方程：a*x+b*y+c=0.\n  过点P且平行于L的直线方程为：1)若直线L斜率不存在，平行线方程为：x = x0;\n  2)若直线L斜率存在，平行线方程：a*x + b*y - a*x0 - b*y0 = 0.");
        return;
    case 539:
        MainWindow::s_strGlobalStr = tr("垂线段 \n  已知点坐标：(x0,y0),\n  已知直线方程：A*x+B*y+C=0.\n  垂线段算法：\n  1).过点(x0,y0)作直线的垂线.\n  2).求两条直线的交点，即垂足.\n  3)连接点(x0,y0)和垂足的点即是垂线段.");
        return;
    case 522:
        switch (s_iTangentLineType) {
        case 1:
            MainWindow::s_strGlobalStr = tr("圆切线 \n  设已知点为P(x0,y0),\n  圆的方程为:(x-a)^2+(y-b)^2=r^2.\n  则过已知点的圆的切线方程为：\n  (x0-a)*(x-a)+(y0-b)*(y-b)=r^2.");
            return;
        case 2:
            MainWindow::s_strGlobalStr = tr("圆锥曲线的切线 \n  1).已知曲线外的一点为P0(x0，y0)，过点P0作圆锥曲线的切线，切点为P1(x1，y1)，写出切线方程.\n  2).将P0点坐标代入切线方程，得出一个关于x1，y1的方程；\n  3).由于P1点在曲线上，将P1点坐标代入曲线方程，得出另一个关于x1，y1的方程；\n  4).解方程组求出切点坐标，便可写出切线方程．");
            return;
        case 3:
            MainWindow::s_strGlobalStr = tr("函数图象的切线 \n  设已知点为P(x0,y0).\n  1).若点P不在函数图像上，则以已知点的x坐标算出同横坐标且在函数图象上的新点P.\n  2).以P为切点作函数图像的切线.\n  3).若点P在函数图象上，则直接以P为切点作函数图像的切线.\n  4).切线为：y-f(x0)=f'(x0)*(x-x0).");
            return;
        default:
            return;
        }
    case 523:
        MainWindow::s_strGlobalStr = tr("内公切线\n  算法：\n  1).作出两圆的公切线与两圆连心线Ｏ1Ｏ2 的交点Ｐ.\n  2).根据三角形相似，可求出点Ｐ分有向线段Ｏ1Ｏ2 的比λ.\n  3).由定比分点坐标公式求出点Ｐ的坐标.\n  4).求出过点Ｐ与⊙Ｏ1(或⊙Ｏ2 )相切的切线方程即为所求内公切线方程.");
        return;
    case 524:
        MainWindow::s_strGlobalStr = tr("外公切线\n  算法：\n  1).作出两圆的公切线与两圆连心线Ｏ1Ｏ2 的交点Ｐ.\n  2).根据三角形相似，求出点Ｐ分有向线段Ｏ1Ｏ2 的比λ.\n  3).由定比分点坐标公式求出点Ｐ的坐标.\n  4).求出过点Ｐ与⊙Ｏ1(或⊙Ｏ2 )相切的切线方程即为所求.");
        return;
    case 525:
        MainWindow::s_strGlobalStr = tr("角平分线 \n  算法：\n  1).计算三个点所形成的角度.\n  2).将角度分为2份.\n  3).过角的顶点作射线分原角为两个等角.");
        return;
    case 526:
        MainWindow::s_strGlobalStr = tr("角N等分线 \n  算法：\n  1).计算三个点所形成的角度.\n  2).将角度分为N份.\n  3).过角的顶点作N-1条射线分原角为N个等角.");
        return;
    case 769:
        MainWindow::s_strGlobalStr = tr("半径圆算法：\n  已知两点为P(x0,y0)，Q(x1,y1).\n  1).点P(x0,y0)为圆心，Q(x1,y1)为圆上一点.\n  2).半径为两点的距离：\n  sqrt((x1-x0)^2+(y1-y0)^2).");
        return;
    case 770:
        MainWindow::s_strGlobalStr = tr("直径圆算法：\n  已知两点为(x0,y0)，(x1,y1).\n  1).圆心为两个点的中点((x0+x1)/2,(y0+y1)/2).\n  2).半径为两点的距离的一半：\n  sqrt((x1-x0)^2+(y1-y0)^2)/2.");
        return;
    case 772:
        MainWindow::s_strGlobalStr = tr("约束半径圆算法：\n  已知一点为(x0,y0)，半径为r.\n  1).圆心为已知点(x0,y0).\n  2).半径为r.");
        return;
    case 771:
        MainWindow::s_strGlobalStr = tr("三点圆算法：\n  已知三点为(x1,y1),(x2,y2),(x3,y3).\n  1).连接三个点形成一个三角形.\n  2).各边中垂线的交点(x0,y0)即为圆心.\n  3).半径为：圆心到任意一已知点的距离.");
        return;
    case 1538:
        MainWindow::s_strGlobalStr = tr("两焦点+椭圆上的点作椭圆算法：\n  椭圆的定义：平面内与两个定点F1、F2的距离之和等于常数(大于｜F1F2｜)的点的轨迹叫做椭圆，这两个定点叫做椭圆的焦点，两焦点间的距离叫做椭圆的焦距.\n  1).已知三个点P(x1,y1),Q(x2,y2),R(x3,y3).\n  2).P、Q为椭圆的焦点，R为椭圆上一点.\n  3).点R到两焦点的距离和等于长轴长2a.\n  4).焦距为两焦点的距离2c.");
        return;
    case 1539:
        MainWindow::s_strGlobalStr = tr("两焦点+椭圆的长轴长度作椭圆算法：\n  1).已知两个点(x1,y1),(x2,y2)为椭圆的焦点,椭圆的长轴长为2a.\n  3).焦距为两焦点的距离2c.");
        return;
    case 1540:
        MainWindow::s_strGlobalStr = tr("焦点+准线上的两点作抛物线算法：\n  抛物线定义：平面内与一个定点F和一条定直线l的距离相等的点的轨迹叫做抛物线，点F叫做抛物线的焦点，直线l叫做抛物线的准线.\n  1).已知三个点(x1,y1),(x2,y2),(x3,y3).\n  2).(x2,y2),(x3,y3)确定的直线为抛物线的准线.\n  3).点(x1,y1)为抛物线的焦点.\n  4).抛物线上的点到焦点和准线的距离相等.");
        return;
    case 1541:
        MainWindow::s_strGlobalStr = tr("焦点+准线作抛物线算法：\n  1).已知点(x1,y1)和直线l.\n  2).直线l为抛物线的准线.\n  3).点(x1,y1)为抛物线的焦点.\n  4).抛物线上的点到焦点和准线的距离相等.");
        return;
    case 1542:
        MainWindow::s_strGlobalStr = tr("两焦点+双曲线上的点作双曲线算法：\n  双曲线定义：平面内与两个定点F1、F2的距离之差的绝对值是常数(大于零且小于｜F1F2｜)的点的轨迹叫做双曲线，这两个定点叫做双曲线的焦点，两焦点的距离叫做双曲线的焦距.\n  1).已知三个点(x1,y1),(x2,y2),(x3,y3).\n  2).(x1,y1),(x2,y2)为双曲线的焦点.\n  3).点(x3,y3)到两焦点距离差的绝对值为实轴长2a.\n  4).焦距为两焦点的距离2c.");
        return;
    case 1543:
        MainWindow::s_strGlobalStr = tr("两焦点+双曲线的实轴长度作双曲线算法：\n  1).已知两个点(x1,y1),(x2,y2)为双曲线的焦点,双曲线的实轴长为2a.\n  2).焦距为两焦点的距离2c.");
        return;
    case 1544:
        MainWindow::s_strGlobalStr = tr("由方程作二次曲线算法：\n  已知二次曲线方程.\n  1).化简方程,判断二次曲线的类型.\n  2).如果是圆锥曲线则根据方程求出曲线的焦点、焦距和长轴长度.\n  3).如果是圆则求出圆心和半径.");
        return;
    case 1795:
        MainWindow::s_strGlobalStr = tr("等边三角形\n  1).已知两个点(x1,y1),(x2,y2)为等边三角形底边的两个顶点.\n  2).求出两顶点之间的距离即为等边三角形的边长.\n  3).作出两顶点构成的线段的中垂线，并求出中垂线上到线段端点距离等于等边三角形边长的点，连接该点与已知两顶点，即可得到等边三角形.");
        return;
    case 1796:
        MainWindow::s_strGlobalStr = tr("等腰三角形\n  1).已知两个点(x1,y1),(x2,y2)为三角形底边的两个顶点.\n  2).三角形的底边边长为两点间的距离.\n  3).三角形顶点为底边中垂线上的点.");
        return;
    case 1798:
        MainWindow::s_strGlobalStr = tr("等腰直角三角形\n  1).已知两个点(x1,y1),(x2,y2)为三角形直角边的两个顶点.\n  2).三角形的两条直角边边长均为两点间的距离.\n  3).三角形斜边长由勾股定理可求解.");
        return;
    case 1797:
        MainWindow::s_strGlobalStr = tr("直角三角形\n  1).已知两个点(x1,y1),(x2,y2)为三角形直角边的两个顶点.\n  2).三角形的直角边边长为两点间的距离.\n  4).三角形斜边长由另一直角边上的点到直角顶点的距离通过勾股定理可求解.");
        return;
    case 1799:
        MainWindow::s_strGlobalStr = tr("三角形重心 \n  三角形三个顶点坐标为：(x1,y1),(x2,y2),(x3,y3).\n  算法：\n  1).三角形三条中线的交点叫重心.\n  2).重心坐标为：((x1+x2+x3)/3,(y1+y2+y3)/3).");
        return;
    case 1800:
        MainWindow::s_strGlobalStr = tr("垂心 \n  三角形三个顶点坐标为：(x1,y1),(x2,y2),(x3,y3).\n  算法：\n  1).三角形三条高的交点叫垂心.\n  2).解方程：\n    (y3-y2)/(x3-x2)=-(x1-x)/(y1-y)和\n    (y2-y1)/(x2-x1)=-(x3-x)/(y3-y).\n  3).x和y即是垂心坐标.");
        return;
    case 1802:
        MainWindow::s_strGlobalStr = tr("内心 \n  三角形三个顶点坐标为：(x1,y1),(x2,y2),(x3,y3).\n  算法：\n  1).三角形三条内角平分线的交点叫内心.\n  2).x=(a*x1+b*x2+c*x3)/(a+b+c),\n  y=(a*y1+b*y2+c*y3)/(a+b+c).\n  注：a、b、c是三角形三边长.");
        return;
    case 1801:
        MainWindow::s_strGlobalStr = tr("外心 \n  三角形三个顶点坐标为：(x1,y1),(x2,y2),(x3,y3).\n  算法：\n  1).三角形三条边垂直平分线的交点叫外心.\n  2).解方程：\n  (y-y1)/(y2-y1)=(x-x1)/(x2-x1),\n  (y-y2)/(y3-y2)=(x-x2)/(x3-x2),\n  (y-y3)/(y1-y3)=(x-x1)/(x3-x1).\n  任取两个方程求出的点即为外心.");
        return;
    case 1803:
        MainWindow::s_strGlobalStr = tr("内切圆 \n  三角形三个顶点坐标为：(x1,y1),(x2,y2),(x3,y3).\n  算法：\n  1).内切圆的圆心为内心.\n  2).半径为：\n  r=2S/(a+b+c)，其中S是三角形面积，a、b、c是三角形三边.\n  3).S=sqrt(p*(p-a)*(p-b)*(p-c))，其中p=(a+b+c)/2.");
        return;
    case 1804:
        MainWindow::s_strGlobalStr = tr("外接圆 \n  三角形三个顶点坐标为：(x1,y1),(x2,y2),(x3,y3).\n  算法：\n  1).外接圆的圆心为外心.\n  2).半径为：\n  2R=a/sin(A) = b/sin(B) = c/sin(c) 注：R为外接圆半径.");
        return;
    case 1805:
        MainWindow::s_strGlobalStr = tr("平行四边形 \n  已知三个顶点坐标为：(x1,y1),(x2,y2),(x3,y3).\n  1).点(x1,y1)到点(x2,y2)的距离和点(x2,y2)到点(x3,y3)的距离为平行四边形相邻边的边长.\n  2).由平行四边形对边平行且相等可求出第四个点.");
        return;
    case 1806:
        MainWindow::s_strGlobalStr = tr("菱形 \n  已知两个顶点坐标为：(x1,y1),(x2,y2),菱形夹角为a.\n  1).点(x1,y1)到点(x2,y2)的距离为菱形的边长.\n  2).由菱形的夹角和边长可求出另两个点.");
        return;
    case 1807:
        MainWindow::s_strGlobalStr = tr("正方形 \n  已知两个顶点坐标为：(x1,y1),(x2,y2).\n  1).点(x1,y1)到点(x2,y2)的距离为正方形的边长.\n  2).由边长可求出另两个点.");
        return;
    case 1808:
        MainWindow::s_strGlobalStr = tr("矩形 \n  已知两个顶点坐标为：(x1,y1),(x2,y2)和矩形长宽比例.\n  1).点(x1,y1)到点(x2,y2)的距离为矩形的宽.\n  2).长宽比例可求出矩形的长.\n  3).根据长宽的长度可求出矩形的另两个点.");
        return;
    case 1812:
        MainWindow::s_strGlobalStr = tr("梯形 \n  已知三个顶点坐标为：(x1,y1),(x2,y2),(x3,y3)和梯形底边和顶边的比例.\n  1).点(x1,y1)到点(x2,y2)的距离为梯形上底边的边长.\n  2).由梯形顶边和底边的比例可求出下底边的边长.\n  3).由梯形的三个顶点和下底边边长可求出梯形第四个点.");
        return;
    case 1809:
        MainWindow::s_strGlobalStr = tr("等腰梯形 \n  已知三个顶点坐标为：(x1,y1),(x2,y2),(x3,y3).\n  1).点(x1,y1)到点(x2,y2)的距离为梯形上底边的边长.\n  2).点(x2,y2)到点(x3,y3)的距离为梯形两腰的边长.\n  2).由梯形两底边平行和梯形的腰长可求出梯形第四个点.");
        return;
    case 1810:
        MainWindow::s_strGlobalStr = tr("直角梯形 \n  已知三个顶点坐标为：(x1,y1),(x2,y2),(x3,y3).\n  1).点(x1,y1)到点(x2,y2)的距离为梯形底边的边长.\n  2).点(x2,y2)到点(x3,y3)的距离为梯形斜腰的边长.\n  2).点(x1,y1)为梯形直角顶点.\n  3).过点(x1,y1)作底边的垂线交过(x3,y3)的底边的交点即为梯形第四个点.");
        return;
    case 1794:
        MainWindow::s_strGlobalStr = tr("正n边形 \n  已知两个顶点坐标为：(x1,y1),(x2,y2)和正多边形的边数N.\n  顶点(x2,y2)绕中心点(x1,y1)依次旋转360/N得到其余(N-1)个顶点.");
        return;
    case 519:
        MainWindow::s_strGlobalStr = tr("平行向量\n  算法：\n  已知一个向量的起点和终点，平行向量的起点.\n  1).由向量的起点和终点确定向量的斜率(斜率存在)和长度.\n  2).确定向量箭头的方向.\n  3).由平行向量的起点、斜率(斜率存在)和向量箭头方向可确定平行向量.\n  4).斜率不存在时，由起点、向量长度及向量箭头可确定平行向量.");
        return;
    case 543:
        MainWindow::s_strGlobalStr = tr("任意两个向量的加法\n  算法：\n  已知两个向量AB和CD的起点和终点.\n  1).将向量CD平移至与向量AB共起点的位置，即移动后新的终点为P(A.x+D.x-C.x,A.y+D.y-C.y).\n  2).相加后的向量以A为起点，终点为：(B.x+P.x-A.x,B.y+P.y-A.y).");
        return;
    case 544:
        MainWindow::s_strGlobalStr = tr("任意两个向量的减法\n  算法：\n  已知两个向量AB和CD的起点和终点.\n  1).将向量CD平移至与向量AB共起点的位置，即移动后新的终点为P(A.x+D.x-C.x,A.y+D.y-C.y).\n  2).相减后的向量以P为起点，B为终点.");
        return;
    case 529:
        MainWindow::s_strGlobalStr = tr("复数加法\n  算法：\n  已知两个复数终点为A、B(以向量形式表示).\n  相加后的复数终点为(A.x+B.x,A.y+B.y).");
        return;
    case 531:
        MainWindow::s_strGlobalStr = tr("复数减法\n  算法：\n  已知两个复数终点为A、B(以向量形式表示).\n  相减后的复数以B为始点，A为终点.");
        return;
    case 532:
        MainWindow::s_strGlobalStr = tr("复数乘法\n  算法：\n  已知两个复数终点为A、B(以向量形式表示).\n  1).分别求出两个复数的模和辐角.\n  2).相乘后的复数的模len即为两复数模的乘积，辐角arg为两复数辐角之和.\n  3).该复数的终点为：(len*cos(arg),len*sin(arg)).");
        return;
    case 533:
        MainWindow::s_strGlobalStr = tr("复数除法\n  算法：\n  已知两个复数终点为A、B(以向量形式表示).\n  1).分别求出两个复数的模和辐角.\n  2).如果第二个向量的模为0，则两个向量相除无意义.\n  3).相除后的复数的模len即为两复数模相除，辐角arg为两复数辐角之差.\n  4).该复数的终点为：(len*cos(arg),len*sin(arg)).");
        return;
    case 534:
        MainWindow::s_strGlobalStr = tr("复数平方\n  算法：\n  1).求出已知复数的模和辐角.\n  2).平方后的复数的模len即为已知复数模的平方，辐角arg为已知复数辐角的2倍.\n  3).该复数的终点为：(len*cos(arg),len*sin(arg)).");
        return;
    case 545:
        MainWindow::s_strGlobalStr = tr("共轭复数\n  算法：\n  1).求出已知复数的模和辐角.\n  2).共轭复数的模len即为已知复数的模，辐角arg为已知复数辐角的相反数.\n  3).该复数的终点为：(len*cos(arg),len*sin(arg)).");
        return;
    case 2577:
        MainWindow::s_strGlobalStr = tr("复数开N次方\n  算法：\n  1).求出已知复数的模和辐角arg0.\n  2).开方后的复数的模len即为已知复数模开N次方，辐角arg为:(arg0+2*PI*i)/N.(i=1，……N-1).\n  3).该复数的终点为：(len*cos(arg),len*sin(arg)).");
        return;
    case 537:
        MainWindow::s_strGlobalStr = tr("两点间的距离 \n  1).两个点的坐标为(x1,y1)，(x2,y2)；\n  距离为：\n  sqrt((x2-x1)^2+(y2-y1)^2).\n点到直线的距离\n  2).点的坐标为(x0,y0)，\n  直线为：a*x+b*y+c=0 \n  距离为：\n  fabs(a*x0+b*y0+c)/sqrt(a^2+b^2).");
        return;
    case 2309:
        MainWindow::s_strGlobalStr = tr("角度 \n  已知三个点的坐标为：(x1,y1),(x2,y2),(x3,y3).\n  算法：\n  1).利用三点构造两个向量.\n  2).按照向量夹角法求出两向量交角a.\n  3).按照三点所形成的三角形面积法,确定三点夹角为锐角还是钝角.\n  4). 在a和2*PI-a之间选择一个符合面积法的角，即为三点夹角.");
        return;
    case 2314:
        MainWindow::s_strGlobalStr = tr("量角器 \n  已知三个点的坐标为：(x1,y1),(x2,y2),(x3,y3).\n  算法：\n  1).点(x1,y1),(x2,y2)形成线l1，点(x2,y2),(x3,y3)形成线l2.\n  2).两直线的夹角即为所成角.");
        return;
    case 2313:
        MainWindow::s_strGlobalStr = tr("两直线夹角 \n  两直线方程：\n   A1*x+B1*y+C1=0,A2*x+B2*y+C2=0.\n  1).两直线平行或重合：夹角为0.\n  2).夹角t=arctan|(A1*B2-A2*B1)/(A1*A2+B1*B2)|.");
        return;
    case 536:
        MainWindow::s_strGlobalStr = tr("线段长度 \n  线段两个端点的坐标为(x1,y1)，(x2,y2);\n  线段长度为：\n  sqrt((x2-x1)^2+(y2-y1)^2).");
        return;
    case 1815:
        switch (s_iRadiusType) {
        case 1:
            MainWindow::s_strGlobalStr = tr("半径 \n  圆方程:(x-x0)^2+(y-y0)^2=r^2.\n  半径为：r.");
            return;
        case 2:
            MainWindow::s_strGlobalStr = tr("弧半径\n  1).若是三点弧，则通过三个点求出圆心.\n  2).圆心和弧上一点的距离即为所求半径.");
            return;
        case 3:
            MainWindow::s_strGlobalStr = tr("扇形半径\n  圆心和扇形上一点的距离即为所求半径.");
            return;
        default:
            return;
        }
    case 1814:
        switch (s_iPerimeterType) {
        case 1:
            MainWindow::s_strGlobalStr = tr("多边形(区域)的周长\n  周长为：各边边长之和.");
            return;
        case 2:
            MainWindow::s_strGlobalStr = tr("圆周长\n  周长为：2*PI*r.");
            return;
        case 3:
            MainWindow::s_strGlobalStr = tr("弧周长\n  周长为：L=R*弧度.");
            return;
        case 4:
            MainWindow::s_strGlobalStr = tr("扇形周长 \n    周长为：2R+L (其中L=R*弧度.)");
            return;
        default:
            return;
        }
    case 1813:
        switch (s_iAreaType) {
        case 1:
            MainWindow::s_strGlobalStr = tr("多边形(区域)的面积\n  取一个多边形其中一个顶点(x0,y0),从它开始向其他的顶点连线,分成(n-2)个三角形,\n  设每个三角形的另两个顶点为(x1,y1),(x2,y2),\n  则这个三角形面积为:\n  (|(x1-x0)*(y2-y0)|+|(x2-x0)*(y1-y0)|)/2，\n  多边形的面积就是所有三角形的面积和.");
            return;
        case 2:
            MainWindow::s_strGlobalStr = tr("圆面积\n  面积为：PI*r^2.");
            return;
        case 3:
            MainWindow::s_strGlobalStr = tr("扇形面积\n  面积:(PI*r^2/360)*n ,(n为圆心角度数.)");
            return;
        case 4:
            MainWindow::s_strGlobalStr = tr("弓形面积\n  a).当弓形弧是劣弧时,S弓形＝S扇形－S三角形;\n  b).当弓形弧是优弧时,S弓形＝S扇形＋S三角形．");
            return;
        default:
            return;
        }
    case 535:
        MainWindow::s_strGlobalStr = tr("斜率 \n  直线方程：a*x+b*y+c=0. \n  1).b≠0,斜率存在：k=-a/b. \n  2).b=0,斜率不存在.");
        return;
    case 2049:
        MainWindow::s_strGlobalStr = tr("关于点对称 \n  已知对称点(x0,y0)和关于点对称的对象.\n  变换对象的X=x0*2-原始点的X，\n  变换对象的Y=y0*2-原始点的Y.");
        return;
    case 2050:
        MainWindow::s_strGlobalStr = tr("关于线对称 \n  已知对称直线l和关于直线对称的对象.\n  设点A(x0,y0)为曲线上一点，直线Ax+By+C=0.\n  令B(x1,y1)为点关于直线的对称点.\n  则A(x0+x1)/2+B(y0+y1)/2+C=0和\n  A(y1-y0)=B(x1-x0)联解方程即可求出对称点B.");
        return;
    case 2051:
        MainWindow::s_strGlobalStr = tr("绕一点旋转 \n  已知参照点(x0,y0)和关于点旋转的角度A.\n  设点(x1,y1)是曲线上的点，旋转后的点为:\n  x'=(x-x0)*cosA-(y-y0)*sinA+x0;\n  y'=(y-y0)*cosA+(x-x0)*sinA+y0.");
        return;
    case 2052:
        MainWindow::s_strGlobalStr = tr("绕一点缩放 \n  已知参照点(x0,y0)和关于点缩放的比例a.\n  [ a 0 0 ]\n  [ 0 a 0 ]\n  [ 0 0 1 ]\n  这是变换矩阵.\n  通过原矩阵与变换矩阵的乘积可以求出变换后的矩阵，从而求出缩放图形.");
        return;
    case 2053:
        MainWindow::s_strGlobalStr = tr("平移 \n  已知平移量为(x0,y0).\n  即将每一点移动到(x+x0, y+y0)，变换矩阵为：\n  [ 1 0 x0 ]\n  [ 0 1 y0]\n  [ 0 0 1 ]\n  通过原矩阵与变换矩阵的乘积可以求出变换后的矩阵，从而求出平移图形.");
        return;
    case 2059:
        MainWindow::s_strGlobalStr = tr("迭代 \n  对一定步骤进行重复执行，在每次执行这些步骤时，都从变量的原值推出它的一个新值.");
        return;
    case 2594:
        MainWindow::s_strGlobalStr = tr("点列 \n  对已知的初始点进行迭代操作，得到符合迭代表达式且等于迭代次数数目的多个点.");
        return;
    case 2576:
        MainWindow::s_strGlobalStr = tr("调整名称位置 \n  使对象名称实现移动对象功能操作.");
        return;
    case 2580:
        MainWindow::s_strGlobalStr = tr("调整方程位置 \n  使方程位置实现移动对象功能操作.");
        return;
    case 2598:
        MainWindow::s_strGlobalStr = tr("点关联 \n  1).对已知的初始点进行移动点操作使得点符合对象上的点生成的条件.\n  2).对已知点进行动画操作.");
        return;
    case 2586:
        MainWindow::s_strGlobalStr = tr("迭代控制 \n  使迭代像增加或者减少一次迭代过程.");
        return;
    case 2587:
        MainWindow::s_strGlobalStr = tr("区域控制 \n  使区域根据设定的角度值进行旋转，或者以第一个点为参照点翻转区域.");
        return;
    case 2570:
        MainWindow::s_strGlobalStr = tr("放大 \n  使坐标系整体放大一倍，对象的形状放大了一倍.");
        return;
    case 2571:
        MainWindow::s_strGlobalStr = tr("缩小 \n  使坐标系整体缩小了一半，对象的形状缩小了一半.");
        return;
    case 2569:
        MainWindow::s_strGlobalStr = tr("坐标移动 \n  坐标系整体及上面的对象进行了平移操作.");
        return;
    case 1:
    case 2602:
        return;
    }
    MainWindow::s_strGlobalStr = "";
    s_bInitialed = 0;
}
