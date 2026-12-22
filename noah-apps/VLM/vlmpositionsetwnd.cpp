/* vlmpositionsetwnd.cpp -- VLMPositionSetWnd (vendor unit @0x608d20..
 * 0x609de0). See vlmpositionsetwnd.h. */

#include "vlmpositionsetwnd.h"
#include <qapplication.h>
#include <qpushbutton.h>
#include <qbuttongroup.h>
#include <qradiobutton.h>
#include <stdlib.h>          /* getenv */

static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

int VLMPositionSetWnd::getPosID()
{
    return m_posID;
}

void VLMPositionSetWnd::procCancelClicked()
{
    qDebug("%s", "procCancelClicked");
    reject();
}

void VLMPositionSetWnd::procOkClicked()
{
    qDebug("%s", "procOkClicked");
    m_posID = m_group->id(m_group->selected());
    accept();
}

VLMPositionSetWnd::~VLMPositionSetWnd()
{
}

void VLMPositionSetWnd::initUI()
{
    setCaption(tr("\xce\xbb\xd6\xc3\xd0\xa3\xd5\xfd"));   /* 位置校正 */
    setFixedSize(240, 150);
    move(40, 26);
    m_group = new QButtonGroup(
        tr("\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xd3\xeb\xb9\xec\xb5\xc0\xb5\xc4\xce\xbb\xd6\xc3\xc9\xe8\xb6\xa8"),   /* 运动对象与轨道的位置设定 */
        this, 0);
    m_group->setRadioButtonExclusive(true);
    QRadioButton* custom = new QRadioButton(tr("\xd7\xd4\xb6\xa8\xd2\xe5\xce\xbb\xd6\xc3"), this, 0);   /* 自定义位置 */
    custom->setChecked(true);
    QRadioButton* surface = new QRadioButton(tr("\xd0\xa3\xd7\xbc\xd4\xda\xb9\xec\xb5\xc0\xb1\xed\xc3\xe6\xc9\xcf"), this, 0);   /* 校准在轨道表面上 */
    QRadioButton* middle = new QRadioButton(tr("\xb4\xa9\xd4\xda\xb9\xec\xb5\xc0\xd6\xd0\xbc\xe4"), this, 0);   /* 穿在轨道中间 */
    m_group->insert(custom, 0);
    m_group->insert(surface, 1);
    m_group->insert(middle, 2);
    m_group->setGeometry(20, 10, 200, 100);
    custom->move(30, 25);
    surface->move(30, 50);
    middle->move(30, 75);
    custom->setFixedWidth(150);
    surface->setFixedWidth(150);
    middle->setFixedWidth(150);
    m_okButton = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this, 0);       /* 确定 */
    m_okButton->setGeometry(40, 125, 60, 20);
    connect(m_okButton, SIGNAL(clicked()), this, SLOT(procOkClicked()));
    m_cancelButton = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this, 0);   /* 取消 */
    m_cancelButton->setGeometry(140, 125, 60, 20);
    connect(m_cancelButton, SIGNAL(clicked()), this, SLOT(procCancelClicked()));
}

VLMPositionSetWnd::VLMPositionSetWnd(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    initUI();
    m_posID = 0;
}

/* Asks; 0 when the user cancels. */
int VLMPositionSetWnd::set(QWidget* parent)
{
    if (!parent) {
        parent = qApp->activeWindow();
        if (!parent) {
            parent = qApp->focusWidget();
            if (!parent)
                parent = qApp->mainWidget();
        }
    }
    VLMPositionSetWnd wnd(parent, "VLMPositionSetWnd");
    wnd.exec();
    return wnd.getPosID();
}
