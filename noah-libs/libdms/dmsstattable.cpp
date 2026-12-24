// The table for statistics: input, files, sums over rows and columns, sorting, diagrams.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include "noahresize.h"
#include <math.h>
#include <qdom.h>
#include <qtextstream.h>
#include <stack>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <qapplication.h>
#include <qbuttongroup.h>
#include <qcheckbox.h>
#include <qcstring.h>
#include <qdir.h>
#include <qfile.h>
#include <qglist.h>
#include <qimage.h>
#include <qlayout.h>
#include <qmainwindow.h>
#include <qmessagebox.h>
#include <qmultilineedit.h>
#include <qobjectlist.h>
#include <qpopupmenu.h>
#include <qradiobutton.h>
#include <qsignalslotimp.h>
#include <qtabwidget.h>
#include <qtextbrowser.h>
#include <qtextcodec.h>
#include <qwidgetstack.h>
#include <unistd.h>

#include "../libnmui/nmfilebrowser.h"
#include "../libnmui/nmsavefiledialog.h"
#include "dmsgeometry.h"
#include "dmsgiacfunction.h"
#include "dmsglobals.h"
#include "dmsgraphic.h"
#include "dmsgraphicwidget.h"
#include "dmsgraphicwizard.h"
#include "dmsnumtable.h"
#include "dmsstatputinsettingdlg.h"
#include "dmsstatcalculatordlg.h"
#include "dmsstatfinddatasettingdlg.h"
#include "dmsstathelpdlg.h"
#include "dmsstatpalettedlg.h"
#include "dmsstatparametersetdlg.h"
#include "dmsstatquestiondlg.h"
#include "dmsstatresultdlg.h"
#include "dmsstatspinbox.h"
#include "dmsstattable.h"
#include "dmsstattablesetdlg.h"
#include "dmstypes.h"
#include "dmsvariables.h"
#include "dmswaitingdlg.h"
#include "global.h"
#include "myqheader.h"
#include "myqtable.h"
#include "nmqdialog.h"
#include "nmqmainwindow.h"
#include "qpeapplication.h"
#include "windowdecorationinterface.h"
#include "dmshostinit.h"
#include <qpe/noahrootfs.h>

int ROWCOUNT = 6;
int COLCOUNT = 4;

static const QString s_names[11] = {
    "求和", "最大值", "最小值", "平均数", "中位数", "众数", "方差", "标准差", "极差", "平方和", "样本数"
};

static ComputeFunction s_functions[11] = {
    &DMSStatTable::ComputeSum, &DMSStatTable::ComputeMax, &DMSStatTable::ComputeMin, &DMSStatTable::ComputeArithAverage, &DMSStatTable::ComputeMedian, &DMSStatTable::ComputePlural,
    &DMSStatTable::ComputeVariance, &DMSStatTable::ComputeStdDeviation, &DMSStatTable::ComputePoor, &DMSStatTable::ComputeSquareSum, &DMSStatTable::ComputeStylebook
};

static bool s_helpShown;

void FreeTABLELIST(QList<tag_tableList> &list);

static QImage qembed_findImage_utility(const QString &name)
{
    if (!QFile::exists(QPEApplication::qpeDir().append("pics/np1000/dms/") + name + ".png"))
        printf("no file'image name =%s\n", name.latin1());
    return QImage(QPEApplication::qpeDir().append("pics/np1000/dms/") + name + ".png");
}

static inline int compareText(const SortStruct &a, const SortStruct &b);

QImage DMSStatTable::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int clicked = 0;
    if (state & QWSButton::MouseOver)
        clicked = (state & QWSButton::Clicked) != 0;
    bool first = m_216->currentPageIndex() == 0;
    if (m_320) {
        QString names[9] = { "help", "statset", "statfunction", "statsearch", "showmap", "putout", "putin", "statop", "problem" };
        int index = button - 4;
        switch (button) {
        case 12:
            if (clicked)
                return qembed_findImage_utility(names[index] + "_clk");
            return qembed_findImage_utility(names[index]);
        case 11:
            if (clicked)
                return qembed_findImage_utility(names[index] + "_clk");
            return qembed_findImage_utility(names[index]);
        case 10:
            if (clicked)
                return qembed_findImage_utility(names[index] + "_clk");
            return qembed_findImage_utility(names[index]);
        case 9:
            if (clicked)
                return qembed_findImage_utility(names[index] + "_clk");
            return qembed_findImage_utility(names[index]);
        case 8:
            if (clicked && first)
                return qembed_findImage_utility(names[index] + "_clk");
            return qembed_findImage_utility(names[index]);
        case 7:
            if (clicked && first)
                return qembed_findImage_utility(names[index] + "_clk");
            return qembed_findImage_utility(names[index]);
        case 6:
            if (clicked && first)
                return qembed_findImage_utility(names[index] + "_clk");
            return qembed_findImage_utility(names[index]);
        case 5:
            if (clicked)
                return qembed_findImage_utility(names[index] + "_clk");
            return qembed_findImage_utility(names[index]);
        case 4:
            if (clicked)
                return qembed_findImage_utility(names[index] + "_clk");
            return qembed_findImage_utility(names[index]);
        default:
            if (clicked)
                return qembed_findImage_utility(names[0] + "_clk");
            return qembed_findImage_utility(names[0]);
        }
    }
    QString names[4] = { "statset", "putout", "putin", "statop" };
    int index = button - 4;
    switch (button) {
    case 7:
        if (clicked)
            return qembed_findImage_utility(names[index] + "_clk");
        return qembed_findImage_utility(names[index]);
    case 6:
        if (clicked)
            return qembed_findImage_utility(names[index] + "_clk");
        return qembed_findImage_utility(names[index]);
    case 5:
        if (clicked)
            return qembed_findImage_utility(names[index] + "_clk");
        return qembed_findImage_utility(names[index]);
    case 4:
        if (clicked)
            return qembed_findImage_utility(names[index] + "_clk");
        return qembed_findImage_utility(names[index]);
    default:
        if (clicked)
            return qembed_findImage_utility(names[0] + "_clk");
        return qembed_findImage_utility(names[0]);
    }
}

void DMSStatTable::ButtonClicked(WindowDecorationInterface::Button button)
{
    bool first = m_216->currentPageIndex() == 0;
    if (m_320) {
        switch (button) {
        case 4:
            statHelp();
            break;
        case 5:
            StatSetting();
            break;
        case 6:
            if (first)
                StatParameterSetting();
            break;
        case 7:
            if (first)
                FindData();
            break;
        case 8:
            if (first)
                ShowDataMap();
            break;
        case 9:
            PutOutData();
            break;
        case 10:
            PutInData();
            break;
        case 11:
            if (first)
                TableOperate();
            else
                DelCurrentGraphic();
            break;
        case 12:
            StataddQuestion();
            break;
        }
    } else {
        switch (button) {
        case 4:
            StatSetting();
            break;
        case 5:
            PutOutData();
            break;
        case 6:
            PutInData();
            break;
        case 7:
            if (first)
                TableOperate();
            else
                DelCurrentGraphic();
            break;
        }
    }
}

bool DMSStatTable::eventFilter(QObject *obj, QEvent *e)
{
    if (e->type() == QEvent::KeyPress || e->type() == QEvent::KeyRelease) {
        ushort key = ((QKeyEvent *)e)->key();
        if (key == Qt::Key_Escape) {
            if (getTableChage() != 0) {
                if (QMessageBox::information(this, tr("温馨提示"), tr("是否保存数据?"), tr("是"), tr("否"), 0, 0, 1) == 0) {
                    PutOutData();
                    return true;
                }
            }
            close(false);
            return true;
        }
        if (key == Qt::Key_F1)
            return QMainWindow::eventFilter(obj, e);
        if (key == Qt::Key_Help) {
            if (!s_helpShown) {
                s_helpShown = true;
                statHelp();
                s_helpShown = false;
            }
            return true;
        }
        if (key == Qt::Key_F2 || key == Qt::Key_Menu)
            return true;
    }
    return QMainWindow::eventFilter(obj, e);
}

void DMSStatTable::statHelp()
{
    DMSStatHelpdlg *statHelpdlg = new DMSStatHelpdlg(this);
    statHelpdlg->setCaption(tr("系统帮助"));
    QString str("<div align=center><font color=#FF6600 size=5>数学统计帮助</font></div>");
    str = str + "<font color=#0000FF>一&nbsp;系统介绍&nbsp;：</font>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;《数学统计》主要有添加试题、表格操作、导入数据、导出数据、显示图表、查找数据、分类统计和表格设置等模块构成。</b>";
    str = str + "<br><font color=#0000FF>二&nbsp;功能介绍&nbsp;：</font>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;1&nbsp;添加试题&nbsp;：&nbsp;单击此按钮，添加统计试题，如果试题已经存在，则可以通过此按钮编辑试题。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2&nbsp;表格操作&nbsp;：&nbsp;有新建表格、插入一行、插入一列、删除一行、删除一列、排序、数值计算和删除当前图表等功能构成。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2.1&nbsp;新建表格&nbsp;：&nbsp;单击此菜单，新建表格。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2.2&nbsp;插入一行&nbsp;：&nbsp;单击此菜单，插入一行。此菜单包括：前面插入和后面插入两个选项。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2.2.1&nbsp;前面插入&nbsp;：&nbsp;单击此菜单，在所选单元格之前插入一行。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2.2.2&nbsp;后面插入&nbsp;：&nbsp;单击此菜单，在所选单元格之后插入一行。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2.3&nbsp;插入一列&nbsp;：&nbsp;单击此菜单，插入一列。此菜单包括：前面插入和后面插入两个选项。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2.3.1&nbsp;前面插入&nbsp;：&nbsp;单击此菜单，在所选单元格之前插入一列。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2.3.2&nbsp;后面插入&nbsp;：&nbsp;单击此菜单，在所选单元格之后插入一列。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2.4&nbsp;删除一行&nbsp;：&nbsp;单击此菜单，删除当前单元格所对应的行。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2.5&nbsp;删除一列&nbsp;：&nbsp;单击此菜单，删除当前单元格所对应的列。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2.6&nbsp;排序&nbsp;：&nbsp;单击此菜单，对选择的一列数据进行排序。此菜单包括：升序和降序两个选项。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2.6.1&nbsp;升序&nbsp;：&nbsp;单击此菜单，在所选列数据按照从小到大的顺序排列。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2.6.2&nbsp;降序&nbsp;：&nbsp;单击此菜单，在所选列数据按照从大到小的顺序排列。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2.7&nbsp;数值计算&nbsp;：&nbsp;单击此菜单，进行简单的数值运算，运算符号包括：+、-、*、/、^和sqrt()等。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2.8&nbsp;删除当前图表&nbsp;：&nbsp;单击此菜单，删除所选图表。此菜单在选择图表后可见。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;3&nbsp;导入数据&nbsp;：&nbsp;单击此按钮，打开以前保存的统计图表。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;4&nbsp;导出数据&nbsp;：&nbsp;单击此按钮，保存现有的统计图表。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;5&nbsp;显示图表&nbsp;：&nbsp;选择表格中需要统计的一块有效区域，单击此按钮，打开图表类型选择页面。图表类型包括：直方图、饼状图、折线图。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;5.1&nbsp;直方图&nbsp;：&nbsp;选择此单选框，作直方图。直方图数据类型包括：原始值、频数和频率。选择以水平为x轴，直方图按照总列数分组，按照总行数分类，行名称为分类名称。不选择以水平为x轴，直方图按照总行数分组，按照总列数分类，列名称为分类名称。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;5.2&nbsp;饼图&nbsp;：&nbsp;选择此单选框，作饼图。饼图数据类型包括：原始值、频数和频率。选择以水平为x轴，饼图按照总列数分组，按照总行数分类，行名称为分类名称。不选择以水平为x轴，饼图按照总行数分组，按照总列数分类，列名称为分类名称。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;5.3&nbsp;折线图&nbsp;：&nbsp;选择此单选框，作折线图。折线图数据类型包括：原始值、频数和频率。选择以水平为x轴，折线图按照总列数分组，按照总行数分类，行名称为分类名称。不选择以水平为x轴，折线图按照总行数分组，按照总列数分类，列名称为分类名称。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;6&nbsp;查找数据&nbsp;：&nbsp;单击此按钮，查找表格中的相同数据。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;7&nbsp;分类统计&nbsp;：&nbsp;选择表格中需要统计的一块有效区域，单击此按钮，打开分类统计参数设置页面。统计类型包括：一维统计、二维统计、随机分布和统计作图。具体操作查看统计参数页面帮助。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;8&nbsp;表格设置&nbsp;：&nbsp;单击此按钮，设置表格的列标题、行标题、总行数和总列数。</b>";
    statHelpdlg->m_216->setText(tr(str.latin1()));
    m_329 = true;
    if (statHelpdlg->exec(true) != 1)
        m_329 = false;
    delete statHelpdlg;
}

void DMSStatTable::showTable(bool ok)
{
    if (ok)
        ReadDataFromDms(true);
    showMaximized();
}

void DMSStatTable::ReadDataFromDms(bool ask)
{
    QList<tag_tableList> list;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *var = variablelist.at(i);
        if (var->m_416) {
            tag_tableList *column = new tag_tableList;
            column->label = var->variableName();
            std::vector<tag_StatInfo> infos = var->m_420;
            int count = infos.size();
            for (int j = 0; j < count; j++) {
                tag_StatInfo info = infos[j];
                if (info.m_0 == 0)
                    column->values.append(QString("%1").arg(info.m_8));
                else if (info.m_0 == 1)
                    column->values.append("无穷大");
                else if (info.m_0 == 2)
                    column->values.append("不存在");
            }
            list.append(column);
        }
    }
    if (ask) {
        if (list.count() == 0)
            return;
        bool filled = false;
        for (int i = 0; i < (int)list.count(); i++) {
            if (list.at(i)->values.count() != 0)
                filled = true;
        }
        if (filled) {
            if (QMessageBox::information(0, tr("提示"), tr("已经设置统计列表。") + "\n" + tr("是否导入数据?"), tr("是"), tr("否"), 0, 0, 1) == 0) {
                fillTableData(list);
                ShowOption(m_324, m_328);
            }
        }
    } else {
        if (list.count() != 0) {
            fillTableData(list);
            ShowOption(m_324, m_328);
        } else {
            QMessageBox::warning(0, tr("警告"), tr("没有设置要统计的变量!"));
        }
    }
}

void DMSStatTable::StatParameterSetting()
{
    tag_TableSelected selected = getSelected();
    if (selected.columns.count() == 0) {
        QMessageBox::warning(0, tr("警告"), tr("请选择数据!"));
        return;
    }
    FreeTABLELIST(selected.columns);
    DMSStatParametersetdlg *dialog = new DMSStatParametersetdlg(getSelected(), getRowInfo(), this);
    if (dialog->exec(true) == 1) {
        int type = dialog->m_212.m_36;
        if (type >= 0 && type <= 10) {
            ComputeData(type, dialog->m_212.m_48);
        } else if (type == 11 || type == 12 || type == 23 || type == 24 || type == 25 || type == 26 || type == 29 || type == 30) {
            showStatResult(type, dialog->m_212.m_40);
        } else if (type == 13 || type == 15 || type == 17 || type == 18 || type == 19 || type == 20 || type == 21 || type == 22) {
            DrawImageDistributing(dialog->m_264);
            showStatResult(dialog->m_212.m_36, dialog->m_212.m_40);
        } else if (type == 14 || type == 16) {
            DrawImageDistributing(dialog->m_264);
            showStatResult(dialog->m_212.m_36, dialog->m_212.m_40);
        } else if (type == 28 || type == 31) {
            DrawImageDistributing(dialog->m_264);
        } else if (type == 27) {
            showStatResult(type, dialog->m_212.m_40);
            showRowData(dialog->m_16384);
        }
    }
    if (dialog)
        delete dialog;
}

void DMSStatTable::ComputeData(int type, int all)
{
    if (m_332 == 0)
        return;
    m_204->stopEdit();
    tag_TableSelected selected = getSelected();
    if (all == 0) {
        if (selected.topRow != -1 && selected.bottomRow != -1) {
            tag_ComputeRect rect;
            rect.m_0 = type;
            if (selected.topRow == selected.bottomRow) {
                if (selected.rightCol == m_204->numCols() - 1) {
                    m_204->clearRowsCompute();
                    m_204->setNumCols(m_204->numCols() + 1);
                }
                QList<tag_tableList> list = selected.columns;
                int columns = list.count();
                int count = 0;
                double *data = new double[columns];
                for (int i = 0; i < columns; i++) {
                    if (list.at(i)->values[0] != "") {
                        bool ok = false;
                        double value = changeValue(list.at(i)->values[0]).toDouble(&ok);
                        if (ok)
                            data[count++] = value;
                    }
                }
                if (count != 0) {
                    QString str = (this->*m_332[type])(data, count);
                    m_204->setText(selected.topRow, m_204->numCols() - 1, QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
                    m_204->adjustColumn(m_204->numCols() - 1);
                    m_204->ensureCellVisible(selected.topRow, m_204->numCols() - 1);
                    rect.m_1 = false;
                    rect.m_4 = selected.leftCol;
                    rect.m_8 = selected.rightCol;
                    m_204->setComputeType(selected.topRow, m_204->numCols() - 1, rect);
                    m_204->adjustColumn(m_204->numCols() - 1);
                    m_204->updateCell(selected.topRow, m_204->numCols() - 1);
                    if (data)
                        delete[] data;
                    if (m_204->numCols() - 1 == m_212)
                        m_212 = -1;
                } else {
                    if (data)
                        delete[] data;
                    return;
                }
            } else {
                if (selected.bottomRow == m_204->numRows() - 1) {
                    m_204->clearColsCompute();
                    m_204->setNumRows(m_204->numRows() + 1);
                }
                if (selected.leftCol <= m_212 && m_212 <= selected.rightCol)
                    m_212 = -1;
                QList<tag_tableList> list = selected.columns;
                for (int i = 0; i < (int)list.count(); i++) {
                    tag_tableList *column = list.at(i);
                    int rows = column->values.count();
                    if (rows != 0) {
                        double *data = new double[rows];
                        memset(data, 0, rows * sizeof(double));
                        int count = 0;
                        for (int j = 0; j < rows; j++) {
                            if (column->values[j] != "") {
                                bool ok = false;
                                double value = changeValue(column->values[j]).toDouble(&ok);
                                if (ok)
                                    data[count++] = value;
                            }
                        }
                        if (count == 0) {
                            if (data)
                                delete[] data;
                            continue;
                        }
                        QString str = (this->*m_332[type])(data, count);
                        m_204->setText(m_204->numRows() - 1, column->col, QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
                        m_204->ensureCellVisible(m_204->numRows() - 1, column->col);
                        rect.m_1 = true;
                        rect.m_4 = selected.topRow;
                        rect.m_8 = selected.bottomRow;
                        m_204->setComputeType(m_204->numRows() - 1, column->col, rect);
                        m_204->adjustColumn(column->col);
                        if (data)
                            delete[] data;
                    }
                }
            }
        }
    } else {
        if (selected.topRow != -1 && selected.bottomRow != -1) {
            QList<tag_tableList> list = selected.columns;
            double *data = new double[(selected.bottomRow - selected.topRow + 1) * (selected.rightCol - selected.leftCol + 1)];
            int count = 0;
            for (int i = 0; i < (int)list.count(); i++) {
                tag_tableList *column = list.at(i);
                int rows = column->values.count();
                if (rows != 0) {
                    double *tmp = new double[rows];
                    memset(tmp, 0, rows * sizeof(double));
                    for (int j = 0; j < rows; j++) {
                        if (column->values[j] != "") {
                            bool ok = false;
                            double value = changeValue(column->values[j]).toDouble(&ok);
                            if (ok)
                                data[count++] = value;
                        }
                    }
                    if (count == 0) {
                        if (tmp)
                            delete[] tmp;
                        continue;
                    }
                    if (tmp)
                        delete[] tmp;
                }
            }
            QString str = (this->*m_332[type])(data, count);
            QMessageBox::information(this, tr("结果显示"), tr(("总体的" + s_names[type] + "=" + str).latin1()));
            if (data)
                delete[] data;
        }
    }
    FreeTABLELIST(selected.columns);
}

void DMSStatTable::closeEvent(QCloseEvent *e)
{
    m_204->stopEdit();
    if (getTableChage() != 0 && QMessageBox::information(this, tr("温馨提示"), tr("是否保存数据?"), tr("是"), tr("否"), 0, 0, 1) == 0)
        PutOutData();
    else
        e->accept();
    QWidget::closeEvent(e);
}

void DMSStatTable::TableOperate()
{
#ifdef NOAH_HOST_RESIZE
    int id = m_344->exec(QPoint(noahWindowRight(this) - 200, 26 + noahWindowShift(this).y()));
#else
    int id = m_344->exec(QPoint(gScreenWidth - 200, 26));
#endif
    if (id < 0)
        return;
    m_204->stopEdit();
    m_204->clearRowsCompute();
    m_204->clearColsCompute();
    switch (id) {
    case 0:
        InsertRow(true);
        TableChanged(1);
        break;
    case 2:
        InsertCol(true);
        TableChanged(1);
        break;
    case 1:
        InsertRow(false);
        TableChanged(1);
        break;
    case 3:
        InsertCol(false);
        TableChanged(1);
        break;
    case 4:
        DelRow();
        TableChanged(2);
        break;
    case 5:
        DelCol();
        TableChanged(2);
        break;
    case 6:
    case 7: {
        int count = 0;
        int col = -1;
        for (int i = 0; i < m_204->numCols(); i++) {
            if (m_204->isColumnSelected(i, true)) {
                if (col == -1)
                    col = i;
                count++;
                if (count > 1)
                    break;
            }
        }
        if (count == 1) {
            int order = id != 6;
            if (col != m_212) {
                m_209 = true;
                m_212 = col;
            } else {
                m_209 = false;
                if (m_208 == order)
                    return;
            }
            m_208 = order;
            sortCol(col);
        } else {
            QMessageBox::information(0, tr("提示"), tr("请选择一列后再排序"));
        }
        break;
    }
    case 8:
        if (getTableChage() != 0) {
            if (QMessageBox::information(this, tr("温馨提示"), tr("是否保存数据?"), tr("是"), tr("否"), 0, 0, 1) == 0)
                PutOutData();
            cleanGraphicWidget();
        } else {
            cleanGraphicWidget();
        }
        cleanStatParameter();
        cleanStatPalette();
        m_204->setNumCols(0);
        m_204->setNumRows(0);
        m_204->setNumCols(COLCOUNT);
        m_204->setNumRows(ROWCOUNT);
        resizeAllCol();
        break;
    case 9: {
        DMSStatCalculatordlg *dialog = new DMSStatCalculatordlg(this, 0, false);
        dialog->exec(false);
        if (dialog)
            delete dialog;
        break;
    }
    }
}

void DMSStatTable::PutOutData()
{
    QDir dir;
    if (!dir.exists(tr(STATPATH.latin1())))
        dir.mkdir(tr(STATPATH.latin1()));
    createUsrDiskDir(STATPATH);
    if (!m_336)
        m_336 = new NMSaveFileDialog(this, 0, true);
    m_336->setDir(tr(STATPATH.latin1()));
    m_336->setNameFilter("*.dst");
    m_336->showMaximized();
    m_336->exec(true);
    endOpenFile();
}

void DMSStatTable::endOpenFile()
{
    QString str("");
    if (m_336->result() == 1) {
        str = m_336->GetSaveFileName();
        if (str != "" && str.right(4) != QTextCodec::codecForName("GBK")->toUnicode("*.dst").right(4)) {
            str = str + QTextCodec::codecForName("GBK")->toUnicode("*.dst").right(4);
        }
    }
    if (str != "") {
        QList<tag_tableList> list = getAlldata().columns;
        saveDataToFile(str, list);
        FreeTABLELIST(list);
    }
}

void DMSStatTable::saveDataToFile(const QString &name, QList<tag_tableList> list)
{
    bool enough = false;
    if (name.find("UsrDisk") > 0) {
        if ((uint)GetDiskFreeSize("/mnt/UsrDisk/") >= 0x100000)
            enough = true;
    } else if (name.find("mmc") > 0) {
        QString total;
        QString free;
        if (Global::Np1000_getSdSize(total, free) && free.toDouble() >= 1.0)
            enough = true;
    }
    if (!enough) {
        QMessageBox::warning(0, tr("警告"), tr("磁盘空间不够!!!"));
        return;
    }
    DMSWaitingDlg *waitingDlg = new DMSWaitingDlg(tr("存储中..."), this);
    waitingDlg->start();
    qApp->processEvents();
    QDomDocument doc("dmsxml");
    QDomNode instr = doc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"gbk\"");
    QDomElement root = doc.createElement("statdocument");
    QDomElement table = doc.createElement("table");
    doc.appendChild(instr);
    doc.appendChild(root);
    root.appendChild(table);
    for (int i = 0; i < (int)list.count(); i++) {
        QDomElement column = doc.createElement("tablecol");
        QDomElement label = doc.createElement("name");
        QDomText text = doc.createTextNode(list.at(i)->label);
        QDomElement ids = doc.createElement("tableid");
        table.appendChild(column);
        column.appendChild(label);
        label.appendChild(text);
        column.appendChild(ids);
        QStringList values = list.at(i)->values;
        for (int j = 0; j < (int)values.count(); j++) {
            QDomElement id = doc.createElement("id");
            QDomText text = doc.createTextNode(values[j]);
            ids.appendChild(id);
            id.appendChild(text);
        }
    }
    QDomElement result = doc.createElement("result");
    root.appendChild(result);
    for (int i = 0; i < (int)m_252.count(); i++) {
        QDomElement item = doc.createElement("res");
        result.appendChild(item);
        DMSStatResultdlg *dialog = m_252.at(i);
        QDomElement tag = doc.createElement("type");
        QDomText text = doc.createTextNode(QString::number(dialog->m_220.m_36));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("value");
        text = doc.createTextNode(dialog->m_220.m_40);
        item.appendChild(tag);
        tag.appendChild(text);
    }
    QDomElement distributing = doc.createElement("distributing");
    root.appendChild(distributing);
    for (int i = 0; i < (int)m_220.count(); i++) {
        QDomElement item = doc.createElement("dis");
        distributing.appendChild(item);
        DMSStatPalettedlg *dialog = m_220.at(i);
        QDomElement tag = doc.createElement("type");
        QDomText text = doc.createTextNode(QString::number(dialog->getSetPalette().m_8));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("value");
        text = doc.createTextNode(dialog->getSetPalette().m_16104);
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("width");
        text = doc.createTextNode(QString::number(dialog->getSetPalette().m_0));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("height");
        text = doc.createTextNode(QString::number(dialog->getSetPalette().m_4));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("centerX");
        text = doc.createTextNode(QString::number(dialog->getSetPalette().m_12));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("centerY");
        text = doc.createTextNode(QString::number(dialog->getSetPalette().m_16));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("nameX");
        text = doc.createTextNode(dialog->getSetPalette().m_48);
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("nameY");
        text = doc.createTextNode(dialog->getSetPalette().m_52);
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("strNote");
        text = doc.createTextNode(dialog->getSetPalette().m_56);
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("maxX");
        text = doc.createTextNode(QString::number(dialog->getSetPalette().m_32));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("maxY");
        text = doc.createTextNode(QString::number(dialog->getSetPalette().m_40));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("length");
        text = doc.createTextNode(QString::number(dialog->getSetPalette().m_24));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("maxNum");
        text = doc.createTextNode(QString::number(dialog->getSetPalette().m_64));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("minNum");
        text = doc.createTextNode(QString::number(dialog->getSetPalette().m_72));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("midNum");
        text = doc.createTextNode(QString::number(dialog->getSetPalette().m_80));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("q1Num");
        text = doc.createTextNode(QString::number(dialog->getSetPalette().m_88));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("q2Num");
        text = doc.createTextNode(QString::number(dialog->getSetPalette().m_96));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("equation");
        text = doc.createTextNode(dialog->getSetPalette().m_16108);
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("formula");
        text = doc.createTextNode(dialog->getSetPalette().m_16112);
        item.appendChild(tag);
        tag.appendChild(text);
        for (int j = 0; j < dialog->getSetPalette().m_24; j++) {
            tag = doc.createElement("valueX" + QString::number(j));
            text = doc.createTextNode(QString::number(dialog->getSetPalette().m_104[j]));
            item.appendChild(tag);
            tag.appendChild(text);
            tag = doc.createElement("valueY" + QString::number(j));
            text = doc.createTextNode(QString::number(dialog->getSetPalette().m_8104[j]));
            item.appendChild(tag);
            tag.appendChild(text);
        }
    }
    QDomElement image = doc.createElement("image");
    root.appendChild(image);
    for (int i = 0; i < (int)m_284.count(); i++) {
        QDomElement item = doc.createElement("pic");
        image.appendChild(item);
        DMSGraphicWidget *widget = m_284.at(i);
        QDomElement tag = doc.createElement("drawtype");
        QDomText text = doc.createTextNode(QString::number(widget->m_168->m_228));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("datatype");
        text = doc.createTextNode(QString::number(widget->m_168->m_60));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("startnum");
        text = doc.createTextNode(QString::number(widget->m_168->m_40));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("step");
        text = doc.createTextNode(QString::number(widget->m_168->m_48));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("teamnum");
        text = doc.createTextNode(QString::number(widget->m_168->m_56));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("auto");
        text = doc.createTextNode(QString::number(widget->m_168->m_64));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("apara");
        text = doc.createTextNode(QString::number(widget->m_168->m_65));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("toprow");
        text = doc.createTextNode(QString::number(widget->m_168->m_112.topRow));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("bottomrow");
        text = doc.createTextNode(QString::number(widget->m_168->m_112.bottomRow));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("leftcol");
        text = doc.createTextNode(QString::number(widget->m_168->m_112.leftCol));
        item.appendChild(tag);
        tag.appendChild(text);
        tag = doc.createElement("rightcol");
        text = doc.createTextNode(QString::number(widget->m_168->m_112.rightCol));
        item.appendChild(tag);
        tag.appendChild(text);
    }
    FILE *file = fopen(NOAH_PATH_C(QTextCodec::codecForName("GBK")->fromUnicode(name)), "w+");
    if (file) {
        QTextStream stream(file, IO_WriteOnly);
        stream.setEncoding(QTextStream::Latin1);
        doc.save(stream, 4);
        fclose(file);
    } else {
        QMessageBox::warning(0, tr("警告"), tr("文件保存失败!!!"));
        if (QFile::exists(name))
            QFile::remove(name);
    }
#ifndef NOAH_HOST_PORT
    sync();
    system("cat /proc/jz/ssfdc ");
#endif
    waitingDlg->stop();
    if (waitingDlg)
        delete waitingDlg;
}

void DMSStatTable::ShowDataMap()
{
    tag_TableSelected selected = getSelected();
    if (selected.columns.count() == 0) {
        QMessageBox::warning(0, tr("警告"), tr("请选择数据!"));
        return;
    }
    FreeTABLELIST(selected.columns);
    DMSGraphicWizard *wizard = new DMSGraphicWizard(this, 0, false);
    wizard->setDataInfo(selected.bottomRow - selected.topRow + 1, selected.rightCol - selected.leftCol + 1);
    if (wizard->exec(false) == 1) {
        int drawType = wizard->getDrawType();
        if (drawType == 3) {
            QString name = allotName((NameType)0);
            tag_StatPalette palette;
            palette.m_8 = 31;
            palette.m_0 = gScreenWidth;
            palette.m_12 = 160;
            palette.m_16 = 85;
            palette.m_48 = "x";
            palette.m_52 = "y";
            palette.m_56 = "坐标图";
            double *x = new double[wizard->m_360];
            double *y = new double[wizard->m_360];
            int countX = 0;
            int countY = 0;
            for (int i = 0; i < wizard->m_360; i++) {
                bool okX = false;
                bool okY = false;
                double valueX = getTable()->text(i + selected.topRow, selected.leftCol).toDouble(&okX);
                double valueY = getTable()->text(i + selected.topRow, selected.leftCol + 1).toDouble(&okY);
                if (okX)
                    x[countX++] = valueX;
                if (okY)
                    y[countY++] = valueY;
            }
            if (countX == 0 && countY == 0) {
                x[0] = 0.0;
                y[0] = 0.0;
                palette.m_24 = 1.0;
            } else {
                palette.m_24 = HOST_LIMIT(countX, 1000);
            }
            for (int i = 0;; i++) {
                double big = bigValue(x, palette.m_24);
                double low = pow(10.0, i);
                double high = pow(10.0, i + 1);
                if (big > 0.0 && big <= 0.001) {
                    palette.m_32 = 0.001;
                    break;
                } else {
                    if (big > 0.001 && big <= 0.01) {
                        palette.m_32 = 0.01;
                        break;
                    }
                    if (big > 0.01 && big <= 0.1) {
                        palette.m_32 = 0.1;
                        break;
                    }
                    if (big > 0.1 && big <= 1.0) {
                        palette.m_32 = 1.0;
                        break;
                    }
                    if (big == 0.0) {
                        palette.m_32 = 1.0;
                        break;
                    }
                    if (big > low && big <= high) {
                        palette.m_32 = high;
                        break;
                    }
                    if (HOST_NOT_FINITE(big)) {
                        palette.m_32 = 1.0;
                        break;
                    }
                }
            }
            for (int i = 0;; i++) {
                double big = bigValue(y, palette.m_24);
                double low = pow(10.0, i);
                double high = pow(10.0, i + 1);
                if (big > 0.0 && big <= 0.001) {
                    palette.m_40 = 0.001;
                    break;
                }
                if (big > 0.001 && big <= 0.01) {
                    palette.m_40 = 0.01;
                    break;
                }
                if (big > 0.01 && big <= 0.1) {
                    palette.m_40 = 0.1;
                    break;
                }
                if (big > 0.1 && big <= 1.0) {
                    palette.m_40 = 1.0;
                    break;
                }
                if (big == 0.0) {
                    palette.m_40 = 1.0;
                    break;
                }
                if (big > low && big <= high) {
                    palette.m_40 = high;
                    break;
                }
                if (HOST_NOT_FINITE(big)) {
                    palette.m_40 = 1.0;
                    break;
                }
            }
            for (int i = 0; i < palette.m_24; i++) {
                palette.m_104[i] = x[i];
                palette.m_8104[i] = y[i];
            }
            HOST_DELETE x;
            HOST_DELETE y;
            DrawImageDistributing(palette);
        } else {
            int dataType = wizard->getDataType();
            double start = wizard->getTeamStart();
            double step = wizard->getTeamStep();
            bool axes = wizard->getAxesParameter();
            int teamNum = wizard->getTeamNum();
            bool autoTeam = dataType == 0;
            if (wizard->m_292->isChecked())
                autoTeam = true;
            DrawImage(drawType, dataType, start, step, autoTeam, teamNum != 0, axes, selected.topRow, selected.bottomRow, selected.leftCol, selected.rightCol);
        }
    }
    disconnect(this, 0, wizard, 0);
    delete wizard;
}

void DMSStatTable::PutInData()
{
    NMFileBrowser *browser = new NMFileBrowser(0, 0, true, 1);
    browser->setDir(tr(STATPATH.latin1()));
    browser->setMultiSelection(false);
    browser->setNameFilter("*.dst");
    browser->exec(true);
    if (browser->result() == 1) {
        if (browser->selectedItem()) {
            QString str = browser->selectedItem()->getFilePath();
            DMSWaitingDlg *waitingDlg = new DMSWaitingDlg(tr("加载中..."), this);
            if (gScreenFlag != 0)
                waitingDlg->move((gScreenWidth - waitingDlg->width()) / 2, (gScreenHeight - waitingDlg->height()) / 2);
            waitingDlg->start();
            qApp->processEvents();
            ReadDataFromFile(str);
            waitingDlg->stop();
            if (waitingDlg)
                delete waitingDlg;
        }
    }
    delete browser;
}

void DMSStatTable::ReadDataFromFile(const QString &name)
{
    QDomDocument doc("mydocument");
    QFile file(name);
    if (!file.open(IO_ReadOnly)) {
        QMessageBox::warning(0, tr("警告"), tr("打开文件失败!"));
        return;
    }
    if (!doc.setContent(&file)) {
        QMessageBox::warning(0, tr("警告"), tr("解析文件失败!"));
        file.close();
        return;
    }
    file.close();
    m_316 = 0;
    QList<tag_tableList> list;
    QDomElement root = doc.documentElement();
    if (root.nodeName() == "statdocument") {
        QDomNode node = root.firstChild();
        while (!node.isNull() && node.isElement()) {
            QDomElement element = node.toElement();
            if (element.tagName() == "table") {
                QDomNode node2 = element.firstChild();
                while (!node2.isNull()) {
                    bool isElement = node2.isElement();
                    if (isElement) {
                        QDomElement element2 = node2.toElement();
                        if (!element2.isNull()) {
                            if (element2.tagName() == "tablecol") {
                                tag_tableList *column = new tag_tableList;
                                QDomNode node3 = element2.firstChild();
                                while (!node3.isNull()) {
                                    if (node3.isElement() && node3.nodeName() == "name") {
                                        QDomElement item = node3.toElement();
                                        if (!item.isNull()) {
                                            qDebug("name  = %s", item.text().latin1());
                                            column->label = QTextCodec::codecForName("GBK")->fromUnicode(item.text());
                                        }
                                    } else if (node3.isElement() && node3.nodeName() == "tableid") {
                                        QDomNode node4 = node3.firstChild();
                                        while (!node4.isNull()) {
                                            if (node4.isElement() && node4.nodeName() == "id") {
                                                QDomElement item = node4.toElement();
                                                if (!item.isNull()) {
                                                    qDebug("name  = %s", item.text().latin1());
                                                    column->values.append(QTextCodec::codecForName("GBK")->fromUnicode(item.text()));
                                                }
                                            }
                                            node4 = node4.nextSibling();
                                        }
                                    }
                                    node3 = node3.nextSibling();
                                }
                                list.append(column);
                            }
                        }
                    }
                    node2 = node2.nextSibling();
                }
                if (list.count() == 0) {
                    QMessageBox::warning(0, tr("警告"), tr("没有统计的数据!"));
                    return;
                }
                fillTableData(list);
                FreeTABLELIST(list);
            } else if (element.tagName() == "result") {
                QDomNode node2 = element.firstChild();
                while (!node2.isNull() && node2.isElement()) {
                    QDomElement element2 = node2.toElement();
                    if (element2.tagName() == "res") {
                        QString value("");
                        QDomNode node3 = element2.firstChild();
                        int type = 0;
                        while (!node3.isNull() && node3.isElement()) {
                            QDomElement item = node3.toElement();
                            if (item.tagName() == "type") {
                                type = item.text().toInt();
                            } else if (item.tagName() == "value") {
                                value = QTextCodec::codecForName("GBK")->fromUnicode(item.text());
                            }
                            node3 = node3.nextSibling();
                        }
                        showStatResult(type, value);
                    }
                    node2 = node2.nextSibling();
                }
            } else if (element.tagName() == "distributing") {
                QDomNode node2 = element.firstChild();
                while (!node2.isNull() && node2.isElement()) {
                    QDomElement element2 = node2.toElement();
                    if (element2.tagName() == "dis") {
                        tag_StatPalette palette;
                        QDomNode node3 = element2.firstChild();
                        while (!node3.isNull() && node3.isElement()) {
                            QDomElement item = node3.toElement();
                            if (item.tagName() == "type") {
                                palette.m_8 = item.text().toInt();
                            } else if (item.tagName() == "value") {
                                palette.m_16104 = QTextCodec::codecForName("GBK")->fromUnicode(item.text());
                            } else if (item.tagName() == "width") {
                                palette.m_0 = item.text().toInt();
                            } else if (item.tagName() == "height") {
                                palette.m_4 = item.text().toInt();
                            } else if (item.tagName() == "centerX") {
                                palette.m_12 = item.text().toInt();
                            } else if (item.tagName() == "centerY") {
                                palette.m_16 = item.text().toInt();
                            } else if (item.tagName() == "nameX") {
                                palette.m_48 = item.text();
                            } else if (item.tagName() == "nameY") {
                                palette.m_52 = item.text();
                            } else if (item.tagName() == "strNote") {
                                palette.m_56 = QTextCodec::codecForName("GBK")->fromUnicode(item.text());
                            } else if (item.tagName() == "maxX") {
                                palette.m_32 = item.text().toDouble();
                            } else if (item.tagName() == "maxY") {
                                palette.m_40 = item.text().toDouble();
                            } else if (item.tagName() == "length") {
                                palette.m_24 = HOST_LIMIT(item.text().toDouble(), 1000);
                            } else if (item.tagName() == "maxNum") {
                                palette.m_64 = item.text().toDouble();
                            } else if (item.tagName() == "minNum") {
                                palette.m_72 = item.text().toDouble();
                            } else if (item.tagName() == "midNum") {
                                palette.m_80 = item.text().toDouble();
                            } else if (item.tagName() == "q1Num") {
                                palette.m_88 = item.text().toDouble();
                            } else if (item.tagName() == "q2Num") {
                                palette.m_96 = item.text().toDouble();
                            } else if (item.tagName() == "equation") {
                                palette.m_16108 = item.text();
                            } else if (item.tagName() == "formula") {
                                palette.m_16112 = item.text();
                            } else if (palette.m_24 != 0.0) {
                                for (int i = 0; i < palette.m_24; i++) {
                                    if (item.tagName() == "valueX" + QString::number(i))
                                        palette.m_104[i] = item.text().toDouble();
                                    if (item.tagName() == "valueY" + QString::number(i))
                                        palette.m_8104[i] = item.text().toDouble();
                                }
                            }
                            node3 = node3.nextSibling();
                        }
                        DrawImageDistributing(palette);
                    }
                    node2 = node2.nextSibling();
                }
            } else if (element.tagName() == "image") {
                QDomNode node2 = element.firstChild();
                while (!node2.isNull() && node2.isElement()) {
                    QDomElement element2 = node2.toElement();
                    if (element2.tagName() == "pic") {
                        QDomNode node3 = element2.firstChild();
                        int drawType = 0;
                        double start = 0.0;
                        int dataType = 0;
                        double step = 1.0;
                        int teamNum = 2;
                        bool autoTeam = true;
                        bool axes = false;
                        int topRow = -1;
                        int bottomRow = -1;
                        int leftCol = -1;
                        int rightCol = -1;
                        while (!node3.isNull() && node3.isElement()) {
                            QDomElement item = node3.toElement();
                            if (item.tagName() == "drawtype") {
                                drawType = item.text().toInt();
                            } else if (item.tagName() == "datatype") {
                                dataType = item.text().toInt();
                            } else if (item.tagName() == "startnum") {
                                start = item.text().toDouble();
                            } else if (item.tagName() == "step") {
                                step = item.text().toDouble();
                            } else if (item.tagName() == "teamnum") {
                                teamNum = item.text().toInt();
                            } else if (item.tagName() == "auto") {
                                autoTeam = item.text().toInt();
                            } else if (item.tagName() == "apara") {
                                axes = item.text().toInt();
                            } else if (item.tagName() == "toprow") {
                                topRow = item.text().toInt();
                            } else if (item.tagName() == "bottomrow") {
                                bottomRow = item.text().toInt();
                            } else if (item.tagName() == "leftcol") {
                                leftCol = item.text().toInt();
                            } else if (item.tagName() == "rightcol") {
                                rightCol = item.text().toInt();
                            }
                            node3 = node3.nextSibling();
                        }
                        qDebug("cccc=%d,%d,%f,%f,%d,%d,%d,%d,%d,%d", drawType, dataType, start, step, teamNum, autoTeam, topRow, bottomRow, leftCol, rightCol);
                        DrawImage(drawType, dataType, start, step, teamNum, autoTeam, axes, topRow, bottomRow, leftCol, rightCol);
                    }
                    node2 = node2.nextSibling();
                }
            }
            node = node.nextSibling();
        }
    }
}

void DMSStatTable::DrawImageDistributing(tag_StatPalette palette)
{
    DMSStatPalettedlg *dialog = new DMSStatPalettedlg(palette);
    m_216->addTab(dialog, tr("图") + QString::number(++m_316));
    m_216->showPage(dialog);
    dialog->showMaximized();
    m_220.append(dialog);
}

void DMSStatTable::QuickSort(SortStruct *data, int low, int high)
{
    int count = high - low;
    if (count <= 0)
        return;
    if (count == 1) {
        if (compareText(data[high], data[low]) < 0)
            swap(data[high], data[low]);
        return;
    }
    swap(data[(low + high) / 2], data[low]);
    std::stack<int> stack;
    if (low < high) {
        int middle = partition(data, low, high);
        stack.push(low);
        stack.push(middle - 1);
        stack.push(middle + 1);
        stack.push(high);
        while (!stack.empty()) {
            high = stack.top();
            stack.pop();
            low = stack.top();
            stack.pop();
            if (low < high) {
                int middle = partition(data, low, high);
                int next = middle - 1;
                if (low < next) {
                    stack.push(low);
                    stack.push(next);
                }
                next = middle + 1;
                if (next < high) {
                    stack.push(next);
                    stack.push(high);
                }
            }
        }
    }
}

int DMSStatTable::partition(SortStruct *data, int low, int high)
{
    SortStruct pivot(data[low]);
    while (low < high) {
        while (low < high && compareText(data[high], pivot) >= 0)
            high--;
        swap(data[low], data[high]);
        while (low < high && compareText(data[low], pivot) <= 0)
            low++;
        swap(data[low], data[high]);
    }
    return low;
}

void DMSStatTable::sortCol(int n)
{
    m_204->clearRowsCompute();
    m_204->clearColsCompute();
    DMSWaitingDlg *waitingDlg = new DMSWaitingDlg(tr("正在排序..."), this);
    waitingDlg->start();
    qApp->processEvents();
    SortThread();
    waitingDlg->stop();
    if (waitingDlg)
        delete waitingDlg;
    TableChanged(0);
    m_204->viewport()->update();
}

void DMSStatTable::SortThread()
{
    int rows = m_204->numRows();
    MyQHeader *header = m_204->verticalHeader();
    if (m_209) {
        SortStruct *data = new SortStruct[rows];
        for (int i = 0; i < rows; i++) {
            data[i].m_0 = i;
            data[i].m_4 = QTextCodec::codecForName("GBK")->fromUnicode(m_204->text(i, m_212));
            data[i].m_8 = getRowInfo().at(i)->label;
        }
        BubbleSort(data, 0, rows - 1);
        tag_TableSelected all = getAlldata();
        if (m_208 == 0) {
            for (int i = 0; i < rows; i++) {
                int row = data[i].m_0;
                if (row != i) {
                    for (int j = 0; j < m_204->numCols(); j++)
                        m_204->setText(i, j, QTextCodec::codecForName("GBK")->toUnicode(all.columns.at(j)->values[row].latin1()));
                    bool ok = false;
                    data[i].m_8.toDouble(&ok);
                    if (ok)
                        header->setLabel(i, QString::number(i));
                    else
                        header->setLabel(i, QTextCodec::codecForName("GBK")->toUnicode(data[i].m_8.latin1()));
                }
            }
        } else {
            for (int i = 0; i < rows; i++) {
                int row = data[i].m_0;
                if (row != rows - 1 - i) {
                    for (int j = 0; j < m_204->numCols(); j++)
                        m_204->setText(rows - 1 - i, j, QTextCodec::codecForName("GBK")->toUnicode(all.columns.at(j)->values[row].latin1()));
                    bool ok = false;
                    data[rows - 1 - i].m_8.toDouble(&ok);
                    if (ok)
                        header->setLabel(i, QString::number(i));
                    else
                        header->setLabel(i, QTextCodec::codecForName("GBK")->toUnicode(data[rows - 1 - i].m_8.latin1()));
                }
            }
        }
        if (data)
            delete[] data;
        FreeTABLELIST(all.columns);
    } else {
        QString *labels = new QString[rows];
        for (int i = 0; i < rows; i++)
            labels[i] = getRowInfo().at(i)->label;
        for (int i = 0; i < rows; i++) {
            bool ok = false;
            labels[rows - 1 - i].toDouble(&ok);
            if (ok)
                header->setLabel(i, QString::number(i));
            else
                header->setLabel(i, QTextCodec::codecForName("GBK")->toUnicode(labels[rows - 1 - i].latin1()));
        }
        if (labels)
            delete[] labels;
        for (int i = 0; i < rows / 2; i++)
            m_204->swapRows(i, rows - 1 - i);
    }
}

void DMSStatTable::BubbleSort(SortStruct *data, int, int high)
{
    for (int i = 0; i < high; i++) {
        int min = i;
        for (int j = i + 1; j <= high; j++) {
            if (compareText(data[min], data[j]) > 0)
                min = j;
        }
        if (min != i) {
            SortStruct tmp;
            tmp = data[i];
            data[i] = data[min];
            data[min] = tmp;
        }
    }
}

int DMSStatTable::Compare(const char *a, const char *b)
{
    if (!a)
        a = "";
    if (!b)
        b = "";
    int type = Separate(a);
    int type2 = Separate(b);
    if (type == 0 && type2 == 0)
        return 0;
    if (type == 1 && type2 == 1) {
        if (strcmp(a, b) == 0)
            return 0;
        double diff = QString(a).toDouble() - QString(b).toDouble();
        if (diff > 1e-19)
            return 1;
        if (diff < 1e-19)
            return -1;
        return 0;
    }
    if (type == 2 && type2 == 2)
        return strcmp(a, b);
    return type - type2;
}

int DMSStatTable::Separate(const char *str)
{
    int type = 1;
    if (str[0] == 0)
        type = 0;
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        int c = str[i];
        if (c >= '0' && c <= '9')
            continue;
        if (c == '.' || c == '-')
            continue;
        return 2;
    }
    if (type == 1) {
        QString text(str);
        if (text.find("-") > 0)
            type = 2;
        if (text.contains('.') >= 2)
            type = 2;
    }
    return type;
}

void DMSStatTable::ItemChanged(int n, int n2)
{
    qDebug("DMSStatTable::currentChanged");
    QString str(m_204->text(n, n2));
    if (n2 == m_212)
        m_212 = -1;
    updateCompute(n, n2);
    if (!(str == "") && (m_204->adjustColumn(n2), n2 == m_212))
        m_212 = -1;
    TableChanged(0);
}

void DMSStatTable::updateCompute(int row, int col)
{
    DMSNumTableItem *item = (DMSNumTableItem *)m_204->item(m_204->numRows() - 1, col);
    if (item) {
        tag_ComputeRect type = item->computeType();
        if (type.m_0 >= 0 && type.m_1) {
            double *data = new double[type.m_8 - type.m_4 + 1];
            if (data) {
                int count = 0;
                for (int i = type.m_4; i <= type.m_8; i++) {
                    if (m_204->text(i, col) != "") {
                        bool ok = false;
                        double value = changeValue(m_204->text(i, col)).toDouble(&ok);
                        if (ok) {
                            if (QTextCodec::codecForName("GBK")->fromUnicode(m_204->text(i, col)).length() == m_204->text(i, col).utf8().length())
                                data[count++] = value;
                        }
                    }
                }
                delete[] data;
            }
        }
    }
    item = (DMSNumTableItem *)m_204->item(row, m_204->numCols() - 1);
    if (item) {
        tag_ComputeRect type = item->computeType();
        if (type.m_0 >= 0 && !type.m_1) {
            double *data = new double[type.m_8 - type.m_4 + 1];
            if (data) {
                int count = 0;
                for (int i = type.m_4; i <= type.m_8; i++) {
                    if (m_204->text(row, i) != "") {
                        bool ok = false;
                        double value = changeValue(m_204->text(row, i)).toDouble(&ok);
                        if (ok) {
                            if (QTextCodec::codecForName("GBK")->fromUnicode(m_204->text(row, i)).length() == m_204->text(row, i).utf8().length())
                                data[count++] = value;
                        }
                    }
                }
                QString str = (this->*m_332[type.m_0])(data, count);
                item->setText(str);
                m_204->updateCell(row, m_204->numCols() - 1);
                delete[] data;
            }
        }
    }
}

QString DMSStatTable::changeValue(QString str)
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

void DMSStatTable::swap(SortStruct &a, SortStruct &b)
{
    SortStruct tmp;
    if (a.m_4 != b.m_4 && a.m_0 != b.m_0) {
        tmp = a;
        a = b;
        b = tmp;
    }
}

tag_SelectedData DMSStatTable::getselectedData()
{
    tag_TableSelected selected = getSelected();
    QList<tag_tableList> list = selected.columns;
    tag_SelectedData data;
    if (list.count() != 0) {
        data.m_8 = list.count();
        data.m_4 = list.at(0)->values.count();
        data.m_0 = new double[data.m_4 * data.m_8];
        for (int i = 0; i < data.m_8; i++) {
            for (int j = 0; j < data.m_4; j++) {
                if (list.at(i)->values[j] != "")
                    data.m_0[i * data.m_4 + j] = list.at(i)->values[j].toDouble();
                else
                    data.m_0[i * data.m_4 + j] = 0.0;
            }
            data.m_12.append(list.at(i)->label);
        }
    }
    FreeTABLELIST(list);
    return data;
}

void DMSStatTable::showRowData(tag_StatResult result)
{
    tag_TableSelected selected = getSelected();
    for (int i = 0; i < result.m_24; i++) {
        m_204->setText(i + selected.topRow, m_204->numCols() - 1, QTextCodec::codecForName("GBK")->toUnicode(QString::number(result.m_32[i]).latin1()));
        m_204->adjustColumn(m_204->numCols() - 1);
        m_204->ensureCellVisible(i + selected.topRow, m_204->numCols() - 1);
    }
    FreeTABLELIST(selected.columns);
}

void FreeTABLELIST(QList<tag_tableList> &list)
{
    for (uint i = 0; i < list.count(); i++) {
        tag_tableList *column = list.at(i);
        if (column)
            delete column;
    }
    list.clear();
}

void DMSStatTable::ShowOption(int col, char option)
{
    m_324 = col;
    m_328 = option;
    col--;
    int rows = m_204->numRows();
    int cols = m_204->numCols();
    double *data = new double[rows];
    memset(data, 0, rows * sizeof(double));
    int count = 0;
    for (int i = 0; i < rows; i++) {
        bool ok = false;
        double value = m_204->text(i, col).toDouble(&ok);
        if (ok) {
            data[i] = value;
            count++;
        }
    }
    double max = ComputeMax(data, count).toDouble();
    double min = ComputeMin(data, count).toDouble();
    for (int i = 0; i < count; i++) {
        if (data[i] == max && option == 2) {
            MyQTableSelection selection;
            for (int j = 0; j < cols; j++) {
                selection.init(i, j);
                selection.expandTo(i, j);
                m_204->addSelection(selection);
                m_204->ensureCellVisible(i, j);
            }
        }
        if (data[i] == min && option == 1) {
            MyQTableSelection selection;
            for (int j = 0; j < cols; j++) {
                selection.init(i, j);
                selection.expandTo(i, j);
                m_204->addSelection(selection);
                m_204->ensureCellVisible(i, j);
            }
        }
    }
    if (data)
        delete[] data;
}

QString DMSStatTable::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString str;
    if (m_320) {
        switch (button) {
        case 12:
            str = tr("添加试题");
            break;
        case 11:
            str = tr("表格操作");
            break;
        case 10:
            str = tr("导入数据");
            break;
        case 9:
            str = tr("导出数据");
            break;
        case 8:
            str = tr("显示图表");
            break;
        case 7:
            str = tr("查找数据");
            break;
        case 6:
            str = tr("分类统计");
            break;
        case 5:
            str = tr("设置");
            break;
        case 4:
            str = tr("帮助");
            break;
        default:
            str = NMTitleButtonsInterface::GetButtonTip(button);
        }
    } else {
        switch (button) {
        case 7:
            str = tr("表格操作");
            break;
        case 6:
            str = tr("导入数据");
            break;
        case 5:
            str = tr("导出数据");
            break;
        case 4:
            str = tr("设置");
            break;
        default:
            str = NMTitleButtonsInterface::GetButtonTip(button);
        }
    }
    return str;
}

void DMSStatTable::DrawImage(int drawType, int dataType, double start, double step, int teamNum, bool autoTeam, bool axes, int topRow, int bottomRow, int leftCol, int rightCol)
{
    DMSGraphicWidget *widget = new DMSGraphicWidget(this);
    widget->setFixedSize(gScreenWidth, gScreenHeight - 45);
    m_216->addTab(widget, tr("图") + QString::number(++m_316));
    m_216->showPage(widget);
    DMSGraphic *graphic = new DMSGraphic();
    QRect rect(50, 8, widget->width() - 120, widget->height() - 65);
    graphic->m_200 = rect;
    graphic->m_228 = drawType;
    graphic->m_60 = dataType;
    graphic->m_40 = start;
    graphic->m_48 = step;
    graphic->m_56 = teamNum;
    graphic->m_64 = autoTeam;
    graphic->m_65 = axes;
    graphic->m_104 = this;
    widget->m_168 = graphic;
    graphic->m_108 = widget;
    graphic->HookData(topRow, bottomRow, leftCol, rightCol);
    if (drawType < 2) {
        graphic->m_72.setAutoDelete(true);
        graphic->m_72.clear();
        MyQHeader *header = getTable()->horizontalHeader();
        MyQHeader *header2 = m_204->verticalHeader();
        if (!graphic->m_65) {
            int count = rightCol - leftCol + (rightCol >= 0);
            for (int i = 0; i < count; i++)
                graphic->m_72.append(new QString(tr(" ") + header->label(leftCol + i)));
        } else {
            int count = bottomRow - topRow + (bottomRow >= 0);
            for (int i = 0; i < count; i++)
                graphic->m_72.append(new QString(tr(" ") + header2->label(topRow + i)));
        }
    }
    connect(this, SIGNAL(TableChanged(int)), graphic, SLOT(OnDataChange(int)));
    m_284.append(widget);
}

void DMSStatTable::StataddQuestion()
{
    DMSStatQuestiondlg *dialog = new DMSStatQuestiondlg(this);
    dialog->setCaption(tr("添加试题"));
    for (int i = 0; i < (int)m_252.count(); i++) {
        DMSStatResultdlg *result = m_252.at(i);
        if (result->m_220.m_36 == 32) {
            dialog->setCaption(tr("编辑试题"));
            dialog->m_216->setText(tr(result->m_220.m_40.latin1()));
        }
    }
    if (dialog->exec(true) == 1) {
        if (dialog->m_220.m_36 == 32) {
            for (int i = 0; i < (int)m_252.count(); i++) {
                DMSStatResultdlg *result = m_252.at(i);
                if (result->m_220.m_36 == 32) {
                    m_216->removePage(m_252.at(i));
                    m_252.remove(result);
                }
            }
            showStatResult(dialog->m_220.m_36, dialog->m_220.m_40);
        }
    }
    delete dialog;
}

void DMSStatTable::showStatResult(int type, QString str)
{
    DMSStatResultdlg *dialog = new DMSStatResultdlg(this);
    m_216->showPage(dialog);
    dialog->showResult(type, str);
    dialog->showMaximized();
    if (type == 32) {
        m_216->addTab(dialog, tr("试题"));
        m_252.insert(0, dialog);
    } else {
        m_216->addTab(dialog, tr("结果") + QString::number(++m_316));
        m_252.append(dialog);
    }
}

void DMSStatTable::fillTableData(QList<tag_tableList> list)
{
    cleanGraphicWidget();
    cleanStatParameter();
    cleanStatPalette();
    int cols = list.count();
    if (cols > 0) {
        int rows = 0;
        for (int i = 0; i < cols; i++) {
            int count = list.at(i)->values.count();
            if (count > rows)
                rows = count;
        }
        m_204->setNumCols(cols);
        m_204->setNumRows(rows);
        for (int i = 0; i < cols; i++) {
            tag_tableList *column = list.at(i);
            m_204->horizontalHeader()->setLabel(i, QTextCodec::codecForName("GBK")->toUnicode(column->label.latin1()));
            for (int j = 0; j < (int)column->values.count(); j++)
                m_204->setText(j, i, QTextCodec::codecForName("GBK")->toUnicode(column->values[j].latin1()));
        }
    } else {
        m_204->setNumCols(cols);
        m_204->setNumRows(0);
    }
    resizeAllCol();
}

tag_TableSelected DMSStatTable::getSelected()
{
    tag_TableSelected selected;
    MyQTableSelection selection = m_204->selection(0);
    if (selection.isActive()) {
        int top = selection.topRow();
        int left = selection.leftCol();
        int right = selection.rightCol();
        int bottom = selection.bottomRow();
        selected.leftCol = left;
        selected.topRow = top;
        selected.rightCol = right;
        selected.bottomRow = bottom;
        qDebug("####### %d %d %d %d", left, top, right, bottom);
        if (left != -1 && top != -1 && right != -1 && bottom != -1) {
            for (int i = left; i <= right; i++) {
                MyQHeader *header = m_204->horizontalHeader();
                tag_tableList *column = new tag_tableList;
                column->col = i;
                column->label = QTextCodec::codecForName("GBK")->fromUnicode(header->label(i));
                for (int j = top; j <= bottom; j++)
                    column->values.append(QTextCodec::codecForName("GBK")->fromUnicode(m_204->text(j, i)));
                selected.columns.append(column);
            }
        }
    }
    return selected;
}

void DMSStatTable::FindData()
{
    QString str;
    DMSStatFindDataSettingDlg *dialog = new DMSStatFindDataSettingDlg(this, 0, false);
    while (dialog->exec(false) == 1) {
        str = dialog->m_212->text();
        if (str == "")
            return;
        int rows = m_204->numRows();
        int cols = m_204->numCols();
        m_204->clearSelection();
        bool found = false;
        for (int i = 0; i < cols; i++) {
            for (int j = 0; j < rows; j++) {
                if (m_204->text(j, i) == str) {
                    MyQTableSelection selection;
                    found = true;
                    selection.init(j, i);
                    selection.expandTo(j, i);
                    m_204->addSelection(selection);
                    m_204->ensureCellVisible(j, i);
                }
            }
        }
        if (found)
            break;
        QMessageBox::information(0, tr("温馨提示"), tr("没有匹配的数据!"));
    }
    if (dialog)
        delete dialog;
}

tag_TableSelected DMSStatTable::getAlldata()
{
    tag_TableSelected selected;
    int rows = m_204->numRows();
    int cols = m_204->numCols();
    selected.topRow = 0;
    selected.bottomRow = rows - 1;
    selected.leftCol = 0;
    selected.rightCol = cols - 1;
    m_204->clearSelection();
    for (int i = 0; i < cols; i++) {
        MyQHeader *header = m_204->horizontalHeader();
        tag_tableList *column = new tag_tableList;
        column->label = QTextCodec::codecForName("GBK")->fromUnicode(header->label(i));
        for (int j = 0; j < rows; j++)
            column->values.append(QTextCodec::codecForName("GBK")->fromUnicode(m_204->text(j, i)));
        selected.columns.append(column);
    }
    return selected;
}

QString DMSStatTable::ComputePlural(double *data, int count)
{
    QString str("");
    int n = 0;
    double *values = CalculatePlural(data, count, &n);
    for (int i = 0; i < n; i++) {
        if (i > 0)
            str.append(";");
        str += doubleTostring(values[i]);
    }
    if (values)
        free(values);
    return str;
}

void DMSStatTable::StatSetting()
{
    DMSStatTablesetdlg *dialog = new DMSStatTablesetdlg(getTableInfo(), getRowInfo(), this);
    if (dialog->exec(false) == 1) {
        QList<tag_tableList> columns = dialog->getTableInfo();
        QList<tag_RowInfo> rows = dialog->getRowInfo();
        int numCols = dialog->getNumCols();
        int numRows = dialog->getNumRows();
        MyQHeader *header = m_204->horizontalHeader();
        MyQHeader *header2 = m_204->verticalHeader();
        m_204->setNumCols(numCols);
        m_204->setNumRows(numRows);
        for (int i = 0; i < numCols; i++)
            header->setLabel(i, QTextCodec::codecForName("GBK")->toUnicode(columns.at(i)->label.latin1()));
        for (int i = 0; i < numRows; i++)
            header2->setLabel(i, QTextCodec::codecForName("GBK")->toUnicode(rows.at(i)->label.latin1()));
        m_204->adjustRow();
        header->repaint(0, 0, header->width(), header->height());
        resizeAllCol();
        TableChanged(3);
    }
    if (dialog)
        delete dialog;
}

QList<tag_tableList> DMSStatTable::getTableInfo()
{
    QList<tag_tableList> list;
    MyQHeader *header = m_204->horizontalHeader();
    for (int i = 0; i < m_204->numCols(); i++) {
        tag_tableList *column = new tag_tableList;
        column->col = i;
        column->label = QTextCodec::codecForName("GBK")->fromUnicode(header->label(i));
        list.append(column);
    }
    return list;
}

QList<tag_RowInfo> DMSStatTable::getRowInfo()
{
    QList<tag_RowInfo> list;
    MyQHeader *header = m_204->verticalHeader();
    for (int i = 0; i < m_204->numRows(); i++) {
        tag_RowInfo *info = new tag_RowInfo;
        info->row = i;
        info->label = QTextCodec::codecForName("GBK")->fromUnicode(header->label(i));
        list.append(info);
    }
    return list;
}

DMSStatTable::DMSStatTable(QWidget *parent, char *name, WFlags wFlags)
    : NMQMainWindow(parent, name, wFlags)
{
    m_332 = 0;
    m_316 = 0;
    m_329 = false;
    initUI();
    m_208 = -1;
    m_212 = -1;
    m_209 = false;
    m_336 = 0;
    m_284.setAutoDelete(false);
    SetCustomButtons(9);
    m_320 = true;
}

DMSStatTable::DMSStatTable(bool, QWidget *parent, char *name, WFlags f)
    : NMQMainWindow(parent, name, f)
{
    m_332 = 0;
    m_316 = 0;
    initUI();
    m_208 = -1;
    m_212 = -1;
    m_209 = false;
    m_336 = 0;
    m_284.setAutoDelete(false);
    SetCustomButtons(4);
    m_320 = false;
}

void DMSStatTable::initUI()
{
    onInitMain();
    if (gScreenFlag == 1) {
        ROWCOUNT = 7;
        COLCOUNT = 9;
    }
    qApp->installEventFilter(this);
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("统计"));
    setFont(QFont("times", 14, 50));
    setFixedSize(gScreenWidth, gScreenHeight);
    QBoxLayout *layout = new QHBoxLayout(this);
    m_216 = new QTabWidget(this);
    layout->addWidget(m_216);
    m_216->setFocusPolicy(NoFocus);
    m_204 = new DMSNumTable(this);
    m_216->addTab(m_204, tr("表格"));
    m_216->showPage(m_204);
    m_204->setSorting(false);
    m_204->setSelectionMode(MyQTable::Multi);
    m_204->setShowGrid(true);
    m_204->setNumRows(ROWCOUNT);
    m_204->setNumCols(COLCOUNT);
    connect(m_204, SIGNAL(valueChanged(int,int)), this, SLOT(ItemChanged(int,int)));
    initFunctionMenu();
    initTableOPMenu();
    resizeAllCol();
}

void DMSStatTable::initTableOPMenu()
{
    m_344 = new QPopupMenu(this);
    m_344->setFont(QFont("times", 14, 50));
    m_344->insertItem(tr("新建"), 8);
    m_344->insertSeparator();
    QPopupMenu *popupMenu = new QPopupMenu(this);
    popupMenu->setFont(QFont("times", 14, 50));
    m_344->insertItem(tr("插入一行"), popupMenu);
    popupMenu->insertItem(tr("前面插入"), 0);
    popupMenu->insertItem(tr("后面插入"), 1);
    popupMenu = new QPopupMenu(this);
    popupMenu->setFont(QFont("times", 14, 50));
    m_344->insertItem(tr("插入一列"), popupMenu);
    popupMenu->insertItem(tr("前面插入"), 2);
    popupMenu->insertItem(tr("后面插入"), 3);
    m_344->insertItem(tr("删除一行"), 4);
    m_344->insertItem(tr("删除一列"), 5);
    m_344->insertSeparator();
    popupMenu = new QPopupMenu(this);
    popupMenu->setFont(QFont("times", 14, 50));
    m_344->insertItem(tr("排序"), popupMenu);
    popupMenu->insertItem(tr("升序"), 6);
    popupMenu->insertItem(tr("降序"), 7);
    (new QPopupMenu(this))->setFont(QFont("times", 14, 50));
    m_344->insertItem(tr("数值计算"), 9);
    popupMenu = new QPopupMenu(this);
    m_348 = popupMenu;
    popupMenu->setFont(QFont("times", 14, 50));
    m_348->insertItem(tr("删除当前图表"), 0);
    m_348->insertItem(tr("数值计算"), 1);
}

void DMSStatTable::InsertRow(bool before)
{
    int row = m_204->currentRow();
    int rows = m_204->numRows();
    if (rows >= 500) {
        QMessageBox::warning(0, tr("警告"), tr("超过最大行数!"));
        return;
    }
    m_212 = -1;
    m_204->setNumRows(rows + 1);
    MyQHeader *header = m_204->verticalHeader();
    int i;
    for (i = rows; i > row + !before; i--) {
        m_204->swapRows(i - 1, i);
        if (header->label(i - 1) != QString::number(i - 1)) {
            header->setLabel(i, header->label(i - 1));
            header->setLabel(i - 1, QString::number(i - 1));
        }
    }
    m_204->cleanRow(i);
    header->setLabel(i, QString::number(i));
}

void DMSStatTable::InsertCol(bool before)
{
    int col = m_204->currentColumn();
    int cols = m_204->numCols();
    if (cols >= 500) {
        QMessageBox::warning(0, tr("警告"), tr("超过最大列数!"));
        return;
    }
    m_204->setNumCols(cols + 1);
    if (m_212 > col)
        m_212++;
    else if (m_212 == col && before)
        m_212++;
    MyQHeader *header = m_204->horizontalHeader();
    int i;
    for (i = cols; i > col + !before; i--) {
        m_204->swapColumns(i - 1, i);
        if (header->label(i - 1) != getDefaultLabel(i - 1)) {
            header->setLabel(i, header->label(i - 1));
            header->setLabel(i - 1, getDefaultLabel(i - 1));
        }
    }
    m_204->cleanCol(i);
    header->setLabel(i, getDefaultLabel(i));
    m_204->adjustColumn(cols);
}

void DMSStatTable::DelRow()
{
    int row = m_204->currentRow();
    int col = m_204->currentColumn();
    int rows = m_204->numRows();
    if (rows > 1) {
        MyQHeader *header = m_204->verticalHeader();
        for (int i = row; i < rows - 1; i++) {
            m_204->swapRows(i, i + 1);
            if (header->label(i + 1) == QString::number(i + 1))
                header->setLabel(i, QString::number(i));
            else
                header->setLabel(i, header->label(i + 1));
        }
        m_204->setNumRows(rows - 1);
        if (row == rows - 1)
            row--;
        m_204->setCurrentCell(row, col);
        m_212 = -1;
    }
}

void DMSStatTable::DelCol()
{
    int row = m_204->currentRow();
    int col = m_204->currentColumn();
    int cols = m_204->numCols();
    if (cols > 1) {
        MyQHeader *header = m_204->horizontalHeader();
        for (int i = col; i < cols - 1; i++) {
            m_204->swapColumns(i, i + 1);
            if (header->label(i + 1) == getDefaultLabel(i + 1))
                header->setLabel(i, getDefaultLabel(i));
            else
                header->setLabel(i, header->label(i + 1));
        }
        m_204->setNumCols(cols - 1);
        if (col == cols - 1)
            col--;
        m_204->setCurrentCell(row, col);
        if (col <= m_212)
            m_212--;
    }
}

int DMSStatTable::getTableChage()
{
    short changed = 0;
    for (int i = 0; i < m_204->numRows(); i++) {
        for (int j = 0; j < m_204->numCols(); j++) {
            if (m_204->text(i, j) != "") {
                changed = 1;
                break;
            }
        }
    }
    if ((int)m_284.count() > 0)
        changed = 1;
    if ((int)m_252.count() > 0)
        changed = 1;
    if ((int)m_220.count() > 0)
        return 1;
    return changed;
}

DMSStatTable::~DMSStatTable()
{
    if (m_336) {
        delete m_336;
        m_336 = 0;
    }
    cleanGraphicWidget();
    cleanStatParameter();
    cleanStatPalette();
    qApp->removeEventFilter(this);
}

SortStruct::SortStruct()
{
    m_0 = 0;
}

SortStruct::SortStruct(const SortStruct &other)
{
    m_0 = other.m_0;
    m_4 = other.m_4;
    m_8 = other.m_8;
}

void DMSStatTable::cleanGraphicWidget()
{
    for (int i = 0; i < (int)m_284.count(); i++) {
        m_216->removePage(m_284.at(i));
        m_284.at(i)->close(false);
    }
    m_284.clear();
    m_316 = 0;
}

void DMSStatTable::cleanStatPalette()
{
    for (int i = 0; i < (int)m_220.count(); i++) {
        m_216->removePage(m_220.at(i));
        delete m_220.at(i);
    }
    m_220.clear();
    m_316 = 0;
}

void DMSStatTable::cleanStatParameter()
{
    for (int i = 0; i < (int)m_252.count(); i++) {
        m_216->removePage(m_252.at(i));
        delete m_252.at(i);
    }
    m_252.clear();
    m_316 = 0;
}

void DMSStatTable::RemoveTab(QWidget *widget)
{
    m_216->removePage(widget);
    m_284.remove((DMSGraphicWidget *)widget);
    widget->close(false);
}

void DMSStatTable::DelCurrentGraphic()
{
#ifdef NOAH_HOST_RESIZE
    int id = m_348->exec(QPoint(noahWindowRight(this) - 200, 26 + noahWindowShift(this).y()));
#else
    int id = m_348->exec(QPoint(gScreenWidth - 200, 26));
#endif
    if (id < 0)
        return;
    if (id == 0) {
        QWidget *widget = m_216->currentPage();
        if (widget != m_204 && widget) {
            m_216->removePage(widget);
            if (m_284.find((DMSGraphicWidget *)widget) != -1) {
                m_284.remove((DMSGraphicWidget *)widget);
                widget->close(false);
            } else if (m_252.find((DMSStatResultdlg *)widget) != -1) {
                m_252.remove((DMSStatResultdlg *)widget);
                delete widget;
            } else if (m_220.find((DMSStatPalettedlg *)widget) != -1) {
                m_220.remove((DMSStatPalettedlg *)widget);
                delete widget;
            }
        }
    } else if (id == 1) {
        DMSStatCalculatordlg *dialog = new DMSStatCalculatordlg(this, 0, false);
        dialog->move(70, 10);
        dialog->exec(false);
        delete dialog;
    }
}

QString DMSStatTable::getPageLable(QWidget *widget)
{
    return m_216->tabLabel(widget);
}

QString DMSStatTable::ComputeSum(double *data, int count)
{
    double sum = 0.0;
    for (int i = 0; i < count; i++)
        sum += data[i];
    return doubleTostring(sum);
}

QString DMSStatTable::ComputeMax(double *data, int count)
{
    double max = data[0];
    for (int i = 1; i < count; i++) {
        max = max > data[i] ? max : data[i];
    }
    return doubleTostring(max);
}

QString DMSStatTable::ComputeMin(double *data, int count)
{
    double min = data[0];
    for (int i = 1; i < count; i++) {
        min = min < data[i] ? min : data[i];
    }
    return doubleTostring(min);
}

QString DMSStatTable::ComputeArithAverage(double *data, int count)
{
    return doubleTostring(CalculateArithmeticAverage(data, count, 1));
}

QString DMSStatTable::ComputeWeightAverage(double *data, int count)
{
    return doubleTostring(CalculateArithmeticAverage(data, count, 2));
}

QString DMSStatTable::ComputeMedian(double *data, int count)
{
    return doubleTostring(CalculateArithmeticAverage(data, count, 3));
}

QString DMSStatTable::ComputeVariance(double *data, int count)
{
    return doubleTostring(CalculateArithmeticAverage(data, count, 4));
}

QString DMSStatTable::ComputeStdDeviation(double *data, int count)
{
    return doubleTostring(CalculateArithmeticAverage(data, count, 5));
}

QString DMSStatTable::ComputePoor(double *data, int count)
{
    return doubleTostring(CalculateArithmeticAverage(data, count, 6));
}

QString DMSStatTable::doubleTostring(double value)
{
    char text[HOST_TEXT(260)] = "";
    sprintf(text, "%f", value);
    for (int i = strlen(text) - 1; i >= 0; i--) {
        if (text[i] == '.') {
            text[i] = 0;
            break;
        }
        if (text[i] != '0')
            break;
        text[i] = 0;
    }
    return QString(text);
}

QString DMSStatTable::ComputeStylebook(double *data, int count)
{
    return doubleTostring(count);
}

QString DMSStatTable::ComputeSquareSum(double *data, int count)
{
    return doubleTostring(CalculateArithmeticAverage(data, count, 7));
}

SortStruct &SortStruct::operator=(const SortStruct &other)
{
    if (this != &other) {
        m_0 = other.m_0;
        m_4 = other.m_4;
        m_8 = other.m_8;
    }
    return *this;
}

void DMSStatTable::resizeAllCol()
{
    int cols = m_204->numCols();
    for (int i = 0; i < cols; i++)
        m_204->adjustColumn(i);
}

void DMSStatTable::clearAllCells()
{
    int rows = m_204->numRows();
    int cols = m_204->numCols();
    for (int i = 0; i < cols; i++)
        for (int j = 0; j < rows; j++)
            m_204->clearCell(j, i);
}

MyQTable*DMSStatTable::getTable()
{
    return m_204;
}

double DMSStatTable::bigValue(double *data, double count)
{
    double big = fabs(data[0]);
    for (int i = 1; i < count; i++)
        big = big > fabs(data[i]) ? big : fabs(data[i]);
    return big;
}

void DMSStatTable::initFunctionMenu()
{
    m_332 = s_functions;
}

int MyThreadfunction(void *void2)
{
    return 0;
}

static inline int compareText(const SortStruct &a, const SortStruct &b)
{
    return DMSStatTable::Compare(QTextCodec::codecForName("GBK")->fromUnicode(a.m_4), QTextCodec::codecForName("GBK")->fromUnicode(b.m_4));
}
