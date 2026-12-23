/* vlcequationamend.cpp: vlcEquationAmend. See vlcequationamend.h. */

#include "vlcequationamend.h"
#include "vlcdata.h"
#include "vlcypmanager.h"
#include "vlmnumlineedit.h"
#include <qcombobox.h>
#include <qlabel.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <stdlib.h>

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

vlcEquationAmend::~vlcEquationAmend()
{
}

/* Vendor quirk: after a bad constant the focus goes to the rate. */
void vlcEquationAmend::saveData()
{
    QString s;
    QMessageBox box(0);
    box.setIcon(QMessageBox::Warning);
    box.setTextFormat(RichText);
    box.setCaption(tr("\xb4\xed\xce\xf3\xcc\xe1\xca\xbe"));   /* 错误提示 */
    bool ok = true;
    double mol = m_mol->text().toDouble(&ok);
    if (!ok) {
        box.setText(tr("\xb7\xb4\xd3\xa6\xcb\xd9\xb6\xc8\xb1\xd8\xd0\xeb\xca\xc7\xb8\xf6\xca\xb5\xca\xfd\xa3\xac\xc7\xeb\xd6\xd8\xd0\xc2\xca\xe4\xc8\xeb\xa1\xa3"));   /* 反应速度必须是个实数，请重新输入。 */
        box.exec();
        setFocusProxy(m_mol);
        return;
    }
    if (mol <= 0) {
        box.setText(tr("\xb7\xb4\xd3\xa6\xcb\xd9\xb6\xc8\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda\xc1\xe3\xa3\xac\xc7\xeb\xd6\xd8\xd0\xc2\xca\xe4\xc8\xeb\xa1\xa3"));   /* 反应速度必须大于零，请重新输入。 */
        box.exec();
        setFocusProxy(m_mol);
        return;
    }
    double balance = m_balance->text().toDouble(&ok);
    if (!ok) {
        box.setText(tr("\xc6\xbd\xba\xe2\xb3\xa3\xca\xfd\xb1\xd8\xd0\xeb\xca\xc7\xb8\xf6\xca\xb5\xca\xfd\xa3\xac\xc7\xeb\xd6\xd8\xd0\xc2\xca\xe4\xc8\xeb\xa1\xa3"));   /* 平衡常数必须是个实数，请重新输入。 */
        box.exec();
        setFocusProxy(m_mol);
        return;
    }
    if (m_balanceType->currentItem() == 0) {
        box.setText(tr("\xc7\xeb\xd1\xa1\xd4\xf1\xc6\xbd\xba\xe2\xb7\xbd\xca\xbd\xa1\xa3"));   /* 请选择平衡方式。 */
        box.exec();
        m_balanceType->setFocus();
        return;
    }
    tmp_myrq.fcs[m_no].tiaojian = m_tiaojian->currentText().stripWhiteSpace();
    tmp_myrq.fcs[m_no].d_mol = mol;
    tmp_myrq.fcs[m_no].balance = balance;
    tmp_myrq.fcs[m_no].balance_type = m_balanceType->text(m_balanceType->currentItem());
    VLCYpManager::resetFcsTypeI(tmp_myrq.fcs[m_no]);
    accept();
}

/* Shows the condition of equation no: the item that it contains is selected, the text is the whole condition. */
void vlcEquationAmend::setFYTJ(int no)
{
    if (tmp_myrq.fcs[no].tiaojian.isNull() || tmp_myrq.fcs[no].tiaojian.isEmpty()) {
        m_tiaojian->setCurrentItem(0);
        return;
    }
    int i;
    for (i = 1; i < m_tiaojian->count(); i++) {
        if (tmp_myrq.fcs[no].tiaojian.find(m_tiaojian->text(i)) != -1)
            break;
    }
    if (i == m_tiaojian->count())
        i = 0;
    m_tiaojian->setCurrentItem(i);
    m_tiaojian->setEditText(tmp_myrq.fcs[no].tiaojian);
}

vlcEquationAmend::vlcEquationAmend(int no, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    m_no = no;
    int width = 212, height = 144;
    static int w = (int)(width * 0.4);
    static int x = (int)(width * 0.5);
    int y = 8;
    int space = 2;
    setGeometry(40, 60, width, height);
    setCaption(tr("\xd0\xde\xb8\xc4"));   /* 修改 */
    QLabel* l = new QLabel(tr("\xb7\xb4\xd3\xa6\xcc\xf5\xbc\xfe:"), this);   /* 反应条件: */
    l->setGeometry(40, y, 53, 21);
    m_tiaojian = new QComboBox(this);
    m_tiaojian->setGeometry(x, y, w, 21);
    m_tiaojian->setEditable(true);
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
    y += l->height() + space;
    QLabel* l2 = new QLabel(tr("\xb7\xb4\xd3\xa6\xcb\xd9\xb6\xc8:"), this);   /* 反应速度: */
    l2->setGeometry(40, y, 53, 21);
    m_mol = new VLMNumLineEdit(this);
    m_mol->setGeometry(x, y, w, 21);
    y += l2->height() + space;
    QLabel* l3 = new QLabel(tr("\xc6\xbd\xba\xe2\xb3\xa3\xca\xfd:"), this);   /* 平衡常数: */
    l3->setGeometry(40, y, 53, 21);
    m_balance = new VLMNumLineEdit(this);
    m_balance->setGeometry(x, y, w, 21);
    y += l3->height() + space;
    QLabel* l4 = new QLabel(tr("\xc6\xbd\xba\xe2\xb7\xbd\xca\xbd:"), this);   /* 平衡方式: */
    l4->setGeometry(40, y, 53, 21);
    m_balanceType = new QComboBox(this);
    m_balanceType->setGeometry(x, y, w, 21);
    m_balanceType->insertItem(tr(""));
    m_balanceType->insertItem(tr("\xb5\xa5\xcf\xf2"));   /* 单向 */
    m_balanceType->insertItem(tr("\xbf\xc9\xc4\xe6"));   /* 可逆 */
    y += l4->height() + space;
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_ok->setGeometry(70, y, 30, 20);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(saveData()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_cancel->setGeometry(140, y, 30, 20);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    if (tmp_myrq.fcs_count == 0)
        return;
    setFYTJ(m_no);
    m_mol->setText(QString::number(tmp_myrq.fcs[m_no].d_mol));
    m_balance->setText(QString::number(tmp_myrq.fcs[m_no].balance));
    for (int i = 1; i < m_balanceType->count(); i++) {
        if (m_balanceType->text(i) == tmp_myrq.fcs[m_no].balance_type) {
            m_balanceType->setCurrentItem(i);
            break;
        }
    }
}
