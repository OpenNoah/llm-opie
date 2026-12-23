/* vlcequationamendmain.cpp: vlcEquationAmendMain. See vlcequationamendmain.h. */

#include "vlcequationamendmain.h"
#include "vlcdata.h"
#include "vlcypmanager.h"
#include "vlmnumlineedit.h"
#include <qcombobox.h>
#include <qheader.h>
#include <qlabel.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qtable.h>
#include <stdlib.h>

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void vlcEquationAmendMain::wenDuSet(int no)
{
    if (no > 2 && no < 5) {
        m_wenDuLabel->show();
        m_wenDuUnit->show();
        m_wenDu->show();
    } else {
        m_wenDuLabel->hide();
        m_wenDuUnit->hide();
        m_wenDu->hide();
    }
}

vlcEquationAmendMain::~vlcEquationAmendMain()
{
}

/* Another equation with the names and the condition typed in, or -1. */
int vlcEquationAmendMain::find_chong_fu(int no)
{
    for (int n = 0; n < all_fcs_count; n++) {
        if (no == n)
            continue;
        int source = 0, target = 0;
        for (int i = 0; i < all_fcs[n]->source_count; i++) {
            for (int j = 0; j < all_fcs[n]->source_count; j++) {
                if (all_fcs[n]->a_source[i] == m_fyw->text(j, 1))
                    source++;
            }
        }
        for (int i = 0; i < all_fcs[n]->target_count; i++) {
            for (int j = 0; j < all_fcs[n]->target_count; j++) {
                if (all_fcs[n]->a_target[i] == m_scw->text(j, 1))
                    target++;
            }
        }
        if (all_fcs[n]->source_count == source && all_fcs[n]->target_count == target
            && m_tiaojian->currentText() == all_fcs[n]->tiaojian)
            return n;
    }
    return -1;
}

void vlcEquationAmendMain::setFYTJ(int no)
{
    if (all_fcs[no]->tiaojian.isNull() || all_fcs[no]->tiaojian.isEmpty()) {
        m_tiaojian->setCurrentItem(0);
        return;
    }
    int i;
    for (i = 1; i < m_tiaojian->count(); i++) {
        if (all_fcs[no]->tiaojian.find(m_tiaojian->text(i)) != -1)
            break;
    }
    if (i == m_tiaojian->count())
        i = 0;
    m_tiaojian->setCurrentItem(i);
    m_tiaojian->setEditText(all_fcs[no]->tiaojian);
}

void vlcEquationAmendMain::createData(int no)
{
    if (no == -1)
        return;
    setFYTJ(no);
    m_mol->setText(QString::number(all_fcs[no]->d_mol));
    m_balance->setText(QString::number(all_fcs[no]->balance));
    int i;
    for (i = 1; i < m_balanceType->count(); i++) {
        if (m_balanceType->text(i) == all_fcs[no]->balance_type) {
            m_balanceType->setCurrentItem(i);
            break;
        }
    }
    for (i = 1; i < m_fanyingType->count(); i++) {
        if (m_fanyingType->text(i) == all_fcs[no]->fanying_type) {
            m_fanyingType->setCurrentItem(i);
            break;
        }
    }
    for (i = 0; i < all_fcs[no]->source_count; i++) {
        m_fyw->setText(i, 0, QString::number(all_fcs[no]->i_source[i]));
        m_fyw->setText(i, 1, all_fcs[no]->a_source[i]);
    }
    for (i = 0; i < all_fcs[no]->target_count; i++) {
        m_scw->setText(i, 0, QString::number(all_fcs[no]->i_target[i]));
        m_scw->setText(i, 1, all_fcs[no]->a_target[i]);
    }
}

vlcEquationAmendMain::vlcEquationAmendMain(QString title, int no, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    m_no = no;
    setFixedSize(320, 240);
    setCaption(title);
    int w = width() / 2 - 15;
    int h = height() - 140;
    m_fyw = new QTable(10, 2, this);
    m_fyw->setLeftMargin(0);
    m_fyw->horizontalHeader()->setLabel(0, tr("\xb7\xb4\xd3\xa6\xcf\xb5\xca\xfd"));   /* 反应系数 */
    m_fyw->horizontalHeader()->setLabel(1, tr("\xb7\xb4\xd3\xa6\xce\xef"));   /* 反应物 */
    m_fyw->setColumnWidth(0, w * 30 / 100);
    m_fyw->setColumnWidth(1, w * 60 / 100);
    m_fyw->setGeometry(15, 2, w, h);
    m_scw = new QTable(10, 2, this);
    m_scw->setLeftMargin(0);
    m_scw->horizontalHeader()->setLabel(0, tr("\xb7\xb4\xd3\xa6\xcf\xb5\xca\xfd"));   /* 反应系数 */
    m_scw->horizontalHeader()->setLabel(1, tr("\xc9\xfa\xb3\xc9\xce\xef"));   /* 生成物 */
    m_scw->setColumnWidth(0, w * 30 / 100);
    m_scw->setColumnWidth(1, w * 60 / 100);
    m_scw->setGeometry(m_fyw->x() + m_fyw->width() + 4, 2, w, h);
    m_fyw->verticalHeader()->hide();
    m_scw->verticalHeader()->hide();
    int y = m_fyw->height() + 4;
    QLabel* label1 = new QLabel(tr("\xb7\xb4\xd3\xa6\xcc\xf5\xbc\xfe:"), this);   /* 反应条件: */
    label1->setAlignment(AlignRight);
    label1->setGeometry(15, y, 70, 20);
    m_tiaojian = new QComboBox(this);
    m_tiaojian->setGeometry(label1->x() + label1->width() + 5, y, 130, 20);
    m_tiaojian->insertItem(tr(""));
    m_tiaojian->insertItem(tr("\xbc\xd3\xc8\xc8"));   /* 加热 */
    m_tiaojian->insertItem(tr("\xbc\xd3\xc7\xbf\xc8\xc8"));   /* 加强热 */
    m_tiaojian->insertItem(tr("\xce\xc2\xb6\xc8>"));   /* 温度> */
    m_tiaojian->insertItem(tr("\xce\xc2\xb6\xc8<"));   /* 温度< */
    m_tiaojian->insertItem(tr("\xb4\xdf\xbb\xaf\xbc\xc1"));   /* 催化剂 */
    m_tiaojian->insertItem(tr("\xc5\xa8\xb6\xc8>"));   /* 浓度> */
    m_tiaojian->insertItem(tr("\xc5\xa8\xb6\xc8<"));   /* 浓度< */
    m_tiaojian->insertItem(tr("PH>"));
    m_tiaojian->insertItem(tr("PH<"));
    m_tiaojian->setEditable(true);
    y += 22;
    QLabel* label2 = new QLabel(tr("\xc6\xbd\xba\xe2\xb7\xbd\xca\xbd:"), this);   /* 平衡方式: */
    label2->setAlignment(AlignRight);
    label2->setGeometry(15, y, 70, 20);
    m_balanceType = new QComboBox(this);
    m_balanceType->setGeometry(label2->x() + label2->width() + 5, y, 65, 20);
    m_balanceType->insertItem(tr(""));
    m_balanceType->insertItem(tr("\xb5\xa5\xcf\xf2"));   /* 单向 */
    m_balanceType->insertItem(tr("\xbf\xc9\xc4\xe6"));   /* 可逆 */
    m_balanceType->setCurrentItem(0);
    QLabel* label3 = new QLabel(tr("\xb7\xb4\xd3\xa6\xcb\xd9\xb6\xc8:"), this);   /* 反应速度: */
    label3->setAlignment(AlignRight);
    label3->setGeometry(m_balanceType->x() + m_balanceType->width() + 5, y, 70, 20);
    m_mol = new VLMNumLineEdit(0.001, this);
    m_mol->setGeometry(label3->x() + label3->width() + 5, y, 65, 20);
    y += 22;
    QLabel* label4 = new QLabel(tr("\xb7\xbd\xb3\xcc\xca\xbd\xc0\xe0\xd0\xcd:"), this);   /* 方程式类型: */
    label4->setAlignment(AlignRight);
    label4->setGeometry(15, y, 70, 20);
    m_fanyingType = new QComboBox(this);
    m_fanyingType->setGeometry(label4->x() + label4->width() + 5, y, 65, 20);
    m_fanyingType->insertItem(tr(""));
    m_fanyingType->insertItem(tr("\xc6\xd5\xcd\xa8"));   /* 普通 */
    m_fanyingType->insertItem(tr("\xc0\xeb\xd7\xd3"));   /* 离子 */
    m_fanyingType->insertItem(tr("\xc0\xa9\xd5\xb9"));   /* 扩展 */
    m_fanyingType->setCurrentItem(0);
    QLabel* label5 = new QLabel(tr("\xc6\xbd\xba\xe2\xb3\xa3\xca\xfd:"), this);   /* 平衡常数: */
    label5->setAlignment(AlignRight);
    label5->setGeometry(m_fanyingType->x() + m_fanyingType->width() + 5, y, 70, 20);
    m_balance = new VLMNumLineEdit(100, this);
    m_balance->setGeometry(label5->x() + label5->width() + 5, y, 65, 20);
    y += 22;
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_ok->setGeometry(width() / 4, y, 30, 20);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(saveData()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_cancel->setGeometry(width() / 3 * 2, y, 30, 20);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    createData(m_no);
}

void vlcEquationAmendMain::saveData()
{
    m_ok->setFocus();
    bool ok = true;
    QString s, name;
    QMessageBox box(0);
    box.setIcon(QMessageBox::Warning);
    box.setTextFormat(RichText);
    box.setCaption(tr("\xb4\xed\xce\xf3\xcc\xe1\xca\xbe"));   /* 错误提示 */
    int i;
    for (i = 0; i < m_fyw->numRows(); i++) {
        s = m_fyw->text(i, 0);
        if (s.isEmpty())
            break;
        int n = s.toInt(&ok);
        if (!ok) {
            box.setText(tr("\xb7\xb4\xd3\xa6\xce\xef\xb5\xc4\xcf\xb5\xca\xfd\xb1\xd8\xd0\xeb\xca\xc7\xd5\xfb\xca\xfd\xa3\xac\xc7\xeb\xbc\xec\xb2\xe9\xca\xe4\xc8\xeb\xca\xc7\xb7\xf1\xd5\xfd\xc8\xb7\xa1\xa3"));   /* 反应物的系数必须是整数，请检查输入是否正确。 */
            box.exec();
            return;
        }
        if (n <= 0) {
            box.setText(tr("\xb7\xb4\xd3\xa6\xcf\xb5\xca\xfd\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda\xc1\xe3\xa1\xa3"));   /* 反应系数必须大于零。 */
            box.exec();
            return;
        }
        s = m_fyw->text(i, 1);
        if (s.isEmpty()) {
            box.setText(tr("\xc7\xeb\xca\xe4\xc8\xeb\xb6\xd4\xd3\xa6\xb5\xc4\xb7\xb4\xd3\xa6\xce\xef\xa1\xa3"));   /* 请输入对应的反应物。 */
            box.exec();
            return;
        }
        if (allyp_name_to_index(s, false) == -1) {
            box.setText(tr("\xc4\xfa\xca\xe4\xc8\xeb\xb5\xc4\xb7\xb4\xd3\xa6\xce\xef\xd2\xa9\xc6\xb7[") + s + tr("]\xc3\xfb\xb3\xc6\xb2\xbb\xb4\xe6\xd4\xda\xa3\xac\xc7\xeb\xbc\xec\xb2\xe9\xca\xe4\xc8\xeb\xca\xc7\xb7\xf1\xd5\xfd\xc8\xb7\xa1\xa3"));   /* 您输入的反应物药品[, ]名称不存在，请检查输入是否正确。 */
            box.exec();
            return;
        }
    }
    for (i = 0; i < m_scw->numRows(); i++) {
        s = m_scw->text(i, 0);
        if (s.isEmpty())
            break;
        int n = s.toInt(&ok);
        if (!ok) {
            box.setText(tr("\xc9\xfa\xb3\xc9\xce\xef\xb5\xc4\xcf\xb5\xca\xfd\xb1\xd8\xd0\xeb\xca\xc7\xd5\xfb\xca\xfd\xa3\xac\xc7\xeb\xbc\xec\xb2\xe9\xca\xe4\xc8\xeb\xca\xc7\xb7\xf1\xd5\xfd\xc8\xb7\xa1\xa3"));   /* 生成物的系数必须是整数，请检查输入是否正确。 */
            box.exec();
            return;
        }
        if (n <= 0) {
            box.setText(tr("\xc9\xfa\xb3\xc9\xce\xef\xcf\xb5\xca\xfd\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda\xc1\xe3\xa1\xa3"));   /* 生成物系数必须大于零。 */
            box.exec();
            return;
        }
        s = m_scw->text(i, 1);
        if (s.isEmpty()) {
            box.setText(tr("\xc7\xeb\xca\xe4\xc8\xeb\xb6\xd4\xd3\xa6\xb5\xc4\xc9\xfa\xb3\xc9\xce\xef\xa1\xa3"));   /* 请输入对应的生成物。 */
            box.exec();
            return;
        }
        if (allyp_name_to_index(s, false) == -1) {
            box.setText(tr("\xc4\xfa\xca\xe4\xc8\xeb\xb5\xc4\xc9\xfa\xb3\xc9\xce\xef\xd2\xa9\xc6\xb7[") + s + tr("]\xc3\xfb\xb3\xc6\xb2\xbb\xb4\xe6\xd4\xda\xa3\xac\xc7\xeb\xbc\xec\xb2\xe9\xca\xe4\xc8\xeb\xca\xc7\xb7\xf1\xd5\xfd\xc8\xb7\xa1\xa3"));   /* 您输入的生成物药品[, ]名称不存在，请检查输入是否正确。 */
            box.exec();
            return;
        }
    }
    s = m_mol->text();
    if (s.isEmpty()) {
        box.setText(tr("\xc7\xeb\xca\xe4\xc8\xeb\xb7\xb4\xd3\xa6\xcb\xd9\xb6\xc8\xa1\xa3"));   /* 请输入反应速度。 */
        box.exec();
        m_mol->setFocus();
        return;
    }
    double mol = s.toDouble(&ok);
    if (!ok || mol <= 0) {
        box.setText(tr("\xb7\xb4\xd3\xa6\xcb\xd9\xb6\xc8\xb1\xd8\xd0\xeb\xca\xc7\xb4\xf3\xd3\xda\xc1\xe3\xb5\xc4\xca\xb5\xca\xfd\xa3\xac\xc7\xeb\xd6\xd8\xd0\xc2\xca\xe4\xc8\xeb\xa1\xa3"));   /* 反应速度必须是大于零的实数，请重新输入。 */
        box.exec();
        m_mol->setFocus();
        return;
    }
    s = m_balance->text();
    if (s.isEmpty()) {
        box.setText(tr("\xc7\xeb\xca\xe4\xc8\xeb\xc6\xbd\xba\xe2\xb3\xa3\xca\xfd\xa1\xa3"));   /* 请输入平衡常数。 */
        box.exec();
        m_balance->setFocus();
        return;
    }
    double balance = s.toDouble(&ok);
    if (!ok || balance < 0 || balance > 100) {
        box.setText(tr("\xb7\xb4\xd3\xa6\xc6\xbd\xba\xe2\xb6\xc8\xca\xc7[0,100]\xd6\xae\xbc\xe4\xb5\xc4\xca\xb5\xca\xfd\xa3\xac\xc7\xeb\xd6\xd8\xd0\xc2\xca\xe4\xc8\xeb\xa1\xa3"));   /* 反应平衡度是[0,100]之间的实数，请重新输入。 */
        box.exec();
        m_balance->setFocus();
        return;
    }
    if (m_balanceType->currentItem() == 0) {
        box.setText(tr("\xc7\xeb\xd1\xa1\xd4\xf1\xc6\xbd\xba\xe2\xb7\xbd\xca\xbd\xa1\xa3"));   /* 请选择平衡方式。 */
        box.exec();
        m_balanceType->setFocus();
        return;
    }
    if (m_fanyingType->currentItem() == 0) {
        box.setText(tr("\xc7\xeb\xd1\xa1\xd4\xf1\xb7\xbd\xb3\xcc\xca\xbd\xc0\xe0\xd0\xcd\xa1\xa3"));   /* 请选择方程式类型。 */
        box.exec();
        m_balanceType->setFocus();
        return;
    }
    if (find_chong_fu(m_no) != -1) {
        if (m_no == -1)
            s = tr("\xcc\xed\xbc\xd3");   /* 添加 */
        else
            s = tr("\xd0\xde\xb8\xc4");   /* 修改 */
        QMessageBox box(s + tr("\xc8\xb7\xc8\xcf"), tr("\xc4\xfa\xca\xe4\xc8\xeb\xb5\xc4\xb7\xbd\xb3\xcc\xca\xbd\xbf\xc9\xc4\xdc\xd3\xeb\xb7\xbd\xb3\xcc\xca\xbd\xbf\xe2\xd6\xd0\xb5\xc4\xb7\xbd\xb3\xcc\xca\xbd\xd6\xd8\xb8\xb4\xa3\xac\xca\xc7\xb7\xf1\xc8\xb7\xb6\xa8") + s + "?",   /* 确认, 您输入的方程式可能与方程式库中的方程式重复，是否确定 */
                        QMessageBox::Information, QMessageBox::Yes | QMessageBox::Default,
                        QMessageBox::No | QMessageBox::Escape, 0, this);
        box.setTextFormat(RichText);
        box.setButtonText(QMessageBox::Yes, tr("\xca\xc7"));   /* 是 */
        box.setButtonText(QMessageBox::No, tr("\xb7\xf1"));   /* 否 */
        if (box.exec() == QMessageBox::No)
            return;
    }
    if (m_no == -1) {
        m_no = all_fcs_count++;
        all_fcs[m_no] = new FANGCHENGSHI;
    }
    for (i = 0; i < m_fyw->numRows(); i++) {
        s = m_fyw->text(i, 0);
        if (s.isEmpty())
            break;
        all_fcs[m_no]->i_source[i] = s.toInt();
        all_fcs[m_no]->a_source[i] = m_fyw->text(i, 1);
    }
    all_fcs[m_no]->source_count = i;
    for (i = 0; i < m_scw->numRows(); i++) {
        s = m_scw->text(i, 0);
        if (s.isEmpty())
            break;
        all_fcs[m_no]->i_target[i] = s.toInt();
        all_fcs[m_no]->a_target[i] = m_scw->text(i, 1);
    }
    all_fcs[m_no]->target_count = i;
    all_fcs[m_no]->tiaojian = m_tiaojian->currentText().stripWhiteSpace();
    all_fcs[m_no]->d_mol = mol;
    all_fcs[m_no]->balance_type = m_balanceType->text(m_balanceType->currentItem());
    all_fcs[m_no]->balance = balance;
    all_fcs[m_no]->fanying_type = m_fanyingType->text(m_fanyingType->currentItem());
    VLCYpManager::resetFcsTypeI(*all_fcs[m_no]);
    accept();
}
