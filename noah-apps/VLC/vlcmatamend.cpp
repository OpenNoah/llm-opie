/* vlcmatamend.cpp: vlcMatAmend. See vlcmatamend.h. */

#include "vlcmatamend.h"
#include "vlcdata.h"
#include "vlmnumlineedit.h"
#include <qlabel.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <stdlib.h>

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void vlcMatAmend::clicked(int no)
{
    if (no == 0) {
        m_molEdit->show();
        m_zhiliangEdit->hide();
    } else {
        m_molEdit->hide();
        m_zhiliangEdit->show();
    }
}

void vlcMatAmend::getData(double* mol, double* zhiliang)
{
    *mol = m_mol;
    *zhiliang = m_zhiliang;
}

vlcMatAmend::~vlcMatAmend()
{
}

void vlcMatAmend::saveData()
{
    bool ok = true;
    QMessageBox box(0);
    box.setIcon(QMessageBox::Warning);
    box.setTextFormat(RichText);
    box.setCaption(tr("\xb4\xed\xce\xf3\xcc\xe1\xca\xbe"));   /* 错误提示 */
    m_name = m_nameLabel->text();
    if (m_group.id(m_group.selected()) == 0) {
        m_mol = m_molEdit->text().toDouble(&ok);
        if (!ok) {
            box.setText(tr("\xc7\xeb\xca\xe4\xc8\xeb\xd3\xd0\xd0\xa7\xca\xb5\xca\xfd"));   /* 请输入有效实数 */
            box.exec();
            m_molEdit->setFocus();
            return;
        }
        if (m_mol <= 0) {
            box.setText(tr("\xd2\xa9\xc6\xb7\xb5\xc4mol\xc1\xbf\xb1\xd8\xb6\xa8\xce\xaa\xd5\xfd\xca\xfd"));   /* 药品的mol量必定为正数 */
            box.exec();
            m_molEdit->setFocus();
            return;
        }
        int no = allyp_name_to_index(m_name, true);
        if (no >= 0)
            m_zhiliang = m_mol * all_yp[no]->fenziliang;
    } else {
        m_zhiliang = m_zhiliangEdit->text().toDouble(&ok);
        if (!ok) {
            box.setText(tr("\xc7\xeb\xca\xe4\xc8\xeb\xd3\xd0\xd0\xa7\xca\xb5\xca\xfd"));   /* 请输入有效实数 */
            box.exec();
            m_zhiliangEdit->setFocus();
            return;
        }
        if (m_zhiliang <= 0) {
            box.setText(tr("\xd2\xa9\xc6\xb7\xb5\xc4\xd6\xca\xc1\xbf\xb1\xd8\xb6\xa8\xce\xaa\xd5\xfd\xca\xfd"));   /* 药品的质量必定为正数 */
            box.exec();
            m_zhiliangEdit->setFocus();
            return;
        }
        int no = allyp_name_to_index(m_name, true);
        if (no >= 0)
            m_mol = m_zhiliang / all_yp[no]->fenziliang;
    }
    accept();
}

/* Vendor quirk: the fields start with the whole numbers of the amounts (toInt of the text), so 0.1 shows as 0. */
vlcMatAmend::vlcMatAmend(QString yp, QString mol, QString zhiliang, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    int y = 10;
    setGeometry(40, 60, 212, 120);
    setCaption(tr("\xd0\xde\xb8\xc4"));   /* 修改 */
    QLabel* l = new QLabel(tr("\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6:"), this);   /* 药品名称: */
    l->setGeometry(5, y, 70, 21);
    m_nameLabel = new QLabel(yp, this);
    m_nameLabel->setGeometry(l->x() + l->width() + 10, y, 106, 21);
    y += l->height() + 5;
    m_molRadio = new QRadioButton(tr("\xce\xef\xd6\xca\xb5\xc4\xc1\xbf(mol):"), this);   /* 物质的量(mol): */
    m_molRadio->setGeometry(5, y, 106, 21);
    m_molEdit = new VLMNumLineEdit(mol.toInt(), this);
    m_molEdit->setGeometry(5 + m_molRadio->width(), y, 91, 21);
    y += l->height() + 5;
    m_zhiliangRadio = new QRadioButton(tr("  \xd6\xca  \xc1\xbf (g) :"), this);   /* 质  量 (g) : */
    m_zhiliangRadio->setGeometry(5, y, 106, 21);
    m_zhiliangEdit = new VLMNumLineEdit(zhiliang.toInt(), this);
    m_zhiliangEdit->setGeometry(5 + m_zhiliangRadio->width(), y, 91, 21);
    y += l->height() + 5;
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_ok->setGeometry(70, y, 30, 20);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(saveData()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_cancel->setGeometry(140, y, 30, 20);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(close ()));
    m_group.insert(m_molRadio);
    m_group.insert(m_zhiliangRadio);
    m_group.setButton(0);
    clicked(0);
    connect(&m_group, SIGNAL(clicked (int)), this, SLOT(clicked (int)));
}
