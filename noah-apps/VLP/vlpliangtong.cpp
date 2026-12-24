/* vlpliangtong.cpp -- vlpLiangTong, the settings of a VLPGraduatedFlask. */

#include "vlpliangtong.h"
#include "vllineedit.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"      /* YI_FONT_HEIGHT */
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include "vlpgraduatedflask.h"
#include <qcombobox.h>

#define MAX_VOLUME 100.0    /* ml */

vlpLiangTong::~vlpLiangTong()
{
}

void vlpLiangTong::btnClickOk()
{
    int liquid = m_pLiquid->currentItem();
    double volume = m_pVolume->text().toDouble();
    if (volume < 0 || volume > MAX_VOLUME) {
        NK2MessageBox::warning(this, "", tr("\xc1\xbf\xcd\xb2\xbf\xc9\xca\xa2\xd2\xba\xcc\xe5\xcc\xe5\xbb\xfd\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7\xa3\xba%1~%2\xba\xc1\xc9\xfd\xa3\xa1"  /* 量筒可盛液体体积的范围是：%1~%2毫升！ */).arg(0.0).arg(MAX_VOLUME),
                               QString::null, QString::null, QString::null, 0, -1);
    } else {
        if (m_pVessel)
            m_pVessel->setLiquid((LIQUID_TYPE)(liquid + 1), volume);
        accept();
    }
}

vlpLiangTong::vlpLiangTong(VLPGraduatedFlask* vessel, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    m_pVessel = vessel;
    QPainter p(this);
    int h = YI_FONT_HEIGHT + 2;
    int w = YI_FONT_WIDTH;
    setCaption(tr("\xc1\xbf\xcd\xb2\xca\xf4\xd0\xd4\xc9\xe8\xd6\xc3"  /* 量筒属性设置 */));
    setFixedSize(210, 110);
    int y = 10;
    QLabel* label = new QLabel(tr("\xd1\xa1\xd4\xf1\xd2\xba\xcc\xe5:"  /* 选择液体: */), this);
    label->setGeometry(5, y, w * 3, h);
    m_pLiquid = new QComboBox(this);
    m_pLiquid->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    for (int i = 0; i < LIQUID_NUM; i++)
        m_pLiquid->insertItem(tr(LIQUID_NAME[i].latin1()));
    int dy = h + 10;
    y += dy;
    label = new QLabel(tr("\xd2\xba\xcc\xe5\xcc\xe5\xbb\xfd:"  /* 液体体积: */), this);
    label->setGeometry(5, y, w * 3, h);
    m_pVolume = new VLLineEdit("0", this);
    m_pVolume->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    label = new QLabel(tr(" \xba\xc1\xc9\xfd"  /*  毫升 */), this);
    label->setGeometry(m_pVolume->x() + m_pVolume->width(), m_pVolume->y(), w * 2, h);
    y += dy;
    m_pOk = new QPushButton(tr("\xc8\xb7\xb6\xa8"  /* 确定 */), this);
    m_pOk->setGeometry(width() / 6, y, width() / 6, m_pOk->height());
    m_pCancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"  /* 取消 */), this);
    m_pCancel->setGeometry(width() / 3 * 2, y, width() / 6, m_pCancel->height());
    connect(m_pOk, SIGNAL(clicked ()), this, SLOT(btnClickOk()));
    connect(m_pCancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    QAccel* accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Qt::Key_Enter), this, SLOT(btnClickOk()));
    accel->connectItem(accel->insertItem(Qt::Key_Escape), this, SLOT(reject()));
    if (m_pVessel) {
        if (m_pVessel->getLiquid() != LT_NONE)
            m_pLiquid->setCurrentItem(m_pVessel->getLiquid() - 1);
        m_pVolume->setText(QString::number(m_pVessel->getLiquidVolume()));
    }
}
