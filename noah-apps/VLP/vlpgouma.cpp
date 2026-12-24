/* vlpgouma.cpp -- vlpGouMa, the settings of a VLPGrapnel. */

#include "vlpgouma.h"
#include "vllineedit.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"      /* YI_FONT_HEIGHT */
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include "vlpgrapnel.h"

#define MIN_WEIGHT 5.0     /* grams */
#define MAX_WEIGHT 500.0

vlpGouMa::~vlpGouMa()
{
}

void vlpGouMa::btnClickOk()
{
    double weight = m_pWeight->text().toDouble();
    if (weight < MIN_WEIGHT || weight > MAX_WEIGHT) {
        NK2MessageBox::warning(this, "", tr("\xb9\xb3\xc2\xeb\xd6\xca\xc1\xbf\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7\xa3\xba%1~%2\xbf\xcb\xa3\xa1"  /* 钩码质量的范围是：%1~%2克！ */).arg(MIN_WEIGHT).arg(MAX_WEIGHT),
                               QString::null, QString::null, QString::null, 0, -1);
        m_pWeight->setFocus();
        m_pWeight->selectAll();
    } else {
        if (m_pGrapnel)
            m_pGrapnel->setWeight((int)weight);
        accept();
    }
}

vlpGouMa::vlpGouMa(VLPGrapnel* grapnel, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    m_pGrapnel = grapnel;
    int h = YI_FONT_HEIGHT + 2;
    int w = YI_FONT_WIDTH;
    setCaption(tr("\xb9\xb3\xc2\xeb\xca\xf4\xd0\xd4\xc9\xe8\xd6\xc3"  /* 钩码属性设置 */));
    setFixedSize(210, 80);
    int y = 10;
    QLabel* label = new QLabel(tr("\xb9\xb3\xc2\xeb\xd6\xca\xc1\xbf:"  /* 钩码质量: */), this);
    label->setGeometry(5, y, w * 3, h);
    m_pWeight = new VLLineEdit(this);
    m_pWeight->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    label = new QLabel(tr(" \xbf\xcb"  /*  克 */), this);
    label->setGeometry(m_pWeight->x() + m_pWeight->width(), m_pWeight->y(), w * 3, h);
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
    if (m_pGrapnel)
        m_pWeight->setText(QString::number(m_pGrapnel->netWeight()));
}
