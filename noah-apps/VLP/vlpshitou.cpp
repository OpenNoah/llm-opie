/* vlpshitou.cpp -- vlpShiTou, the settings of a VLPStone. */

#include "vlpshitou.h"
#include "vllineedit.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"      /* YI_FONT_HEIGHT */
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include "vlpstone.h"

#define MIN_VOLUME 6.0     /* cubic cm */
#define MAX_VOLUME 50.0

vlpShiTou::~vlpShiTou()
{
}

void vlpShiTou::procVolumeChanged()
{
    if (m_iSetting)
        return;
    qDebug("[%s:%d]%s", "edit/vlpShiTou.cpp", 113, "procVolumeChanged");
    double weight = m_pWeight->text().toDouble();
    double volume = m_pVolume->text().toDouble();
    if (weight != volume * STONE_DENSITY) {
        m_iSetting = 1;
        m_pWeight->setText(QString::number(volume * STONE_DENSITY));
        m_iSetting = 0;
    }
}

void vlpShiTou::procWeightChanged()
{
    if (m_iSetting)
        return;
    qDebug("[%s:%d]%s", "edit/vlpShiTou.cpp", 97, "procWeightChanged");
    double volume = m_pVolume->text().toDouble();
    double weight = m_pWeight->text().toDouble();
    if (volume != weight / STONE_DENSITY) {
        m_iSetting = 1;
        m_pVolume->setText(QString::number(weight / STONE_DENSITY));
        m_iSetting = 0;
    }
}

void vlpShiTou::btnClickOk()
{
    double weight = m_pWeight->text().toDouble();
    double volume = m_pVolume->text().toDouble();
    if (volume < MIN_VOLUME || volume > MAX_VOLUME) {
        NK2MessageBox::warning(this, "", tr("\xca\xaf\xbf\xe9\xcc\xe5\xbb\xfd\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7\xa3\xba%1~%2\xc1\xa2\xb7\xbd\xc0\xe5\xc3\xd7\xa3\xa1"  /* 石块体积的范围是：%1~%2立方厘米！ */).arg(MIN_VOLUME).arg(MAX_VOLUME),
                               QString::null, QString::null, QString::null, 0, -1);
        m_pVolume->setFocus();
        m_pVolume->selectAll();
    } else {
        if (m_pStone) {
            m_pStone->setWeight(weight);
            m_pStone->setVolume(volume);
        }
        accept();
    }
}

vlpShiTou::vlpShiTou(VLPStone* stone, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    m_pStone = stone;
    QPainter p(this);
    int h = YI_FONT_HEIGHT + 2;
    int w = YI_FONT_WIDTH;
    setCaption(tr("\xca\xaf\xcd\xb7\xca\xf4\xd0\xd4\xc9\xe8\xd6\xc3"  /* 石头属性设置 */));
    setFixedSize(210, 110);
    int y = 10;
    QLabel* label = new QLabel(tr("\xca\xaf\xbf\xe9\xd6\xca\xc1\xbf:"  /* 石块质量: */), this);
    label->setGeometry(5, y, w * 3, h);
    m_pWeight = new VLLineEdit(this);
    m_pWeight->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    label = new QLabel(tr(" \xbf\xcb"  /*  克 */), this);
    label->setGeometry(m_pWeight->x() + m_pWeight->width(), m_pWeight->y(), w * 3, h);
    int dy = h + 10;
    y += dy;
    label = new QLabel(tr("\xca\xaf\xbf\xe9\xcc\xe5\xbb\xfd:"  /* 石块体积: */), this);
    label->setGeometry(5, y, w * 3, h);
    m_pVolume = new VLLineEdit(this);
    m_pVolume->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    label = new QLabel(tr(" \xc1\xa2\xb7\xbd\xc0\xe5\xc3\xd7"  /*  立方厘米 */), this);
    label->setGeometry(m_pVolume->x() + m_pVolume->width(), m_pVolume->y(), w * 3, h);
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
    m_iSetting = 0;
    connect(m_pWeight, SIGNAL(textChanged( const QString & )), this, SLOT(procWeightChanged()));
    connect(m_pVolume, SIGNAL(textChanged( const QString & )), this, SLOT(procVolumeChanged()));
    if (m_pStone) {
        m_pWeight->setText(QString::number(m_pStone->weight()));
        m_pVolume->setText(QString::number(m_pStone->volume()));
    }
}
