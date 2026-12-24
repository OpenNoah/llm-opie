/* vlpqianshuiting.cpp -- vlpQianShuiTing, the settings of a VLPPigboat. */

#include "vlpqianshuiting.h"
#include "mytoolbar.h"      /* YI_FONT_HEIGHT */
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include "vlppigboat.h"
#include "vlptools.h"
#include <qslider.h>

#define MAX_WATER 28

/* The tank in the picture and its colour (names ours). */
static QPoint s_pntTank(24, 29);
static QColor s_colorWater(0x82bcd5);
#define TANK_RADIUS 17
#define TANK_BORDER 4

void vlpQianShuiTing::drawCircle()
{
    QPixmap pix(TANK_RADIUS * 2, TANK_RADIUS * 2);
    pix.fill(Qt::white);
    QPainter p(&pix);
    p.setPen(s_colorWater);
    p.setBrush(s_colorWater);
    p.drawEllipse(0, 0, TANK_RADIUS * 2, TANK_RADIUS * 2);
    p.setBrush(Qt::white);
    p.drawEllipse(TANK_BORDER, TANK_BORDER, (TANK_RADIUS - TANK_BORDER) * 2, (TANK_RADIUS - TANK_BORDER) * 2);
    p.end();
    m_imgWater = pix;
    VLPUtensil::transResImg(m_imgWater, Qt::white, 0);
}

void vlpQianShuiTing::drawPic()
{
    QImage img;
    QPixmap pix;
    img = m_pixBoat;
    pix = img;
    if (m_iWater > 0) {
        QPainter p(&pix);
        int h = (int)(m_iWater / (double)MAX_WATER * m_imgWater.height());
        p.drawImage(s_pntTank.x() - TANK_RADIUS, s_pntTank.y() + TANK_RADIUS - h, m_imgWater, 0, TANK_RADIUS * 2 - h,
                    TANK_RADIUS * 2, h);
        p.end();
    }
    m_pPicture->setBackgroundPixmap(pix);
}

void vlpQianShuiTing::procNewValue(int value)
{
    m_iWater = value;
    drawPic();
}

void vlpQianShuiTing::btnClickOk()
{
    if (m_pBoat)
        m_pBoat->setWaterCapability(m_iWater);
    accept();
}

vlpQianShuiTing::~vlpQianShuiTing()
{
}

vlpQianShuiTing::vlpQianShuiTing(VLPPigboat* boat, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0), m_pBoat(boat)
{
    setCaption(tr("\xc7\xb1\xcb\xae\xcd\xa7\xca\xf4\xd0\xd4\xc9\xe8\xd6\xc3"  /* 潜水艇属性设置 */));
    setFixedSize(240, 160);
    m_iWater = 0;
    QLabel* title = new QLabel(tr("\xc7\xb1\xcb\xae\xcd\xa7\xc6\xca\xc3\xe6\xca\xbe\xd2\xe2\xcd\xbc\xa3\xba"  /* 潜水艇剖面示意图： */), this);
    QLabel* in = new QLabel(tr("\xce\xfc\xcb\xae"  /* 吸水 */), this);
    QLabel* out = new QLabel(tr("\xc5\xc5\xcb\xae"  /* 排水 */), this);
    m_pixBoat = vlpLoadPixmap("res/qianpou");
    m_pPicture = new QLabel(this);
    m_pPicture->setFixedSize(m_pixBoat.size());
    m_pSlider = new QSlider(0, MAX_WATER, 1, 0, Qt::Horizontal, this);
    m_pSlider->setTickmarks(QSlider::Below);
    m_pSlider->setFixedSize(160, m_pSlider->height());
    connect(m_pSlider, SIGNAL(valueChanged(int)), this, SLOT(procNewValue(int)));
    m_pOk = new QPushButton(tr("\xc8\xb7\xb6\xa8"  /* 确定 */), this);
    m_pCancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"  /* 取消 */), this);
    m_pOk->setFixedSize(40, m_pOk->height());
    m_pCancel->setFixedSize(40, m_pCancel->height());
    connect(m_pOk, SIGNAL(clicked ()), this, SLOT(btnClickOk()));
    connect(m_pCancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    QAccel* accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Qt::Key_Enter), this, SLOT(btnClickOk()));
    accel->connectItem(accel->insertItem(Qt::Key_Escape), this, SLOT(reject()));
    int w = YI_FONT_WIDTH * 2 / 3;
    int h = YI_FONT_HEIGHT;
    int x = 10;
    int y = 10;
    title->move(x, y);
    int len = title->text().length();
    m_pPicture->move(x + w * len, y);
    y += m_pPicture->height() + h;
    out->move(x, y);
    len = out->text().length();
    x = w * len + 10;
    m_pSlider->move(x, y);
    in->move(x + m_pSlider->width() + 5, y);
    y += m_pSlider->height() + h;
    x = width() / 3;
    m_pOk->move(x, y);
    m_pCancel->move(x + w + m_pOk->width(), y);
    drawCircle();
    if (m_pBoat) {
        m_iWater = m_pBoat->getWaterCapability();
        m_pSlider->setValue(m_iWater);
        drawPic();
    }
}
