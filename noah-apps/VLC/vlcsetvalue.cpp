/* vlcsetvalue.cpp: vlcSetValue. See vlcsetvalue.h. */

#include "vlcsetvalue.h"
#include "vlallbl.h"
#include "vlcdata.h"
#include <qlabel.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <stdlib.h>

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

vlcSetValue::~vlcSetValue()
{
}

/* An emptied name deletes its variable. */
void vlcSetValue::saveData()
{
    QString mol, zhiliang;
    QMessageBox box(0);
    box.setIcon(QMessageBox::Warning);
    box.setTextFormat(RichText);
    box.setCaption(tr("\xb4\xed\xce\xf3\xcc\xe1\xca\xbe"));   /* 错误提示 */
    mol = m_mol->text();
    zhiliang = m_zhiliang->text();
    if (!mol.isEmpty() && !zhiliang.isEmpty() && mol == zhiliang) {
        box.setText(tr("\xb1\xe4\xc1\xbf\xc3\xfb\xb3\xc6\xb2\xbb\xc4\xdc\xcd\xac\xc3\xfb,\xc7\xeb\xd6\xd8\xd0\xc2\xca\xe4\xc8\xeb\xa1\xa3"));   /* 变量名称不能同名,请重新输入。 */
        box.exec();
        m_mol->setFocus();
        return;
    }
    if (mol.isEmpty()) {
        if (m_molName != "") {
            tmp_myrq.s3856[m_no] = "";
            tmp_myallbl.deletebl(tmp_myallbl.nametoindex(m_molName));
            after_bl(m_molName, mol, 0);
        }
    } else if (mol != m_molName) {
        if (tmp_myallbl.nametoindex(mol) != -1) {
            box.setText(tr("\xd2\xd1\xbe\xad\xd3\xd0\xb4\xcb\xc3\xfb\xb3\xc6\xb5\xc4\xb1\xe4\xc1\xbf,\xc7\xeb\xd3\xc3\xc1\xed\xcd\xe2\xd2\xbb\xb8\xf6\xc3\xfb\xb3\xc6\xa1\xa3"));   /* 已经有此名称的变量,请用另外一个名称。 */
            box.exec();
            m_mol->setFocus();
            return;
        }
        if (m_molName == "") {
            tmp_myrq.s3856[m_no] = mol;
            tmp_myallbl.b[tmp_myallbl.num].i4 = 1;
            tmp_myallbl.b[tmp_myallbl.num].i8 = 0;
            tmp_myallbl.b[tmp_myallbl.num].name = mol;
            tmp_myallbl.b[tmp_myallbl.num].text = tr("\xce\xaa\xd2\xa9\xc6\xb7\xb6\xa8\xd2\xe5\xb5\xc4\xc4\xa6\xb6\xfb\xc1\xbf\xb1\xe4\xc1\xbf");   /* 为药品定义的摩尔量变量 */
            tmp_myallbl.num++;
        } else {
            tmp_myrq.s3856[m_no] = mol;
            tmp_myallbl.b[tmp_myallbl.nametoindex(m_molName)].name = mol;
            after_bl(m_molName, mol, 0);
        }
    }
    m_molName = mol;
    if (zhiliang == "") {
        if (m_zhiliangName != "") {
            tmp_myrq.s3456[m_no] = "";
            tmp_myallbl.deletebl(tmp_myallbl.nametoindex(m_zhiliangName));
            after_bl(m_zhiliangName, zhiliang, 0);
        }
    } else if (zhiliang != m_zhiliangName) {
        if (tmp_myallbl.nametoindex(zhiliang) != -1) {
            box.setText(tr("\xd2\xd1\xbe\xad\xd3\xd0\xb4\xcb\xc3\xfb\xb3\xc6\xb5\xc4\xb1\xe4\xc1\xbf,\xc7\xeb\xd3\xc3\xc1\xed\xcd\xe2\xd2\xbb\xb8\xf6\xc3\xfb\xb3\xc6\xa1\xa3"));   /* 已经有此名称的变量,请用另外一个名称。 */
            box.exec();
            m_zhiliang->setFocus();
            return;
        }
        if (m_zhiliangName == "") {
            tmp_myrq.s3456[m_no] = zhiliang;
            tmp_myallbl.b[tmp_myallbl.num].i4 = 1;
            tmp_myallbl.b[tmp_myallbl.num].i8 = 0;
            tmp_myallbl.b[tmp_myallbl.num].name = zhiliang;
            tmp_myallbl.b[tmp_myallbl.num].text = tr("\xce\xaa\xd2\xa9\xc6\xb7\xb6\xa8\xd2\xe5\xb5\xc4\xd6\xca\xc1\xbf\xb1\xe4\xc1\xbf");   /* 为药品定义的质量变量 */
            tmp_myallbl.num++;
        } else {
            tmp_myrq.s3456[m_no] = zhiliang;
            tmp_myallbl.b[tmp_myallbl.nametoindex(m_zhiliangName)].name = zhiliang;
            after_bl(m_zhiliangName, zhiliang, 0);
        }
    }
    m_zhiliangName = zhiliang;
    accept();
}

vlcSetValue::vlcSetValue(int no, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    m_no = no;
    m_ypName = tmp_myrq.yp_name[no];
    m_molName = tmp_myrq.s3856[m_no];
    m_zhiliangName = tmp_myrq.s3456[m_no];
    int y = 10;
    setGeometry(40, 60, 240, 120);
    setCaption(tr("\xce\xaa\xca\xb5\xd1\xe9\xca\xfd\xbe\xdd\xb6\xa8\xd2\xe5\xb1\xe4\xc1\xbf"));   /* 为实验数据定义变量 */
    QLabel* l = new QLabel(tr("\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6:"), this);   /* 药品名称: */
    l->setGeometry(5, y, 80, 21);
    m_nameLabel = new QLabel(m_ypName, this);
    m_nameLabel->setGeometry(l->x() + l->width() + 10, y, 120, 21);
    y += l->height() + 5;
    QLabel* l2 = new QLabel(tr("\xce\xef\xd6\xca\xb5\xc4\xc1\xbf(mol):  \xb1\xe4\xc1\xbf\xc3\xfb"), this);   /* 物质的量(mol):  变量名 */
    l2->setGeometry(5, y, 140, 21);
    m_mol = new QLineEdit(m_molName, this);
    m_mol->setGeometry(5 + l2->width(), y, 85, 21);
    m_mol->setDefInputMethods(31, 8);
    m_mol->setMaxLength(32);
    y += l2->height() + 5;
    QLabel* l3 = new QLabel(tr("  \xd6\xca  \xc1\xbf (g) :  \xb1\xe4\xc1\xbf\xc3\xfb"), this);   /* 质  量 (g) :  变量名 */
    l3->setGeometry(5, y, 140, 21);
    m_zhiliang = new QLineEdit(m_zhiliangName, this);
    m_zhiliang->setGeometry(5 + l3->width(), y, 85, 21);
    m_zhiliang->setDefInputMethods(31, 8);
    m_zhiliang->setMaxLength(32);
    y += l3->height() + 5;
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_ok->setGeometry(80, y, 30, 20);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(saveData()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_cancel->setGeometry(160, y, 30, 20);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(close ()));
}
