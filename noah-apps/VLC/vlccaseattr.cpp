/* vlccaseattr.cpp: vlcCaseAttr. See vlccaseattr.h. */

#include <iostream>
#include <qlist.h>
#include <qpushbutton.h>
#include "nk2messagebox.h"
#include <qtextcodec.h>
#include <stdlib.h>
#include "vlcdata.h"
#include "vlcguifun.h"
#include <qvbox.h>
#include <stdio.h>
#include <qiconset.h>
#include <qcursor.h>
#include "nk2skinbutton.h"
#include <qspinbox.h>
#include "vlctable.h"
#include <qcheckbox.h>
#include "vlcaddleechdom.h"
#include "vlccaseattr.h"
#include <qapplication.h>
#include <qmessagebox.h>
#include <qheader.h>
#include "vlcequationamend.h"
#include "vlcdefs.h"
#include "vlcmatamend.h"
#include <qmap.h>
#include "vlcsearchequation.h"
#include <qtabwidget.h>
#include "vlallbl.h"
#include <qregexp.h>
#include <qslider.h>
#include "vlcequationadd.h"
#include <qgroupbox.h>
#include <qpainter.h>
#include <qtimer.h>
#include <qimage.h>
#include "mytoolbar.h"
#include "vlcolorlabel.h"
#include <qpopupmenu.h>
#include "vldeps.h"
#include "vlcsetvalue.h"

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */

static const char* s_btnIcons[] = { "edit", "add", "delete", "clean" };
static const char* s_btnTips[] = {
    "\xd0\xde\xb8\xc4",   /* 修改 */
    "\xcc\xed\xbc\xd3",   /* 添加 */
    "\xc9\xbe\xb3\xfd",   /* 删除 */
    "\xc8\xab\xb2\xbf\xc9\xbe\xb3\xfd",   /* 全部删除 */
};
static const char* s_noteTips[] = {
    "o",
    "\xa1\xfc",   /* ↑ */
    "\xa1\xfd",   /* ↓ */
    "=",
    "\xa1\xfa",   /* → */
    "\xa1\xf7",   /* △ */
    "\xa1\xc0",   /* ± */
    "\xa1\xe6",   /* ℃ */
    "\xa6\xc1",   /* α */
    "\xa6\xc2",   /* β */
    "\xa6\xc3",   /* γ */
    "\xb1\xe4\xc1\xbf",   /* 变量 */
};
static const char* s_noteIcons[] = { "bicon1", "bicon2", "bicon3", "bicon4", "bicon5", "bicon6",
                                     "bicon7", "bicon8", "bicon9", "bicon10", "bicon11", "bicon12" };

allbl tmp_myallbl;           /* the variables and the container the dialogs work on */
RONGQI tmp_myrq;
FANGCHENGSHI tmp_fcs;        /* not used */

void vlcCaseAttr::valueChangeFun(int value)
{
    m_speed = value;
}

void vlcCaseAttr::setControlDisable()
{
    m_ok->setEnabled(false);
    m_setValue->setEnabled(false);
    m_search->setEnabled(false);
    for (int i = 0; i < 4; i++)
        m_buttons[i]->setEnabled(false);
}

void vlcCaseAttr::setButtonEnabled()
{
    int page = m_tab->currentPageIndex();
    if (page < 0 || page > 1)
        return;
    if (m_table[page]->numRows() == 0) {
        m_buttons[0]->setEnabled(false);
        m_buttons[2]->setEnabled(false);
        m_buttons[3]->setEnabled(false);
        m_setValue->hide();
    } else {
        if (doing_key != 0) {
            m_buttons[0]->setEnabled(false);
            m_buttons[2]->setEnabled(false);
            m_buttons[3]->setEnabled(false);
        } else {
            m_buttons[0]->setEnabled(true);
            m_buttons[2]->setEnabled(true);
            m_buttons[3]->setEnabled(true);
        }
        m_setValue->show();
    }
}

void vlcCaseAttr::currentChanged(QWidget* page)
{
    m_setValue->hide();
    m_search->hide();
    if (page == m_page[0])
        m_setValue->show();
    if (page == m_page[1])
        m_search->show();
    if (page == m_page[0] || page == m_page[1]) {
        for (int i = 0; i < 4; i++)
            m_buttons[i]->show();
    }
    if (page == m_page[2]) {
        for (int i = 0; i < 4; i++)
            m_buttons[i]->hide();
    }
    setButtonEnabled();
}

/* The loop over the reagents counts in page, so that a container's equations go as well when it had one reagent. */
void vlcCaseAttr::deleteAll()
{
    int page = m_tab->currentPageIndex();
    if (m_table[page]->numRows() == 0)
        return;
    if (!m_table[page]->deleteAll())
        return;
    if (page == 0) {
        for (; page < tmp_myrq.yp_count; page++) {
            tmp_myrq.yp_name[page] = "";
            tmp_myrq.d2256[page] = 0;
            tmp_myrq.d656[page] = 0;
            tmp_myrq.yp[page] = 0;
        }
        tmp_myrq.yp_count = 0;
    }
    if (page == 1)
        tmp_myrq.fcs_count = 0;
    setButtonEnabled();
}

void vlcCaseAttr::clickDingYiBianLiang()
{
    vlcSetValue dlg(m_table[0]->currentRow(), this);
    dlg.exec();
}

void vlcCaseAttr::clickCheck(int no)
{
    if (no > 0)
        return;
    if (m_auto->isChecked())
        m_lizi->show();
    else
        m_lizi->hide();
}

void vlcCaseAttr::initCount()
{
    tmp_myrq = *myrq[adjust_no];
    tmp_myallbl.num = myallbl.num;
    for (int i = 0; i < 300; i++) {
        tmp_myallbl.b[i].i0 = myallbl.b[i].i0;
        tmp_myallbl.b[i].i4 = myallbl.b[i].i4;
        tmp_myallbl.b[i].i8 = myallbl.b[i].i8;
        tmp_myallbl.b[i].i12 = myallbl.b[i].i12;
        tmp_myallbl.b[i].i16 = myallbl.b[i].i16;
        tmp_myallbl.b[i].i20 = myallbl.b[i].i20;
        tmp_myallbl.b[i].i24 = myallbl.b[i].i24;
        tmp_myallbl.b[i].i28 = myallbl.b[i].i28;
        tmp_myallbl.b[i].i32 = myallbl.b[i].i32;
        tmp_myallbl.b[i].i36 = myallbl.b[i].i36;
        tmp_myallbl.b[i].i40 = myallbl.b[i].i40;
        tmp_myallbl.b[i].i44 = myallbl.b[i].i44;
        tmp_myallbl.b[i].i48 = myallbl.b[i].i48;
        tmp_myallbl.b[i].name = myallbl.b[i].name;
        tmp_myallbl.b[i].text = myallbl.b[i].text;
        tmp_myallbl.b[i].value = myallbl.b[i].value;
        tmp_myallbl.b[i].s64 = myallbl.b[i].s64;
    }
}

/* page is used up as in deleteAll(): with the only reagent goes an equation. The variable names of the reagents
 * behind the deleted one stay where they were. */
void vlcCaseAttr::deleted()
{
    int page = m_tab->currentPageIndex();
    if (m_table[page]->numRows() == 0)
        return;
    int row = m_table[page]->currentRow();
    if (!m_table[page]->deleteRow(row))
        return;
    m_table[page]->numRows();
    if (page == 0) {
        if (tmp_myrq.s3856[row] != "")
            tmp_myallbl.deletebl(tmp_myallbl.nametoindex(tmp_myrq.s3856[row]));
        if (tmp_myrq.s3456[row] != "")
            tmp_myallbl.deletebl(tmp_myallbl.nametoindex(tmp_myrq.s3456[row]));
        for (page = row; page < tmp_myrq.yp_count; page++) {
            tmp_myrq.yp_name[page] = tmp_myrq.yp_name[page + 1];
            tmp_myrq.d2256[page] = tmp_myrq.d2256[page + 1];
            tmp_myrq.d656[page] = tmp_myrq.d656[page + 1];
            tmp_myrq.yp[page] = tmp_myrq.yp[page + 1];
        }
        tmp_myrq.yp_count--;
    }
    if (page == 1) {
        for (int i = row; i < 49; i++)
            tmp_myrq.fcs[i] = tmp_myrq.fcs[i + 1];
        tmp_myrq.fcs_count--;
    }
    setButtonEnabled();
}

void vlcCaseAttr::addOneYP(QString yp, double mol, double zhiliang, double tiji)
{
    int count = m_table[0]->numRows();
    int i;
    for (i = 0; i < count; i++) {
        if (m_table[0]->text(i, 0) == yp)
            break;
    }
    if (i == count) {
        m_table[0]->setNumRows(count + 1);
        m_table[0]->setText(count, 0, yp);
        m_table[0]->setText(count, 1, QString::number(mol));
        m_table[0]->setText(count, 2, QString::number(zhiliang));
        tmp_myrq.yp_count++;
        tmp_myrq.yp_name[count] = yp;
        tmp_myrq.d2256[count] = mol;
        tmp_myrq.d656[count] = zhiliang;
        int no = allyp_name_to_index(yp, true);
        if (no >= 0)
            tmp_myrq.yp[count] = all_yp[no];
    } else {
        m_table[0]->setText(i, 1, QString::number(m_table[0]->text(i, 1).toDouble() + mol));
        m_table[0]->setText(i, 2, QString::number(m_table[0]->text(i, 2).toDouble() + zhiliang));
        tmp_myrq.d2256[i] = mol;
        tmp_myrq.d656[i] = zhiliang;
    }
    m_table[0]->currentChangedFun(i, 0);
    m_table[0]->setFocus();
    setButtonEnabled();
}

void vlcCaseAttr::amend()
{
    int row = m_table[0]->currentRow();
    double mol = 0;
    double zhiliang = 0;
    if (m_tab->currentPageIndex() == 0) {
        vlcMatAmend dlg(m_table[0]->text(row, 0), m_table[0]->text(row, 1), m_table[0]->text(row, 2), this);
        if (dlg.exec() == 1) {
            dlg.getData(&mol, &zhiliang);
            m_table[0]->setText(row, 1, QString::number(mol));
            m_table[0]->setText(row, 2, QString::number(zhiliang));
            tmp_myrq.d2256[row] = mol;
            tmp_myrq.d656[row] = zhiliang;
        }
    } else {
        vlcEquationAmend dlg(m_table[1]->currentRow(), this);
        dlg.exec();
    }
}

void vlcCaseAttr::showRqYpLiang()
{
    QString s;
    if (adjust_key > 100 && adjust_key < 300) {
        m_table[0]->setNumRows(myrq[adjust_no]->yp_count);
        for (int i = 0; i < myrq[adjust_no]->yp_count; i++) {
            m_table[0]->setText(i, 0, myrq[adjust_no]->yp_name[i]);
            m_table[0]->setText(i, 1, QString::number(myrq[adjust_no]->d2256[i]));
            m_table[0]->setText(i, 2, QString::number(myrq[adjust_no]->d656[i]));
        }
        m_table[1]->setNumRows(myrq[adjust_no]->fcs_count);
        for (int i = 0; i < tmp_myrq.fcs_count; i++) {
            s = zuHeFangChengShi(&myrq[adjust_no]->fcs[i]);
            m_table[1]->setText(i, 0, " " + s);
        }
    }
}

void vlcCaseAttr::clickBut(int no)
{
    if (no < 11)
        m_edit->insert(tr(s_noteTips[no]));
    else
        m_edit->insert("{}");
}

vlcCaseAttr::~vlcCaseAttr()
{
}

void vlcCaseAttr::addLeechdom()
{
    int i, count;
    for (i = 0; i < tmp_myrq.yp_count; i++) {
        tmp_myrq.yp_name[i] = "";
        tmp_myrq.d656[i] = 0;
        tmp_myrq.d2256[i] = 0;
        tmp_myrq.yp[i] = 0;
    }
    tmp_myrq.yp_count = 0;
    count = m_table[0]->numRows();
    for (i = 0; i < count; i++) {
        int no = allyp_name_to_index(m_table[0]->text(i, 0), true);
        if (no >= 0)
            tmp_myrq.yp[tmp_myrq.yp_count] = all_yp[no];
        tmp_myrq.yp_name[tmp_myrq.yp_count] = m_table[0]->text(i, 0);
        tmp_myrq.d2256[tmp_myrq.yp_count] = m_table[0]->text(i, 1).toDouble();
        tmp_myrq.d656[tmp_myrq.yp_count] = m_table[0]->text(i, 2).toDouble();
        tmp_myrq.yp_count++;
    }
    tmp_myrq.w156[2] = m_auto->isChecked();
    tmp_myrq.w16264[0] = m_lizi->isChecked();
    tmp_myrq.w16264[1] = m_rongjie->isChecked();
    tmp_myrq.w16264[2] = m_speed;
    tmp_myrq.zhu_shi.color = qcolorToInt(m_color->getColor());
    tmp_myrq.zhu_shi.lines.clear();
    count = m_edit->numLines();
    for (i = 0; i < count; i++) {
        tmp_myrq.zhu_shi.lines.append(m_edit->textLine(i));
    }
    QPainter p(this);
    int width = 0;
    for (i = 0; i < count; i++) {
        int w = p.fontMetrics().width(m_edit->textLine(i));
        if (w > width)
            width = w;
    }
    tmp_myrq.zhu_shi.w12 = width;
    tmp_myrq.zhu_shi.w28 = YI_FONT_HEIGHT;
    tmp_myrq.zhu_shi.w16 = (int)(YI_FONT_HEIGHT * 1.1 * count);
    *myrq[adjust_no] = tmp_myrq;
    myallbl.num = tmp_myallbl.num;
    for (i = 0; i < 300; i++) {
        myallbl.b[i].i0 = tmp_myallbl.b[i].i0;
        myallbl.b[i].i4 = tmp_myallbl.b[i].i4;
        myallbl.b[i].i8 = tmp_myallbl.b[i].i8;
        myallbl.b[i].i12 = tmp_myallbl.b[i].i12;
        myallbl.b[i].i16 = tmp_myallbl.b[i].i16;
        myallbl.b[i].i20 = tmp_myallbl.b[i].i20;
        myallbl.b[i].i24 = tmp_myallbl.b[i].i24;
        myallbl.b[i].i28 = tmp_myallbl.b[i].i28;
        myallbl.b[i].i32 = tmp_myallbl.b[i].i32;
        myallbl.b[i].i36 = tmp_myallbl.b[i].i36;
        myallbl.b[i].i40 = tmp_myallbl.b[i].i40;
        myallbl.b[i].i44 = tmp_myallbl.b[i].i44;
        myallbl.b[i].i48 = tmp_myallbl.b[i].i48;
        myallbl.b[i].name = tmp_myallbl.b[i].name;
        myallbl.b[i].text = tmp_myallbl.b[i].text;
        myallbl.b[i].value = tmp_myallbl.b[i].value;
        myallbl.b[i].s64 = tmp_myallbl.b[i].s64;
    }
    accept();
}

void vlcCaseAttr::initTitleWidgets()
{
    QString normal;
    QString clicked;
    QString gray;
    for (int i = 0; i < 4; i++) {
        normal = clicked = gray = s_btnIcons[i];
        if (!normal.isEmpty()) {
            clicked += QString("_clk");
            gray += QString("_gry");
        }
        m_buttons[i] = new NK2SkinButton(customBar(),
                                         vlcLoadPixmap(normal),
                                         vlcLoadPixmap(clicked),
                                         vlcLoadPixmap(gray),
                                         tr(s_btnTips[i]));
    }
    connect(m_buttons[0], SIGNAL(clicked()), this, SLOT(amend()));
    connect(m_buttons[1], SIGNAL(clicked()), this, SLOT(add()));
    connect(m_buttons[2], SIGNAL(clicked()), this, SLOT(deleted()));
    connect(m_buttons[3], SIGNAL(clicked()), this, SLOT(deleteAll()));
}

void vlcCaseAttr::initTableData(int page)
{
    QString s;
    if (page < 0 || page > 2)
        return;
    form4_show_key = 1;
    switch (page) {
    case 0:
        m_count[0] = tmp_myrq.yp_count;
        m_table[0]->setNumRows(tmp_myrq.yp_count);
        for (int i = 0; i < m_count[0]; i++) {
            m_table[0]->setText(i, 0, tmp_myrq.yp_name[i]);
            m_table[0]->setText(i, 1, QString::number(tmp_myrq.d2256[i]));
            m_table[0]->setText(i, 2, QString::number(tmp_myrq.d656[i]));
        }
        setButtonEnabled();
        break;
    case 1:
        m_count[1] = tmp_myrq.fcs_count;
        m_table[1]->setNumRows(tmp_myrq.fcs_count);
        for (int i = 0; i < tmp_myrq.fcs_count; i++) {
            s = zuHeFangChengShi(&tmp_myrq.fcs[i]);
            m_table[1]->setText(i, 0, " " + s);
        }
        setButtonEnabled();
        break;
    case 2:
        if (tmp_myrq.w156[2] == 1) {
            m_auto->setChecked(true);
            m_lizi->show();
            m_lizi->setChecked(true);
        } else {
            m_auto->setChecked(false);
            m_lizi->setChecked(false);
        }
        m_lizi->setChecked(tmp_myrq.w16264[0]);
        m_rongjie->setChecked(tmp_myrq.w16264[1]);
        m_slider->setValue(tmp_myrq.w16264[2]);
        m_speed = tmp_myrq.w16264[2];
        for (uint i = 0; i < tmp_myrq.zhu_shi.lines.count(); i++)
            m_edit->insertLine(tmp_myrq.zhu_shi.lines[i]);
        break;
    }
}

/* Adds the equations of the file whose reactants (way 1: and products) are all in the container. */
void vlcCaseAttr::clickZiDongSouSuo()
{
    bool lizi = true;
    bool kuozhan = true;
    int way = 0;
    vlcSearchEquation dlg(this);
    if (dlg.exec() == 1) {
        dlg.getSearchSet(&lizi, &kuozhan, &way);
        for (int i = 0; i < all_fcs_count; i++) {
            if (!lizi && all_fcs[i]->fanying_type == tr("\xc0\xeb\xd7\xd3"))   /* 离子 */
                continue;
            if (!kuozhan && all_fcs[i]->fanying_type == tr("\xc0\xa9\xd5\xb9"))   /* 扩展 */
                continue;
            if (!fcsTiaoJianIsValid(all_fcs[i], -1))
                continue;
            int no, source, target;
            for (source = 0; source < all_fcs[i]->source_count; source++) {
                no = -1;
                for (int k = 0; k < tmp_myrq.yp_count; k++) {
                    if (tmp_myrq.yp_name[k] == all_fcs[i]->a_source[source]) {
                        no = k;
                        break;
                    }
                }
                if (no == -1)
                    break;
            }
            for (target = 0; target < all_fcs[i]->target_count; target++) {
                no = -1;
                for (int k = 0; k < tmp_myrq.yp_count; k++) {
                    if (tmp_myrq.yp_name[k] == all_fcs[i]->a_target[target]) {
                        no = k;
                        break;
                    }
                }
                if (no == -1)
                    break;
            }
            if ((way == 0 && all_fcs[i]->source_count == source)
                || (way == 1 && all_fcs[i]->source_count == source && all_fcs[i]->target_count == target)) {
                no = -1;
                for (int k = 0; k < tmp_myrq.fcs_count; k++) {
                    if (comp_fcs(&tmp_myrq.fcs[k], all_fcs[i], 1) == 1) {
                        no = k;
                        break;
                    }
                }
                if (no == -1) {
                    tmp_myrq.fcs[tmp_myrq.fcs_count] = *all_fcs[i];
                    tmp_myrq.fcs_count++;
                }
            }
        }
        initTableData(1);
    }
    setButtonEnabled();
}

void vlcCaseAttr::initWinC()
{
    static int x = 160;
    QString normal;
    QString clicked;
    QString gray;
    QPainter p(this);
    int h = YI_FONT_HEIGHT;
    int w = YI_FONT_WIDTH;
    m_page[2] = new QVBox(m_tab);
    m_tab->addTab(m_page[2], tr("\xc8\xdd\xc6\xf7\xcf\xe0\xb9\xd8\xc9\xe8\xd6\xc3"));   /* 容器相关设置 */
    QFrame* frame = new QFrame(m_page[2]);
    m_editBox = new QGroupBox(frame);
    m_editBox->setGeometry(5, 5, 190, 80);
    m_edit = new QMultiLineEdit(m_editBox);
    m_edit->setGeometry(2, 2, m_editBox->width() - 4, m_editBox->height() - 4);
    m_edit->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_edit->setWrapPolicy(QMultiLineEdit::Anywhere);
    m_edit->setFrameStyle(QFrame::NoFrame);
    x = m_editBox->width() + 16;
    int y = 5;
    for (int i = 0; i < 12; i++) {
        normal = clicked = gray = s_noteIcons[i];
        if (!normal.isEmpty()) {
            clicked += QString("_clk");
            gray += QString("_gry");
        }
        m_noteButtons[i] = new NK2SkinButton(frame,
                                             vlcLoadPixmap(normal),
                                             vlcLoadPixmap(clicked),
                                             vlcLoadPixmap(gray),
                                             tr(s_noteTips[i]));
        m_noteButtons[i]->setGeometry(x, y, 21, 21);
        m_noteGroup.insert(m_noteButtons[i]);
        if (i == 5) {
            x = m_editBox->width() + 16;
            y += 23;
        } else
            x += 23;
    }
    y = m_edit->height() + 12;
    m_auto = new QCheckBox(tr("\xd6\xc7\xc4\xdc\xb4\xa6\xc0\xed\xb7\xb4\xd3\xa6"), frame);   /* 智能处理反应 */
    m_auto->setGeometry(5, y, 5 * w, h);
    m_checkGroup.insert(m_auto);
    m_lizi = new QCheckBox(tr("\xbf\xbc\xc2\xc7\xc0\xeb\xd7\xd3\xb7\xb4\xd3\xa6"), frame);   /* 考虑离子反应 */
    m_lizi->setGeometry(160, y, 5 * w, h);
    m_checkGroup.insert(m_lizi);
    m_lizi->hide();
    y += m_lizi->height() + 7;
    m_rongjie = new QCheckBox(tr("\xbc\xc6\xcb\xe3\xce\xef\xd6\xca\xb5\xc4\xc8\xdc\xbd\xe2\xba\xcd\xce\xf6\xb3\xf6"), frame);   /* 计算物质的溶解和析出 */
    m_rongjie->setGeometry(5, y, 7 * w, h);
    m_checkGroup.insert(m_rongjie);
    QLabel* label = new QLabel(tr("\xce\xc4\xd7\xd6\xd1\xd5\xc9\xab:"), frame);   /* 文字颜色: */
    label->setGeometry(m_rongjie->x() + m_rongjie->width() + 5, y, 3 * w, h);
    m_color = new vlColorLabel(QColor(tmp_myrq.zhu_shi.color), frame);
    m_color->setGeometry(label->x() + label->width() + 5, y, 30, 20);
    y += m_rongjie->height() + 7;
    label = new QLabel(tr("\xb7\xb4\xd3\xa6\xcb\xd9\xb6\xc8\xb5\xf7\xbd\xda:"), frame);   /* 反应速度调节: */
    label->setGeometry(5, y, 5 * w, h);
    x = label->x() + label->width() + 5;
    m_slider = new QSlider(1, 100, 1, 50, QSlider::Horizontal, frame);
    m_slider->setGeometry(x, y, 7 * w, h + h / 2);
    m_slider->setTickmarks(QSlider::Below);
    connect(m_slider, SIGNAL(valueChanged (int)), this, SLOT(valueChangeFun (int)));
    y += m_slider->height() + 7;
    label = new QLabel(tr("*0.1"), frame);
    label->setGeometry(m_slider->x(), y, w, h);
    label = new QLabel(tr("*10"), frame);
    label->setGeometry(m_slider->x() + m_slider->width() - w, y, w, h);
    setFocusProxy(m_edit);
    connect(&m_noteGroup, SIGNAL(clicked (int)), this, SLOT(clickBut (int)));
    connect(&m_checkGroup, SIGNAL(clicked (int)), this, SLOT(clickCheck (int)));
    initTableData(2);
}

void vlcCaseAttr::initWinB()
{
    m_page[1] = new QVBox(m_tab);
    m_count[1] = 51;
    m_table[1] = new vlcTable(m_count[1], 1, AlignLeft | AlignVCenter, m_page[1]);
    m_table[1]->setGeometry(0, 0, 320, 100);
    m_table[1]->setColumnWidth(0, 480);
    m_table[1]->horizontalHeader()->setLabel(0, tr("\xb7\xbd\xb3\xcc\xca\xbd"));   /* 方程式 */
    m_table[1]->setSelectionMode(QTable::NoSelection);
    m_table[1]->setTabelHeadBeginText(tr("\xd0\xf2\xba\xc5"));   /* 序号 */
    initTableData(1);
    m_tab->addTab(m_page[1], tr("\xc8\xdd\xc6\xf7\xd6\xd0\xb5\xc4\xb7\xb4\xd3\xa6"));   /* 容器中的反应 */
    connect(m_table[1], SIGNAL(pressEscKey()), this, SLOT(reject()));
    connect(m_table[1], SIGNAL(pressEnterKey()), this, SLOT(addLeechdom()));
}

void vlcCaseAttr::initWinA()
{
    m_page[0] = new QVBox(m_tab);
    m_count[0] = 1;
    m_table[0] = new vlcTable(m_count[0], 3, m_page[0]);
    m_table[0]->setGeometry(0, 0, 320, 100);
    int w = 300 - m_table[0]->verticalHeader()->width();
    m_table[0]->setColumnWidth(0, w * 40 / 100);
    m_table[0]->setColumnWidth(1, w * 30 / 100);
    m_table[0]->setColumnWidth(2, w * 30 / 100);
    m_table[0]->horizontalHeader()->setLabel(0, tr("\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6"));   /* 药品名称 */
    m_table[0]->horizontalHeader()->setLabel(1, tr("\xce\xef\xd6\xca\xb5\xc4\xc1\xbf(mol)"));   /* 物质的量(mol) */
    m_table[0]->horizontalHeader()->setLabel(2, tr("\xd6\xca\xc1\xbf(g)"));   /* 质量(g) */
    m_table[0]->setSelectionMode(QTable::NoSelection);
    m_table[0]->setTabelHeadBeginText(tr("\xd0\xf2\xba\xc5"));   /* 序号 */
    initTableData(0);
    m_tab->addTab(m_page[0], tr("\xc8\xdd\xc6\xf7\xd6\xd0\xb5\xc4\xd2\xa9\xc6\xb7"));   /* 容器中的药品 */
    connect(m_table[0], SIGNAL(pressEscKey()), this, SLOT(reject()));
    connect(m_table[0], SIGNAL(pressEnterKey()), this, SLOT(addLeechdom()));
}

vlcCaseAttr::vlcCaseAttr(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    setCaption(tr("\xc8\xdd\xc6\xf7\xca\xf4\xd0\xd4"));   /* 容器属性 */
    setFixedSize(320, 240);
    initTitleWidgets();
    m_tab = new QTabWidget(this);
    m_tab->setFixedSize(320, 194);
    connect(m_tab, SIGNAL(currentChanged (QWidget *)), this, SLOT(currentChanged(QWidget *)));
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_ok->setGeometry(m_tab->width() / 2, m_tab->y() + m_tab->height(), 40, 20);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(addLeechdom()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_cancel->setGeometry(m_tab->width() / 4 * 3, m_tab->y() + m_tab->height(), 40, 20);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    m_setValue = new QPushButton(tr("\xb6\xa8\xd2\xe5\xb1\xe4\xc1\xbf"), this);   /* 定义变量 */
    m_setValue->setGeometry(m_tab->width() / 8, m_tab->y() + m_tab->height(), 60, 20);
    connect(m_setValue, SIGNAL(clicked ()), this, SLOT(clickDingYiBianLiang ()));
    m_search = new QPushButton(tr("\xd7\xd4\xb6\xaf\xcb\xd1\xcb\xf7"), this);   /* 自动搜索 */
    m_search->setGeometry(m_tab->width() / 8, m_tab->y() + m_tab->height(), 60, 20);
    connect(m_search, SIGNAL(clicked ()), this, SLOT(clickZiDongSouSuo ()));
    initCount();
    initWinA();
    initWinB();
    initWinC();
    if (doing_key != 0)
        setControlDisable();
}

void vlcCaseAttr::add()
{
    if (m_tab == 0)
        return;
    int page = m_tab->currentPageIndex();
    if (page == 0) {
        NK2MessageBox::warning(0, "", tr("\xd2\xa9\xc6\xb7\xbf\xe2\xca\xfd\xbe\xdd\xd7\xbc\xb1\xb8\xd6\xd0\xa3\xac\xc7\xeb\xc9\xd4\xba\xf2!"), QString::null, QString::null, QString::null);   /* 药品库数据准备中，请稍候! */
        vlcAddLeechdom dlg(false, this, "");
        if (dlg.exec() == 1) {
            m_yp = "";
            m_mol[0] = 0;
            m_zhiliang[0] = 0;
            m_tiji[0] = 0;
            m_yp2 = "";
            m_mol[1] = 0;
            m_zhiliang[1] = 0;
            m_tiji[1] = 0;
            dlg.getAddYp(&m_yp, &m_mol[0], &m_zhiliang[0], &m_tiji[0], &m_yp2, &m_mol[1], &m_zhiliang[1], &m_tiji[1]);
            addOneYP(m_yp, m_mol[0], m_zhiliang[0], m_tiji[0]);
            if (m_yp2 != "")
                addOneYP(m_yp2, m_mol[1], m_zhiliang[1], m_tiji[1]);
        }
    } else if (page == 1) {
        NK2MessageBox::warning(0, "", tr("\xb7\xbd\xb3\xcc\xca\xbd\xca\xfd\xbe\xdd\xd7\xbc\xb1\xb8\xd6\xd0\xa3\xac\xc7\xeb\xc9\xd4\xba\xf2!"), QString::null, QString::null, QString::null);   /* 方程式数据准备中，请稍候! */
        vlcEquationAdd dlg(this);
        if (dlg.exec() == 1) {
            QString s = dlg.getAdd();
            int row = dlg.getAnswer();
            if (!(s == 0)) {
                m_table[1]->setNumRows(tmp_myrq.fcs_count);
                m_table[1]->setText(row, 0, " " + s);
            }
            m_table[1]->setCurrentCell(row, 0);
            m_table[1]->setFocus();
        }
    }
    setButtonEnabled();
}
