/* vlpmukuai.cpp -- vlpMuKuai, the settings of a VLPWood. */

#include "vlpmukuai.h"
#include "vllineedit.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"      /* YI_FONT_HEIGHT */
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include "vlpwood.h"

#define MIN_HEIGHT 0.1     /* cm */
#define MAX_HEIGHT 8.0
#define MIN_AREA   0.1     /* square cm */
#define MAX_AREA   16.0

vlpMuKuai::~vlpMuKuai()
{
}

void vlpMuKuai::procValueChanged(const QString&)
{
    double height = m_pHeight->text().toDouble();
    double area = m_pArea->text().toDouble();
    m_pWeight->setText(QString::number(height * area * WOOD_DENSITY));
}

void vlpMuKuai::btnClickOk()
{
    double weight = m_pWeight->text().toDouble();
    double height = m_pHeight->text().toDouble();
    double area = m_pArea->text().toDouble();
    if (height < MIN_HEIGHT || height > MAX_HEIGHT) {
        NK2MessageBox::warning(this, "", tr("\xc4\xbe\xbf\xe9\xb8\xdf\xb6\xc8\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7\xa3\xba%1~%2\xc0\xe5\xc3\xd7\xa3\xa1"  /* 木块高度的范围是：%1~%2厘米！ */).arg(MIN_HEIGHT).arg(MAX_HEIGHT),
                               QString::null, QString::null, QString::null, 0, -1);
        m_pHeight->setFocus();
        m_pHeight->selectAll();
    } else if (area < MIN_AREA || area > MAX_AREA) {
        NK2MessageBox::warning(this, "", tr("\xc4\xbe\xbf\xe9\xba\xe1\xbd\xd8\xc3\xe6\xbb\xfd\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7\xa3\xba%1~%2\xc6\xbd\xb7\xbd\xc0\xe5\xc3\xd7\xa3\xa1"  /* 木块横截面积的范围是：%1~%2平方厘米！ */).arg(MIN_AREA).arg(MAX_AREA),
                               QString::null, QString::null, QString::null, 0, -1);
        m_pArea->setFocus();
        m_pArea->selectAll();
    } else {
        if (m_pWood) {
            m_pWood->setWeight(weight);
            m_pWood->setHeight(height);
            m_pWood->setArea(area);
        }
        accept();
    }
}

vlpMuKuai::vlpMuKuai(VLPWood* wood, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    m_pWood = wood;
    int h = YI_FONT_HEIGHT + 2;
    int w = YI_FONT_WIDTH;
    setCaption(tr("\xc4\xbe\xbf\xe9\xca\xf4\xd0\xd4\xc9\xe8\xd6\xc3"  /* 木块属性设置 */));
    setFixedSize(210, 135);
    int y = 10;
    QLabel* label = new QLabel(tr("\xc4\xbe\xbf\xe9\xd6\xca\xc1\xbf:"  /* 木块质量: */), this);
    label->setGeometry(5, y, w * 3, h);
    m_pWeight = new VLLineEdit(this);
    m_pWeight->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    m_pWeight->setReadOnly(true);
    label = new QLabel(tr(" \xbf\xcb"  /*  克 */), this);
    label->setGeometry(m_pWeight->x() + m_pWeight->width(), m_pWeight->y(), w * 3, h);
    int dy = h + 10;
    y += dy;
    label = new QLabel(tr("\xc4\xbe\xbf\xe9\xb8\xdf\xb6\xc8:"  /* 木块高度: */), this);
    label->setGeometry(5, y, w * 3, h);
    m_pHeight = new VLLineEdit(this);
    m_pHeight->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    label = new QLabel(tr(" \xc0\xe5\xc3\xd7"  /*  厘米 */), this);
    label->setGeometry(m_pHeight->x() + m_pHeight->width(), m_pHeight->y(), w * 2, h);
    y += dy;
    label = new QLabel(tr("\xba\xe1\xbd\xd8\xc3\xe6\xbb\xfd: "  /* 横截面积:  */), this);
    label->setGeometry(5, y, w * 3, h);
    m_pArea = new VLLineEdit(this);
    m_pArea->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    label = new QLabel(tr(" \xc6\xbd\xb7\xbd\xc0\xe5\xc3\xd7"  /*  平方厘米 */), this);
    label->setGeometry(m_pArea->x() + m_pArea->width(), m_pArea->y(), w * 3, h);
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
    connect(m_pHeight, SIGNAL(textChanged(const QString &)), this, SLOT(procValueChanged(const QString &)));
    connect(m_pArea, SIGNAL(textChanged(const QString &)), this, SLOT(procValueChanged(const QString &)));
    if (m_pWood) {
        m_pWeight->setText(QString::number(m_pWood->weight()));
        m_pHeight->setText(QString::number(m_pWood->getHeight()));
        m_pArea->setText(QString::number(m_pWood->getArea()));
    }
}
