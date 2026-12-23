/* vlmselectobject.cpp: VLMSelectObject: the object chooser, see vlmselectobject.h. */

#include "vlmselectobject.h"
#include "nk2dialog.h"
#include "nk2messagebox.h"
#include <qaccel.h>
#include <qcombobox.h>
#include <qlabel.h>
#include <qstringlist.h>
#include <qlistbox.h>
#include <qpushbutton.h>
#include "vlmkernel.h"
#include "vlmdraw.h"
#include "vlmguifun.h"
#include "mytoolbar.h"   /* YI_FONT_WIDTH, YI_FONT_HEIGHT */

/* @0x490d60 */
void VLMSelectObject::procTypeSelected(int a1)
{
    qDebug("%d", a1);
    m_i252 = a1;
    m_listBox240->clear();
    switch (a1) {
    case 0:
        for (int i = 0; i < 50; i++) {
            if (s_obj[i].i0 == 0)
                break;
            m_listBox240->insertItem(s_obj[i].s480);
        }
        break;
    case 1:
        for (int i = 0; i < 100; i++) {
            if (gu_ding_dian[i].i0 == 0)
                break;
            m_listBox240->insertItem(gu_ding_dian[i].s88);
        }
        break;
    case 2:
        for (int i = 0; i < 20; i++) {
            if (EE_name[i] == "")
                break;
            m_listBox240->insertItem(EE_name[i]);
        }
        break;
    case 3:
        for (int i = 0; i < 20; i++) {
            if (EA_name[i] == "")
                break;
            m_listBox240->insertItem(EA_name[i]);
        }
        break;
    case 4:
        for (int i = 0; i < 20; i++) {
            if (BA_name[i] == "")
                break;
            m_listBox240->insertItem(BA_name[i]);
        }
        break;
    case 5:
        for (int i = 0; i < 20; i++) {
            if (MMM_name[i] == "")
                break;
            m_listBox240->insertItem(MMM_name[i]);
        }
        break;
    case 6:
        for (int i = 0; i < 20; i++) {
            if (ZZ_name[i] == "")
                break;
            m_listBox240->insertItem(ZZ_name[i]);
        }
        break;
    case 7:
        for (int i = 0; i < 20; i++) {
            if (TH_name[i] == "")
                break;
            m_listBox240->insertItem(TH_name[i]);
        }
        break;
    case 8:
        for (int i = 0; i < 20; i++) {
            if (E_TH_name[i] == "")
                break;
            m_listBox240->insertItem(E_TH_name[i]);
        }
        break;
    case 9:
        for (int i = 0; i < 20; i++) {
            if (SH_name[i] == "")
                break;
            m_listBox240->insertItem(SH_name[i]);
        }
        break;
    case 10:
        for (int i = 0; i < 20; i++) {
            if (E_SH_name[i] == "")
                break;
            m_listBox240->insertItem(E_SH_name[i]);
        }
        break;
    case 11:
        for (int i = 0; i < 20; i++) {
            if (GAN_name[i] == "")
                break;
            m_listBox240->insertItem(GAN_name[i]);
        }
        break;
    case 12:
        for (int i = 0; i < 20; i++) {
            if (E_GAN_name[i] == "")
                break;
            m_listBox240->insertItem(E_GAN_name[i]);
        }
        break;
    case 13:
        for (int i = 0; i < 20; i++) {
            if (TB_name[i] == "")
                break;
            m_listBox240->insertItem(TB_name[i]);
        }
        break;
    case 14:
        for (int i = 0; i < 20; i++) {
            if (CT_name[i] == "")
                break;
            m_listBox240->insertItem(CT_name[i]);
        }
        break;
    case 15:
        for (int i = 0; i < 20; i++) {
            if (ding_zi[i].i0 == 0)
                break;
            m_listBox240->insertItem(ding_zi[i].s24);
        }
        break;
    case 16:
        for (int i = 0; i < 20; i++) {
            if (hua_lun[i].i0 == 0)
                break;
            m_listBox240->insertItem(hua_lun[i].s28);
        }
        break;
    }
    if (m_listBox240->count() == 0) {
        m_listBox240->setFocus();
        return;
    }
    m_listBox240->setCurrentItem(0);
    m_listBox240->setSelected(0, 1);
    m_listBox240->setFocus();
}

/* @0x491484 */
VLMSelectObject::~VLMSelectObject()
{
}

/* @0x4917d8 */
void VLMSelectObject::procOkClicked()
{
    if (m_listBox240->currentItem() < 0) {
        NK2MessageBox::message("", tr("\xc4\xfa\xbb\xb9\xce\xb4\xd1\xa1\xd4\xf1\xb6\xd4\xcf\xf3"), QString::null, 0, 0);   /* 您还未选择对象 */
        return;
    }
    creating_key = 0;
    int r1 = m_listBox240->currentItem();
    PHY_NO = r1;
    switch (m_i252) {
    case 0:
        obj_type = s_obj[r1].i0;
        adjust_key = 1;
        break;
    case 1:
        adjust_key = 51;
        break;
    case 2:
        adjust_key = 2;
        break;
    case 3:
        adjust_key = 3;
        break;
    case 4:
        adjust_key = 5;
        break;
    case 5:
        adjust_key = 6;
        break;
    case 6:
        adjust_key = 7;
        break;
    case 7:
        adjust_key = 12;
        break;
    case 8:
        adjust_key = 13;
        break;
    case 9:
        adjust_key = 16;
        break;
    case 10:
        adjust_key = 17;
        break;
    case 11:
        adjust_key = 18;
        break;
    case 12:
        adjust_key = 19;
        break;
    case 13:
        adjust_key = 14;
        break;
    case 14:
        adjust_key = 15;
        break;
    case 15:
        adjust_key = 20;
        break;
    case 16:
        adjust_key = 21;
        break;
    }
    accept();
}

/* The names of the object types, in the order of procTypeSelected's cases (vendor .data
 * 0x6d0f84). */
static const char* TYPE_LIST[] =
{
    "\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xa1\xa2\xbb\xac\xbf\xe9\xa1\xa2\xc6\xbd\xb0\xe5\xa1\xa2\xd0\xb1\xc3\xe6",   /* 运动对象、滑块、平板、斜面 */
    "\xb8\xa8\xd6\xfa\xb5\xe3",   /* 辅助点 */
    "\xb5\xe3\xb5\xe7\xba\xc9",   /* 点电荷 */
    "\xd4\xc8\xc7\xbf\xb5\xe7\xb3\xa1",   /* 匀强电场 */
    "\xd4\xc8\xc7\xbf\xb4\xc5\xb3\xa1",   /* 匀强磁场 */
    "\xcd\xf2\xd3\xd0\xd2\xfd\xc1\xa6",   /* 万有引力 */
    "\xd7\xe8\xc4\xe1\xbd\xe9\xd6\xca",   /* 阻尼介质 */
    "\xd0\xfc\xb9\xd2\xb5\xaf\xbb\xc9",   /* 悬挂弹簧 */
    "\xc1\xac\xbd\xd3\xb5\xaf\xbb\xc9",   /* 连接弹簧 */
    "\xd0\xfc\xb9\xd2\xcf\xb8\xc9\xfe",   /* 悬挂细绳 */
    "\xc1\xac\xbd\xd3\xcf\xb8\xc9\xfe",   /* 连接细绳 */
    "\xd0\xfc\xb9\xd2\xb8\xd5\xb8\xcb",   /* 悬挂刚杆 */
    "\xc1\xac\xbd\xd3\xb8\xd5\xb8\xcb",   /* 连接刚杆 */
    "\xd6\xb1\xcf\xdf\xb9\xec\xb5\xc0",   /* 直线轨道 */
    "\xd4\xb2\xbb\xa1\xb9\xec\xb5\xc0",   /* 圆弧轨道 */
    "\xb6\xa4\xd7\xd3",   /* 钉子 */
    "\xbb\xac\xc2\xd6",   /* 滑轮 */
    0
};

/* @0x491b98 */
void VLMSelectObject::initTypeList()
{
    if (m_combo236 == 0)
        return;
    QStringList list;
    for (int i = 0; TYPE_LIST[i]; i++)
        list << tr(TYPE_LIST[i]);
    m_combo236->insertStringList(list);
    procTypeSelected(0);
}

/* @0x4923d4 */
void VLMSelectObject::initUI()
{
    setCaption(tr("\xb6\xd4\xcf\xf3\xd1\xa1\xd4\xf1"));   /* 对象选择 */
    setFixedSize(320, 214);
    move(0, 0);
    QLabel* label1 = new QLabel(tr("\xb6\xd4\xcf\xf3\xc0\xe0\xd0\xcd:"), this);   /* 对象类型: */
    label1->setGeometry(15, 5, 60, 24);
    m_combo236 = new QComboBox(0, this);
    m_combo236->setGeometry(75, 5, 220, 24);
    m_combo236->setFocusPolicy(NoFocus);
    QLabel* label2 = new QLabel(tr("\xd2\xd1\xbd\xa8\xb6\xd4\xcf\xf3:"), this);   /* 已建对象: */
    label2->setGeometry(15, 31, 60, 24);
    m_listBox240 = new QListBox(this);
    m_listBox240->setGeometry(75, 31, 220, 140);
    m_listBox240->setFocus();
    m_button244 = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_button244->setGeometry(100, 180, 50, 24);
    m_button248 = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_button248->setGeometry(190, 180, 50, 24);
    connect(m_button244, SIGNAL(clicked()), this, SLOT(procOkClicked()));
    connect(m_button248, SIGNAL(clicked()), this, SLOT(reject()));
    connect(m_combo236, SIGNAL(activated(int)), this, SLOT(procTypeSelected(int)));
    QAccel* accel3 = new QAccel(this);
    accel3->connectItem(accel3->insertItem(0x1005), this, SLOT(procOkClicked()));
    initTypeList();
}

/* @0x492bd4 */
VLMSelectObject::VLMSelectObject(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, 1)
{
    m_i252 = -1;
    initUI();
}
