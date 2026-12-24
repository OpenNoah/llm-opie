// The window of 汇率换算 (rate). Reconstructed from the vendor's binary.
#include <iostream>
#include <qimage.h>
#include <qpe/qpeapplication.h>
#include "nk2rateconvert.h"
#include "nk2rateset.h"
#include "nk2ratewidget.h"

NK2RateConvert::NK2RateConvert(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQMainWindow(parent, name, f, hasTaskBar)
{
    setBackgroundColor(QColor(255, 255, 255));
    setCaption(tr("汇率换算"));
    clearWFlags(WStyle_Minimize);
    setWFlags(WType_TopLevel);
    m_settings = false;
    m_widget = new NK2RateWidget(this);
    m_widget->setGeometry(0, 0, 320, 214);
    SetCustomButtons(2);
    connect(m_widget, SIGNAL(sendCloseWindowSign()), this, SLOT(close()));
    qt_vendor_reserved = false;
}

NK2RateConvert::~NK2RateConvert()
{
}

void NK2RateConvert::paintEvent(QPaintEvent *e)
{
    setFixedSize(320, 240);
    QMainWindow::paintEvent(e);
}

void NK2RateConvert::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);
}

int NK2RateConvert::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 39;
}

int NK2RateConvert::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

QImage NK2RateConvert::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QImage image;
    bool pressed = (state & 1) && (state & 2);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (!m_settings) {
            if (pressed)
                image = QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/btl_button/" + "pic_to_set_btn2.png");
            else
                image = QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/btl_button/" + "pic_to_set_btn.png");
        } else {
            if (pressed)
                image = QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/btl_button/" + "pic_default_btn2.png");
            else
                image = QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/btl_button/" + "pic_default_btn.png");
        }
        break;
    case WindowDecorationInterface::ExtraB:
        if (!m_settings) {
            if (pressed)
                image = QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/btl_button/" + "pic_to_clean_btn2.png");
            else
                image = QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/btl_button/" + "pic_to_clean_btn.png");
        } else {
            if (pressed)
                image = QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/btl_button/" + "pic_save_btn2.png");
            else
                image = QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/btl_button/" + "pic_save_btn.png");
        }
        break;
    default:
        break;
    }
    return image;
}

void NK2RateConvert::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraA) {
        if (!m_settings)
            setExchangeRate();
    } else if (b == WindowDecorationInterface::ExtraB) {
        if (!m_settings)
            clearExchangeRate();
    }
}

// The vendor's slip: the signal is connected after the dialog has closed; it still
// arrives, the destructor sends it.
void NK2RateConvert::setExchangeRate()
{
    NK2RateSet *set = new NK2RateSet(this, "SetWindow", WType_TopLevel | WStyle_Dialog | WStyle_ContextHelp);
    set->showMaximized();
    set->exec(false);
    connect(set, SIGNAL(sendSignalClearExchangeRate()), this, SLOT(clearExchangeRate()));
    delete set;
}

void NK2RateConvert::clearExchangeRate()
{
    m_widget->clearZeroExchangeRate();
}
