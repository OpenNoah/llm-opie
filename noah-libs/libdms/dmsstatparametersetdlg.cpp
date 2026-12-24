// Dialogs for the computations of the statistics: one page for each method and the texts with the results.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include <qapplication.h>
#include <qbutton.h>
#include <qcheckbox.h>
#include <qcombobox.h>
#include <qcstring.h>
#include <qfile.h>
#include <qframe.h>
#include <qglist.h>
#include <qgroupbox.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtextview.h>
#include <qwidgetstack.h>

#include "dmsgeometry.h"
#include "dmsgiacfunction.h"
#include "dmsglobals.h"
#include "dmsstathelpdlg.h"
#include "dmsstatparametersetdlg.h"
#include "dmsstatspinbox.h"
#include "dmstypes.h"
#include "nmqdialog.h"
#include "qpeapplication.h"
#include "windowdecorationinterface.h"
#include "dmshostinit.h"
#include <qmultilineedit.h>  // not needed; with it the compiler makes the same code as the vendor's

int SPINWIDTH = 35;
int COMBOWIDTH = 72;
int SIGNCOMBOWIDTH = 38;

static const QString s_oneDimensions[12] = {
    "一维统计", "求和", "最大值", "最小值", "平均数", "中位数", "众数", "方差", "标准差", "极差", "平方和", "样本数"
};
static const QString s_twoDimensions[11] = {
    "二维统计", "线性回归", "对数回归", "指数回归", "多项式回归", "协方差", "数学期望", "总体标准差", "相关系数", "加权平均数", "混合运算"
};
static const QString s_distributions[4] = {
    "随机分布", "二项分布", "正态分布", "泊松分布"
};
static const QString s_plots[3] = {
    "统计作图", "散点图", "盒须图"
};

DMSStatBoxWhiskerDlg::~DMSStatBoxWhiskerDlg()
{
}

void DMSStatParametersetdlg::confirm()
{
    if (m_212.m_36 == 11) {
        ComputeWeightedAverage();
    } else if (m_212.m_36 == 12) {
        ComputeModule();
    } else if (m_212.m_36 == 13) {
        ComputeLinearRegression();
    } else if (m_212.m_36 == 14) {
        ComputePoisson();
    } else if (m_212.m_36 == 15) {
        ComputeNormal();
    } else if (m_212.m_36 == 16) {
        ComputeBinomial();
    } else if (m_212.m_36 == 17) {
        ComputeLogarithm();
    } else if (m_212.m_36 == 18) {
        ComputeExponent();
    } else if (m_212.m_36 == 19 || m_212.m_36 == 21 || m_212.m_36 == 22) {
        ComputePolynomial();
    } else if (m_212.m_36 == 20) {
        ComputePower();
    } else if (m_212.m_36 == 23) {
        ComputePerm();
    } else if (m_212.m_36 == 24) {
        ComputeComb();
    } else if (m_212.m_36 == 25) {
        ComputeCorrelation();
    } else if (m_212.m_36 == 26) {
        ComputeCovariance();
    } else if (m_212.m_36 == 27) {
        ComputeOperation();
    } else if (m_212.m_36 == 28) {
        ComputeBoxWhisker();
    } else if (m_212.m_36 == 29) {
        ComputeExpectation();
    } else if (m_212.m_36 == 30) {
        ComputeCollectivity();
    } else if (m_212.m_36 == 31) {
        ComputeDispersePoint();
    } else if (m_212.m_36 >= 0 && m_212.m_36 < 11) {
        if (m_24496->m_192->isChecked())
            m_212.m_48 = 1;
        else
            m_212.m_48 = 0;
        accept();
    } else {
        QMessageBox::warning(0, tr("警告"), tr("请选择统计分类!"));
    }
}

void DMSStatParametersetdlg::ComputeLinearRegression()
{
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = oneCompages(1, y);
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的数据y必须为数字，\n请重新选择!"), x, y);
        return;
    }
    if (m_24420->m_192->isChecked()) {
        for (int i = 0; i < count; i++)
            x[i] = i + 1;
        if (count == 1) {
            clewInformation(tr("警告"), tr("数据y至少包含两个数，\n请重新选择!"), x, y);
            return;
        }
    } else {
        int countx = oneCompages(0, x);
        if (count != countx) {
            clewInformation(tr("警告"), tr("您选择的数据x和数据y个数不相同，\n请重新选择!"), x, y);
            return;
        }
        if (count == 1) {
            clewInformation(tr("警告"), tr("数据x和数据y至少包含两个数，\n请重新选择!"), x, y);
            return;
        }
    }
    bool same = true;
    for (int i = 0; i < count; i++) {
        int next = i + 1;
        if (next <= count - 1 && x[i] != x[next]) {
            same = false;
            break;
        }
    }
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    QString ys(DMSGiacFunction::vectorTransform(y, count));
    if (same) {
        QString text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>数据y为: <b><font color=#0000FF>" + ys + "</font></b><br><br>线性回归结果为: <br><br>斜率 <b><font color=#FF0000>k=不存在" + "</font></b><br><br>常数 <b><font color=#FF0000>b=不存在" + "</font></b><br><br>回归方程 <b><font color=#FF0000>x=" + QString::number(x[0]) + "</font></b>";
        m_212.m_40 = text;
        m_264.m_16108 = "x=" + QString::number(x[0]);
        m_264.m_16112 = m_264.m_16108;
    } else {
        tag_StatResult result = DMSGiacFunction::ComputeStat(1, x, y, count);
        if (result.m_0 != "" && result.m_4 != "" && result.m_8 != "") {
            QString text("");
            QString residual = DMSGiacFunction::ComputeStatCurrency("-(" + result.m_4 + ")*xi-(" + result.m_8 + ")");
#ifdef NOAH_HOST_PORT
            if (residual.left(1) != "-")
                residual = "+" + residual;
#endif
            if (m_24420->m_220->isChecked())
                text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>数据y为: <b><font color=#0000FF>" + ys + "</font></b><br><br>线性回归结果为: <br><br>斜率 <b><font color=#FF0000>k=" + result.m_4 + "</font></b><br><br>常数 <b><font color=#FF0000>b=" + result.m_8 + "</font></b><br><br>回归方程 <b><font color=#FF0000>y=" + DMSGiacFunction::ComputeStatCurrency("(" + result.m_4 + ")*x+(" + result.m_8 + ")") + "</font></b><br><br>样本点(xi,yi)的残差为: <br><br><b><font color=#FF0000>e=yi" + residual + ",i=1,2,....</font></b>";
            else
                text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>数据y为: <b><font color=#0000FF>" + ys + "</font></b><br><br>线性回归结果为: <br><br>斜率 <b><font color=#FF0000>k=" + result.m_4 + "</font></b><br><br>常数 <b><font color=#FF0000>b=" + result.m_8 + "</font></b><br><br>回归方程 <b><font color=#FF0000>y=" + DMSGiacFunction::ComputeStatCurrency("(" + result.m_4 + ")*x+(" + result.m_8 + ")") + "</font></b>";
            m_212.m_40 = text;
            m_264.m_16108 = DMSGiacFunction::ComputeStatCurrency("(" + result.m_4 + ")*x+(" + result.m_8 + ")");
            m_264.m_16112 = m_264.m_16108;
        } else {
            clewInformation(tr("警告"), tr("线性回归计算出错!"), x, y);
            return;
        }
    }
    m_264.m_8 = m_212.m_36;
    setPalette(x, y, count);
    accept();
}

void DMSStatParametersetdlg::ComputeNormal()
{
    if (m_24432->m_212->text().utf8().length() != m_24432->m_212->text().length()) {
        m_24432->m_212->clear();
        m_24432->m_212->setFocus();
        QMessageBox::warning(0, tr("警告"), tr("总体均值μ不合法，\n请重新输入!"));
        return;
    }
    if (m_24432->m_216->text().utf8().length() != m_24432->m_216->text().length()) {
        m_24432->m_216->clear();
        m_24432->m_216->setFocus();
        QMessageBox::warning(0, tr("警告"), tr("方差σ不合法，\n请重新输入!"));
        return;
    }
    m_212.m_16 = changeValue(m_24432->m_212->text());
    m_212.m_20 = changeValue(m_24432->m_216->text());
    bool ok = false;
    bool ok2 = false;
    m_212.m_16.toDouble(&ok);
    m_212.m_20.toDouble(&ok2);
    int size = dimensionArray();
    double *x = new double[size];
    int count = twoCompages(x);
    if (m_212.m_16 == "" || !ok || m_212.m_16.toDouble() < 0) {
        m_24432->m_212->clear();
        m_24432->m_212->setFocus();
        clewOneInformation(tr("警告"), tr("您输入的均值μ不能为空且μ>=0，\n请重新输入!"), x);
        return;
    }
    if (m_212.m_20 == "" || !ok2 || m_212.m_20.toDouble() <= 0) {
        m_24432->m_216->clear();
        m_24432->m_216->setFocus();
        clewOneInformation(tr("警告"), tr("您输入的方差σ不能为空且σ>0，\n请重新输入!"), x);
        return;
    }
    if (count == 0) {
        clewOneInformation(tr("警告"), tr("您选择的数据x为数字，\n请重新选择!"), x);
        return;
    }
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    tag_StatResult result = DMSGiacFunction::ComputeStatDistributing(0, x, m_212.m_16, m_212.m_20, count);
    if (result.m_0 != "") {
        QString text = "均值μ为: <b><font color=#0000FF>" + m_212.m_16 + "</font></b><br><br>方差σ为: <b><font color=#0000FF>" + m_212.m_20
            + "</font></b><br><br>数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>正态分布的结果为: <br><br>数据y <b><font color=#FF0000>"
            + changeValue(result.m_0) + "</font><br><br>正态方程 <font color=#FF0000>y="
            + DMSGiacFunction::ComputeStatCurrency("(1/(" + m_212.m_20 + "*sqrt(2*PI))*e^(-(x-" + m_212.m_16 + ")^2/(2*(" + m_212.m_20 + ")^2))") + "</font></b>";
        m_212.m_40 = text;
        m_264.m_16108 = DMSGiacFunction::ComputeStatCurrency("(1/(" + m_212.m_20 + "*sqrt(2*PI))*e^(-(x-" + m_212.m_16 + ")^2/(2*(" + m_212.m_20 + ")^2))");
        m_264.m_16112 = DMSGiacFunction::ComputeStatCurrency("(1/(" + m_212.m_20 + "*sqrt(2*PI))*e^(-(x-" + m_212.m_16 + ")*(x-" + m_212.m_16 + ")/(2*(" + m_212.m_20 + ")^2))");
        double *y = new double[size];
        for (int i = 0; i < count; i++)
            y[i] = result.m_32[i];
        m_264.m_8 = m_212.m_36;
        setPalette(x, y, count);
        accept();
    } else {
        clewOneInformation(tr("警告"), tr("正态分布计算出错!"), x);
    }
}

void DMSStatParametersetdlg::ComputeModule()
{
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = oneCompages(0, x);
    int county = oneCompages(1, y);
    if (count != county) {
        clewInformation(tr("警告"), tr("您选择的被除数a和除数b个数不相同，\n请重新选择!"), x, y);
        return;
    }
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的被除数a必须为自然数，\n请重新选择!"), x, y);
        return;
    }
    for (int i = 0; i < count; i++) {
        QString fractionx(DMSGiacFunction::DecimalFraction(x[i]));
        QString fractiony(DMSGiacFunction::DecimalFraction(y[i]));
        if ((x[i] > 0 && fractionx.toDouble() != 0) || x[i] < 0) {
            clewInformation(tr("警告"), tr("您输入的a必须为自然数，\n请重新输入!"), x, y);
            return;
        }
        if ((y[i] > 0 && fractiony.toDouble() != 0) || y[i] < 0) {
            clewInformation(tr("警告"), tr("您输入的b必须为自然数，\n请重新输入!"), x, y);
            return;
        }
    }
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    QString ys(DMSGiacFunction::vectorTransform(y, count));
    tag_StatResult result = DMSGiacFunction::ComputeStat(2, x, y, count);
    if (result.m_0 != "" && result.m_4 != "" && result.m_8 != "") {
        QString text = "被除数a为: <b><font color=#0000FF>" + xs + "</font></b><br><br>除数b为: <b><font color=#0000FF>" + ys + "</font></b><br><br>求余运算的结果为: <br><br>商 <b><font color=#FF0000>" + result.m_4 + "</font></b><br><br>余数 <b><font color=#FF0000>" + result.m_8 + "</font></b>";
        m_212.m_40 = text;
        HOST_DELETE x;
        HOST_DELETE y;
        accept();
    } else {
        clewInformation(tr("警告"), tr("求余计算出错!"), x, y);
    }
}

void DMSStatParametersetdlg::ComputePoisson()
{
    if (m_24428->m_196->text().utf8().length() != m_24428->m_196->text().length()) {
        m_24428->m_196->clear();
        m_24428->m_196->setFocus();
        QMessageBox::warning(0, tr("警告"), tr("总体均值μ不合法，\n请重新输入!"));
        return;
    }
    QString value(changeValue(m_24428->m_196->text()));
    m_212.m_16 = value;
    bool ok = false;
    m_212.m_16.toDouble(&ok);
    int size = dimensionArray();
    double *x = new double[size];
    int count = oneCompages(0, x);
    if (m_212.m_16 == "" || !ok || m_212.m_16.toDouble() < 0) {
        clewOneInformation(tr("警告"), tr("总体均值μ不能为空且μ>=0，\n请重新输入!"), x);
        m_24428->m_196->clear();
        m_24428->m_196->setFocus();
        return;
    }
    if (count == 0) {
        clewOneInformation(tr("警告"), tr("您选择的数据x不合法，\n请重新选择!"), x);
        return;
    }
    for (int i = 0; i < count; i++) {
        QString fraction(DMSGiacFunction::DecimalFraction(x[i]));
        if ((x[i] > 0 && fraction.toDouble() != 0) || x[i] < 0) {
            clewOneInformation(tr("警告"), tr("您输入的x必须为自然数，\n请重新输入!"), x);
            return;
        }
    }
    if (bigValue(x, count) > 3000) {
        clewOneInformation(tr("警告"), tr("您输入的自然数x不能大于3000，\n请重新输入!"), x);
        return;
    }
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    tag_StatResult result = DMSGiacFunction::ComputeStatDistributing(1, x, m_212.m_16, "", count);
    // vendor quirk: no return on the device, x is freed twice after this message
    if (result.m_0 == "") {
        clewOneInformation(tr("警告"), tr("泊松分布计算出错，\n请重新选择!"), x);
#ifndef __mips__
        return;
#endif
    }
    result.m_0.replace(QRegExp("undefined"), "0.0");
    QString text = "总体均值μ为: <b><font color=#0000FF>" + m_212.m_16 + "</font></b><br><br>次数x为: <b><font color=#0000FF>" + xs
        + "</font></b><br><br>泊松分布的结果为: <b><br><br><font color=#FF0000>" + result.m_0 + "</font></b>";
    double *y = new double[size];
    for (int i = 0; i < count; i++)
        y[i] = result.m_32[i];
    m_212.m_40 = text;
    m_264.m_16104 = text;
    m_264.m_8 = m_212.m_36;
    m_264.m_48 = "k";
    m_264.m_52 = "P{X=k}";
    count = HOST_LIMIT(count, 1000);
    m_264.m_24 = count;
    m_264.m_56 = "μ=" + m_212.m_16;
    int index;
    index = 0;
    while (true) {
        double big = bigValue(x, m_264.m_24);
        if (big == 0.0) {
            m_264.m_32 = 1.0;
            break;
        }
        if (big > 0.1 && big <= 1.0) {
            m_264.m_32 = 1.0;
            break;
        }
        if (big > 0.01 && big <= 0.1) {
            m_264.m_32 = 0.1;
            break;
        }
        if (big > 0.001 && big <= 0.01) {
            m_264.m_32 = 0.01;
            break;
        }
        if (big > 0.0001 && big <= 0.001) {
            m_264.m_32 = 0.001;
            break;
        }
        if (big <= 0.0001) {
            m_264.m_32 = big;
            break;
        }
        if (big > 1.0 && big > index && big <= index + 10) {
            m_264.m_32 = index + 10;
            break;
        }
        if (HOST_SCALE(big, m_264.m_32))
            break;
        index += 10;
    }
    index = 0;
    while (true) {
        double big = bigValue(y, m_264.m_24);
        if (big == 0.0) {
            m_264.m_40 = 1.0;
            break;
        }
        if (big > 0.1 && big <= 1.0) {
            m_264.m_40 = 1.0;
            break;
        }
        if (big > 0.01 && big <= 0.1) {
            m_264.m_40 = 0.1;
            break;
        }
        if (big > 0.001 && big <= 0.01) {
            m_264.m_40 = 0.01;
            break;
        }
        if (big > 0.0001 && big <= 0.001) {
            m_264.m_40 = 0.001;
            break;
        }
        if (big <= 0.0001) {
            m_264.m_40 = big;
            break;
        }
        if (big > 1.0 && big > index && big <= index + 10) {
            m_264.m_40 = index + 10;
            break;
        }
        if (HOST_SCALE(big, m_264.m_40))
            break;
        index += 10;
    }
    m_264.m_12 = 50;
    for (int i = 0; i < count; i++) {
        m_264.m_104[i] = x[i];
        m_264.m_8104[i] = y[i];
    }
    HOST_DELETE x;
    HOST_DELETE y;
    accept();
}

void DMSStatParametersetdlg::ComputeBinomial()
{
    if (m_24436->m_212->text().utf8().length() != m_24436->m_212->text().length()) {
        m_24436->m_212->clear();
        m_24436->m_212->setFocus();
        QMessageBox::warning(0, tr("警告"), tr("概率p不合法，\n请重新输入!"));
        return;
    }
    if (m_24436->m_216->text().utf8().length() != m_24436->m_216->text().length()) {
        m_24436->m_216->clear();
        m_24436->m_216->setFocus();
        QMessageBox::warning(0, tr("警告"), tr("总数n不合法，\n请重新输入!"));
        return;
    }
    QString first(changeValue(m_24436->m_212->text()));
    QString second(changeValue(m_24436->m_216->text()));
    m_212.m_16 = first;
    m_212.m_20 = second;
    bool ok = false;
    bool ok2 = false;
    m_212.m_16.toDouble(&ok);
    m_212.m_20.toDouble(&ok2);
    QString fraction(DMSGiacFunction::DecimalFraction(m_212.m_20.toDouble()));
    int size = dimensionArray();
    double *x = new double[size];
    int count = twoCompages(x);
    if (m_212.m_16 == "" || !ok || !(m_212.m_16.toDouble() > 0) || !(m_212.m_16.toDouble() < 1)) {
        m_24436->m_212->clear();
        m_24436->m_212->setFocus();
        clewOneInformation(tr("警告"), tr("概率p不能为空且0<p<1，\n请重新输入!"), x);
        return;
    }
    if (m_212.m_20 == "" || !ok2 || (m_212.m_20.toDouble() > 0 && fraction.toDouble() != 0) || m_212.m_20.toDouble() < 0 || m_212.m_20.toDouble() > 1000) {
        m_24436->m_216->clear();
        m_24436->m_216->setFocus();
        clewOneInformation(tr("警告"), tr("您输入的n必须为不大于1000的自然数，\n请重新输入!"), x);
        return;
    }
    if (count == 0) {
        clewOneInformation(tr("警告"), tr("您选择的数据k必须为自然数，\n请重新选择!"), x);
        return;
    }
    for (int i = 0; i < count; i++) {
        QString fractionx(DMSGiacFunction::DecimalFraction(x[i]));
        if ((x[i] > 0 && fractionx.toDouble() != 0) || x[i] < 0) {
            clewOneInformation(tr("警告"), tr("您输入的k必须为自然数，\n请重新输入!"), x);
            return;
        }
        if (x[i] > 1000) {
            clewOneInformation(tr("警告"), tr("您输入的k必须为不大于1000的自然数，\n请重新输入!"), x);
            return;
        }
        if (m_212.m_20.toDouble() < x[i]) {
            clewOneInformation(tr("警告"), tr("您输入的次数n必须大于等于次数k，\n请重新输入!"), x);
            return;
        }
    }
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    tag_StatResult result = DMSGiacFunction::ComputeStatDistributing(2, x, m_212.m_20, m_212.m_16, count);
    // vendor quirk: no return on the device, x is freed twice after this message
    if (result.m_0 == "") {
        clewOneInformation(tr("警告"), tr("二项分布计算出错，\n请重新选择!"), x);
#ifndef __mips__
        return;
#endif
    }
    result.m_0.replace(QRegExp("undefined"), "0.0");
    QString times(QString::number((long)dmsInt(m_212.m_20.toDouble())));
    QString text = "试验次数n为: <b><font color=#0000FF>" + times + "</font></b><br><br>次数k为: <b><font color=#0000FF>" + xs
        + "</font></b><br><br>概率P为: <b><font color=#0000FF>" + m_212.m_16 + "</font></b><br><br>二项分布的结果为: <b><font color=#FF0000>"
        + result.m_0 + "</font></b>";
    double *y = new double[size];
    for (int i = 0; i < count; i++)
        y[i] = result.m_32[i];
    m_212.m_40 = text;
    m_264.m_16104 = text;
    m_264.m_8 = m_212.m_36;
    m_264.m_48 = "k";
    m_264.m_52 = "P";
    count = HOST_LIMIT(count, 1000);
    m_264.m_24 = count;
    m_264.m_56 = "n=" + times + "  p=" + m_212.m_16;
    int index;
    index = 0;
    while (true) {
        double big = bigValue(x, m_264.m_24);
        if (big == 0.0) {
            m_264.m_32 = 1.0;
            break;
        }
        if (big > 0.1 && big <= 1.0) {
            m_264.m_32 = 1.0;
            break;
        }
        if (big > 0.01 && big <= 0.1) {
            m_264.m_32 = 0.1;
            break;
        }
        if (big > 0.001 && big <= 0.01) {
            m_264.m_32 = 0.01;
            break;
        }
        if (big > 0.0001 && big <= 0.001) {
            m_264.m_32 = 0.001;
            break;
        }
        if (big <= 0.0001) {
            m_264.m_32 = big;
            break;
        }
        if (big > 1.0 && big > index && big <= index + 10) {
            m_264.m_32 = index + 10;
            break;
        }
        if (HOST_SCALE(big, m_264.m_32))
            break;
        index += 10;
    }
    index = 0;
    while (true) {
        double big = bigValue(y, m_264.m_24);
        if (big == 0.0) {
            m_264.m_40 = 1.0;
            break;
        }
        if (big > 0.1 && big <= 1.0) {
            m_264.m_40 = 1.0;
            break;
        }
        if (big > 0.01 && big <= 0.1) {
            m_264.m_40 = 0.1;
            break;
        }
        if (big > 0.001 && big <= 0.01) {
            m_264.m_40 = 0.01;
            break;
        }
        if (big > 0.0001 && big <= 0.001) {
            m_264.m_40 = 0.001;
            break;
        }
        if (big <= 0.0001) {
            m_264.m_40 = big;
            break;
        }
        if (big > 1.0 && big > index && big <= index + 10) {
            m_264.m_40 = index + 10;
            break;
        }
        if (HOST_SCALE(big, m_264.m_40))
            break;
        index += 10;
    }
    m_264.m_12 = 50;
    for (int i = 0; i < count; i++) {
        m_264.m_104[i] = x[i];
        m_264.m_8104[i] = y[i];
    }
    HOST_DELETE x;
    HOST_DELETE y;
    accept();
}

void DMSStatParametersetdlg::ComputeLogarithm()
{
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = oneCompages(1, y);
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的数据y必须为数字，\n请重新选择!"), x, y);
        return;
    }
    if (m_24440->m_192->isChecked()) {
        for (int i = 0; i < count; i++)
            x[i] = i + 1;
        if (count == 1) {
            clewInformation(tr("警告"), tr("数据y至少包含两个数，\n请重新选择!"), x, y);
            return;
        }
    } else {
        int countx = oneCompages(0, x);
        if (count != countx) {
            clewInformation(tr("警告"), tr("您选择的数据x和数据y个数不相同，\n请重新选择!"), x, y);
            return;
        }
        if (count == 1) {
            clewInformation(tr("警告"), tr("数据x和数据y至少包含两个数，\n请重新选择!"), x, y);
            return;
        }
    }
    bool same = true;
    for (int i = 0; i < count; i++) {
        int next = i + 1;
        if (next <= count - 1 && x[i] != x[next]) {
            same = false;
            break;
        }
    }
    if (same) {
        clewInformation(tr("警告"), tr("数据x不能相同，\n请重新输入!"), x, y);
        return;
    }
    for (int j = 0; j < count; j++) {
        if (x[j] <= 0) {
            clewInformation(tr("警告"), tr("数据x必须大于0，\n请重新输入!"), x, y);
            return;
        }
    }
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    QString ys(DMSGiacFunction::vectorTransform(y, count));
    tag_StatResult result = DMSGiacFunction::ComputeStat(3, x, y, count);
    if (result.m_0 != "" && result.m_4 != "" && result.m_8 != "") {
        QString text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>数据y为: <b><font color=#0000FF>" + ys + "</font></b><br><br>对数回归结果为: <br><br>系数 <b><font color=#FF0000>a=" + result.m_4 + "</font></b><br><br>系数 <b><font color=#FF0000>b=" + result.m_8 + "</font></b><br><br>对数方程 <b><font color=#FF0000>y=" + DMSGiacFunction::ComputeStatCurrency("(" + result.m_4 + ")*ln(x)+(" + result.m_8 + ")") + "</font></b>";
        m_212.m_40 = text;
        m_264.m_16108 = DMSGiacFunction::ComputeStatCurrency("(" + result.m_4 + ")*ln(x)+(" + result.m_8 + ")");
        m_264.m_16112 = m_264.m_16108;
        m_264.m_8 = m_212.m_36;
        setPalette(x, y, count);
        accept();
        return;
    }
    clewInformation(tr("警告"), tr("对数回归计算出错!"), x, y);
}

void DMSStatParametersetdlg::ComputeExponent()
{
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = oneCompages(1, y);
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的数据y必须为数字，\n请重新选择!"), x, y);
        return;
    }
    if (m_24444->m_192->isChecked()) {
        for (int i = 0; i < count; i++)
            x[i] = i + 1;
        if (count == 1) {
            clewInformation(tr("警告"), tr("数据y至少包含两个数，\n请重新选择!"), x, y);
            return;
        }
    } else {
        int countx = oneCompages(0, x);
        if (count != countx) {
            clewInformation(tr("警告"), tr("您选择的数据x和数据y个数不相同，\n请重新选择!"), x, y);
            return;
        }
        if (count == 1) {
            clewInformation(tr("警告"), tr("数据x和数据y至少包含两个数，\n请重新选择!"), x, y);
            return;
        }
    }
    bool same = true;
    for (int i = 0; i < count; i++) {
        int next = i + 1;
        if (next <= count - 1 && x[i] != x[next]) {
            same = false;
            break;
        }
    }
    if (same) {
        clewInformation(tr("警告"), tr("数据x不能相同，\n请重新输入!"), x, y);
        return;
    }
    for (int j = 0; j < count; j++) {
        if (y[j] <= 0) {
            clewInformation(tr("警告"), tr("数据y必须大于0，\n请重新输入!"), x, y);
            return;
        }
    }
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    QString ys(DMSGiacFunction::vectorTransform(y, count));
    tag_StatResult result = DMSGiacFunction::ComputeStat(4, x, y, count);
    if (result.m_0 != "" && result.m_4 != "" && result.m_8 != "") {
        QString text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>数据y为: <b><font color=#0000FF>" + ys + "</font></b><br><br>指数回归结果为: <br><br>系数 <b><font color=#FF0000>m=" + result.m_4 + "</font></b><br><br>系数 <b><font color=#FF0000>b=" + result.m_8 + "</font></b><br><br>指数方程 <b><font color=#FF0000>y=" + DMSGiacFunction::ComputeStatCurrency(result.m_8 + "*(" + result.m_4 + ")^x") + "</font></b>";
        m_212.m_40 = text;
        m_264.m_16108 = DMSGiacFunction::ComputeStatCurrency(result.m_8 + "*(" + result.m_4 + ")^x");
        m_264.m_16112 = result.m_8 + "|" + result.m_4;
        m_264.m_8 = m_212.m_36;
        setPalette(x, y, count);
        accept();
    } else {
        clewInformation(tr("警告"), tr("指数回归计算出错!"), x, y);
    }
}

void DMSStatParametersetdlg::ComputePower()
{
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = oneCompages(0, x);
    int county = oneCompages(1, y);
    if (count != county) {
        clewInformation(tr("警告"), tr("您选择的数据x和数据y个数不相同，\n请重新选择!"), x, y);
        return;
    }
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的数据x必须为数字，\n请重新选择!"), x, y);
        return;
    }
    if (count == 1) {
        clewInformation(tr("警告"), tr("数据x和数据y至少包含两个数，\n请重新选择!"), x, y);
        return;
    }
    bool same = true;
    for (int i = 0; i < count; i++) {
        int next = i + 1;
        if (next <= count - 1 && x[i] != x[next]) {
            same = false;
            break;
        }
    }
    if (same) {
        clewInformation(tr("警告"), tr("数据x不能相同，\n请重新输入!"), x, y);
        return;
    }
    for (int j = 0; j < count; j++) {
        if (x[j] == 0) {
            clewInformation(tr("警告"), tr("数据x必须不等于0，\n请重新输入!"), x, y);
            return;
        }
        if (y[j] == 0) {
            clewInformation(tr("警告"), tr("数据y必须不等于0，\n请重新输入!"), x, y);
            return;
        }
    }
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    QString ys(DMSGiacFunction::vectorTransform(y, count));
    tag_StatResult result = DMSGiacFunction::ComputeStat(5, x, y, count);
    if (result.m_0 != "" && result.m_4 != "" && result.m_8 != "") {
        QString text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>数据y为: <b><font color=#0000FF>" + ys + "</font></b><br><br>幂回归结果为: <br><br>系数 <b><font color=#FF0000>m=" + result.m_4 + "</font></b><br><br>系数 <b><font color=#FF0000>b=" + result.m_8 + "</font></b><br><br>幂函数方程 <b><font color=#FF0000>y=" + DMSGiacFunction::ComputeStatCurrency(result.m_8 + "*x^(" + result.m_4 + ")") + "</font></b>";
        m_212.m_40 = text;
        m_264.m_16108 = DMSGiacFunction::ComputeStatCurrency(result.m_8 + "*x^(" + result.m_4 + ")");
        m_264.m_8 = m_212.m_36;
        setPalette(x, y, count);
        accept();
        return;
    }
    clewInformation(tr("警告"), tr("幂回归计算出错!"), x, y);
}

void DMSStatParametersetdlg::ComputePolynomial()
{
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = oneCompages(1, y);
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的数据y必须为数字，\n请重新选择!"), x, y);
        return;
    }
    if (m_24448->m_192->isChecked()) {
        for (int i = 0; i < count; i++)
            x[i] = i + 1;
        if (count == 1) {
            clewInformation(tr("警告"), tr("数据y至少包含两个数，\n请重新选择!"), x, y);
            return;
        }
    } else {
        int countx = oneCompages(0, x);
        if (count != countx) {
            clewInformation(tr("警告"), tr("您选择的数据x和数据y个数不相同，\n请重新选择!"), x, y);
            return;
        }
    }
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    QString ys(DMSGiacFunction::vectorTransform(y, count));
    QString text("");
    QString equation("");
    QString product("");
    if (m_212.m_36 == 19) {
        tag_StatResult result = DMSGiacFunction::ComputeStat(6, x, y, count);
        if (result.m_0 != "" && result.m_4 != "" && result.m_8 != "" && result.m_12 != "") {
            text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>数据y为: <b><font color=#0000FF>" + ys + "</font></b><br><br>二次回归的结果为: <br><br>系数 <b><font color=#FF0000>a=" + result.m_4 + "</font></b><br><br>系数 <b><font color=#FF0000>b=" + result.m_8 + "</font></b><br><br>常数 <b><font color=#FF0000>c=" + result.m_12 + "</font></b><br><br>二次方程 <b><font color=#FF0000>y=(" + result.m_4 + ")*x^2+(" + result.m_8 + ")*x+(" + result.m_12 + ")</font></b>";
            equation = "(" + result.m_4 + ")*x^2+(" + result.m_8 + ")*x+(" + result.m_12 + ")";
            product = "(" + result.m_4 + ")*x*x+(" + result.m_8 + ")*x+(" + result.m_12 + ")";
        } else {
            clewInformation(tr("警告"), tr("二次回归计算出错!"), x, y);
            return;
        }
    } else if (m_212.m_36 == 21) {
        tag_StatResult result = DMSGiacFunction::ComputeStat(7, x, y, count);
        if (result.m_0 != "" && result.m_4 != "" && result.m_8 != "" && result.m_12 != "" && result.m_16 != "") {
            text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>数据y为: <b><font color=#0000FF>" + ys + "</font></b><br><br>三次回归的结果为: <br><br>系数 <b><font color=#FF0000>a=" + result.m_4 + "</font></b><br><br>系数 <b><font color=#FF0000>b=" + result.m_8 + "</font></b><br><br>系数 <b><font color=#FF0000>c=" + result.m_12 + "</font></b><br><br>常数 <b><font color=#FF0000>d=" + result.m_16 + "</font></b><br><br>三次回归方程 <b><font color=#FF0000>y=(" + result.m_4 + ")*x^3+(" + result.m_8 + ")*x^2+(" + result.m_12 + ")*x+(" + result.m_16 + ")</font></b>";
            equation = "(" + result.m_4 + ")*x^3+(" + result.m_8 + ")*x^2+(" + result.m_12 + ")*x+(" + result.m_16 + ")";
            product = "(" + result.m_4 + ")*x*x*x+(" + result.m_8 + ")*x*x+(" + result.m_12 + ")*x+(" + result.m_16 + ")";
        } else {
            clewInformation(tr("警告"), tr("三次回归计算出错!"), x, y);
            return;
        }
    } else if (m_212.m_36 == 22) {
        tag_StatResult result = DMSGiacFunction::ComputeStat(8, x, y, count);
        if (result.m_0 != "" && result.m_4 != "" && result.m_8 != "" && result.m_12 != "" && result.m_16 != "" && result.m_20 != "") {
            text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>数据y为: <b><font color=#0000FF>" + ys + "</font></b><br><br>四次回归的结果为: <br><br>系数 <b><font color=#FF0000>a=" + result.m_4 + "</font></b><br><br>系数 <b><font color=#FF0000>b=" + result.m_8 + "</font></b><br><br>系数 <b><font color=#FF0000>c=" + result.m_12 + "</font></b><br><br>系数 <b><font color=#FF0000>d=" + result.m_16 + "</font></b><br><br>常数 <b><font color=#FF0000>e=" + result.m_20 + "</font></b><br><br>四次回归方程 <b><font color=#FF0000>y=(" + result.m_4 + ")*x^4+(" + result.m_8 + ")*x^3+(" + result.m_12 + ")*x^2+(" + result.m_16 + ")*x+(" + result.m_20 + ")</font></b>";
            equation = "(" + result.m_4 + ")*x^4+(" + result.m_8 + ")*x^3+(" + result.m_12 + ")*x^2+(" + result.m_16 + ")*x+(" + result.m_20 + ")";
            product = "(" + result.m_4 + ")*x*x*x*x+(" + result.m_8 + ")*x*x*x+(" + result.m_12 + ")*x*x+(" + result.m_16 + ")*x+(" + result.m_20 + ")";
        } else {
            clewInformation(tr("警告"), tr("四次回归计算出错!"), x, y);
            return;
        }
    }
    equation = equation.replace(QRegExp("C_0"), "1");
    equation = equation.replace(QRegExp("C_1"), "1");
    equation = equation.replace(QRegExp("C_2"), "1");
    equation = equation.replace(QRegExp("C_3"), "1");
    product = product.replace(QRegExp("C_0"), "1");
    product = product.replace(QRegExp("C_1"), "1");
    product = product.replace(QRegExp("C_2"), "1");
    product = product.replace(QRegExp("C_3"), "1");
    m_212.m_40 = text;
    m_264.m_16108 = DMSGiacFunction::ComputeStatCurrency(equation);
    m_264.m_16112 = DMSGiacFunction::ComputeStatCurrency(product);
    m_264.m_8 = m_212.m_36;
    setPalette(x, y, count);
    accept();
}

void DMSStatParametersetdlg::ComputePerm()
{
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = oneCompages(0, x);
    int county = oneCompages(1, y);
    if (count != county) {
        clewInformation(tr("警告"), tr("您选择的两组数据个数不相同，\n请重新选择!"), x, y);
        return;
    }
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的总数n必须为自然数，\n请重新选择!"), x, y);
        return;
    }
    for (int i = 0; i < count; i++) {
        QString fractionx(DMSGiacFunction::DecimalFraction(x[i]));
        QString fractiony(DMSGiacFunction::DecimalFraction(y[i]));
        if ((x[i] > 0 && fractionx.toDouble() != 0) || x[i] < 0) {
            clewInformation(tr("警告"), tr("您输入的n必须为自然数，\n请重新输入!"), x, y);
            return;
        }
        if ((y[i] > 0 && fractiony.toDouble() != 0) || y[i] < 0) {
            clewInformation(tr("警告"), tr("您输入的r必须为自然数，\n请重新输入!"), x, y);
            return;
        }
        if (!(x[i] >= y[i])) {
            clewInformation(tr("警告"), tr("您输入的n必须大于或等于r，\n请重新输入!"), x, y);
            return;
        }
    }
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    QString ys(DMSGiacFunction::vectorTransform(y, count));
    tag_StatResult result = DMSGiacFunction::ComputeStat(9, x, y, count);
    if (result.m_0 != "") {
        QString text = "总数n为: <b><font color=#0000FF>" + xs + "</font></b><br><br>部分r为: <b><font color=#0000FF>" + ys + "</font></b><br><br>计算排列数的结果为: <b><font color=#FF0000>" + result.m_0 + "</font></b>";
        m_212.m_40 = text;
        HOST_DELETE x;
        HOST_DELETE y;
        accept();
    } else {
        clewInformation(tr("警告"), tr("排列数计算出错!"), x, y);
    }
}

void DMSStatParametersetdlg::ComputeComb()
{
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = oneCompages(0, x);
    int county = oneCompages(1, y);
    if (count != county) {
        clewInformation(tr("警告"), tr("您选择的两组数据个数不相同，\n请重新选择!"), x, y);
        return;
    }
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的总数n必须为自然数，\n请重新选择!"), x, y);
        return;
    }
    for (int i = 0; i < count; i++) {
        QString fractionx(DMSGiacFunction::DecimalFraction(x[i]));
        QString fractiony(DMSGiacFunction::DecimalFraction(y[i]));
        if ((x[i] > 0 && fractionx.toDouble() != 0) || x[i] < 0) {
            clewInformation(tr("警告"), tr("您输入的n必须为自然数，\n请重新输入!"), x, y);
            return;
        }
        if ((y[i] > 0 && fractiony.toDouble() != 0) || y[i] < 0) {
            clewInformation(tr("警告"), tr("您输入的r必须为自然数，\n请重新输入!"), x, y);
            return;
        }
        if (!(x[i] >= y[i])) {
            clewInformation(tr("警告"), tr("您输入的n必须大于或等于r，\n请重新输入!"), x, y);
            return;
        }
    }
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    QString ys(DMSGiacFunction::vectorTransform(y, count));
    tag_StatResult result = DMSGiacFunction::ComputeStat(10, x, y, count);
    if (result.m_0 != "") {
        QString text = "总数n为: <b><font color=#0000FF>" + xs + "</font></b><br><br>部分r为: <b><font color=#0000FF>" + ys + "</font></b><br><br>计算组合数的结果为: <b><font color=#FF0000>" + result.m_0 + "</font></b>";
        m_212.m_40 = text;
        HOST_DELETE x;
        HOST_DELETE y;
        accept();
    } else {
        clewInformation(tr("警告"), tr("组合数计算出错!"), x, y);
    }
}

void DMSStatParametersetdlg::ComputeCorrelation()
{
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = oneCompages(0, x);
    int county = oneCompages(1, y);
    if (count != county) {
        clewInformation(tr("警告"), tr("您选择的两组数据个数不相同,\n请重新选择!"), x, y);
        return;
    }
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的数据x不合法，\n请重新选择!"), x, y);
        return;
    }
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    QString ys(DMSGiacFunction::vectorTransform(y, count));
    tag_StatResult result = DMSGiacFunction::ComputeStat(11, x, y, count);
    if (result.m_0 != "") {
        if (result.m_0 == "undefined") {
            clewInformation(tr("警告"), tr("Σ((x-x平均数)^2)≠0或\nΣ((y-y平均数)^2)≠0，\n请重新输入!"), x, y);
            return;
        }
        QString text("");
        if (m_24464->m_216->isChecked())
            text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>数据y为: <b><font color=#0000FF>" + ys + "</font></b><br><br>相关系数的结果为: <b><font color=#FF0000>" + changeValue(result.m_0) + "</font></b><br><br>决定系数的结果为: <b><font color=#FF0000>" + changeValue("(" + result.m_0 + ")^2") + "</font></b>";
        else
            text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>数据y为: <b><font color=#0000FF>" + ys + "</font></b><br><br>相关系数的结果为: <b><font color=#FF0000>" + changeValue(result.m_0) + "</font></b>";
        m_212.m_40 = text;
        HOST_DELETE x;
        HOST_DELETE y;
        accept();
    } else {
        clewInformation(tr("警告"), tr("相关系数计算出错!"), x, y);
    }
}

void DMSStatParametersetdlg::ComputeCovariance()
{
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = oneCompages(0, x);
    int county = oneCompages(1, y);
    if (count != county) {
        clewInformation(tr("警告"), tr("您选择的两组数据个数不相同,\n请重新选择!"), x, y);
        return;
    }
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的数据x不合法，\n请重新选择!"), x, y);
        return;
    }
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    QString ys(DMSGiacFunction::vectorTransform(y, count));
    tag_StatResult result = DMSGiacFunction::ComputeStat(12, x, y, count);
    if (result.m_0 != "") {
        QString text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>数据y为: <b><font color=#0000FF>" + ys + "</font></b><br><br>协方差的结果为: <b><font color=#FF0000>" + DMSGiacFunction::ComputeStatCurrency(result.m_0) + "</font></b>";
        m_212.m_40 = text;
        HOST_DELETE x;
        HOST_DELETE y;
        accept();
    } else {
        clewInformation(tr("警告"), tr("协方差计算出错!"), x, y);
    }
}

void DMSStatParametersetdlg::ComputeOperation()
{
    if (m_24476->m_220->text().utf8().length() != m_24476->m_220->text().length()) {
        m_24476->m_220->clear();
        m_24476->m_220->setFocus();
        QMessageBox::warning(0, tr("警告"), tr("数1不合法，\n请重新输入!"));
        return;
    }
    if (m_24476->m_224->text().utf8().length() != m_24476->m_224->text().length()) {
        m_24476->m_224->clear();
        m_24476->m_224->setFocus();
        QMessageBox::warning(0, tr("警告"), tr("数2不合法，\n请重新输入!"));
        return;
    }
    const QString first(changeValue(m_24476->m_220->text()));
    const QString second(changeValue(m_24476->m_224->text()));
    m_212.m_16 = first;
    m_212.m_20 = second;
    bool ok = false;
    bool ok2 = false;
    m_212.m_16.toDouble(&ok);
    m_212.m_20.toDouble(&ok2);
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = ComputeColData(m_212.m_8, x);
    int county = ComputeColData(m_212.m_12, y);
    if (count != county) {
        clewInformation(tr("警告"), tr("您选择的两列数据个数不相同,\n请重新选择!"), x, y);
        return;
    }
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的列一不合法，\n请重新选择!"), x, y);
        return;
    }
    if (m_212.m_16 == "" || !ok) {
        m_24476->m_220->clear();
        m_24476->m_220->setFocus();
        clewInformation(tr("警告"), tr("您输入的数1必须为数字，\n请重新选择!"), x, y);
        return;
    }
    if (m_212.m_20 == "" || !ok2) {
        m_24476->m_224->clear();
        m_24476->m_224->setFocus();
        clewInformation(tr("警告"), tr("您输入的数2必须为数字，\n请重新选择!"), x, y);
        return;
    }
    const QString sign(getSign(m_212.m_24));
    const QString sign1(getSign(m_212.m_28));
    const QString sign2(getSign(m_212.m_32));
    if (sign1 == "/" && m_212.m_16.toDouble() == 0) {
        clewInformation(tr("警告"), tr("您输入的除数1不能等于0，\n请重新输入!"), x, y);
        return;
    }
    if (sign2 == "/" && m_212.m_20.toDouble() == 0) {
        clewInformation(tr("警告"), tr("您输入的除数2不能等于0，\n请重新输入!"), x, y);
        return;
    }
    const QString xs(DMSGiacFunction::vectorTransform(x, count));
    const QString ys(DMSGiacFunction::vectorTransform(y, count));
    m_16384 = DMSGiacFunction::ComputeStatMix(x, y, sign1, sign, sign2, m_212.m_16, m_212.m_20, count);
    if (m_16384.m_0.find("inf") != -1) {
        clewInformation(tr("警告"), tr("运算后分子不能等于0，\n请重新输入!"), x, y);
        return;
    }
    const QString text = "列1为: <b><font color=#0000FF>" + xs + "</font></b><br><br>列2为: <b><font color=#0000FF>" + ys
        + "</font></b><br><br>计算表达式为: <b><font color=#0000FF>(列1" + sign1 + "(" + m_212.m_16 + "))" + sign + "(列2" + sign2 + "("
        + m_212.m_20 + "))" + "</font></b><br><br>混合运算结果为: <b><font color=#FF0000>" + m_16384.m_0 + "</font></b>";
    m_16384.m_24 = count;
    m_212.m_40 = text;
    HOST_DELETE x;
    HOST_DELETE y;
    accept();
}

void DMSStatParametersetdlg::ComputeBoxWhisker()
{
    double *x = new double[dimensionArray()];
    int count = oneCompages(0, x);
    if (count == 0) {
        clewOneInformation(tr("警告"), tr("您选择的数据x必须为数字，\n请重新选择!"), x);
        return;
    }
    double max = x[0];
    double min = x[0];
    double middle = CalculateArithmeticAverage(x, count, 3);
    for (int i = 1; i < count; i++) {
        max = x[i] < max ? max : x[i];
        min = min < x[i] ? min : x[i];
    }
    double q1 = (middle + min) / 2;
    double q3 = (middle + max) / 2;
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    m_264.m_16104 = "盒须图的结果如下: <br><br>数据x: <b><font color=#FF0000>" + xs
        + "</font></b><br><br>最小值: <b><font color=#FF0000>" + QString::number(min)
        + "</font></b><br><br>中位数: <b><font color=#FF0000>" + QString::number(middle)
        + "</font></b><br><br>最大值: <b><font color=#FF0000>" + QString::number(max)
        + "</font></b><br><br>第一个四分位数Q1: <b><font color=#FF0000>" + QString::number(q1)
        + "</font></b><br><br>第三个四分位数Q3: <b><font color=#FF0000>" + QString::number(q3) + "</font></b>";
    m_264.m_64 = max;
    m_264.m_72 = min;
    m_264.m_80 = middle;
    m_264.m_88 = q1;
    m_264.m_96 = q3;
    m_264.m_8 = m_212.m_36;
    count = HOST_LIMIT(count, 1000);
    m_264.m_24 = count;
    for (int i = 0; i < count; i++) {
        m_264.m_104[i] = x[i];
        m_264.m_8104[i] = x[i];
    }
    HOST_DELETE x;
    accept();
}

void DMSStatParametersetdlg::ComputeExpectation()
{
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = oneCompages(0, x);
    int county = oneCompages(1, y);
    if (count != county) {
        clewInformation(tr("警告"), tr("您选择的两组数据个数不相同，\n请重新选择!"), x, y);
        return;
    }
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的数据x必须为数字，\n请重新选择!"), x, y);
        return;
    }
    for (int i = 0; i < count; i++) {
        if (!(y[i] >= 0 && y[i] <= 1)) {
            clewInformation(tr("警告"), tr("您选择的概率p必须满足0≤p≤1，\n请重新选择!"), x, y);
            return;
        }
    }
    double sum = 0.0;
    for (int i = 0; i < count; i++)
        sum += x[i] * y[i];
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    QString ys(DMSGiacFunction::vectorTransform(y, count));
    QString text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>概率p为: <b><font color=#0000FF>" + ys + "</font></b><br><br>数学期望的结果为: <b><font color=#FF0000>" + QString::number(sum) + "</font></b>";
    m_212.m_40 = text;
    HOST_DELETE x;
    HOST_DELETE y;
    accept();
}

void DMSStatParametersetdlg::ComputeCollectivity()
{
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = oneCompages(0, x);
    int county = oneCompages(1, y);
    if (count != county) {
        clewInformation(tr("警告"), tr("您选择的两组数据个数不相同，\n请重新选择!"), x, y);
        return;
    }
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的数据x必须为数字，\n请重新选择!"), x, y);
        return;
    }
    for (int i = 0; i < count; i++) {
        if (!(y[i] >= 0 && y[i] <= 1)) {
            clewInformation(tr("警告"), tr("您选择的概率p必须满足0≤p≤1，\n请重新选择!"), x, y);
            return;
        }
    }
    double sum = 0.0;
    double square = 0.0;
    for (int i = 0; i < count; i++) {
        sum += x[i] * y[i];
        square += x[i] * x[i] * y[i];
    }
    double deviation = sqrt(square - sum * sum);
    QString xs(DMSGiacFunction::vectorTransform(x, count));
    QString ys(DMSGiacFunction::vectorTransform(y, count));
    QString text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>概率p为: <b><font color=#0000FF>" + ys + "</font></b><br><br>总体标准差的结果为: <b><font color=#FF0000>" + QString::number(deviation) + "</font></b>";
    m_212.m_40 = text;
    HOST_DELETE x;
    HOST_DELETE y;
    accept();
}

QImage DMSStatParametersetdlg::GetButtonImage(WindowDecorationInterface::Button button, int n2) const
{
    QString str("");
    if (button == WindowDecorationInterface::ExtraA)
        str = "help";
    if (!QFile::exists(QPEApplication::qpeDir().append("pics/np1000/dms/") + str + ".png"))
        printf("no file\'image name =%s\n", str.latin1());
    return QPEApplication::qpeDir().append("pics/np1000/dms/") + str + ".png";
}

void DMSStatParametersetdlg::ComputeWeightedAverage()
{
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = oneCompages(0, x);
    int county = oneCompages(1, y);
    if (count != county) {
        clewInformation(tr("警告"), tr("您选择的数据x和次数f个数不相同，\n请重新选择!"), x, y);
        return;
    }
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的数据x必须为数字，\n请重新选择!"), x, y);
        return;
    }
    double sum = 0.0;
    for (int i = 0; i < count; i++) {
        QString fraction(DMSGiacFunction::DecimalFraction(y[i]));
        if ((y[i] > 0 && fraction.toDouble() != 0) || y[i] < 0) {
            clewInformation(tr("警告"), tr("您输入的次数f必须为自然数，\n请重新输入!"), x, y);
            return;
        }
        sum += y[i];
    }
    if (sum == 0) {
        clewInformation(tr("警告"), tr("次数和不能为0，\n请重新输入!"), x, y);
    } else {
        QString xs(DMSGiacFunction::vectorTransform(x, count));
        QString ys(DMSGiacFunction::vectorTransform(y, count));
        tag_StatResult result = DMSGiacFunction::ComputeStat(0, x, y, count);
        if (result.m_0 != "") {
            QString text = "数据x为: <b><font color=#0000FF>" + xs + "</font></b><br><br>次数f为: <b><font color=#0000FF>" + ys + "</font></b><br><br>加权平均数的结果为: <b><font color=#FF0000>" + result.m_0 + "</font></b>";
            m_212.m_40 = text;
            HOST_DELETE x;
            HOST_DELETE y;
            accept();
        } else {
            clewInformation(tr("警告"), tr("加权平均数计算出错!"), x, y);
        }
    }
}

DMSStatParametersetdlg::~DMSStatParametersetdlg()
{
    qApp->removeEventFilter(this);
    if (m_24416) {
        delete m_24416;
        m_24416 = 0;
    }
    if (m_24424) {
        delete m_24424;
        m_24424 = 0;
    }
    if (m_24420) {
        delete m_24420;
        m_24420 = 0;
    }
    if (m_24428) {
        delete m_24428;
        m_24428 = 0;
    }
    if (m_24432) {
        delete m_24432;
        m_24432 = 0;
    }
    if (m_24436) {
        delete m_24436;
        m_24436 = 0;
    }
    if (m_24440) {
        delete m_24440;
        m_24440 = 0;
    }
    if (m_24444) {
        delete m_24444;
        m_24444 = 0;
    }
    if (m_24448) {
        delete m_24448;
        m_24448 = 0;
    }
    if (m_24452) {
        delete m_24452;
        m_24452 = 0;
    }
    if (m_24456) {
        delete m_24456;
        m_24456 = 0;
    }
    if (m_24460) {
        delete m_24460;
        m_24460 = 0;
    }
    if (m_24464) {
        delete m_24464;
        m_24464 = 0;
    }
    if (m_24468) {
        delete m_24468;
        m_24468 = 0;
    }
    if (m_24472) {
        delete m_24472;
        m_24472 = 0;
    }
    if (m_24476) {
        delete m_24476;
        m_24476 = 0;
    }
    if (m_24480) {
        delete m_24480;
        m_24480 = 0;
    }
    if (m_24484) {
        delete m_24484;
        m_24484 = 0;
    }
    if (m_24488) {
        delete m_24488;
        m_24488 = 0;
    }
    if (m_24492) {
        delete m_24492;
        m_24492 = 0;
    }
    if (m_24496) {
        delete m_24496;
        m_24496 = 0;
    }
    FreeTABLELIST(m_24560.columns);
}

void DMSStatParametersetdlg::ComputeDispersePoint()
{
    int size = dimensionArray();
    double *x = new double[size];
    double *y = new double[size];
    int count = oneCompages(1, y);
    if (count == 0) {
        clewInformation(tr("警告"), tr("您选择的数据y必须为数字，\n请重新选择!"), x, y);
        return;
    }
    if (m_24492->m_224->isChecked()) {
        for (int i = 0; i < count; i++)
            x[i] = i + 1;
    } else {
        int countx = oneCompages(0, x);
        if (count != countx) {
            clewInformation(tr("警告"), tr("您选择的两组数据个数不相同，\n请重新选择!"), x, y);
            return;
        }
    }
    m_264.m_8 = 31;
    setPalette(x, y, count);
    accept();
}

int DMSStatParametersetdlg::oneCompages(int index, double *data)
{
    if (m_212.m_0 == 1 && m_212.m_4 == 1) {
        if (index == 0)
            return ComputeColData(m_212.m_8, data);
        return ComputeColData(m_212.m_12, data);
    }
    if (m_212.m_0 == 1 && m_212.m_4 == 0) {
        if (index == 0)
            return ComputeColData(m_212.m_8, data);
        return ComputeRowData(m_212.m_12, data);
    }
    if (m_212.m_0 == 0 && m_212.m_4 == 0) {
        if (index == 0)
            return ComputeRowData(m_212.m_8, data);
        return ComputeRowData(m_212.m_12, data);
    }
    if (m_212.m_0 == 0 && m_212.m_4 == 1) {
        if (index == 0)
            return ComputeRowData(m_212.m_8, data);
        return ComputeColData(m_212.m_12, data);
    }
    return 0;
}

int DMSStatParametersetdlg::twoCompages(double *data)
{
    if (m_212.m_0 == 1)
        return ComputeColData(m_212.m_8, data);
    if (m_212.m_0 == 0)
        return ComputeRowData(m_212.m_8, data);
    return 0;
}

int DMSStatParametersetdlg::ComputeRowData(int row, double *data)
{
    QList<tag_tableList> list(m_24560.columns);
    int count = list.count();
    int n = 0;
    double *numbers = new double[count];
    for (int i = 0; i < count; i++) {
        if (list.at(i)->values[row] != "") {
            bool ok = false;
            double value = changeValue(list.at(i)->values[row]).toDouble(&ok);
            if (ok) {
                numbers[n] = value;
                data[n] = value;
                n++;
            }
        }
    }
    if (numbers)
        delete[] numbers;
    return n;
}

int DMSStatParametersetdlg::ComputeColData(int col, double *data)
{
    QList<tag_tableList> list(m_24560.columns);
    QStringList *values = &list.at(col)->values;
    int count = values->count();
    double *numbers = new double[count];
    memset(numbers, 0, sizeof(double) * count);
    int n = 0;
    for (int i = 0; i < count; i++) {
        if ((*values)[i] != "") {
            bool ok = false;
            double value = changeValue((*values)[i]).toDouble(&ok);
            if (ok) {
                numbers[n] = value;
                data[n] = value;
                n++;
            }
        }
    }
    if (numbers)
        delete[] numbers;
    return n;
}

QString DMSStatParametersetdlg::changeValue(QString str)
{
    char text[str.isNull() ? 1 : strlen(str.latin1()) + 1];
    HOST_COPY(text, str.latin1(), sizeof(text));
    int type = TestFunction(text);
    int editable = type != 0 && type != 3;
    if (editable) {
        if (str.find("%") == -1) {
            QString value(DMSGiacFunction::ComputeStatFloatingPoint(str));
            if (value.find("x") == -1 && !(value == "infinity"))
                return value;
            return str;
        }
    }
    return str;
}

void DMSStatParametersetdlg::oneDimensionSelected(int n)
{
    hideFrame();
    showFrame();
    m_24540->setCurrentItem(0);
    m_24544->setCurrentItem(0);
    m_24548->setCurrentItem(0);
    m_24496->m_192->setChecked(false);
    m_24496->show();
    m_24500->addWidget(m_24496, 33);
    m_24500->raiseWidget(m_24496);
    switch (n) {
    case 1:
        m_212.m_36 = 0;
        setCaption(tr("统计参数-求和"));
        m_24496->m_192->setText(tr("按照行列计算总体的和"));
        break;
    case 2:
        m_212.m_36 = 1;
        setCaption(tr("统计参数-最大数"));
        m_24496->m_192->setText(tr("按照行列计算总体的最大值"));
        break;
    case 3:
        m_212.m_36 = 2;
        setCaption(tr("统计参数-最小数"));
        m_24496->m_192->setText(tr("按照行列计算总体的最小值"));
        break;
    case 4:
        m_212.m_36 = 3;
        setCaption(tr("统计参数-平均数"));
        m_24496->m_192->setText(tr("按照行列计算总体的平均数"));
        break;
    case 5:
        m_212.m_36 = 4;
        setCaption(tr("统计参数-中位数"));
        m_24496->m_192->setText(tr("按照行列计算总体的中位数"));
        break;
    case 6:
        m_212.m_36 = 5;
        setCaption(tr("统计参数-众数"));
        m_24496->m_192->setText(tr("按照行列计算总体的众数"));
        break;
    case 7:
        m_212.m_36 = 6;
        setCaption(tr("统计参数-方差"));
        m_24496->m_192->setText(tr("按照行列计算总体的方差"));
        break;
    case 8:
        m_212.m_36 = 7;
        setCaption(tr("统计参数-标准差"));
        m_24496->m_192->setText(tr("按照行列计算总体的标准差"));
        break;
    case 9:
        m_212.m_36 = 8;
        setCaption(tr("统计参数-极差"));
        m_24496->m_192->setText(tr("按照行列计算总体的极差"));
        break;
    case 10:
        m_212.m_36 = 9;
        setCaption(tr("统计参数-平方和"));
        m_24496->m_192->setText(tr("按照行列计算总体的平方和"));
        break;
    case 11:
        m_212.m_36 = 10;
        setCaption(tr("统计参数-样本数"));
        m_24496->m_192->setText(tr("按照行列计算总体的样本数"));
        break;
    default:
        m_212.m_36 = -1;
        setCaption(tr("统计参数"));
        showFrame();
        break;
    }
    initSpinBox();
}

void DMSStatParametersetdlg::distributingSelected(int n)
{
    hideFrame();
    m_24536->setCurrentItem(0);
    m_24540->setCurrentItem(0);
    m_24548->setCurrentItem(0);
    switch (n) {
    case 1:
        setCaption(tr("统计参数-二项分布"));
        m_212.m_36 = 16;
        m_24436->show();
        m_24500->addWidget(m_24436, 5);
        m_24500->raiseWidget(m_24436);
        break;
    case 2:
        setCaption(tr("统计参数-正态分布"));
        m_212.m_36 = 15;
        m_24432->show();
        m_24500->addWidget(m_24432, 4);
        m_24500->raiseWidget(m_24432);
        break;
    case 3:
        setCaption(tr("统计参数-泊松分布"));
        m_212.m_36 = 14;
        m_24428->show();
        m_24500->addWidget(m_24428, 3);
        m_24500->raiseWidget(m_24428);
        break;
    default:
        m_212.m_36 = -1;
        setCaption(tr("统计参数"));
        showFrame();
        break;
    }
    initSpinBox();
}

void DMSStatParametersetdlg::twoDimensionSelected(int n)
{
    hideFrame();
    m_24536->setCurrentItem(0);
    m_24544->setCurrentItem(0);
    m_24548->setCurrentItem(0);
    switch (n) {
    case 1:
        setCaption(tr("统计参数-线性回归"));
        m_212.m_36 = 13;
        m_24420->show();
        m_24500->addWidget(m_24420, 2);
        m_24500->raiseWidget(m_24420);
        break;
    case 2:
        setCaption(tr("统计参数-对数回归"));
        m_212.m_36 = 17;
        m_24440->show();
        m_24500->addWidget(m_24440, 6);
        m_24500->raiseWidget(m_24440);
        break;
    case 3:
        setCaption(tr("统计参数-指数回归"));
        m_212.m_36 = 18;
        m_24444->show();
        m_24500->addWidget(m_24444, 7);
        m_24500->raiseWidget(m_24444);
        break;
    case 4:
        setCaption(tr("统计参数-多项式回归"));
        m_212.m_36 = 19;
        m_24448->show();
        m_24500->addWidget(m_24448, 8);
        m_24500->raiseWidget(m_24448);
        break;
    case 5:
        setCaption(tr("统计参数-协方差"));
        m_212.m_36 = 26;
        m_24468->show();
        m_24500->addWidget(m_24468, 13);
        m_24500->raiseWidget(m_24468);
        break;
    case 6:
        setCaption(tr("统计参数-数学期望"));
        m_212.m_36 = 29;
        m_24484->show();
        m_24500->addWidget(m_24484, 16);
        m_24500->raiseWidget(m_24484);
        break;
    case 7:
        setCaption(tr("统计参数-总体标准差"));
        m_212.m_36 = 30;
        m_24488->show();
        m_24500->addWidget(m_24488, 17);
        m_24500->raiseWidget(m_24488);
        break;
    case 8:
        setCaption(tr("统计参数-相关系数"));
        m_212.m_36 = 25;
        m_24464->show();
        m_24500->addWidget(m_24464, 12);
        m_24500->raiseWidget(m_24464);
        break;
    case 9:
        setCaption(tr("统计参数-加权平均数"));
        m_212.m_36 = 11;
        m_24416->show();
        m_24500->addWidget(m_24416, 0);
        m_24500->raiseWidget(m_24416);
        break;
    case 10:
        setCaption(tr("统计参数-混合运算"));
        m_212.m_36 = 27;
        m_24476->show();
        m_24500->addWidget(m_24476, 14);
        m_24500->raiseWidget(m_24476);
        m_24476->m_208->setCurrentItem(0);
        m_24476->m_212->setCurrentItem(0);
        m_24476->m_236->setValue(m_24560.leftCol);
        m_24476->m_240->setValue(m_24560.leftCol);
        m_24476->m_236->setRange(m_24560.leftCol, m_24560.rightCol);
        m_24476->m_240->setRange(m_24560.leftCol, m_24560.rightCol);
        m_24476->m_228->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24560.columns.at(0)->label.latin1()));
        m_24476->m_232->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24560.columns.at(0)->label.latin1()));
        break;
    default:
        m_212.m_36 = -1;
        setCaption(tr("统计参数"));
        showFrame();
        break;
    }
    initSpinBox();
}

void DMSStatParametersetdlg::constructSelected(int n)
{
    hideFrame();
    if (n == 1) {
        setCaption(tr("统计参数-散点图"));
        m_212.m_36 = 31;
        m_24492->show();
        m_24500->addWidget(m_24492, 18);
        m_24500->raiseWidget(m_24492);
        m_264.m_56 = "散点图";
    } else if (n == 2) {
        setCaption(tr("统计参数-盒须图"));
        m_212.m_36 = 28;
        m_24480->show();
        m_24500->addWidget(m_24480, 15);
        m_24500->raiseWidget(m_24480);
    } else {
        m_212.m_36 = -1;
        setCaption(tr("统计参数"));
        showFrame();
    }
    initSpinBox();
}

void DMSStatParametersetdlg::dataOneSelected(int index)
{
    m_212.m_0 = index;
    if (index == 1) {
        if (m_212.m_36 == 11) {
            m_24416->m_200->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24416->m_200->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 12) {
            m_24424->m_200->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24424->m_200->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 13) {
            m_24420->m_204->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24420->m_204->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 14) {
            m_24428->m_204->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24428->m_204->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 15) {
            m_24432->m_196->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24432->m_196->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 16) {
            m_24436->m_196->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24436->m_196->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 17) {
            m_24440->m_204->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24440->m_204->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 18) {
            m_24444->m_204->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24444->m_204->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 19 || m_212.m_36 == 21 || m_212.m_36 == 22) {
            m_24448->m_212->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24448->m_212->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 20) {
            m_24452->m_200->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24452->m_200->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 23) {
            m_24456->m_200->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24456->m_200->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 24) {
            m_24460->m_200->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24460->m_200->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 25) {
            m_24464->m_200->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24464->m_200->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 26) {
            m_24468->m_200->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24468->m_200->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 28) {
            m_24480->m_196->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24480->m_196->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 29) {
            m_24484->m_200->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24484->m_200->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 30) {
            m_24488->m_200->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24488->m_200->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 31) {
            m_24492->m_208->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24492->m_208->setValue(m_24560.leftCol);
        }
        UpdateDataOneColTitle(m_24560.columns.at(0)->label);
    } else {
        if (m_212.m_36 == 11) {
            m_24416->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24416->m_200->setValue(m_24560.topRow);
            m_24416->m_208->setReadOnly(true);
        } else if (m_212.m_36 == 12) {
            m_24424->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24424->m_200->setValue(m_24560.topRow);
            m_24424->m_208->setReadOnly(true);
        } else if (m_212.m_36 == 13) {
            m_24420->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24420->m_204->setValue(m_24560.topRow);
            m_24420->m_212->setReadOnly(true);
        } else if (m_212.m_36 == 14) {
            m_24428->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24428->m_204->setValue(m_24560.topRow);
            m_24428->m_208->setReadOnly(true);
        } else if (m_212.m_36 == 15) {
            m_24432->m_196->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24432->m_196->setValue(m_24560.topRow);
            m_24432->m_200->setReadOnly(true);
        } else if (m_212.m_36 == 16) {
            m_24436->m_196->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24436->m_196->setValue(m_24560.topRow);
            m_24436->m_200->setReadOnly(true);
        } else if (m_212.m_36 == 17) {
            m_24440->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24440->m_204->setValue(m_24560.topRow);
            m_24440->m_212->setReadOnly(true);
        } else if (m_212.m_36 == 18) {
            m_24444->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24444->m_204->setValue(m_24560.topRow);
            m_24444->m_212->setReadOnly(true);
        } else if (m_212.m_36 == 19 || m_212.m_36 == 21 || m_212.m_36 == 22) {
            m_24448->m_212->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24448->m_212->setValue(m_24560.topRow);
            m_24448->m_220->setReadOnly(true);
        } else if (m_212.m_36 == 20) {
            m_24452->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24452->m_200->setValue(m_24560.topRow);
            m_24452->m_208->setReadOnly(true);
        } else if (m_212.m_36 == 23) {
            m_24456->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24456->m_200->setValue(m_24560.topRow);
            m_24456->m_208->setReadOnly(true);
        } else if (m_212.m_36 == 24) {
            m_24460->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24460->m_200->setValue(m_24560.topRow);
            m_24460->m_208->setReadOnly(true);
        } else if (m_212.m_36 == 25) {
            m_24464->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24464->m_200->setValue(m_24560.topRow);
            m_24464->m_208->setReadOnly(true);
        } else if (m_212.m_36 == 26) {
            // vendor quirk: the range goes to the dialog for the correlation
            m_24464->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24468->m_200->setValue(m_24560.topRow);
            m_24468->m_208->setReadOnly(true);
        } else if (m_212.m_36 == 28) {
            m_24480->m_196->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24480->m_196->setValue(m_24560.topRow);
            m_24480->m_200->setReadOnly(true);
        } else if (m_212.m_36 == 29) {
            m_24484->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24484->m_200->setValue(m_24560.topRow);
            m_24484->m_208->setReadOnly(true);
        } else if (m_212.m_36 == 30) {
            m_24488->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24488->m_200->setValue(m_24560.topRow);
            m_24488->m_208->setReadOnly(true);
        } else if (m_212.m_36 == 31) {
            m_24492->m_208->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24492->m_208->setValue(m_24560.topRow);
            m_24492->m_216->setReadOnly(true);
        }
        UpdateDataOneColTitle(m_24608.at(m_24560.topRow)->label);
    }
}

void DMSStatParametersetdlg::dataTwoSelected(int index)
{
    m_212.m_4 = index;
    if (index == 1) {
        if (m_212.m_36 == 11) {
            m_24416->m_204->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24416->m_204->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 12) {
            m_24424->m_204->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24424->m_204->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 13) {
            m_24420->m_208->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24420->m_208->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 17) {
            m_24440->m_208->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24440->m_208->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 18) {
            m_24444->m_208->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24444->m_208->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 19 || m_212.m_36 == 21 || m_212.m_36 == 22) {
            m_24448->m_216->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24448->m_216->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 20) {
            m_24452->m_204->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24452->m_204->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 23) {
            m_24456->m_204->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24456->m_204->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 24) {
            m_24460->m_204->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24460->m_204->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 25) {
            m_24464->m_204->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24464->m_204->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 26) {
            m_24468->m_204->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24468->m_204->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 29) {
            m_24484->m_204->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24484->m_204->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 30) {
            m_24488->m_204->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24488->m_204->setValue(m_24560.leftCol);
        } else if (m_212.m_36 == 31) {
            m_24492->m_212->setRange(m_24560.leftCol, m_24560.rightCol);
            m_24492->m_212->setValue(m_24560.leftCol);
        }
        UpdateDataTwoColTitle(m_24560.columns.at(0)->label);
    } else {
        if (m_212.m_36 == 11) {
            m_24416->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24416->m_204->setValue(m_24560.topRow);
            m_24416->m_212->setText("");
            m_24416->m_212->setReadOnly(true);
        } else if (m_212.m_36 == 12) {
            m_24424->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24424->m_204->setValue(m_24560.topRow);
            m_24424->m_212->setReadOnly(true);
        } else if (m_212.m_36 == 13) {
            m_24420->m_208->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24420->m_208->setValue(m_24560.topRow);
            m_24420->m_216->setReadOnly(true);
        } else if (m_212.m_36 == 17) {
            m_24440->m_208->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24440->m_208->setValue(m_24560.topRow);
            m_24440->m_216->setReadOnly(true);
        } else if (m_212.m_36 == 18) {
            m_24444->m_208->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24444->m_208->setValue(m_24560.topRow);
            m_24444->m_216->setReadOnly(true);
        } else if (m_212.m_36 == 19 || m_212.m_36 == 21 || m_212.m_36 == 22) {
            m_24448->m_216->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24448->m_216->setValue(m_24560.topRow);
            m_24448->m_224->setReadOnly(true);
        } else if (m_212.m_36 == 20) {
            m_24452->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24452->m_204->setValue(m_24560.topRow);
            m_24452->m_212->setReadOnly(true);
        } else if (m_212.m_36 == 23) {
            m_24456->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24456->m_204->setValue(m_24560.topRow);
            m_24456->m_212->setReadOnly(true);
        } else if (m_212.m_36 == 24) {
            m_24460->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24460->m_204->setValue(m_24560.topRow);
            m_24460->m_212->setReadOnly(true);
        } else if (m_212.m_36 == 25) {
            m_24464->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24464->m_204->setValue(m_24560.topRow);
            m_24464->m_212->setReadOnly(true);
        } else if (m_212.m_36 == 26) {
            m_24468->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24468->m_204->setValue(m_24560.topRow);
            m_24468->m_212->setReadOnly(true);
        } else if (m_212.m_36 == 29) {
            m_24484->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24484->m_204->setValue(m_24560.topRow);
            m_24484->m_212->setReadOnly(true);
        } else if (m_212.m_36 == 30) {
            m_24488->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24488->m_204->setValue(m_24560.topRow);
            m_24488->m_212->setReadOnly(true);
        } else if (m_212.m_36 == 31) {
            m_24492->m_212->setRange(m_24560.topRow, m_24560.bottomRow);
            m_24492->m_212->setValue(m_24560.topRow);
            m_24492->m_220->setReadOnly(true);
        }
        UpdateDataTwoColTitle(m_24608.at(m_24560.topRow)->label);
    }
}

void DMSStatParametersetdlg::dataOneCurrentColChange(int value)
{
    if (m_212.m_0 == 1 || m_212.m_36 == 27) {
        int index = value - m_24560.leftCol;
        if (index >= 0) {
            m_212.m_8 = index;
            UpdateDataOneColTitle(m_24560.columns.at(index)->label);
        }
    } else {
        if (value >= 0) {
            m_212.m_8 = value;
            UpdateDataOneColTitle(m_24608.at(value)->label);
        }
    }
}

void DMSStatParametersetdlg::dataTwoCurrentColChange(int value)
{
    if (m_212.m_4 == 1 || m_212.m_36 == 27) {
        int index = value - m_24560.leftCol;
        if (index >= 0) {
            m_212.m_12 = index;
            UpdateDataTwoColTitle(m_24560.columns.at(index)->label);
        }
    } else {
        if (value >= 0) {
            m_212.m_12 = value;
            UpdateDataTwoColTitle(m_24608.at(value)->label);
        }
    }
}

void DMSStatParametersetdlg::UpdateDataOneColTitle(QString str)
{
    if (m_212.m_36 == 11)
        m_24416->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 12)
        m_24424->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 13)
        m_24420->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 14)
        m_24428->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 15)
        m_24432->m_200->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 16)
        m_24436->m_200->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 17)
        m_24440->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 18)
        m_24444->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 19 || m_212.m_36 == 21 || m_212.m_36 == 22)
        m_24448->m_220->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 20)
        m_24452->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 23)
        m_24456->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 24)
        m_24460->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 25)
        m_24464->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 26)
        m_24468->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 27)
        m_24476->m_228->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 28)
        m_24480->m_200->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 29)
        m_24484->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 30)
        m_24488->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 31)
        m_24492->m_216->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
}

void DMSStatParametersetdlg::UpdateDataTwoColTitle(QString str)
{
    if (m_212.m_36 == 11)
        m_24416->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 12)
        m_24424->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 13)
        m_24420->m_216->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 17)
        m_24440->m_216->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 18)
        m_24444->m_216->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 19 || m_212.m_36 == 21 || m_212.m_36 == 22)
        m_24448->m_224->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 20)
        m_24452->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 23)
        m_24456->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 24)
        m_24460->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 25)
        m_24464->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 26)
        m_24468->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 27)
        m_24476->m_232->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 29)
        m_24484->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 30)
        m_24488->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    else if (m_212.m_36 == 31)
        m_24492->m_220->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
}

bool DMSStatParametersetdlg::eventFilter(QObject *obj, QEvent *e)
{
    bool ok;
    if ((e->type() == QEvent::KeyPress || e->type() == QEvent::KeyRelease) && ((QKeyEvent *)e)->key() == Qt::Key_Help) {
        ok = true;
        if (!m_24640) {
            statHelp();
            ok = true;
        }
    } else {
        ok = QObject::eventFilter(obj, e);
    }
    return ok;
}

void DMSStatParametersetdlg::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == WindowDecorationInterface::ExtraA)
        statHelp();
}

void DMSStatParametersetdlg::statHelp()
{
    DMSStatHelpdlg *dialog = new DMSStatHelpdlg(this);
    if (m_212.m_36 == 0) {
        dialog->setCaption(tr("帮助-求和"));
        dialog->m_216->setText(tr("<font color=#0000FF>求和：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;n个数x1、x1、x2、…、xn的和等于x1+x1+x2+…+xn。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.打开统计参数界面,选择一维统计中的求和选项。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.在进行求和运算时,只对数字进行运算,其它字母、汉字等不参加运算。<br>&nbsp;&nbsp;&nbsp;&nbsp;4.选择求和的计算范围，如果选择按照行列计算总体的和，则按照整体计算，否则以行列为单位单独计算。<br>&nbsp;&nbsp;&nbsp;&nbsp; 5.点击确定查看结果，选择一行时结果显示到表格区域的最后一列，选择多行时结果显示到表格区域的最后一行，选择按照行列计算总体的和时结果显示在提示框中。</b>"));
    } else if (m_212.m_36 == 1) {
        dialog->setCaption(tr("帮助-最大值"));
        dialog->m_216->setText(tr("<font color=#0000FF>最大值：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;n个数x1、x1、x2、…、xn的最大数。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.打开统计参数界面,选择一维统计中的最大值选项。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.在进行最大值运算时,只对数字进行运算,其它字母、汉字等不参加运算。<br>&nbsp;&nbsp;&nbsp;&nbsp;4.选择求最大值的计算范围，如果选择按照行列计算总体的最大值，则按照整体计算，否则以行列为单位单独计算。<br>&nbsp;&nbsp;&nbsp;&nbsp; 5.点击确定查看结果，选择一行时结果显示到表格区域的最后一列，选择多行时结果显示到表格区域的最后一行，选择按照行列计算总体的最大值时结果显示在提示框中。</b>"));
    } else if (m_212.m_36 == 2) {
        dialog->setCaption(tr("帮助-最小值"));
        dialog->m_216->setText(tr("<font color=#0000FF>最小值：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;n个数x1、x1、x2、…、xn的最小数。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.打开统计参数界面,选择一维统计中的最小值选项。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.在进行最小值运算时,只对数字进行运算,其它字母、汉字等不参加运算。<br>&nbsp;&nbsp;&nbsp;&nbsp;4.选择求最小值的计算范围，如果选择按照行列计算总体的最小值，则按照整体计算，否则以行列为单位单独计算。<br>&nbsp;&nbsp;&nbsp;&nbsp;5.点击确定查看结果，选择一行时结果显示到表格区域的最后一列，选择多行时结果显示到表格区域的最后一行，选择按照行列计算总体的最小值时结果显示在提示框中。</b>"));
    } else if (m_212.m_36 == 3) {
        dialog->setCaption(tr("帮助-平均数"));
        dialog->m_216->setText(tr("<font color=#0000FF>平均数：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;算术平均数是指在一组数据中所有数据之和再除以数据的个数，平均数=(a1+a2+…+ak)/k。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.打开统计参数界面,选择一维统计中的平均数选项。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.在进行平均数运算时,只对数字进行运算,其它字母、汉字等不参加运算。<br>&nbsp;&nbsp;&nbsp;&nbsp;4.选择求平均数的计算范围，如果选择按照行列计算总体的平均数，则按照整体计算，否则以行列为单位单独计算。<br>&nbsp;&nbsp;&nbsp;&nbsp;5.点击确定查看结果，选择一行时结果显示到表格区域的最后一列，选择多行时结果显示到表格区域的最后一行，选择按照行列计算总体的平均数时结果显示在提示框中。</b>"));
    } else if (m_212.m_36 == 4) {
        dialog->setCaption(tr("帮助-中位数"));
        dialog->m_216->setText(tr("<font color=#0000FF>中位数：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;将数据排序后，位置在最中间的数值。即将数据分成两部分，一部分大于该数值，一部分小于该数值。中位数的位置：当样本数为奇数时，中位数=(N+1)/2 ; 当样本数为偶数时，中位数为N/2与1+N/2的均值。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.打开统计参数界面,选择一维统计中的中位数选项。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.在进行中位数运算时,只对数字进行运算,其它字母、汉字等不参加运算。<br>&nbsp;&nbsp;&nbsp;&nbsp;4.选择求中位数的计算范围，如果选择按照行列计算总体的中位数，则按照整体计算，否则以行列为单位单独计算。<br>&nbsp;&nbsp;&nbsp;&nbsp;5.点击确定查看结果，选择一行时结果显示到表格区域的最后一列，选择多行时结果显示到表格区域的最后一行，选择按照行列计算总体的中位数时结果显示在提示框中。</b>"));
    } else if (m_212.m_36 == 5) {
        dialog->setCaption(tr("帮助-众数"));
        dialog->m_216->setText(tr("<font color=#0000FF>众数：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;一般来说，一组数据中，出现次数最多的数就叫这组数据的众数。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.打开统计参数界面,选择一维统计中的众数选项。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.在进行众数运算时,只对数字进行运算,其它字母、汉字等不参加运算。<br>&nbsp;&nbsp;&nbsp;&nbsp;4.选择求众数的计算范围，如果选择按照行列计算总体的众数，则按照整体计算，否则以行列为单位单独计算。<br>&nbsp;&nbsp;&nbsp;&nbsp;5.点击确定查看结果，选择一行时结果显示到表格区域的最后一列，选择多行时结果显示到表格区域的最后一行，选择按照行列计算总体的众数时结果显示在提示框中。</b>"));
    } else if (m_212.m_36 == 6) {
        dialog->setCaption(tr("帮助-方差"));
        dialog->m_216->setText(tr("<font color=#0000FF>方差：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;样本中各数据与样本平均数的差的平方和的平均数叫做样本方差,数学上一般用E{[X-E(X)]^2}来度量随机变量X与其均值E(X)即期望的偏离程度，称为X的方差。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.打开统计参数界面,选择一维统计中的方差选项。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.在进行方差运算时,只对数字进行运算,其它字母、汉字等不参加运算。<br>&nbsp;&nbsp;&nbsp;&nbsp;4.选择求方差的计算范围，如果选择按照行列计算总体的方差，则按照整体计算，否则以行列为单位单独计算。<br>&nbsp;&nbsp;&nbsp;&nbsp;5.点击确定查看结果，选择一行时结果显示到表格区域的最后一列，选择多行时结果显示到表格区域的最后一行，选择按照行列计算总体的方差时结果显示在提示框中。</b>"));
    } else if (m_212.m_36 == 7) {
        dialog->setCaption(tr("帮助-标准差"));
        dialog->m_216->setText(tr("<font color=#0000FF>标准差(一维统计)：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;样本方差的算术平方根叫做样本标准差,设X是一个随机变量，若E{[X-E(X)]^2}存在，则称E{[X-E(X)]^2}为X的方差，记为D(X)或DX。即D(X)=E{[X-E(X)]^2}，而σ(X)=D(X)^0.5（与X有相同的量纲）称为标准差或均方差。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.打开统计参数界面,选择一维统计中的标准差选项。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.在进行标准差运算时,只对数字进行运算,其它字母、汉字等不参加运算。<br>&nbsp;&nbsp;&nbsp;&nbsp;4.选择求标准差的计算范围，如果选择按照行列计算总体的标准差，则按照整体计算，否则以行列为单位单独计算。<br>&nbsp;&nbsp;&nbsp;&nbsp;5.点击确定查看结果，选择一行时结果显示到表格区域的最后一列，选择多行时结果显示到表格区域的最后一行，选择按照行列计算总体的标准差时结果显示在提示框中。</b>"));
    } else if (m_212.m_36 == 8) {
        dialog->setCaption(tr("帮助-极差"));
        dialog->m_216->setText(tr("<font color=#0000FF>极差：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;极差反映一组数据中两个极端数之间的差异情况,极差的计算公式是极差＝最大值－最小值。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.打开统计参数界面,选择一维统计中的极差选项。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.在进行极差运算时,只对数字进行运算,其它字母、汉字等不参加运算。<br>&nbsp;&nbsp;&nbsp;&nbsp;4.选择求极差的计算范围，如果选择按照行列计算总体的极差，则按照整体计算，否则以行列为单位单独计算。<br>&nbsp;&nbsp;&nbsp;&nbsp;5.点击确定查看结果，选择一行时结果显示到表格区域的最后一列，选择多行时结果显示到表格区域的最后一行，选择按照行列计算总体的极差时结果显示在提示框中。</b>"));
    } else if (m_212.m_36 == 9) {
        dialog->setCaption(tr("帮助-平方和"));
        dialog->m_216->setText(tr("<font color=#0000FF>平方和：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;n个数x1、x1、x2、…、xn的平方和等于x1^2+x1^2+x2^2+…+xn^2=n(n+1)(2n+1)/6。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.打开统计参数界面,选择一维统计中的平方和选项。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.在进行平方和运算时,只对数字进行运算,其它字母、汉字等不参加运算。<br>&nbsp;&nbsp;&nbsp;&nbsp;4.选择求平方和的计算范围，如果选择按照行列计算总体的平方和，则按照整体计算，否则以行列为单位单独计算。<br>&nbsp;&nbsp;&nbsp;&nbsp;5.点击确定查看结果，选择一行时结果显示到表格区域的最后一列，选择多行时结果显示到表格区域的最后一行，选择按照行列计算总体的平方和时结果显示在提示框中。</b>"));
    } else if (m_212.m_36 == 10) {
        dialog->setCaption(tr("帮助-样本数"));
        dialog->m_216->setText(tr("<font color=#0000FF>样本数：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;统计数据中样本数据的总数。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.打开统计参数界面,选择一维统计中的样本数选项。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.在进行样本数运算时,只对数字进行运算,其它字母、汉字等不参加运算。<br>&nbsp;&nbsp;&nbsp;&nbsp;4.选择求样本数的计算范围，如果选择按照行列计算总体的样本数，则按照整体计算，否则以行列为单位单独计算。<br>&nbsp;&nbsp;&nbsp;&nbsp;5.点击确定查看结果，选择一行时结果显示到表格区域的最后一列，选择多行时结果显示到表格区域的最后一行，选择按照行列计算总体的样本数时结果显示在提示框中。</b>"));
    } else if (m_212.m_36 == 11) {
        dialog->setCaption(tr("帮助-加权平均数"));
        dialog->m_216->setText(tr("<font color=#0000FF>加权平均数：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;若n个数中，x1出现f1次，x2出现f2次，…，xk出现fk次，那么(x1f1 + x2f2 + ... xkfk)/(f1 + f2 + ... + fk) 叫做x1，x2，…，xk的加权平均数。f1，f2，…，fk是x1，x2，…，xk的权。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择一组数据x（行、列）和次数f（行、列），次数f必须为自然数，且次数f和不能为0，数据x和次数f一一对应。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果，结果为加权平均数的值。</b>"));
    } else if (m_212.m_36 == 12) {
        dialog->setCaption(tr("帮助-求余运算"));
        dialog->m_216->setText(tr("<font color=#0000FF>求余运算：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;被除数a和除数b求余，余数c=a%b。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为自然数。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择一组被除数a（行、列）和除数b（行、列），被除数a和除数b都为自然数且一一对应。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果,结果包括商和余数，以向量的形式对应显示。</b>"));
    } else if (m_212.m_36 == 13) {
        dialog->setCaption(tr("帮助-线性回归"));
        dialog->m_216->setText(tr("<font color=#0000FF>线性回归：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;一元线性回归方程为y=kx+b,b为常数，k称为y对x的回归系数，简称回归系数。通过最小二乘估计法求常数b和回归系数k。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选中数据x取默认值复选框，数据x为从1开始和数据y个数相等的自然数，否则选择一组数据x（行、列）和数据y（行、列），数据x和数据y至少包含两个数且一一对应,选择显示残差复选框,默认为不选择。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果和图形,结果包括常数b、回归系数k和回归方程,图形为线性回归直线,如果选择了显示残差复选框,就在结果列表中显示残差计算式。</b>"));
    } else if (m_212.m_36 == 14) {
        dialog->setCaption(tr("帮助-泊松分布"));
        dialog->m_216->setText(tr("<font color=#0000FF>泊松分布：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;罕见事件的发生数为X，则X服从Piosson分布。记为：X~P(μ)。x的发生概率P(x)=((μ^x)/x!)*e^(-μ),Piosson分布的总体均数为μ,Piosson分布的均数和方差相等,μ＝σ^2。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为自然数。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择一组次数x（行、列）和输入总体均数μ，μ&gt;0且x为自然数。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果和图形,结果为x的概率Ｐ(x=k),图形为泊松分布图。</b>"));
    } else if (m_212.m_36 == 15) {
        dialog->setCaption(tr("帮助-正态分布"));
        dialog->m_216->setText(tr("<font color=#0000FF>正态分布：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;正态分布是具有两个参数μ和σ的连续型随机变量的分布，第一参数μ是遵从正态分布的随机变量的均值，第二个参数σ是此随机变量的方差，所以正态分布记作N(μ，σ)。遵从正态分布的随机变量的概率规律为取 μ邻近的值的概率大，而取离μ越远的值的概率越小；σ越小，分布越集中在μ附近，σ越大，分布越分散。正态分布的密度函数的特点是：关于μ对称，在μ处达到最大值，在正（负）无穷远处取值为0，在μ±σ处有拐点。它的形状是中间高两边低 ，图像是一条位于x轴上方的钟形曲线。当μ＝0，σ＝1时，称为标准正态分布，记为N（0，1）。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择数据x（行、列）和输入均值μ和方差σ，均值μ和方差σ不能为空且σ不能等于0。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果和图形,结果y依次以向量形式显示,图形为正态分布曲线。</b>"));
    } else if (m_212.m_36 == 16) {
        dialog->setCaption(tr("帮助-二项分布"));
        dialog->m_216->setText(tr("<font color=#0000FF>二项分布：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;若某事件概率为p，现重复试验n次，该事件发生k次的概率为:P=C(k,n)×p^k×(1-p)^(n-k).C(k,n)表示组合数，即从n个事物中拿出k个的方法数。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为自然数。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择次数k（行、列）、输入总数n和概率p,0&lt;p&lt;1,n&gt;=k，n&lt;=1000,k&lt;=1000且n、k都为自然数。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果和图形,结果P依次以向量形式显示,图形为二项分布图。</b>"));
    } else if (m_212.m_36 == 17) {
        dialog->setCaption(tr("帮助-对数回归"));
        dialog->m_216->setText(tr("<font color=#0000FF>对数回归：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;对数回归方程为y=a*ln(x)+b,b为常数，a称为y对x的回归系数。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选中数据x取默认值复选框，数据x为从1开始和数据y个数相等的自然数，否则选择一组数据x（行、列）和数据y（行、列），数据x不能相同,同时数据x大于0,数据x和数据y至少包含两个数且一一对应。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果和图形,结果包括常数b、回归系数a和对数回归方程,图形为对数回归图。</b>"));
    } else if (m_212.m_36 == 18) {
        dialog->setCaption(tr("帮助-指数回归"));
        dialog->m_216->setText(tr("<font color=#0000FF>指数回归：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;指数回归方程为y=b*(m^x)。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选中数据x取默认值复选框，数据x为从1开始和数据y个数相等的自然数，否则选择一组数据x（行、列）和数据y（行、列），数据x不能相同,同时数据y大于0,数据x和数据y至少包含两个数且一一对应。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果和图形,结果包括：系数m、系数b和指数回归方程,图形为指数回归图。</b>"));
    } else if (m_212.m_36 == 19) {
        dialog->setCaption(tr("帮助-二次回归"));
        dialog->m_216->setText(tr("<font color=#0000FF>二次回归：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;二次回归方程为y=a*x^2+b*x+c。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选中数据x取默认值复选框，数据x为从1开始和数据y个数相等的自然数，否则选择一组数据x（行、列）和数据y（行、列），数据x和数据y一一对应。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果和图形,结果包括：系数a、系数b、常数c和二次回归方程,图形为二次回归图。注意:二次回归方程存在常数项C_0和C_1,在作图时默认取C_0=C_1=1。</b>"));
    } else if (m_212.m_36 == 20) {
        dialog->setCaption(tr("帮助-幂回归"));
        dialog->m_216->setText(tr("<font color=#0000FF>幂回归：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;幂回归方程为y=b*x^m。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择一组数据x（行、列）和数据y（行、列），数据x不能相同,数据x和数据y不等于0,数据x和数据y至少包含两个数且一一对应。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果和图形,结果包括：系数m、系数b和幂回归方程,图形为幂回归图。</b>"));
    } else if (m_212.m_36 == 21) {
        dialog->setCaption(tr("帮助-三次回归"));
        dialog->m_216->setText(tr("<font color=#0000FF>三次回归：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;三次回归方程为y=a*x^3+b*x^2+c*x+d。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选中数据x取默认值复选框，数据x为从1开始和数据y个数相等的自然数，否则选择一组数据x（行、列）和数据y（行、列），数据x和数据y一一对应。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果和图形,结果包括：系数a、系数b、系数c、常数d和三次回归方程,图形为三次回归图。注意:三次回归方程存在常数项C_0、C_1和C_2,在作图时默认取C_0=C_1=c_2=1。</b>"));
    } else if (m_212.m_36 == 22) {
        dialog->setCaption(tr("帮助-四次回归"));
        dialog->m_216->setText(tr("<font color=#0000FF>四次回归：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;四次回归方程为y=a*x^４+b*x^3+c*x^2+d*x+e。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选中数据x取默认值复选框，数据x为从1开始和数据y个数相等的自然数，否则选择一组数据x（行、列）和数据y（行、列），数据x和数据y一一对应。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果和图形,结果包括：系数a、系数b、系数c、和常数e和四次回归方程,图形为四次回归图。注意:四次回归方程存在常数项C_0、C_1、C_2和C_3,在作图时默认取C_0=C_1=c_2=C_3=1。</b>"));
    } else if (m_212.m_36 == 23) {
        dialog->setCaption(tr("帮助-排列数"));
        dialog->m_216->setText(tr("<font color=#0000FF>排列：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;从n个不同的元素中，取r个不重复的元素，按次序排列，称为从n个中取r个的无重排列。排列的全体组成的集合用 P(n,r)表示。排列的个数用P(n,r)表示。当r=n时称为全排列。一般不说可重即无重。可重排列的相应记号为 P(n,r)。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为自然数。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择一组总数n（行、列）和部分r（行、列），总数n和部分r为自然数且n&gt;=r，总数n和部分r一一对应。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果,结果为排列个数P(n,r)，可以显示多组结果。</b>"));
    } else if (m_212.m_36 == 24) {
        dialog->setCaption(tr("帮助-组合数"));
        dialog->m_216->setText(tr("<font color=#0000FF>组合：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;从n个不同元素中取r个不重复的元素组成一个子集，而不考虑其元素的顺序，称为从n个中取r个的无重组合。组合的全体组成的集合用C(n,r)表示，组合的个数用C(n,r)表示，对应于可重组合有记号C(n,r)。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为自然数。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择一组总数n（行、列）和部分r（行、列），总数n和部分r为自然数且n&gt;=r，总数n和部分r一一对应。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果,结果为组合个数C(n,r)，可以显示多组结果。</b>"));
    } else if (m_212.m_36 == 25) {
        dialog->setCaption(tr("帮助-相关系数"));
        dialog->m_216->setText(tr("<font color=#0000FF>相关系数：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;设(X,Y)是二维随机变量,则称E[(X-EX)(Y-EY)]为X与Y的协方差(Covariance)记为cov(X,Y)或σ(X,Y)，即cov(X,Y)＝σ(X,Y)＝ E[(X-EX)(Y-EY)]。若σx=sqrt(DX)≠0,且σy=sqrt(DY)≠0,则称ρXY=σxy/(σx*σy)=cov(X,Y)/(sqrt(DX)*sqrt(DY)),为X,Y的相关系数。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择一组变量x（行、列）和变量y（行、列），Σ((x-x平均数)^2)≠0或Σ((y-y平均数)^2)≠0变量x和变量y一一对应,选择显示决定系数复选框,默认为不选择。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果ρXY,如果选择了显示决定系数复选框,就在结果列表中显示决定系数。</b>"));
    } else if (m_212.m_36 == 26) {
        dialog->setCaption(tr("帮助-协方差"));
        dialog->m_216->setText(tr("<font color=#0000FF>协方差：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;设(X,Y)是二维随机变量,则称E[(X-EX)(Y-EY)]为X与Y的协方差(Covariance)记为cov(X,Y)或σ(X,Y)，即cov(X,Y)＝σ(X,Y)＝ E[(X-EX)(Y-EY)]。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择一组变量x（行、列）和变量y（行、列），变量x和变量y一一对应。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果cov(X,Y)。</b>"));
    } else if (m_212.m_36 == 27) {
        dialog->setCaption(tr("帮助-混合运算"));
        dialog->m_216->setText(tr("<font color=#0000FF>混合运算：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;数据列之间进行的加、减、乘、除和次方的混合运算，默认的运算公式为：（列1+数1）+（列2+数2），符号包括：＋、－、×、÷和^。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择一组列1和列2，列1和列2一一对应，输入运算数1和数2，数1和数2必须为数字，选择运算符。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果，结果显示到表格区域的最后一列。</b>"));
    } else if (m_212.m_36 == 28) {
        dialog->setCaption(tr("帮助-盒须图"));
        dialog->m_216->setText(tr("<font color=#0000FF>盒须图：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;盒须图又称为箱形图，其绘制须使用常用的统计量，最适宜提供有关数据的位置和分散的参考，尤其在不同的母体数据时更可表现其差异。盒须图提供了一种只用5个点对数据集做简单的总结的方式。这5个点包括中点、Q1、Q3、分部状态的高位和低位。盒须图很形象的分为中心、延伸以及分部状态的全部范围。盒式图中最重要的是对相关统计点的计算,相关统计点都可以通过百分位计算方法进行实现。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择一行或一列数据对相关数据点进行计算。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看结果和图形，结果包括：最小值，最大值，中位数，第一四分位数和第三四分位数，图形为箱形盒须图。</b>"));
    } else if (m_212.m_36 == 29) {
        dialog->setCaption(tr("帮助-数学期望"));
        dialog->m_216->setText(tr("<font color=#0000FF>数学期望：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;设离散型随机变量Ｘ的分布律为P{X=xk}=Pk,k=1,2,...若级数x1*p1+x2*p2+....+xk*pk绝对收敛，则称级数x1*p1+x2*p2+....+xk*pk的和为随机变量X的数学期望，记为E(X)。即E(X)=x1*p1+x2*p2+....+xk*pk。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择一组数据x（行、列）和概率p（行、列），概率p满足0≤p≤1,数据x和概率p一一对应。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看数学期望结果。</b>"));
    } else if (m_212.m_36 == 30) {
        dialog->setCaption(tr("帮助-总体标准差"));
        dialog->m_216->setText(tr("<font color=#0000FF>总体标准差(二维统计)：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;样本方差的算术平方根叫做样本标准差,设X是一个随机变量，若E{[X-E(X)]^2}存在，则称E{[X-E(X)]^2}为X的方差，记为D(X)或DX。即D(X)=E{[X-E(X)]^2}，而σ(X)=D(X)^0.5（与X有相同的量纲）称为总体标准差或均方差。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择一组数据x（行、列）和概率p（行、列），概率p满足0≤p≤1,数据x和概率p一一对应。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定查看总体标准差结果。</b>"));
    } else if (m_212.m_36 == 31) {
        dialog->setCaption(tr("帮助-散点图"));
        dialog->m_216->setText(tr("<font color=#0000FF>散点图（残差图、坐标图）：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;散点图又称散点分布图，是以一个变量为横坐标，另一变量为纵坐标，利用散点（坐标点）的分布形态反映变量统计关系的一种图形。特点是能直观表现出影响因素和预测对象之间的总体关系趋势。优点是能通过直观醒目的图形方式反映变量间关系的变化形态，以便决定用何种数学表达方式来模拟变量之间的关系。散点图不仅可传递变量间关系类型的信息，也能反映变量间关系的明确程度。残差图是指以残差为纵坐标，以任何其他指定的量为横坐标的散点图。如在分析测试中常用的散点图是以自变量为横坐标的残差图。可用它来检查回归线的异常点。</b><br><font color=#0000FF>操作说明：</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;1.选择需要做统计的合法表格区域,表格区域中的每一项必须为数字。<br>&nbsp;&nbsp;&nbsp;&nbsp;2.选择图形类型下拉列表，选中数据x取默认值复选框，数据x为从1开始和数据y相等的自然数，数据x的设置框自动隐藏，只需要设置数据y（行、列）。否则设置一组数据x（行、列）和数据y（行、列）,数据x和数据y一一对应。<br>&nbsp;&nbsp;&nbsp;&nbsp;3.点击确定绘制（散点、残差、坐标）图。</b>"));
    } else {
        dialog->setCaption(tr("帮助-分类统计"));
        dialog->m_216->setText(tr("<div align=center><font color=#FF6600 size=5>分类统计帮助</font></div>&nbsp;&nbsp;&nbsp;&nbsp;<font color=#0000FF>统计介绍&nbsp;：</font><b>统计分为四大模块:一维统计、二维统计、随机分布和统计作图。</b><br>&nbsp;&nbsp;&nbsp;&nbsp;<font color=#0000FF>功能介绍&nbsp;：&nbsp;</font><br><b>&nbsp;&nbsp;&nbsp;&nbsp;一维统计包括&nbsp;：&nbsp;求和、最大值、最小值、平均数、中位数、众数、方差、标准差、极差、平方和和样本数。<br>&nbsp;&nbsp;&nbsp;&nbsp;二维统计包括&nbsp;：&nbsp;线性回归、对数回归、指数回归、二次回归、三次回归、四次回归、协方差、数学期望、总体标准差、相关系数、加权平均和混合运算。<br>&nbsp;&nbsp;&nbsp;&nbsp;随机分布包括&nbsp;：&nbsp;泊松分布、二项分布、正态分布。<br>&nbsp;&nbsp;&nbsp;&nbsp;统计作图包括&nbsp;：&nbsp;散点图和盒须图。</b>"));
    }
    m_24640 = true;
    if (dialog->exec(true) != 1)
        m_24640 = false;
    if (dialog)
        delete dialog;
}

DMSStatParametersetdlg::DMSStatParametersetdlg(tag_TableSelected selected, QList<tag_RowInfo> rows, QWidget *parent)
    : NMQDialog(parent, 0, true, 0, true), m_24560(selected), m_24608(rows)
{
    if (gScreenFlag == 1) {
        SPINWIDTH = 90;
        COMBOWIDTH = 170;
        SIGNCOMBOWIDTH = 70;
    } else {
        SPINWIDTH = 35;
        COMBOWIDTH = 72;
        SIGNCOMBOWIDTH = 38;
    }
    initUI();
}

void DMSStatParametersetdlg::initUI()
{
    SetCustomButtons(1);
    setFont(QFont("times", 12, 50));
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("统计参数"));
    qApp->installEventFilter(this);
    m_24640 = false;
    m_24504 = new QGridLayout(this, 6, 3, 5, 4, "MainLayout");
    m_24516 = new QGroupBox(tr("统计分类"), this);
    m_24504->addMultiCellWidget(m_24516, 0, 5, 0, 0);
    int n = 0;
    m_24508 = new QGridLayout(m_24516, 4, 1, 6, 8, "StatBoxLayout");
    QComboBox *combo = new QComboBox(false, m_24516, "OneDimensionBox");
    m_24536 = combo;
    m_24508->addWidget(combo, 0, 0);
    for (n = 0; n != 12; ++n) {
        m_24536->insertItem(tr(s_oneDimensions[n].latin1()), n);
        if (gScreenFlag == 1)
            m_24536->setFixedWidth(120);
    }
    m_24540 = new QComboBox(false, m_24516, "TwoDimensionBox");
    m_24508->addWidget(m_24540, 1, 0);
    for (n = 0; n != 11; ++n)
        m_24540->insertItem(tr(s_twoDimensions[n].latin1()), n);
    m_24544 = new QComboBox(false, m_24516, "DistributingBox");
    m_24508->addWidget(m_24544, 2, 0);
    for (n = 0; n != 4; ++n)
        m_24544->insertItem(tr(s_distributions[n].latin1()), n);
    combo = new QComboBox(false, m_24516, "ConstructBox");
    m_24548 = combo;
    m_24508->addWidget(combo, 3, 0);
    for (n = 0; n != 3; ++n)
        m_24548->insertItem(tr(s_plots[n].latin1()), n);
    m_24520 = new QGroupBox(tr("统计说明"), this);
    m_24504->addMultiCellWidget(m_24520, 0, 4, 1, 2);
    if (gScreenFlag == 1)
        m_24520->setFixedWidth(330);
    m_24512 = new QGridLayout(m_24520, 1, 1, 14, 0, "ParamterBoxLayout");
    m_24500 = new QWidgetStack(m_24520);
    m_24512->addWidget(m_24500, 0, 0);
    m_24524 = new QPushButton(tr("确定"), this);
    m_24504->addWidget(m_24524, 5, 1);
    m_24528 = new QPushButton(tr("取消"), this);
    m_24504->addWidget(m_24528, 5, 2);
    connect(m_24544, SIGNAL(highlighted( int)), this, SLOT(distributingSelected( int)));
    connect(m_24536, SIGNAL(highlighted( int)), this, SLOT(oneDimensionSelected( int)));
    connect(m_24540, SIGNAL(highlighted( int)), this, SLOT(twoDimensionSelected( int)));
    connect(m_24548, SIGNAL(highlighted( int)), this, SLOT(constructSelected( int)));
    connect(m_24524, SIGNAL(clicked()), this, SLOT(confirm()));
    connect(m_24528, SIGNAL(clicked()), this, SLOT(cancel()));
    m_24472 = new DMSStatExplainDlg(this);
    m_24416 = new DMSStatWeightedAverageDlg(this);
    m_24420 = new DMSStatLinearRegressionDlg(this);
    m_24428 = new DMSStatPoissonDlg(this);
    m_24432 = new DMSStatNormalDlg(this);
    m_24424 = new DMSStatModuleDlg(this);
    m_24436 = new DMSStatBinomialDlg(this);
    m_24440 = new DMSStatlogarithmRegressionDlg(this);
    m_24444 = new DMSStatExponentRegressionDlg(this);
    m_24448 = new DMSStatMultinomialRegressionDlg(this);
    m_24452 = new DMSStatPowerRegressionDlg(this);
    m_24456 = new DMSStatPermDlg(this);
    m_24460 = new DMSStatCombDlg(this);
    m_24464 = new DMSStatCorrelationDlg(this);
    m_24468 = new DMSStatCovarianceDlg(this);
    m_24476 = new DMSStatOperationDlg(this);
    m_24480 = new DMSStatBoxWhiskerDlg(this);
    m_24484 = new DMSStatExpectationDlg(this);
    m_24488 = new DMSStatCollectivityDlg(this);
    m_24492 = new DMSStatDispersePointDlg(this);
    m_24496 = new DMSStatOneDimensionDlg(this);
    hideFrame();
    initSpinBox();
    showFrame();
}

DMSStatWeightedAverageDlg::DMSStatWeightedAverageDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatWeightedAverageDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "AverageLayout");
    m_192 = new QComboBox(false, this, "DataBox");
    m_192->insertItem(tr("数据X取行"), 0);
    m_192->insertItem(tr("数据X取列"), 1);
    m_188->addWidget(m_192, 0, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataSpin");
    int n = SPINWIDTH;
    m_200 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_200, 0, 1);
    m_208 = new QLineEdit(this);
    m_188->addWidget(m_208, 0, 2);
    m_208->setReadOnly(true);
    m_196 = new QComboBox(false, this, "TimeBox");
    m_196->insertItem(tr("次数f取行"), 0);
    m_196->insertItem(tr("次数f取列"), 1);
    m_188->addWidget(m_196, 1, 0);
    statSpinBox = new DMSStatSpinBox(this, "TimeSpin");
    n = SPINWIDTH;
    m_204 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_204, 1, 1);
    m_212 = new QLineEdit(this);
    m_188->addWidget(m_212, 1, 2);
    m_212->setReadOnly(true);
    connect(m_192, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_200, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_196, SIGNAL(highlighted( int)), parent(), SLOT(dataTwoSelected( int)));
    connect(m_204, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
}

DMSStatLinearRegressionDlg::DMSStatLinearRegressionDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatLinearRegressionDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "LinearLayout");
    m_192 = new QCheckBox(tr("数据x取默认值(1,2,3..)"), this);
    m_188->addMultiCellWidget(m_192, 0, 0, 0, 2);
    m_196 = new QComboBox(false, this, "DataXbox");
    m_196->insertItem(tr("数据x取行"), 0);
    m_196->insertItem(tr("数据x取列"), 1);
    m_188->addWidget(m_196, 1, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_204 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_204, 1, 1);
    m_212 = new QLineEdit(this);
    m_188->addWidget(m_212, 1, 2);
    m_212->setReadOnly(true);
    m_200 = new QComboBox(false, this, "DataYbox");
    m_200->insertItem(tr("数据y取行"), 0);
    m_200->insertItem(tr("数据y取列"), 1);
    m_188->addWidget(m_200, 2, 0);
    statSpinBox = new DMSStatSpinBox(this, "DataYSpin");
    n = SPINWIDTH;
    m_208 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_208, 2, 1);
    m_216 = new QLineEdit(this);
    m_188->addWidget(m_216, 2, 2);
    m_216->setReadOnly(true);
    m_220 = new QCheckBox(tr("显示残差方程"), this);
    m_188->addWidget(m_220, 3, 0);
    connect(m_196, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_204, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_200, SIGNAL(highlighted( int)), parent(), SLOT(dataTwoSelected( int)));
    connect(m_208, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
    connect(m_192, SIGNAL(toggled(bool)), parent(), SLOT(getCheckChange(bool)));
}

DMSStatModuleDlg::DMSStatModuleDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatModuleDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "ModuleLayout");
    m_192 = new QComboBox(false, this, "DataXbox");
    m_192->insertItem(tr("被除数a取行"), 0);
    m_192->insertItem(tr("被除数a取列"), 1);
    m_188->addWidget(m_192, 0, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_200 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_200, 0, 1);
    m_208 = new QLineEdit(this);
    m_188->addWidget(m_208, 0, 2);
    m_208->setReadOnly(true);
    m_196 = new QComboBox(false, this, "DataYbox");
    m_196->insertItem(tr("除数b取行"), 0);
    m_196->insertItem(tr("除数b取列"), 1);
    m_188->addWidget(m_196, 1, 0);
    statSpinBox = new DMSStatSpinBox(this, "DataYSpin");
    n = SPINWIDTH;
    m_204 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_204, 1, 1);
    m_212 = new QLineEdit(this);
    m_188->addWidget(m_212, 1, 2);
    m_212->setReadOnly(true);
    connect(m_192, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_200, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_196, SIGNAL(highlighted( int)), parent(), SLOT(dataTwoSelected( int)));
    connect(m_204, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
}

DMSStatPoissonDlg::DMSStatPoissonDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatPoissonDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "PoissonLayout");
    m_192 = new QLabel(tr("总体均数μ"), this);
    m_188->addWidget(m_192, 0, 0);
    m_196 = new QLineEdit(this);
    m_196->setDefInputMethods(543, 2);
    m_188->addMultiCellWidget(m_196, 0, 0, 1, 2);
    m_200 = new QComboBox(false, this, "DataXbox");
    m_200->insertItem(tr("次数x取行"), 0);
    m_200->insertItem(tr("次数x取列"), 1);
    m_188->addWidget(m_200, 1, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_204 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_204, 1, 1);
    m_208 = new QLineEdit(this);
    m_188->addWidget(m_208, 1, 2);
    m_208->setReadOnly(true);
    connect(m_200, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_204, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
}

DMSStatNormalDlg::DMSStatNormalDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatNormalDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "PoissonLayout");
    m_192 = new QComboBox(false, this, "DataXbox");
    m_192->insertItem(tr("数据x取行"), 0);
    m_192->insertItem(tr("数据x取列"), 1);
    m_188->addWidget(m_192, 2, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_196 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_196, 2, 1);
    m_200 = new QLineEdit(this);
    m_188->addWidget(m_200, 2, 2);
    m_200->setReadOnly(true);
    m_204 = new QLabel(tr("均值μ为"), this);
    m_188->addWidget(m_204, 0, 0);
    m_212 = new QLineEdit(this);
    m_212->setDefInputMethods(543, 2);
    m_188->addMultiCellWidget(m_212, 0, 0, 1, 2);
#ifdef NOAH_HOST_PORT
    m_208 = new QLabel(tr("标准差σ为"), this);
#else
    m_208 = new QLabel(tr("方差σ为"), this);
#endif
    m_188->addWidget(m_208, 1, 0);
    m_216 = new QLineEdit(this);
    m_216->setDefInputMethods(543, 2);
    m_188->addMultiCellWidget(m_216, 1, 1, 1, 2);
    connect(m_192, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_196, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
}

DMSStatBinomialDlg::DMSStatBinomialDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatBinomialDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "BinomialLayout");
    m_204 = new QLabel(tr("发生概率p"), this);
    m_188->addWidget(m_204, 0, 0);
    m_212 = new QLineEdit(this);
    m_212->setDefInputMethods(543, 2);
    m_188->addMultiCellWidget(m_212, 0, 0, 1, 2);
    m_208 = new QLabel(tr("试验次数n"), this);
    m_188->addWidget(m_208, 1, 0);
    m_216 = new QLineEdit(this);
    m_216->setDefInputMethods(543, 2);
    m_188->addMultiCellWidget(m_216, 1, 1, 1, 2);
    m_192 = new QComboBox(false, this, "DataXbox");
    m_192->insertItem(tr("次数k取行"), 0);
    m_192->insertItem(tr("次数k取列"), 1);
    m_188->addWidget(m_192, 2, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_196 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_196, 2, 1);
    m_200 = new QLineEdit(this);
    m_188->addWidget(m_200, 2, 2);
    m_200->setReadOnly(true);
    connect(m_192, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_196, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
}

DMSStatlogarithmRegressionDlg::DMSStatlogarithmRegressionDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatlogarithmRegressionDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "logarithmLayout");
    m_192 = new QCheckBox(tr("数据x取默认值(1,2,3..)"), this);
    m_188->addMultiCellWidget(m_192, 0, 0, 0, 2);
    m_196 = new QComboBox(false, this, "DataXbox");
    m_196->insertItem(tr("数据x取行"), 0);
    m_196->insertItem(tr("数据x取列"), 1);
    m_188->addWidget(m_196, 1, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_204 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_204, 1, 1);
    m_212 = new QLineEdit(this);
    m_188->addWidget(m_212, 1, 2);
    m_212->setReadOnly(true);
    m_200 = new QComboBox(false, this, "DataYbox");
    m_200->insertItem(tr("数据y取行"), 0);
    m_200->insertItem(tr("数据y取列"), 1);
    m_188->addWidget(m_200, 2, 0);
    statSpinBox = new DMSStatSpinBox(this, "DataYSpin");
    n = SPINWIDTH;
    m_208 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_208, 2, 1);
    m_216 = new QLineEdit(this);
    m_188->addWidget(m_216, 2, 2);
    m_216->setReadOnly(true);
    connect(m_196, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_204, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_200, SIGNAL(highlighted( int)), parent(), SLOT(dataTwoSelected( int)));
    connect(m_208, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
    connect(m_192, SIGNAL(toggled(bool)), parent(), SLOT(getCheckChange(bool)));
}

DMSStatExponentRegressionDlg::DMSStatExponentRegressionDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatExponentRegressionDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "ExponentLayout");
    m_192 = new QCheckBox(tr("数据x取默认值(1,2,3..)"), this);
    m_188->addMultiCellWidget(m_192, 0, 0, 0, 2);
    m_196 = new QComboBox(false, this, "DataXbox");
    m_196->insertItem(tr("数据x取行"), 0);
    m_196->insertItem(tr("数据x取列"), 1);
    m_188->addWidget(m_196, 1, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_204 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_204, 1, 1);
    m_212 = new QLineEdit(this);
    m_188->addWidget(m_212, 1, 2);
    m_212->setReadOnly(true);
    m_200 = new QComboBox(false, this, "DataYbox");
    m_200->insertItem(tr("数据y取行"), 0);
    m_200->insertItem(tr("数据y取列"), 1);
    m_188->addWidget(m_200, 2, 0);
    statSpinBox = new DMSStatSpinBox(this, "DataYSpin");
    n = SPINWIDTH;
    m_208 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_208, 2, 1);
    m_216 = new QLineEdit(this);
    m_188->addWidget(m_216, 2, 2);
    m_216->setReadOnly(true);
    connect(m_196, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_204, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_200, SIGNAL(highlighted( int)), parent(), SLOT(dataTwoSelected( int)));
    connect(m_208, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
    connect(m_192, SIGNAL(toggled(bool)), parent(), SLOT(getCheckChange(bool)));
}

DMSStatMultinomialRegressionDlg::DMSStatMultinomialRegressionDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatMultinomialRegressionDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "MultinomialLayout");
    m_196 = new QLabel(tr("选择回归类型"), this);
    m_188->addWidget(m_196, 0, 0);
    m_200 = new QComboBox(false, this, "DataXbox");
    m_200->insertItem(tr("二次回归"), 0);
    m_200->insertItem(tr("三次回归"), 1);
    m_200->insertItem(tr("四次回归"), 2);
    m_200->setFixedWidth(COMBOWIDTH);
    m_188->addMultiCellWidget(m_200, 0, 0, 1, 2);
    m_192 = new QCheckBox(tr("数据x取默认值(1,2,3..)"), this);
    m_188->addMultiCellWidget(m_192, 1, 1, 0, 2);
    m_204 = new QComboBox(false, this, "DataXbox");
    m_204->insertItem(tr("数据x取行"), 0);
    m_204->insertItem(tr("数据x取列"), 1);
    m_188->addWidget(m_204, 2, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_212 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_212, 2, 1);
    m_220 = new QLineEdit(this);
    m_188->addWidget(m_220, 2, 2);
    m_220->setReadOnly(true);
    m_208 = new QComboBox(false, this, "DataYbox");
    m_208->insertItem(tr("数据y取行"), 0);
    m_208->insertItem(tr("数据y取列"), 1);
    m_188->addWidget(m_208, 3, 0);
    statSpinBox = new DMSStatSpinBox(this, "DataYSpin");
    n = SPINWIDTH;
    m_216 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_216, 3, 1);
    m_224 = new QLineEdit(this);
    m_188->addWidget(m_224, 3, 2);
    m_224->setReadOnly(true);
    connect(m_200, SIGNAL(highlighted( int)), parent(), SLOT(timeSelected( int)));
    connect(m_204, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_212, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_208, SIGNAL(highlighted( int)), parent(), SLOT(dataTwoSelected( int)));
    connect(m_216, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
    connect(m_192, SIGNAL(toggled(bool)), parent(), SLOT(getCheckChange(bool)));
}

DMSStatPowerRegressionDlg::DMSStatPowerRegressionDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatPowerRegressionDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "MultinomialLayout");
    m_192 = new QComboBox(false, this, "DataXbox");
    m_192->insertItem(tr("数据x取行"), 0);
    m_192->insertItem(tr("数据x取列"), 1);
    m_188->addWidget(m_192, 0, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_200 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_200, 0, 1);
    m_208 = new QLineEdit(this);
    m_188->addWidget(m_208, 0, 2);
    m_208->setReadOnly(true);
    m_196 = new QComboBox(false, this, "DataYbox");
    m_196->insertItem(tr("数据y取行"), 0);
    m_196->insertItem(tr("数据y取列"), 1);
    m_188->addWidget(m_196, 1, 0);
    statSpinBox = new DMSStatSpinBox(this, "DataYSpin");
    n = SPINWIDTH;
    m_204 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_204, 1, 1);
    m_212 = new QLineEdit(this);
    m_188->addWidget(m_212, 1, 2);
    m_212->setReadOnly(true);
    connect(m_192, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_200, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_196, SIGNAL(highlighted( int)), parent(), SLOT(dataTwoSelected( int)));
    connect(m_204, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
}

DMSStatPermDlg::DMSStatPermDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatPermDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "PermLayout");
    m_192 = new QComboBox(false, this, "DataXbox");
    m_192->insertItem(tr("总数行n"), 0);
    m_192->insertItem(tr("总数列n"), 1);
    m_188->addWidget(m_192, 0, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_200 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_200, 0, 1);
    m_208 = new QLineEdit(this);
    m_188->addWidget(m_208, 0, 2);
    m_208->setReadOnly(true);
    m_196 = new QComboBox(false, this, "DataYbox");
    m_196->insertItem(tr("部分行r"), 0);
    m_196->insertItem(tr("部分列r"), 1);
    m_188->addWidget(m_196, 1, 0);
    statSpinBox = new DMSStatSpinBox(this, "DataYSpin");
    n = SPINWIDTH;
    m_204 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_204, 1, 1);
    m_212 = new QLineEdit(this);
    m_188->addWidget(m_212, 1, 2);
    m_212->setReadOnly(true);
    connect(m_192, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_200, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_196, SIGNAL(highlighted( int)), parent(), SLOT(dataTwoSelected( int)));
    connect(m_204, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
}

DMSStatCombDlg::DMSStatCombDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatCombDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "CombLayout");
    m_192 = new QComboBox(false, this, "DataXbox");
    m_192->insertItem(tr("总数行n"), 0);
    m_192->insertItem(tr("总数列n"), 1);
    m_188->addWidget(m_192, 0, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_200 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_200, 0, 1);
    m_208 = new QLineEdit(this);
    m_188->addWidget(m_208, 0, 2);
    m_208->setReadOnly(true);
    m_196 = new QComboBox(false, this, "DataYbox");
    m_196->insertItem(tr("部分行r"), 0);
    m_196->insertItem(tr("部分列r"), 1);
    m_188->addWidget(m_196, 1, 0);
    statSpinBox = new DMSStatSpinBox(this, "DataYSpin");
    n = SPINWIDTH;
    m_204 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_204, 1, 1);
    m_212 = new QLineEdit(this);
    m_188->addWidget(m_212, 1, 2);
    m_212->setReadOnly(true);
    connect(m_192, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_200, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_196, SIGNAL(highlighted( int)), parent(), SLOT(dataTwoSelected( int)));
    connect(m_204, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
}

DMSStatCorrelationDlg::DMSStatCorrelationDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatCorrelationDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "CorrelationLayout");
    m_192 = new QComboBox(false, this, "DataXbox");
    m_192->insertItem(tr("变量x取行"), 0);
    m_192->insertItem(tr("变量x取列"), 1);
    m_188->addWidget(m_192, 0, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_200 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_200, 0, 1);
    m_208 = new QLineEdit(this);
    m_188->addWidget(m_208, 0, 2);
    m_208->setReadOnly(true);
    m_196 = new QComboBox(false, this, "DataYbox");
    m_196->insertItem(tr("变量y取行"), 0);
    m_196->insertItem(tr("变量y取列"), 1);
    m_188->addWidget(m_196, 1, 0);
    statSpinBox = new DMSStatSpinBox(this, "DataYSpin");
    n = SPINWIDTH;
    m_204 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_204, 1, 1);
    m_212 = new QLineEdit(this);
    m_188->addWidget(m_212, 1, 2);
    m_212->setReadOnly(true);
    m_216 = new QCheckBox(tr("显示决定系数"), this);
    m_188->addMultiCellWidget(m_216, 2, 2, 0, 1);
    connect(m_192, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_200, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_196, SIGNAL(highlighted( int)), parent(), SLOT(dataTwoSelected( int)));
    connect(m_204, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
}

DMSStatCovarianceDlg::DMSStatCovarianceDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatCovarianceDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "CovarianceLayout");
    m_192 = new QComboBox(false, this, "DataXbox");
    m_192->insertItem(tr("变量x取行"), 0);
    m_192->insertItem(tr("变量x取列"), 1);
    m_188->addWidget(m_192, 0, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_200 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_200, 0, 1);
    m_208 = new QLineEdit(this);
    m_188->addWidget(m_208, 0, 2);
    m_208->setReadOnly(true);
    m_196 = new QComboBox(false, this, "DataYbox");
    m_196->insertItem(tr("变量y取行"), 0);
    m_196->insertItem(tr("变量y取列"), 1);
    m_188->addWidget(m_196, 1, 0);
    statSpinBox = new DMSStatSpinBox(this, "DataYSpin");
    n = SPINWIDTH;
    m_204 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_204, 1, 1);
    m_212 = new QLineEdit(this);
    m_188->addWidget(m_212, 1, 2);
    m_212->setReadOnly(true);
    connect(m_192, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_200, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_196, SIGNAL(highlighted( int)), parent(), SLOT(dataTwoSelected( int)));
    connect(m_204, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
}

DMSStatExpectationDlg::DMSStatExpectationDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatExpectationDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "ExpectationLayout");
    m_192 = new QComboBox(false, this, "DataXbox");
    m_192->insertItem(tr("数据x取行"), 0);
    m_192->insertItem(tr("数据x取列"), 1);
    m_188->addWidget(m_192, 0, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_200 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_200, 0, 1);
    m_208 = new QLineEdit(this);
    m_188->addWidget(m_208, 0, 2);
    m_208->setReadOnly(true);
    m_196 = new QComboBox(false, this, "DataYbox");
    m_196->insertItem(tr("概率p取行"), 0);
    m_196->insertItem(tr("概率p取列"), 1);
    m_188->addWidget(m_196, 1, 0);
    statSpinBox = new DMSStatSpinBox(this, "DataYSpin");
    n = SPINWIDTH;
    m_204 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_204, 1, 1);
    m_212 = new QLineEdit(this);
    m_188->addWidget(m_212, 1, 2);
    m_212->setReadOnly(true);
    connect(m_192, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_200, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_196, SIGNAL(highlighted( int)), parent(), SLOT(dataTwoSelected( int)));
    connect(m_204, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
}

DMSStatCollectivityDlg::DMSStatCollectivityDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatCollectivityDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "CollectivityLayout");
    m_192 = new QComboBox(false, this, "DataXbox");
    m_192->insertItem(tr("数据x取行"), 0);
    m_192->insertItem(tr("数据x取列"), 1);
    m_188->addWidget(m_192, 0, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_200 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_200, 0, 1);
    m_208 = new QLineEdit(this);
    m_188->addWidget(m_208, 0, 2);
    m_208->setReadOnly(true);
    m_196 = new QComboBox(false, this, "DataYbox");
    m_196->insertItem(tr("概率p取行"), 0);
    m_196->insertItem(tr("概率p取列"), 1);
    m_188->addWidget(m_196, 1, 0);
    statSpinBox = new DMSStatSpinBox(this, "DataYSpin");
    n = SPINWIDTH;
    m_204 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_204, 1, 1);
    m_212 = new QLineEdit(this);
    m_188->addWidget(m_212, 1, 2);
    m_212->setReadOnly(true);
    connect(m_192, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_200, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_196, SIGNAL(highlighted( int)), parent(), SLOT(dataTwoSelected( int)));
    connect(m_204, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
}

DMSStatOperationDlg::DMSStatOperationDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatOperationDlg::InitUI()
{
    m_188 = new QGridLayout(this, 4, 4, 5, 5, "OperationLayout");
    m_200 = new QLabel(tr("列1"), this);
    m_188->addWidget(m_200, 0, 0);
    m_236 = new DMSStatSpinBox(this, "DataXSpin");
    m_188->addWidget(m_236, 0, 1);
    m_228 = new QLineEdit(this);
    m_188->addWidget(m_228, 0, 2);
    m_228->setReadOnly(true);
    m_208 = new QComboBox(false, this, "DataXbox");
    m_208->insertItem(tr("＋"), 0);
    m_208->insertItem(tr("－"), 1);
    m_208->insertItem(tr("×"), 2);
    m_208->insertItem(tr("÷"), 3);
    m_208->insertItem(tr("^"), 4);
    m_188->addWidget(m_208, 0, 3);
    m_208->setFixedWidth(SIGNCOMBOWIDTH);
    m_192 = new QLabel(tr("数1"), this);
    m_188->addWidget(m_192, 1, 0);
    m_220 = new QLineEdit(this);
    m_220->setDefInputMethods(543, 2);
    m_188->addWidget(m_220, 1, 1);
    m_216 = new QComboBox(false, this, "Databox");
    m_216->insertItem(tr("＋"), 0);
    m_216->insertItem(tr("－"), 1);
    m_216->insertItem(tr("×"), 2);
    m_216->insertItem(tr("÷"), 3);
    m_216->insertItem(tr("^"), 4);
    m_188->addWidget(m_216, 1, 2);
    m_216->setFixedWidth(SIGNCOMBOWIDTH);
    m_204 = new QLabel(tr("列2"), this);
    m_188->addWidget(m_204, 2, 0);
    m_240 = new DMSStatSpinBox(this, "DataYSpin");
    m_188->addWidget(m_240, 2, 1);
    m_232 = new QLineEdit(this);
    m_188->addWidget(m_232, 2, 2);
    m_232->setReadOnly(true);
    m_212 = new QComboBox(false, this, "DataYbox");
    m_212->insertItem(tr("＋"), 0);
    m_212->insertItem(tr("－"), 1);
    m_212->insertItem(tr("×"), 2);
    m_212->insertItem(tr("÷"), 3);
    m_212->insertItem(tr("^"), 4);
    m_188->addWidget(m_212, 2, 3);
    m_212->setFixedWidth(SIGNCOMBOWIDTH);
    m_196 = new QLabel(tr("数2"), this);
    m_188->addWidget(m_196, 3, 0);
    m_224 = new QLineEdit(this);
    m_224->setDefInputMethods(543, 2);
    m_188->addWidget(m_224, 3, 1);
    connect(m_208, SIGNAL(highlighted( int)), parent(), SLOT(signOneSelected( int)));
    connect(m_212, SIGNAL(highlighted( int)), parent(), SLOT(signTwoSelected( int)));
    connect(m_216, SIGNAL(highlighted( int)), parent(), SLOT(signSelected( int)));
    connect(m_236, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_240, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
}

DMSStatExplainDlg::DMSStatExplainDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatExplainDlg::InitUI()
{
    m_188 = new QGridLayout(this, 1, 1, 5, 5, "ExplainLayout");
    m_192 = new QLabel(tr("1.在进行统计操作之前必须选择合法表格区域。<br><br>2.选择左侧的统计分类中的一种统计方法进行参数设置。<br><br>3.操作不清楚，请查看帮助。"), this);
    m_188->addWidget(m_192, 0, 0);
}

DMSStatOneDimensionDlg::DMSStatOneDimensionDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatOneDimensionDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 1, 5, 5, "OneDimensionLayout");
    m_192 = new QCheckBox(tr("按照行列同时计算总体"), this);
    m_188->addWidget(m_192, 0, 0);
}

DMSStatBoxWhiskerDlg::DMSStatBoxWhiskerDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatBoxWhiskerDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "BoxWhiskerLayout");
    m_192 = new QComboBox(false, this, "DataXbox");
    m_192->insertItem(tr("数据X取行"), 0);
    m_192->insertItem(tr("数据X取列"), 1);
    m_188->addWidget(m_192, 0, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_196 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_196, 0, 1);
    m_200 = new QLineEdit(this);
    m_188->addWidget(m_200, 0, 2);
    m_200->setReadOnly(true);
    connect(m_192, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_196, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
}

DMSStatDispersePointDlg::DMSStatDispersePointDlg(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    InitUI();
}

void DMSStatDispersePointDlg::InitUI()
{
    m_188 = new QGridLayout(this, 5, 3, 5, 5, "DispersePointLayout");
    m_192 = new QLabel(tr("选择图形类型"), this);
    m_188->addWidget(m_192, 0, 0);
    m_196 = new QComboBox(false, this, "Databox");
    m_196->insertItem(tr("散点图"), 0);
    m_196->insertItem(tr("残差图"), 1);
    m_196->insertItem(tr("坐标图"), 2);
    m_188->addMultiCellWidget(m_196, 0, 0, 1, 2);
    m_224 = new QCheckBox(tr("数据x取默认值(1,2,3..)"), this);
    m_188->addMultiCellWidget(m_224, 1, 1, 0, 2);
    m_200 = new QComboBox(false, this, "DataXbox");
    m_200->insertItem(tr("数据x取行"), 0);
    m_200->insertItem(tr("数据x取列"), 1);
    m_188->addWidget(m_200, 2, 0);
    DMSStatSpinBox *statSpinBox = new DMSStatSpinBox(this, "DataXSpin");
    int n = SPINWIDTH;
    m_208 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_208, 2, 1);
    m_216 = new QLineEdit(this);
    m_188->addWidget(m_216, 2, 2);
    m_216->setReadOnly(true);
    m_204 = new QComboBox(false, this, "DataYbox");
    m_204->insertItem(tr("数据y取行"), 0);
    m_204->insertItem(tr("数据y取列"), 1);
    m_188->addWidget(m_204, 3, 0);
    statSpinBox = new DMSStatSpinBox(this, "DataYSpin");
    n = SPINWIDTH;
    m_212 = statSpinBox;
    statSpinBox->setFixedWidth(n);
    m_188->addWidget(m_212, 3, 1);
    m_220 = new QLineEdit(this);
    m_188->addWidget(m_220, 3, 2);
    m_220->setReadOnly(true);
    connect(m_196, SIGNAL(highlighted( int)), parent(), SLOT(typeSelected( int)));
    connect(m_200, SIGNAL(highlighted( int)), parent(), SLOT(dataOneSelected( int)));
    connect(m_208, SIGNAL(valueChanged( int )), parent(), SLOT(dataOneCurrentColChange(int)));
    connect(m_204, SIGNAL(highlighted( int)), parent(), SLOT(dataTwoSelected( int)));
    connect(m_212, SIGNAL(valueChanged( int )), parent(), SLOT(dataTwoCurrentColChange(int)));
    connect(m_224, SIGNAL(toggled(bool)), parent(), SLOT(getCheckChange(bool)));
}

void DMSStatParametersetdlg::hideFrame()
{
    m_24472->hide();
    m_24416->hide();
    m_24424->hide();
    m_24420->hide();
    m_24428->hide();
    m_24432->hide();
    m_24436->hide();
    m_24440->hide();
    m_24444->hide();
    m_24448->hide();
    m_24452->hide();
    m_24456->hide();
    m_24460->hide();
    m_24464->hide();
    m_24468->hide();
    m_24476->hide();
    m_24480->hide();
    m_24484->hide();
    m_24488->hide();
    m_24492->hide();
    m_24496->hide();
    m_24500->removeWidget(m_24472);
    m_24500->removeWidget(m_24416);
    m_24500->removeWidget(m_24424);
    m_24500->removeWidget(m_24420);
    m_24500->removeWidget(m_24428);
    m_24500->removeWidget(m_24432);
    m_24500->removeWidget(m_24436);
    m_24500->removeWidget(m_24440);
    m_24500->removeWidget(m_24444);
    m_24500->removeWidget(m_24448);
    m_24500->removeWidget(m_24452);
    m_24500->removeWidget(m_24456);
    m_24500->removeWidget(m_24460);
    m_24500->removeWidget(m_24464);
    m_24500->removeWidget(m_24468);
    m_24500->removeWidget(m_24476);
    m_24500->removeWidget(m_24480);
    m_24500->removeWidget(m_24484);
    m_24500->removeWidget(m_24488);
    m_24500->removeWidget(m_24492);
    m_24500->removeWidget(m_24496);
    m_212.m_0 = 0;
    m_212.m_4 = 0;
    m_212.m_8 = 0;
    m_212.m_12 = 0;
    m_24520->setTitle(tr("参数设置"));
}

void DMSStatParametersetdlg::showFrame()
{
    m_24472->show();
    m_24500->addWidget(m_24472, 14);
    m_24500->raiseWidget(m_24472);
    m_24520->setTitle(tr("统计说明"));
}

void DMSStatParametersetdlg::initSpinBox()
{
    m_24416->m_192->setCurrentItem(0);
    m_24416->m_196->setCurrentItem(0);
    m_24416->m_200->setValue(m_24560.topRow);
    m_24416->m_204->setValue(m_24560.topRow);
    m_24416->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24416->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24416->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24416->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24420->m_196->setCurrentItem(0);
    m_24420->m_200->setCurrentItem(0);
    m_24420->m_204->setValue(m_24560.topRow);
    m_24420->m_208->setValue(m_24560.topRow);
    m_24420->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24420->m_208->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24420->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24420->m_216->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24428->m_200->setCurrentItem(0);
    m_24428->m_204->setValue(m_24560.topRow);
    m_24428->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24428->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24432->m_192->setCurrentItem(0);
    m_24432->m_196->setValue(m_24560.topRow);
    m_24432->m_196->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24432->m_200->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24424->m_192->setCurrentItem(0);
    m_24424->m_196->setCurrentItem(0);
    m_24424->m_200->setValue(m_24560.topRow);
    m_24424->m_204->setValue(m_24560.topRow);
    m_24424->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24424->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24424->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24424->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24436->m_192->setCurrentItem(0);
    m_24436->m_196->setValue(m_24560.topRow);
    m_24436->m_196->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24436->m_200->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24440->m_196->setCurrentItem(0);
    m_24440->m_200->setCurrentItem(0);
    m_24440->m_204->setValue(m_24560.topRow);
    m_24440->m_208->setValue(m_24560.topRow);
    m_24440->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24440->m_208->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24440->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24440->m_216->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24444->m_196->setCurrentItem(0);
    m_24444->m_200->setCurrentItem(0);
    m_24444->m_204->setValue(m_24560.topRow);
    m_24444->m_208->setValue(m_24560.topRow);
    m_24444->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24444->m_208->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24444->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24444->m_216->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24448->m_204->setCurrentItem(0);
    m_24448->m_208->setCurrentItem(0);
    m_24448->m_212->setValue(m_24560.topRow);
    m_24448->m_216->setValue(m_24560.topRow);
    m_24448->m_212->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24448->m_216->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24448->m_220->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24448->m_224->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24452->m_192->setCurrentItem(0);
    m_24452->m_196->setCurrentItem(0);
    m_24452->m_200->setValue(m_24560.topRow);
    m_24452->m_204->setValue(m_24560.topRow);
    m_24452->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24452->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24452->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24452->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24456->m_192->setCurrentItem(0);
    m_24456->m_196->setCurrentItem(0);
    m_24456->m_200->setValue(m_24560.topRow);
    m_24456->m_204->setValue(m_24560.topRow);
    m_24456->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24456->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24456->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24456->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24460->m_192->setCurrentItem(0);
    m_24460->m_196->setCurrentItem(0);
    m_24460->m_200->setValue(m_24560.topRow);
    m_24460->m_204->setValue(m_24560.topRow);
    m_24460->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24460->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24460->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24460->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24464->m_192->setCurrentItem(0);
    m_24464->m_196->setCurrentItem(0);
    m_24464->m_200->setValue(m_24560.topRow);
    m_24464->m_204->setValue(m_24560.topRow);
    m_24464->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24464->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24464->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24464->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24468->m_192->setCurrentItem(0);
    m_24468->m_196->setCurrentItem(0);
    m_24468->m_200->setValue(m_24560.topRow);
    m_24468->m_204->setValue(m_24560.topRow);
    m_24468->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24468->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24468->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24468->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24480->m_192->setCurrentItem(0);
    m_24480->m_196->setValue(m_24560.topRow);
    m_24480->m_196->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24480->m_200->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24484->m_192->setCurrentItem(0);
    m_24484->m_196->setCurrentItem(0);
    m_24484->m_200->setValue(m_24560.topRow);
    m_24484->m_204->setValue(m_24560.topRow);
    m_24484->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24484->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24484->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24484->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24488->m_192->setCurrentItem(0);
    m_24488->m_196->setCurrentItem(0);
    m_24488->m_200->setValue(m_24560.topRow);
    m_24488->m_204->setValue(m_24560.topRow);
    m_24488->m_200->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24488->m_204->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24488->m_208->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24488->m_212->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24492->m_200->setCurrentItem(0);
    m_24492->m_204->setCurrentItem(0);
    m_24492->m_208->setValue(m_24560.topRow);
    m_24492->m_212->setValue(m_24560.topRow);
    m_24492->m_208->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24492->m_212->setRange(m_24560.topRow, m_24560.bottomRow);
    m_24492->m_216->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
    m_24492->m_220->setText(QTextCodec::codecForName("GBK")->toUnicode(m_24608.at(m_24560.topRow)->label.latin1()));
}

DMSStatDispersePointDlg::~DMSStatDispersePointDlg()
{
}

DMSStatNormalDlg::~DMSStatNormalDlg()
{
}

DMSStatBinomialDlg::~DMSStatBinomialDlg()
{
}

DMSStatlogarithmRegressionDlg::~DMSStatlogarithmRegressionDlg()
{
}

DMSStatExponentRegressionDlg::~DMSStatExponentRegressionDlg()
{
}

DMSStatMultinomialRegressionDlg::~DMSStatMultinomialRegressionDlg()
{
}

DMSStatWeightedAverageDlg::~DMSStatWeightedAverageDlg()
{
}

DMSStatLinearRegressionDlg::~DMSStatLinearRegressionDlg()
{
}

DMSStatModuleDlg::~DMSStatModuleDlg()
{
}

DMSStatPoissonDlg::~DMSStatPoissonDlg()
{
}

DMSStatPowerRegressionDlg::~DMSStatPowerRegressionDlg()
{
}

DMSStatPermDlg::~DMSStatPermDlg()
{
}

DMSStatCombDlg::~DMSStatCombDlg()
{
}

DMSStatCorrelationDlg::~DMSStatCorrelationDlg()
{
}

DMSStatCovarianceDlg::~DMSStatCovarianceDlg()
{
}

DMSStatExpectationDlg::~DMSStatExpectationDlg()
{
}

DMSStatCollectivityDlg::~DMSStatCollectivityDlg()
{
}

DMSStatOperationDlg::~DMSStatOperationDlg()
{
}

DMSStatExplainDlg::~DMSStatExplainDlg()
{
}

DMSStatOneDimensionDlg::~DMSStatOneDimensionDlg()
{
}

tag_TableSelected DMSStatParametersetdlg::getTableSelectInfo()
{
    return m_24560;
}

QList<tag_RowInfo> DMSStatParametersetdlg::getRowInfo()
{
    return m_24608;
}

void DMSStatParametersetdlg::clewInformation(QString str, QString str2, double *d, double *d2)
{
    QMessageBox::warning(0, str, str2);
#ifdef __mips__
    operator delete(d);
    operator delete(d2);
#else
    delete[] d;
    delete[] d2;
#endif
}

void DMSStatParametersetdlg::clewOneInformation(QString str, QString str2, double *d)
{
    QMessageBox::warning(0, str, str2);
#ifdef __mips__
    operator delete(d);
#else
    delete[] d;
#endif
}

void DMSStatParametersetdlg::setPalette(double *x, double *y, int count)
{
    m_264.m_48 = "x";
    m_264.m_52 = "y";
    m_264.m_24 = HOST_LIMIT(count, 1000);
    int index;
    index = 0;
    while (true) {
        double big = bigValue(x, m_264.m_24);
        if (big == 0.0) {
            m_264.m_32 = 1.0;
            break;
        }
        if (big > 0.1 && big <= 1.0) {
            m_264.m_32 = 1.0;
            break;
        }
        if (big > 0.01 && big <= 0.1) {
            m_264.m_32 = 0.1;
            break;
        }
        if (big > 0.001 && big <= 0.01) {
            m_264.m_32 = 0.01;
            break;
        }
        if (big > 0.0001 && big <= 0.001) {
            m_264.m_32 = 0.001;
            break;
        }
        if (big <= 0.0001) {
            m_264.m_32 = big;
            break;
        }
        if (big > 1.0 && big > index && big <= index + 10) {
            m_264.m_32 = index + 10;
            break;
        }
        if (HOST_SCALE(big, m_264.m_32))
            break;
        index += 10;
    }
    index = 0;
    while (true) {
        double big = bigValue(y, m_264.m_24);
        if (big == 0.0) {
            m_264.m_40 = 1.0;
            break;
        }
        if (big > 0.1 && big <= 1.0) {
            m_264.m_40 = 1.0;
            break;
        }
        if (big > 0.01 && big <= 0.1) {
            m_264.m_40 = 0.1;
            break;
        }
        if (big > 0.001 && big <= 0.01) {
            m_264.m_40 = 0.01;
            break;
        }
        if (big > 0.0001 && big <= 0.001) {
            m_264.m_40 = 0.001;
            break;
        }
        if (big <= 0.0001) {
            m_264.m_40 = big;
            break;
        }
        if (big > 1.0 && big > index && big <= index + 10) {
            m_264.m_40 = index + 10;
            break;
        }
        if (HOST_SCALE(big, m_264.m_40))
            break;
        index += 10;
    }
    for (int i = 0; i < m_264.m_24; i++) {
        m_264.m_104[i] = x[i];
        m_264.m_8104[i] = y[i];
    }
    delete x;
    delete y;
}

QString DMSStatParametersetdlg::getSign(int index)
{
    QString sign("+");
    if (index == 0)
        sign = "+";
    else if (index == 1)
        sign = "-";
    else if (index == 2)
        sign = "*";
    else if (index == 3)
        sign = "/";
    else if (index == 4)
        sign = "^";
    return sign;
}

void DMSStatParametersetdlg::typeSelected(int index)
{
    if (index == 0)
        m_264.m_56 = "散点图";
    else if (index == 1)
        m_264.m_56 = "残差图";
    else if (index == 2)
        m_264.m_56 = "坐标图";
}

QString DMSStatParametersetdlg::GetButtonTip(WindowDecorationInterface::Button button)
{
    if (button == WindowDecorationInterface::ExtraA)
        return tr("帮助");
    return NMQDialog::GetButtonTip(button);
}

void DMSStatParametersetdlg::closeEvent(QCloseEvent *closeEvent2)
{
    closeEvent2->accept();
}

void DMSStatParametersetdlg::cancel()
{
    reject();
}

int DMSStatParametersetdlg::dimensionArray()
{
    if (m_24560.rightCol < m_24560.bottomRow)
        return m_24560.bottomRow + 1;
    return m_24560.rightCol + 1;
}

double DMSStatParametersetdlg::bigValue(double *data, double count)
{
    double big = fabs(data[0]);
    for (int i = 1; i < count; i++) {
        big = fabs(data[i]) < big ? big : fabs(data[i]);
    }
    return big;
}

void DMSStatParametersetdlg::timeSelected(int n)
{
    if (n == 0) {
        m_212.m_36 = 19;
        return;
    }
    if (n == 1) {
        m_212.m_36 = 21;
        return;
    }
    if (n == 2)
        m_212.m_36 = 22;
}

void DMSStatParametersetdlg::signSelected(int n)
{
    m_212.m_24 = n;
}

void DMSStatParametersetdlg::signOneSelected(int n)
{
    m_212.m_28 = n;
}

void DMSStatParametersetdlg::signTwoSelected(int n)
{
    m_212.m_32 = n;
}

void DMSStatParametersetdlg::getCheckChange(bool on)
{
    if (on) {
        if (m_212.m_36 == 13) {
            m_24420->m_196->hide();
            m_24420->m_204->hide();
            m_24420->m_212->hide();
        } else if (m_212.m_36 == 17) {
            m_24440->m_196->hide();
            m_24440->m_204->hide();
            m_24440->m_212->hide();
        } else if (m_212.m_36 == 18) {
            m_24444->m_196->hide();
            m_24444->m_204->hide();
            m_24444->m_212->hide();
        } else if (m_212.m_36 == 19 || m_212.m_36 == 21 || m_212.m_36 == 22) {
            m_24448->m_204->hide();
            m_24448->m_212->hide();
            m_24448->m_220->hide();
        } else if (m_212.m_36 == 31) {
            m_24492->m_200->hide();
            m_24492->m_208->hide();
            m_24492->m_216->hide();
        }
    } else {
        if (m_212.m_36 == 13) {
            m_24420->m_196->show();
            m_24420->m_204->show();
            m_24420->m_212->show();
        } else if (m_212.m_36 == 17) {
            m_24440->m_196->show();
            m_24440->m_204->show();
            m_24440->m_212->show();
        } else if (m_212.m_36 == 18) {
            m_24444->m_196->show();
            m_24444->m_204->show();
            m_24444->m_212->show();
        } else if (m_212.m_36 == 19 || m_212.m_36 == 21 || m_212.m_36 == 22) {
            m_24448->m_204->show();
            m_24448->m_212->show();
            m_24448->m_220->show();
        } else if (m_212.m_36 == 31) {
            m_24492->m_200->show();
            m_24492->m_208->show();
            m_24492->m_216->show();
        }
    }
}
