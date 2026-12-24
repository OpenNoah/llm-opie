/* vlpreqiqiu.cpp -- vlpReQiQiu, the settings of a VLPFireBallon. */

#include "vlpreqiqiu.h"
#include "vllineedit.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"      /* YI_FONT_HEIGHT */
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include "vlpfireballon.h"

vlpReQiQiu::~vlpReQiQiu()
{
}

void vlpReQiQiu::btnClickOk()
{
    double weight = m_pWeight->text().toDouble();
    double volume = m_pVolume->text().toDouble();
    double density = m_pDensity->text().toDouble();
    if (weight <= 0) {
        NK2MessageBox::warning(this, "", tr("\xc8\xc8\xc6\xf8\xc7\xf2\xb5\xc4\xd6\xca\xc1\xbf\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0!"  /* 热气球的质量必须大于0! */),
                               QString::null, QString::null, QString::null, 0, -1);
        m_pWeight->setFocus();
        m_pWeight->selectAll();
    } else if (volume <= 0) {
        NK2MessageBox::warning(this, "", tr("\xc8\xc8\xc6\xf8\xc7\xf2\xb5\xc4\xcc\xe5\xbb\xfd\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0!"  /* 热气球的体积必须大于0! */),
                               QString::null, QString::null, QString::null, 0, -1);
        m_pVolume->setFocus();
        m_pVolume->selectAll();
    } else if (density <= 0) {
        NK2MessageBox::warning(this, "", tr("\xc8\xc8\xc6\xf8\xc3\xdc\xb6\xc8\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0!"  /* 热气密度必须大于0! */),
                               QString::null, QString::null, QString::null, 0, -1);
        m_pDensity->setFocus();
        m_pDensity->selectAll();
    } else {
        if (m_pBallon) {
            m_pBallon->setWeight(weight);
            m_pBallon->setVolume(volume);
            m_pBallon->setDensity(density);
        }
        accept();
    }
}

vlpReQiQiu::vlpReQiQiu(VLPFireBallon* ballon, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    m_pBallon = ballon;
    QPainter p(this);
    int h = YI_FONT_HEIGHT + 2;
    int w = YI_FONT_WIDTH;
    setCaption(tr("\xc8\xc8\xc6\xf8\xc7\xf2\xca\xf4\xd0\xd4\xc9\xe8\xd6\xc3"  /* 热气球属性设置 */));
    setFixedSize(240, 150);
    int y = 10;
    QLabel* label = new QLabel(tr("\xc8\xc8\xc6\xf8\xc7\xf2\xd6\xca\xc1\xbf:"  /* 热气球质量: */), this);
    label->setGeometry(5, y, w * 3, h);
    m_pWeight = new VLLineEdit(this);
    m_pWeight->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    label = new QLabel(tr(" \xc7\xa7\xbf\xcb"  /*  千克 */), this);
    label->setGeometry(m_pWeight->x() + m_pWeight->width(), m_pWeight->y(), w * 3, h);
    int dy = h + 10;
    y += dy;
    label = new QLabel(tr("(\xb2\xbb\xb0\xfc\xc0\xa8\xc8\xc8\xc6\xf8)"  /* (不包括热气) */), this);
    label->setGeometry(5, y, w * 4, h);
    y += dy;
    label = new QLabel(tr("\xc6\xf8\xc7\xf2\xcc\xe5\xbb\xfd:"  /* 气球体积: */), this);
    label->setGeometry(5, y, w * 3, h);
    m_pVolume = new VLLineEdit(this);
    m_pVolume->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    label = new QLabel(tr(" \xc1\xa2\xb7\xbd\xc3\xd7"  /*  立方米 */), this);
    label->setGeometry(m_pVolume->x() + m_pVolume->width(), m_pVolume->y(), w * 3, h);
    y += dy;
    label = new QLabel(tr("\xc8\xc8\xc6\xf8\xc3\xdc\xb6\xc8: "  /* 热气密度:  */), this);
    label->setGeometry(5, y, w * 3, h);
    m_pDensity = new VLLineEdit(this);
    m_pDensity->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    label = new QLabel(tr(" \xc7\xa7\xbf\xcb/\xc1\xa2\xb7\xbd\xc3\xd7"  /*  千克/立方米 */), this);
    label->setGeometry(m_pDensity->x() + m_pDensity->width(), m_pDensity->y(), w * 4, h);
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
    if (m_pBallon) {
        m_pWeight->setText(QString::number(m_pBallon->getWeight()));
        m_pVolume->setText(QString::number(m_pBallon->getVolume()));
        m_pDensity->setText(QString::number(m_pBallon->getDensity()));
    }
}
