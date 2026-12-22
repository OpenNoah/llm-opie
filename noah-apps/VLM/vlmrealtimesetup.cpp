/* vlmrealtimesetup.cpp -- VLMRealTimeSetup (vendor unit @0x60d210..
 * 0x60eb10). See vlmrealtimesetup.h. */

#include "vlmrealtimesetup.h"
#include "vlmkernel.h"
#include <qlabel.h>
#include <qcombobox.h>
#include <qpushbutton.h>
#include <stdlib.h>          /* getenv */

static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

/* Item 0 is 不输出数据, so the object index is the item minus 1. The
 * qDebug is the vendor's. */
void VLMRealTimeSetup::procOK()
{
    DATA_OUT = m_combo->currentItem() - 1;
    qDebug("DATA_OUT: %d", DATA_OUT);
    accept();
}

VLMRealTimeSetup::~VLMRealTimeSetup()
{
    if (m_label1) {
        delete m_label1;
        m_label1 = 0;
    }
    if (m_label2) {
        delete m_label2;
        m_label2 = 0;
    }
    if (m_combo) {
        delete m_combo;
        m_combo = 0;
    }
    if (m_okButton) {
        delete m_okButton;
        m_okButton = 0;
    }
    if (m_cancelButton) {
        delete m_cancelButton;
        m_cancelButton = 0;
    }
}

/* The objects are listed while their d264 is non-zero; the current
 * object (PHY_NO) is preselected. */
VLMRealTimeSetup::VLMRealTimeSetup(QWidget* parent)
    : NK2Dialog(parent, "VLMRealTimeSetup", 1, true, 0)
{
    setCaption(tr("\xca\xb5\xca\xb1\xca\xfd\xbe\xdd\xca\xe4\xb3\xf6\xc9\xe8\xd6\xc3"));   /* 实时数据输出设置 */
    setFixedSize(220, 100);
    m_label1 = new QLabel(tr("\xb6\xd4\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3:"), this, 0, 0);   /* 对运动对象: */
    m_label2 = new QLabel(tr("\xca\xe4\xb3\xf6\xca\xb5\xca\xb1\xca\xfd\xbe\xdd"), this, 0, 0); /* 输出实时数据 */
    m_combo = new QComboBox(this, 0);
    m_okButton = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this, 0);       /* 确定 */
    m_cancelButton = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this, 0);   /* 取消 */
    m_label1->move(20, 0);
    m_combo->setGeometry(60, 25, 100, 20);
    m_label2->move(60, 44);
    m_okButton->setGeometry(100, 74, 60, 20);
    m_cancelButton->setGeometry(162, 74, 60, 20);
    connect(m_okButton, SIGNAL(clicked()), this, SLOT(procOK()));
    connect(m_cancelButton, SIGNAL(clicked()), this, SLOT(reject()));
    m_combo->clear();
    m_combo->insertItem(tr("\xb2\xbb\xca\xe4\xb3\xf6\xca\xfd\xbe\xdd"), -1);   /* 不输出数据 */
    for (int i = 0; s_obj[i].d264 != 0.0; i++)
        m_combo->insertItem(s_obj[i].s480, -1);
    m_combo->setCurrentItem(PHY_NO + 1);
}
