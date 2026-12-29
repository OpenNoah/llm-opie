// Dialog: the state line and explanations of the tools.

#include <iostream>     // vendor: not used
#include "dmsnames.h"
#include "dmsstatemess.h"
#include "mainwindow.h"
#include "nmqdialog.h"

DMSStateMess::~DMSStateMess()
{
}

DMSStateMess::DMSStateMess(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true, 0, true)
{
    clearWFlags(WStyle_ContextHelp);
    setFont(QFont("times", 12, 50));
}

void DMSStateMess::setExplain(QString str)
{
    if (str == tr("移动点")) {
        MainWindow::s_workExplain = "拖动点.";
    } else if (str == tr("移动对象")) {
        MainWindow::s_workExplain = "拖拽对象.";
    } else if (str == tr("复制")) {
        MainWindow::s_workExplain = "拖拽对象复制出新对象.";
    } else if (str == tr("新点")) {
        MainWindow::s_workExplain = "绘制点.";
    } else if (str == tr("坐标点")) {
        MainWindow::s_workExplain = "按指定的坐标绘制一点.";
    } else if (str == tr("交点")) {
        MainWindow::s_workExplain = "构造选中对象的交点.";
    } else if (str == tr("中点")) {
        MainWindow::s_workExplain = "构造选中对象的中点.";
    } else if (str == tr("定比分点")) {
        MainWindow::s_workExplain = "构造选中两点的定比分点.";
    } else if (str == tr("新建参数")) {
        MainWindow::s_workExplain = "创建一个新的函数.";
    } else if (str == tr("函数图像")) {
        MainWindow::s_workExplain = "在当前坐标系根据输入的方程绘制一个函数的图像.";
    } else if (str == tr("函数拟合")) {
        MainWindow::s_workExplain = "构造过选定点按选定类型拟合的函数图像.";
    } else if (str == tr("二分法")) {
        MainWindow::s_workExplain = "用二分法求解给定的方程，并构造函数图像及解.";
    } else if (str == tr("牛顿迭代法")) {
        MainWindow::s_workExplain = "用牛顿迭代法求解给定的方程，并构造函数图像及解.";
    } else if (str == tr("定积分")) {
        MainWindow::s_workExplain = "构造给定方程的函数图像并求出定积分.";
    } else if (str == tr("两点直线")) {
        MainWindow::s_workExplain = "过选定两点构造一条直线.";
    } else if (str == tr("两点线段")) {
        MainWindow::s_workExplain = "构造选中两点间线段.";
    } else if (str == tr("约束线段")) {
        MainWindow::s_workExplain = "过选定点和线段长度构造一线段.";
    } else if (str == tr("两点射线")) {
        MainWindow::s_workExplain = "过选定两点构造一条射线.";
    } else if (str == tr("垂线")) {
        MainWindow::s_workExplain = "构造过一选定点且垂直于另一选定线的直线.";
    } else if (str == tr("中垂线")) {
        MainWindow::s_workExplain = "构造过选定线段中点且垂直于选定线段的直线.";
    } else if (str == tr("平行线")) {
        MainWindow::s_workExplain = "构造过一选定点且平行于另一选定线的直线.";
    } else if (str == tr("垂线段")) {
        MainWindow::s_workExplain = "构造过选定点且垂直于选定线止于垂足的线段.";
    } else if (str == tr("数轴")) {
        MainWindow::s_workExplain = "绘制数轴.";
    } else if (str == tr("切线")) {
        MainWindow::s_workExplain = "构造过选定点和选定圆相切的直线.";
    } else if (str == tr("内公切线")) {
        MainWindow::s_workExplain = "构造选定两圆的内公切线.";
    } else if (str == tr("外公切线")) {
        MainWindow::s_workExplain = "构造选定两圆的外公切线.";
    } else if (str == tr("单标注线")) {
        MainWindow::s_workExplain = "构造过选定线的单标注线.";
    } else if (str == tr("双标注线")) {
        MainWindow::s_workExplain = "构造过选定线的双标注线.";
    } else if (str == tr("约束角")) {
        MainWindow::s_workExplain = "过选定的两点，以指定的角度构造一角.";
    } else if (str == tr("角平分线")) {
        MainWindow::s_workExplain = "构造一选定三点所成角的平分线，第二选定点为角顶点.";
    } else if (str == tr("角N等分线")) {
        MainWindow::s_workExplain = "构造N-1条射线，将选定三点所成角平分为N份.";
    } else if (str == tr("角标记（单弧）")) {
        MainWindow::s_workExplain = "绘制由选定三点所成角的单弧角标记.";
    } else if (str == tr("角标记(双弧)")) {
        MainWindow::s_workExplain = "绘制由选定三点所成角的双弧角标记.";
    } else if (str == tr("角标记(直角)")) {
        MainWindow::s_workExplain = "绘制由选定三点所成角的直角标记.";
    } else if (str == tr("半径圆")) {
        MainWindow::s_workExplain = "构造一圆，以第一选中点为圆心，两点距离为半径.";
    } else if (str == tr("直径圆")) {
        MainWindow::s_workExplain = "构造一圆，过选定两点，且以两点距离作直径.";
    } else if (str == tr("约束半径圆")) {
        MainWindow::s_workExplain = "构造一圆，以选定点为圆心，给定数据为半径.";
    } else if (str == tr("通过三点的圆")) {
        MainWindow::s_workExplain = "构造一圆过选定三点.";
    } else if (str == tr("圆心和两点作圆弧")) {
        MainWindow::s_workExplain = "构造一圆弧，选定第一点为圆心，选定前两点距离为半径.";
    } else if (str == tr("三点作圆弧")) {
        MainWindow::s_workExplain = "构造一段弧从第一选中点过第二选中点终止第三选中点.";
    } else if (str == tr("三点作弓形")) {
        MainWindow::s_workExplain = "构造弧内部从第一选中点过第二选中点终止第三选中点.";
    } else if (str == tr("圆心和两点作扇形")) {
        MainWindow::s_workExplain = "构造扇形，选定第一点为圆心，选定前两点距离为半径.";
    } else if (str == tr("内切圆")) {
        MainWindow::s_workExplain = "构造一内切圆，以选定点为圆心，内切于选定圆.";
    } else if (str == tr("外切圆")) {
        MainWindow::s_workExplain = "构造一外切圆，以选定点为圆心，外切于选定圆.";
    } else if (str == tr("五点二次曲线")) {
        MainWindow::s_workExplain = "构造二次曲线过选定五点.";
    } else if (str == tr("两焦点+椭圆上的点作椭圆")) {
        MainWindow::s_workExplain = "构造椭圆，过第三选定点且以选定前两点为焦点.";
    } else if (str == tr("两焦点+椭圆的长轴长度作椭圆")) {
        MainWindow::s_workExplain = "构造椭圆，以选定两点为焦点，给定数据为长轴长度.";
    } else if (str == tr("焦点+准线上的两点作抛物线")) {
        MainWindow::s_workExplain = "构造抛物线，以选定第一点为焦点，后两点为准线上点.";
    } else if (str == tr("焦点+准线作抛物线")) {
        MainWindow::s_workExplain = "构造抛物线，以选定点为焦点，选定线为准线.";
    } else if (str == tr("两焦点+双曲线上的点作双曲线")) {
        MainWindow::s_workExplain = "构造双曲线，过第三选定点且以选定前两点为焦点.";
    } else if (str == tr("两焦点+双曲线的实轴长度作双曲线")) {
        MainWindow::s_workExplain = "构造双曲线，以选定两点为焦点，给定数据为实轴长度.";
    } else if (str == tr("由方程作二次曲线")) {
        MainWindow::s_workExplain = "构造二次曲线，根据输入的方程.";
    } else if (str == tr("等边三角形")) {
        MainWindow::s_workExplain = "构造等边三角形，过选定两点，两点距离为边长.";
    } else if (str == tr("等腰三角形")) {
        MainWindow::s_workExplain = "构造等腰三角形，过选定两点，两点距离为底边长.";
    } else if (str == tr("等腰直角三角形")) {
        MainWindow::s_workExplain = "构造等腰直角三角形，过选定两点，两点线段为直角边.";
    } else if (str == tr("直角三角形")) {
        MainWindow::s_workExplain = "构造直角三角形，过选定两点且第二点所在角为60度.";
    } else if (str == tr("三角形（重心）")) {
        MainWindow::s_workExplain = "构造三角形重心，过选定三点作三角形.";
    } else if (str == tr("三角形（垂心）")) {
        MainWindow::s_workExplain = "构造三角形垂心，过选定三点作三角形.";
    } else if (str == tr("三角形（内心）")) {
        MainWindow::s_workExplain = "构造三角形内心，过选定三点作三角形.";
    } else if (str == tr("三角形（外心）")) {
        MainWindow::s_workExplain = "构造三角形外心，过选定三点作三角形.";
    } else if (str == tr("三角形（内切圆）")) {
        MainWindow::s_workExplain = "构造三角形内切圆，过选定三点作三角形.";
    } else if (str == tr("三角形（外接圆）")) {
        MainWindow::s_workExplain = "构造三角形外接圆，过选定三点作三角形.";
    } else if (str == tr("平行四边形")) {
        MainWindow::s_workExplain = "构造平行四边形，过选定三点，三点顺次相连为邻边.";
    } else if (str == tr("菱形")) {
        MainWindow::s_workExplain = "构造菱形，过选定两点，以给定角度为菱形一夹角.";
    } else if (str == tr("正方形")) {
        MainWindow::s_workExplain = "构造正方形，过选定两点，以两点距离为边长.";
    } else if (str == tr("矩形")) {
        MainWindow::s_workExplain = "构造矩形，过选定两点，两点距离为矩形宽，比例为长宽比.";
    } else if (str == tr("梯形")) {
        MainWindow::s_workExplain = "构造梯形过选定三点，前两点线段为上底.";
    } else if (str == tr("等腰梯形")) {
        MainWindow::s_workExplain = "构造梯形过选定三点，前两点线段为底边，后两点线段为腰.";
    } else if (str == tr("直角梯形")) {
        MainWindow::s_workExplain = "构造梯形过选定三点，第一个选中点为直角顶点.";
    } else if (str == tr("多边形")) {
        MainWindow::s_workExplain = "构造多边形，过选定的所有点，且第一点和最后一点相同.";
    } else if (str == tr("正n边形")) {
        MainWindow::s_workExplain = "构造正多边形，第一点为中心，过选定第二个点.";
    } else if (str == tr("区域填充")) {
        MainWindow::s_workExplain = "构造区域，过选定的所有点形成的封闭图形.";
    } else if (str == tr("不等式区域")) {
        MainWindow::s_workExplain = "构造线性区域，解决线性规划问题.";
    } else if (str == tr("两点向量")) {
        MainWindow::s_workExplain = "构造一向量过选定两点.";
    } else if (str == tr("平行向量")) {
        MainWindow::s_workExplain = "构造过一选定点且平行于另一选定向量的向量.";
    } else if (str == tr("任意两个向量的加法")) {
        MainWindow::s_workExplain = "构造一向量，选定两向量的和形成的向量.";
    } else if (str == tr("任意两个向量的减法")) {
        MainWindow::s_workExplain = "构造一向量，选定两向量的差形成的向量.";
    } else if (str == tr("复数的加法")) {
        MainWindow::s_workExplain = "构造一复数，为选定两点对应复数之和.";
    } else if (str == tr("复数的减法")) {
        MainWindow::s_workExplain = "构造一复数，为选定两点对应复数之差.";
    } else if (str == tr("复数的乘法")) {
        MainWindow::s_workExplain = "构造一复数，为选定两点对应复数之积.";
    } else if (str == tr("复数的除法")) {
        MainWindow::s_workExplain = "构造一复数，为选定两点对应复数之商.";
    } else if (str == tr("复数的平方")) {
        MainWindow::s_workExplain = "构造一复数，为选定点对应复数的平方.";
    } else if (str == tr("共轭复数")) {
        MainWindow::s_workExplain = "构造一复数，为选定点对应复数之共轭.";
    } else if (str == tr("复数开N次方")) {
        MainWindow::s_workExplain = "构造一复数，为选定点对应复数的N次方根.";
    } else if (str == tr("距离")) {
        MainWindow::s_workExplain = "度量选中两点间的距离.";
    } else if (str == tr("角度")) {
        MainWindow::s_workExplain = "度量选中三点形成角的角度.";
    } else if (str == tr("量角器")) {
        MainWindow::s_workExplain = "度量选中三点形成角且小于等于平角的角度.";
    } else if (str == tr("两直线夹角")) {
        MainWindow::s_workExplain = "度量选中的两条直线的夹角.";
    } else if (str == tr("线段长度")) {
        MainWindow::s_workExplain = "度量选中线段的长度.";
    } else if (str == tr("半径")) {
        MainWindow::s_workExplain = "度量选中圆、扇形或弓形的半径长度.";
    } else if (str == tr("周长")) {
        MainWindow::s_workExplain = "度量选中区域、圆、扇形的周长.";
    } else if (str == tr("面积")) {
        MainWindow::s_workExplain = "度量选中区域、圆的面积.";
    } else if (str == tr("斜率")) {
        MainWindow::s_workExplain = "度量选中线段、射线、直线的斜率.";
    } else if (str == tr("X坐标")) {
        MainWindow::s_workExplain = "度量选中点的横坐标.";
    } else if (str == tr("Y坐标")) {
        MainWindow::s_workExplain = "度量选中点的纵坐标.";
    } else if (str == tr("线段比例")) {
        MainWindow::s_workExplain = "定义同一直线上三点组成两线段长度所成的比.";
    } else if (str == tr("动画")) {
        MainWindow::s_workExplain = "设置选中点的运动状态.";
    } else if (str == tr("关于一点对称")) {
        MainWindow::s_workExplain = "以选中的点为定点，使选中的对象关于该点对称.";
    } else if (str == tr("关于一线对称")) {
        MainWindow::s_workExplain = "使选中的对象关于选中的线对称.";
    } else if (str == tr("绕一点旋转")) {
        MainWindow::s_workExplain = "以选中的点为圆心，按设置的角度旋转.";
    } else if (str == tr("绕一点缩放")) {
        MainWindow::s_workExplain = "以选中的点为圆心，按设置的比例缩放.";
    } else if (str == tr("平移")) {
        MainWindow::s_workExplain = "按标记的向量平移选中的对象.";
    } else if (str == tr("变换迭代")) {
        MainWindow::s_workExplain = "构造选择对象的迭代图.";
    } else if (str == tr("圆形滑杆")) {
        MainWindow::s_workExplain = "绘制圆形滑杆.";
    } else if (str == tr("区间滑杆")) {
        MainWindow::s_workExplain = "绘制区间滑杆.";
    } else if (str == tr("计算")) {
        MainWindow::s_workExplain = "显示给定表达式及计算结果.";
    } else if (str == tr("添加帮助")) {
        MainWindow::s_workExplain = "";
    } else if (str == tr("插入文字")) {
        MainWindow::s_workExplain = "";
    } else if (str == tr("插入图片")) {
        MainWindow::s_workExplain = "";
    } else if (str == tr("插入按钮")) {
        MainWindow::s_workExplain = "";
    } else if (str == tr("放大")) {
        MainWindow::s_workExplain = "坐标放大.";
    } else if (str == tr("缩小")) {
        MainWindow::s_workExplain = "坐标缩小.";
    } else if (str == tr("坐标移动")) {
        MainWindow::s_workExplain = "";
    } else if (str == tr("调整名称位置")) {
        MainWindow::s_workExplain = "移动对象名称的位置.";
    } else if (str == tr("调整方程位置")) {
        MainWindow::s_workExplain = "移动方程显示的位置.";
    } else if (str == tr("隐藏对象名称")) {
        MainWindow::s_workExplain = "隐藏或显示选定对象的名称.";
    } else if (str == tr("隐藏对象")) {
        MainWindow::s_workExplain = "隐藏或显示选中的对象，不影响几何关系.";
    } else if (str == tr("点关联")) {
        MainWindow::s_workExplain = "使选定点和选定对象关联，实现点在对象上的功能.";
    } else if (str == tr("迭代控制")) {
        MainWindow::s_workExplain = "构造迭代控制按钮.";
    } else if (str == tr("区域控制")) {
        MainWindow::s_workExplain = "构造区域控制按钮.";
    } else if (str == tr("新建")) {
        MainWindow::s_workExplain = "创建一个新的、空白的画板.";
    } else if (str == tr("打开")) {
        MainWindow::s_workExplain = "打开一个存在的文件.";
    } else if (str == tr("保存")) {
        MainWindow::s_workExplain = "保存当前文件.";
    } else if (str == tr("退出")) {
        MainWindow::s_workExplain = "关闭程序；提示保存文件.";
    } else if (str == tr("删除")) {
        MainWindow::s_workExplain = "删除选择的对象.";
    } else if (str == tr("属性")) {
        MainWindow::s_workExplain = "检查或改变对象的属性.";
    } else if (str == tr("设置")) {
        MainWindow::s_workExplain = "设置参数选项.";
    } else if (str == tr("画笔")) {
        MainWindow::s_workExplain = "";
    } else if (str == tr("擦除轨迹")) {
        MainWindow::s_workExplain = "清除点运动产生的所有轨迹.";
    } else if (str == tr("查看例题")) {
        MainWindow::s_workExplain = "";
    } else if (str == tr("工具条")) {
        MainWindow::s_workExplain = "控制左侧工具栏的可见性.";
    } else if (str == tr("演示文本")) {
        MainWindow::s_workExplain = "";
    } else if (str == tr("导入变量")) {
        MainWindow::s_workExplain = "显示屏幕上显示的变量，可以参与表格运算.";
    } else if (str == tr("数据表格")) {
        MainWindow::s_workExplain = "显示表格，提供表格相应操作.";
    } else if (str == tr("函数表格")) {
        MainWindow::s_workExplain = "";
    } else if (str == tr("")) {
        MainWindow::s_workExplain = "";
    }
}
