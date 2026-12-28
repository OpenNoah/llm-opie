/*
 * CSettingWnd_Read.cpp: CSettingWnd_Read (see CSettingWnd_Read.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qbuttongroup.h>
#include <qradiobutton.h>
#include <qslider.h>
#include "CSettingWnd_Read.h"

CSettingWnd_Read::CSettingWnd_Read(QWidget *parent, T_ReadCfg &cfg) : QWidget(parent)
{
    m_mode = cfg.mode;
    m_words = cfg.words;
    m_speed = cfg.speed;
#ifndef NOAH_HOST_RESIZE
    setWFlags(WRepaintNoErase | WResizeNoErase);
#endif
    showMaximized();
    btngReadMode = new QButtonGroup(QObject::tr("ReadMode"), this);
    btngReadMode->setGeometry(0, 0, 320, 75);
    connect(btngReadMode, SIGNAL(clicked (int)), this, SLOT(btngReadModeClicked(int)));
    m_common = new QRadioButton(QObject::tr("Common Reading"), btngReadMode);
    m_common->setGeometry(10, 20, 90, 20);
    btngReadMode->insert(m_common, 0);
    m_scroll = new QRadioButton(QObject::tr("Scrolling Reading"), btngReadMode);
    m_scroll->setGeometry(120, 20, 90, 20);
    btngReadMode->insert(m_scroll, 1);
    m_jump = new QRadioButton(QObject::tr("Jumping Reading"), btngReadMode);
    m_jump->setGeometry(220, 20, 90, 20);
    btngReadMode->insert(m_jump, 2);
    m_openCurtain = new QRadioButton(QObject::tr("Open Curtain Reading"), btngReadMode);
    m_openCurtain->setGeometry(10, 45, 90, 20);
    btngReadMode->insert(m_openCurtain, 3);
    m_closeCurtain = new QRadioButton(QObject::tr("Close Curtain Reading"), btngReadMode);
    m_closeCurtain->setGeometry(120, 45, 90, 20);
    btngReadMode->insert(m_closeCurtain, 4);
    btngReadSpeed = new QButtonGroup(QObject::tr("ReadSpeed"), this);
    btngReadSpeed->setGeometry(0, 78, 320, 80);
    m_everyMin = new QRadioButton(QObject::tr("Words/min:"), btngReadSpeed);
    m_everyMin->setChecked(TRUE);
    m_everyMin->setGeometry(10, 20, fontMetrics().width(m_everyMin->text()) + 50, 20);
    sdReadSpeed_EveryMin = new QSlider(QSlider::Horizontal, btngReadSpeed);
    sdReadSpeed_EveryMin->setRange(60, 300);
    sdReadSpeed_EveryMin->setTickmarks(QSlider::NoMarks);
    sdReadSpeed_EveryMin->setGeometry(10, 47, 140, 20);
    connect(sdReadSpeed_EveryMin, SIGNAL(valueChanged(int)), this, SLOT(sdReadSpeed_EveryMinValueChanged(int)));
    m_everyTime = new QRadioButton(QObject::tr("Words/time:"), btngReadSpeed);
    m_everyTime->setChecked(FALSE);
    m_everyTime->setGeometry(170, 20, fontMetrics().width(m_everyTime->text()) + 50, 20);
    m_everyTime->hide();
    sdReadSpeed_EveryTime = new QSlider(QSlider::Horizontal, btngReadSpeed);
    sdReadSpeed_EveryTime->setRange(1, 5);
    sdReadSpeed_EveryTime->setValue(1);
    sdReadSpeed_EveryTime->setTickmarks(QSlider::NoMarks);
    sdReadSpeed_EveryTime->setTickInterval(1);
    sdReadSpeed_EveryTime->setGeometry(170, 47, 140, 20);
    sdReadSpeed_EveryTime->hide();
    connect(sdReadSpeed_EveryTime, SIGNAL(valueChanged(int)), this, SLOT(sdReadSpeed_EveryTimeValueChanged(int)));
    btngReadMode->setButton(m_mode);
    sdReadSpeed_EveryMin->setValue(m_speed);
    sdReadSpeed_EveryTime->setValue(m_words);
}

CSettingWnd_Read::~CSettingWnd_Read()
{
}

void CSettingWnd_Read::btngReadModeClicked(int mode)
{
    m_mode = (E_ReadMode)mode;
}

void CSettingWnd_Read::sdReadSpeed_EveryMinValueChanged(int value)
{
    m_speed = value;
    QString text;
    text.sprintf("%d", value);
    text = QObject::tr("Words/min:") + text;
    m_everyMin->setText(text);
}

void CSettingWnd_Read::sdReadSpeed_EveryTimeValueChanged(int value)
{
    m_words = value;
    QString text;
    text.sprintf("%d", value);
    text = QObject::tr("Words/time:") + text;
    m_everyTime->setText(text);
}
