/* vlpwenduka.cpp -- vlpWenDuKa, the settings of a VLPTempCard. */

#include "vlpwenduka.h"
#include "vllineedit.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"      /* YI_FONT_HEIGHT */
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include "vlptempcard.h"

#define MIN_TIME 1      /* minutes */
#define MAX_TIME 10

vlpWenDuKa::~vlpWenDuKa()
{
}

void vlpWenDuKa::btnClickOk()
{
    int time = m_pTime->text().toInt();
    if (time < MIN_TIME || time > MAX_TIME) {
        NK2MessageBox::warning(this, "", tr("\xbc\xc7\xc2\xbc\xca\xb1\xbc\xe4\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7\xa3\xba%1~%2\xb7\xd6\xd6\xd3\xa3\xa1"  /* 记录时间的范围是：%1~%2分钟！ */).arg(MIN_TIME).arg(MAX_TIME),
                               QString::null, QString::null, QString::null, 0, -1);
        m_pTime->setFocus();
        m_pTime->selectAll();
        return;
    }
    if (m_pCard)
        m_pCard->setRecordTime(time);
    accept();
}

vlpWenDuKa::vlpWenDuKa(VLPTempCard* card, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    m_pCard = card;
    QPainter p(this);
    int h = YI_FONT_HEIGHT + 2;
    int w = YI_FONT_WIDTH;
    setCaption(tr("\xce\xc2\xb6\xc8\xbf\xa8\xc6\xac\xc9\xe8\xd6\xc3"  /* 温度卡片设置 */));
    setFixedSize(210, 80);
    int y = 10;
    QLabel* label = new QLabel(tr("\xbc\xc7\xc2\xbc\xca\xb1\xbc\xe4:"  /* 记录时间: */), this);
    label->setGeometry(5, y, w * 3, h);
    m_pTime = new VLLineEdit(this);
    m_pTime->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    label = new QLabel(tr(" \xb7\xd6\xd6\xd3"  /*  分钟 */), this);
    label->setGeometry(m_pTime->x() + m_pTime->width(), m_pTime->y(), w * 3, h);
    y += h + 10;
    m_pOk = new QPushButton(tr("\xc8\xb7\xb6\xa8"  /* 确定 */), this);
    m_pOk->setGeometry(width() / 6, y, width() / 6, m_pOk->height());
    m_pCancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"  /* 取消 */), this);
    m_pCancel->setGeometry(width() / 3 * 2, y, width() / 6, m_pCancel->height());
    connect(m_pOk, SIGNAL(clicked ()), this, SLOT(btnClickOk()));
    connect(m_pCancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    QAccel* accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Qt::Key_Enter), this, SLOT(btnClickOk()));
    accel->connectItem(accel->insertItem(Qt::Key_Escape), this, SLOT(reject()));
    if (m_pCard)
        m_pTime->setText(QString::number(m_pCard->recordTime()));
}
