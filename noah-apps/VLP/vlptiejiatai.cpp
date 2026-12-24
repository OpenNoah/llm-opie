/* vlptiejiatai.cpp -- vlpTieJiaTai, the settings of a VLPHobDais, not finished by the vendor. */

#include "vlptiejiatai.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"      /* YI_FONT_HEIGHT */
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include <qgroupbox.h>
#include <qcheckbox.h>

void vlpTieJiaTai::btnClickOk()
{
    accept();
}

vlpTieJiaTai::~vlpTieJiaTai()
{
}

vlpTieJiaTai::vlpTieJiaTai(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    QPainter p(this);
    int h = YI_FONT_HEIGHT + 2;
    int w = YI_FONT_WIDTH;
    setCaption(tr("\xcc\xfa\xbc\xdc\xcc\xa8\xc9\xe8\xd6\xc3"  /* 铁架台设置 */));
    setFixedSize(175, 136);
    move(80, 26);
    m_pGroup = new QGroupBox(tr("\xb0\xb2\xd7\xb0"  /* 安装 */), this);
    m_pGroup->setGeometry(15, 10, w * 6, h * 4);
    m_pRing = new QCheckBox(tr("\xcc\xfa\xc8\xa6"  /* 铁圈 */), m_pGroup);
    int y = 20;
    m_pRing->setGeometry(45, y, w * 3, h);
    y += h + 10;
    m_pStand = new QCheckBox(tr("\xcc\xfa\xbc\xdc"  /* 铁架 */), m_pGroup);
    m_pStand->setGeometry(45, y, w * 3, h);
    y = m_pGroup->y() + m_pGroup->height() + 5;
    m_pOk = new QPushButton(tr("\xc8\xb7\xb6\xa8"  /* 确定 */), this);
    m_pOk->setGeometry(width() / 6, y, width() / 5, m_pOk->height());
    m_pCancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"  /* 取消 */), this);
    m_pCancel->setGeometry(width() / 3 * 2, y, width() / 5, m_pCancel->height());
    connect(m_pOk, SIGNAL(clicked ()), this, SLOT(btnClickOk()));
    connect(m_pCancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    QAccel* accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Qt::Key_Enter), this, SLOT(btnClickOk()));
    accel->connectItem(accel->insertItem(Qt::Key_Escape), this, SLOT(reject()));
}
