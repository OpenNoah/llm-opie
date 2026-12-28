/*
 * SpeedSettingWnd.cpp: SpeedSettingWnd (see SpeedSettingWnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qimage.h>
#include <qlabel.h>
#include <qpixmap.h>
#include <qradiobutton.h>
#include <qslider.h>
#include <qapplication.h>
#include "SpeedSettingWnd.h"
#include "ReadOperationWnd.h"
#include "WndController.h"

SpeedSettingWnd::SpeedSettingWnd(QWidget *parent) : AbstractWnd(parent)
{
    m_pSliderEveryTime = 0;
    m_pSliderEveryMin = 0;
    m_rbMin = 0;
    m_rbTime = 0;
    m_cfg = 0;
    m_lblTime = 0;
    m_lblMin = 0;
    m_btnOK = 0;
    m_btnCancel = 0;
    InitConstructData();
}

SpeedSettingWnd::~SpeedSettingWnd()
{
}

int SpeedSettingWnd::FreeConstructData()
{
    return 0;
}

E_WndFlag SpeedSettingWnd::Flag()
{
    return WND_SPEED;
}

int SpeedSettingWnd::Unactivate()
{
    hide();
    FreeActivateData();
    return 0;
}

int SpeedSettingWnd::SetReadCfg(T_ReadCfg *cfg)
{
    m_cfg = cfg;
    return 1;
}

void SpeedSettingWnd::ReturnFileOperationWnd()
{
    WndController::Instance()->returnWnd();
}

void SpeedSettingWnd::procBack()
{
    if (WndController::Instance()->GetWnd(WND_READ))
        ReturnFileOperationWnd();
}

void SpeedSettingWnd::procOk()
{
    ReadOperationWnd *w = (ReadOperationWnd *)WndController::Instance()->GetWnd(WND_READ);
    if (w) {
        if (m_cfg->mode == EB_READ_JUMP)
            w->SetSpeedType(m_speed, m_words);
        else
            w->SetSpeedType(m_speed, 0);
        procBack();
    }
}

void SpeedSettingWnd::SliderEveryMin(int value)
{
    m_speed = value;
    QString text = QString::null;
    text = QString("%1").arg(value);
    text += QObject::tr("Words/min:");
    m_lblMin->setText(text);
}

int SpeedSettingWnd::InitConstructData()
{
    setCaption(QObject::tr("Speed Setting"));
    setGeometry(0, 0, 320, 240);
    setName("SpeedSettingWnd");
    QColor color;
    color.setRgb(240, 240, 240);
    setBackgroundColor(color);
    clearWFlags(WStyle_Minimize);
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    QFont font;
    font.setPointSize(16);
    setFont(font);
    QString text = QString::null;
    if (!m_rbMin) {
        text = QObject::tr("Speed");
        m_rbMin = new QRadioButton(text, this, "m_rbMin");
        connect(m_rbMin, SIGNAL(clicked()), this, SLOT(switchRadioMin()));
    }
    m_rbMin->setChecked(FALSE);
    m_rbMin->setBackgroundColor(color);
    m_rbMin->setGeometry(20, 10, fontMetrics().width(m_rbMin->text()) + 32, 20);
    if (!m_lblMin) {
        m_lblMin = new QLabel(this);
        m_lblMin->setText(QObject::tr("Words/min:"));
        m_lblMin->setBackgroundColor(color);
        m_lblMin->setGeometry(20, 35, 200, 20);
    }
    if (!m_pSliderEveryMin) {
        m_pSliderEveryMin = new QSlider(QSlider::Horizontal, this, "m_pSliderEveryMin");
        m_pSliderEveryMin->setRange(60, 300);
        m_pSliderEveryMin->setTickmarks(QSlider::NoMarks);
        m_pSliderEveryMin->setGeometry(20, 60, 200, 20);
        m_pSliderEveryMin->setBackgroundColor(color);
        connect(m_pSliderEveryMin, SIGNAL(valueChanged(int)), this, SLOT(SliderEveryMin(int)));
    }
    if (!m_rbTime) {
        text = QObject::tr("Words Count");
        m_rbTime = new QRadioButton(text, this, "m_rbTime");
        connect(m_rbTime, SIGNAL(clicked()), this, SLOT(switchRadioTime()));
    }
    m_rbTime->setChecked(FALSE);
    m_rbTime->setGeometry(20, 100, fontMetrics().width(m_rbTime->text()) + 32, 20);
    m_rbTime->setBackgroundColor(color);
    if (!m_lblTime) {
        m_lblTime = new QLabel(this);
        m_lblTime->setText(QObject::tr("Words/time:"));
        m_lblTime->setBackgroundColor(lightGray);
        m_lblTime->setGeometry(20, 125, 200, 20);
        m_lblTime->setBackgroundColor(color);
    }
    if (!m_pSliderEveryTime) {
        m_pSliderEveryTime = new QSlider(QSlider::Horizontal, this, "m_pSliderEveryTime");
        m_pSliderEveryTime->setRange(1, 5);
        m_pSliderEveryTime->setValue(1);
        m_pSliderEveryTime->setTickmarks(QSlider::Below);
        m_pSliderEveryTime->setTickInterval(1);
        m_pSliderEveryTime->setGeometry(20, 150, 200, 20);
        m_pSliderEveryTime->setBackgroundColor(color);
        m_pSliderEveryTime->hide();
        connect(m_pSliderEveryTime, SIGNAL(valueChanged(int)), this, SLOT(SliderEveryTime(int)));
    }
    if (!m_btnOK) {
        QPixmap down;
        down.convertFromImage(QImage(QString(EB_PICTURES) + "btn_bg_mac_clk.png"));
        QPixmap gray;
        gray.convertFromImage(QImage(QString(EB_PICTURES) + "btn_bg_mac_gry.png"));
        m_btnOK = new NMQPushButton(this);
        m_btnOK->SetPixmap(down, gray);
        m_btnOK->setText(QObject::tr("Comfirm"));
        m_btnOK->setGeometry(240, 40, 50, 25);
        connect(m_btnOK, SIGNAL(clicked()), this, SLOT(procOk()));
    }
    if (!m_btnCancel) {
        QPixmap down;
        down.convertFromImage(QImage(QString(EB_PICTURES) + "btn_bg_mac_clk.png"));
        QPixmap gray;
        gray.convertFromImage(QImage(QString(EB_PICTURES) + "btn_bg_mac_gry.png"));
        m_btnCancel = new NMQPushButton(this);
        m_btnCancel->SetPixmap(down, gray);
        m_btnCancel->setText(QObject::tr("Concel"));
        m_btnCancel->setGeometry(240, 90, 50, 25);
        connect(m_btnCancel, SIGNAL(clicked()), this, SLOT(close()));
    }
    return 0;
}

void SpeedSettingWnd::SliderEveryTime(int value)
{
    m_words = value;
    QString text = QString::null;
    text = QObject::tr("Words/time:");
    text += QString("%1").arg(value);
    m_lblTime->setText(text);
}

/* Vendor: shows 100 for a speed that was not set, but sets 60 */
int SpeedSettingWnd::Activate()
{
    m_words = 0;
    m_speed = 0;
    QString unused = QString::null;
    if (m_cfg->mode == EB_READ_JUMP) {
        if (m_pSliderEveryTime) {
            m_pSliderEveryTime->setValue(1);
            m_pSliderEveryTime->show();
        }
        if (m_rbTime)
            m_rbTime->show();
        if (m_lblTime)
            m_lblTime->show();
    } else {
        if (m_pSliderEveryTime)
            m_pSliderEveryTime->hide();
        if (m_rbTime)
            m_rbTime->hide();
        if (m_lblTime)
            m_lblTime->hide();
    }
    if (m_pSliderEveryMin) {
        m_pSliderEveryMin->setValue(60);
        m_pSliderEveryMin->setTickInterval(10);
    }
    m_rbMin->setChecked(TRUE);
    m_rbTime->setChecked(FALSE);
    if (m_cfg->speed == 0) {
        m_pSliderEveryMin->setValue(60);
        m_cfg->speed = 60;
        QString text = QString::null;
        text = QString("%1").arg(100);
        text += QObject::tr("Words/min:");
        m_lblMin->setText(text);
    } else {
        m_pSliderEveryMin->setValue(m_cfg->speed);
        QString text = QString::null;
        text = QString("%1").arg(m_cfg->speed);
        text += QObject::tr("Words/min:");
        m_lblMin->setText(text);
    }
    if (m_cfg->words == 0) {
        m_pSliderEveryTime->setValue(1);
        m_cfg->words = 1;
        QString text = QString::null;
        text = QObject::tr("Words/time:");
        text += QString("%1").arg(1);
        m_lblTime->setText(text);
    } else {
        m_pSliderEveryTime->setValue(m_cfg->words);
        QString text = QString::null;
        text = QObject::tr("Words/time:");
        text += QString("%1").arg(m_cfg->words);
        m_lblTime->setText(text);
    }
    showMaximized();
    setFocus();
    return 0;
}

void SpeedSettingWnd::switchRadioTime()
{
    m_rbMin->setChecked(!m_rbTime->isChecked());
}

void SpeedSettingWnd::switchRadioMin()
{
    m_rbTime->setChecked(!m_rbMin->isChecked());
}

/* Not called: this and SetReadCfg() */
void SpeedSettingWnd::SetSpeed(T_Speed speed)
{
    m_speed = speed.speed;
    m_words = speed.words;
}

void SpeedSettingWnd::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Down:
        if (m_cfg->mode == EB_READ_JUMP) {
            m_rbMin->setChecked(FALSE);
            m_rbTime->setChecked(TRUE);
        } else {
            m_rbMin->setChecked(TRUE);
            m_rbTime->setChecked(FALSE);
        }
        break;
    case Key_Up:
        m_rbMin->setChecked(TRUE);
        m_rbTime->setChecked(FALSE);
        break;
    case Key_Left:
        if (m_rbMin->isChecked()) {
            int value = m_pSliderEveryMin->value();
            if (value > m_pSliderEveryMin->minValue())
                m_pSliderEveryMin->setValue(value - 1);
        } else {
            int value = m_pSliderEveryTime->value();
            if (value > m_pSliderEveryTime->minValue())
                m_pSliderEveryTime->setValue(value - 1);
        }
        break;
    case Key_Right:
        if (m_rbMin->isChecked()) {
            int value = m_pSliderEveryMin->value();
            if (value < m_pSliderEveryMin->maxValue())
                m_pSliderEveryMin->setValue(value + 1);
        } else {
            int value = m_pSliderEveryTime->value();
            if (value < m_pSliderEveryTime->maxValue())
                m_pSliderEveryTime->setValue(value + 1);
        }
        break;
    case Key_Return:
    case Key_Enter:
        procOk();
        break;
    case Key_F6:
        delete WndController::Instance();
        break;
    }
}
