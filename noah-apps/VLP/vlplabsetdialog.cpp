/* vlplabsetdialog.cpp -- vlpLabSetDialog, the surroundings' settings. */

#include "vlplabsetdialog.h"
#include "vllineedit.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"      /* YI_FONT_HEIGHT */
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include "vlpdefs.h"
#include "vlptools.h"

vlpLabSetDialog::~vlpLabSetDialog()
{
}

void vlpLabSetDialog::btnClickOk()
{
    double temperature = m_pTemperature->text().toDouble();
    double pressure = m_pPressure->text().toDouble();
    double density = m_pDensity->text().toDouble();
    double gravity = m_pGravity->text().toDouble();
    QString str;
    temperature = getNumPrec(temperature, ENV_TEMP_PREC);
    pressure = getNumPrec(pressure, ATM_PRESSURE_PREC);
    density = getNumPrec(density, ATM_DENSITY_PREC);
    gravity = getNumPrec(gravity, GRAVITY_ACCEL_PREC);
    if (temperature < ENV_TEMP_MIN || temperature > ENV_TEMP_MAX) {
        str = tr("\xbb\xb7\xbe\xb3\xce\xc2\xb6\xc8\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7\xa3\xba%1~%2\xc9\xe3\xca\xcf\xb6\xc8\xa3\xa1"  /* 环境温度的范围是：%1~%2摄氏度！ */).arg(ENV_TEMP_MIN).arg(ENV_TEMP_MAX);
        NK2MessageBox::warning(this, "", str, QString::null, QString::null, QString::null, 0, -1);
        m_pTemperature->setFocus();
        m_pTemperature->selectAll();
        return;
    }
    if (pressure < ATM_PRESSURE_MIN || pressure > ATM_PRESSURE_MAX) {
        str = tr("\xb4\xf3\xc6\xf8\xd1\xb9\xc7\xbf\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7\xa3\xba%1~%2\xc0\xe5\xc3\xd7\xb9\xaf\xd6\xf9\xa3\xa1"  /* 大气压强的范围是：%1~%2厘米汞柱！ */).arg(ATM_PRESSURE_MIN).arg(ATM_PRESSURE_MAX);
        NK2MessageBox::warning(this, "", str, QString::null, QString::null, QString::null, 0, -1);
        m_pPressure->setFocus();
        m_pPressure->selectAll();
        return;
    }
    if (density < ATM_DENSITY_MIN || density > ATM_DENSITY_MAX) {
        str = tr("\xb4\xf3\xc6\xf8\xc3\xdc\xb6\xc8\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7\xa3\xba%1~%2\xc7\xa7\xbf\xcb/\xc1\xa2\xb7\xbd\xc3\xd7\xa3\xa1"  /* 大气密度的范围是：%1~%2千克/立方米！ */).arg(ATM_DENSITY_MIN).arg(ATM_DENSITY_MAX);
        NK2MessageBox::warning(this, "", str, QString::null, QString::null, QString::null, 0, -1);
        m_pDensity->setFocus();
        m_pDensity->selectAll();
        return;
    }
    if (gravity < GRAVITY_ACCEL_MIN || gravity > GRAVITY_ACCEL_MAX) {
        str = tr("\xd6\xd8\xc1\xa6\xbc\xd3\xcb\xd9\xb6\xc8\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7\xa3\xba%1~%2\xc3\xd7/\xc6\xbd\xb7\xbd\xc3\xeb\xa3\xa1"  /* 重力加速度的范围是：%1~%2米/平方秒！ */).arg(GRAVITY_ACCEL_MIN).arg(GRAVITY_ACCEL_MAX);
        NK2MessageBox::warning(this, "", str, QString::null, QString::null, QString::null, 0, -1);
        m_pGravity->setFocus();
        m_pGravity->selectAll();
        return;
    }
    g_dbEnvTemperatue = temperature;
    g_dbAtmPressure = pressure;
    g_dbAtmDensity = density;
    g_dbGravityAccel = gravity;
    accept();
}

vlpLabSetDialog::vlpLabSetDialog(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    QPainter p(this);
    int h = YI_FONT_HEIGHT + 2;
    int w = YI_FONT_WIDTH;
    setCaption(tr("\xca\xb5\xd1\xe9\xca\xd2\xbb\xb7\xbe\xb3\xc9\xe8\xd6\xc3"  /* 实验室环境设置 */));
    setFixedSize(320, 214);
    int y = 16;
    QLabel* label = new QLabel(tr("\xbb\xb7\xbe\xb3\xce\xc2\xb6\xc8:"  /* 环境温度: */), this);
    label->setGeometry(40, y, w * 4, h);
    m_pTemperature = new VLLineEdit(this);
    m_pTemperature->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    label = new QLabel(tr(" \xc9\xe3\xca\xcf\xb6\xc8"  /*  摄氏度 */), this);
    label->setGeometry(m_pTemperature->x() + m_pTemperature->width(), m_pTemperature->y(), w * 3, h);
    int dy = h + 16;
    y += dy;
    label = new QLabel(tr("\xb4\xf3\xc6\xf8\xd1\xb9\xc7\xbf:"  /* 大气压强: */), this);
    label->setGeometry(40, y, w * 4, h);
    m_pPressure = new VLLineEdit(this);
    m_pPressure->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    label = new QLabel(tr(" \xc0\xe5\xc3\xd7\xb9\xaf\xd6\xf9"  /*  厘米汞柱 */), this);
    label->setGeometry(m_pPressure->x() + m_pPressure->width(), m_pPressure->y(), w * 3, h);
    y += dy;
    label = new QLabel(tr("\xb4\xf3\xc6\xf8\xc3\xdc\xb6\xc8:"  /* 大气密度: */), this);
    label->setGeometry(40, y, w * 4, h);
    m_pDensity = new VLLineEdit(this);
    m_pDensity->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    label = new QLabel(tr(" \xc7\xa7\xbf\xcb/\xc1\xa2\xb7\xbd\xc3\xd7"  /*  千克/立方米 */), this);
    label->setGeometry(m_pDensity->x() + m_pDensity->width(), m_pDensity->y(), w * 5, h);
    y += dy;
    label = new QLabel(tr("\xd6\xd8\xc1\xa6\xbc\xd3\xcb\xd9\xb6\xc8:"  /* 重力加速度: */), this);
    label->setGeometry(40, y, w * 4, h);
    m_pGravity = new VLLineEdit(this);
    m_pGravity->setGeometry(label->x() + label->width(), label->y(), w * 4, h + 2);
    label = new QLabel(tr(" \xc3\xd7/\xc3\xeb"  /*  米/秒 */), this);
    label->setGeometry(m_pGravity->x() + m_pGravity->width(), m_pGravity->y(), w * 2, h);
    QLabel* square = new QLabel(tr("2"), this);
    square->setGeometry(label->x() + label->width() - 8, label->y() - 4, w / 2, h);
    y += h + 8;
    m_pOk = new QPushButton(tr("\xc8\xb7\xb6\xa8"  /* 确定 */), this);
    m_pOk->setGeometry(width() / 6, y, width() / 6, m_pOk->height());
    m_pCancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"  /* 取消 */), this);
    m_pCancel->setGeometry(width() / 3 * 2, y, width() / 6, m_pCancel->height());
    connect(m_pOk, SIGNAL(clicked ()), this, SLOT(btnClickOk()));
    connect(m_pCancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    QAccel* accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Qt::Key_Enter), this, SLOT(btnClickOk()));
    accel->connectItem(accel->insertItem(Qt::Key_Escape), this, SLOT(reject()));
    m_pTemperature->setText(QString::number(g_dbEnvTemperatue));
    m_pPressure->setText(QString::number(g_dbAtmPressure));
    m_pDensity->setText(QString::number(g_dbAtmDensity));
    m_pGravity->setText(QString::number(g_dbGravityAccel));
}
