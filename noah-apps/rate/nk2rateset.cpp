// The settings of 汇率换算 (rate). Reconstructed from the vendor's binary.
#include <iostream>
#include <qapplication.h>
#include <qimage.h>
#include <qmessagebox.h>
#include <qpe/qpeapplication.h>
#include "nk2rateset.h"
#include "nk2ratewidget.h"

int m_saveFalg;

// The vendor's slip: NMQDialog has a parameter for modal in front of the flags.
NK2RateSet::NK2RateSet(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, f, hasTaskBar)
{
    setCaption(tr("汇率设置"));
    clearWFlags(WStyle_Minimize);
    m_widget = new NK2RateSetWidget(0, this);
    m_widget->setGeometry(0, 0, 320, 214);
    SetCustomButtons(2);
    m_message = 0;
    m_saveFalg = 0;
    connect(m_widget, SIGNAL(sendCloseWindowSign()), this, SLOT(close()));
    qt_vendor_reserved = true;
}

NK2RateSet::~NK2RateSet()
{
    emit sendSignalClearExchangeRate();
}

void NK2RateSet::paintEvent(QPaintEvent *e)
{
    setFixedSize(320, 240);
    QWidget::paintEvent(e);
}

int NK2RateSet::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 39;
}

int NK2RateSet::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

QImage NK2RateSet::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    bool pressed = (state & 1) && (state & 2);
    QImage image;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (pressed)
            image = QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/btl_button/" + "pic_default_btn2.png");
        else
            image = QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/btl_button/" + "pic_default_btn.png");
        break;
    case WindowDecorationInterface::ExtraB:
        if (pressed)
            image = QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/btl_button/" + "pic_save_btn2.png");
        else
            image = QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/btl_button/" + "pic_save_btn.png");
        break;
    default:
        break;
    }
    return image;
}

void NK2RateSet::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        defaultExchangeRate();
        break;
    case WindowDecorationInterface::ExtraB:
        saveExchangeRate();
        break;
    default:
        break;
    }
}

void NK2RateSet::defaultExchangeRate()
{
    m_widget->loadDefaultExchangeRate();
    m_widget->saveNewExchangeRate();
}

void NK2RateSet::saveExchangeRate()
{
    m_saveFalg = 0;
    if (m_widget->saveNewExchangeRate()) {
        m_message = new QMessageBox(tr("提示"), tr("设置信息已保存!"), QMessageBox::Information, QMessageBox::Yes, 0, 0);
        m_message->setButtonText(QMessageBox::Yes, tr("确定"));
    } else {
        m_message = new QMessageBox(tr("提示"), tr("信息设置不合理!"), QMessageBox::Information, QMessageBox::Yes, 0, 0);
        m_message->setButtonText(QMessageBox::Yes, tr("确定"));
    }
    startTimer(3000);
    m_message->exec();
    if (m_message) {
        delete m_message;
        m_message = 0;
    }
}

// Saves without asking.
int NK2RateSet::ifSaveExchangeRate()
{
    m_widget->saveNewExchangeRate();
    return 0;
}

void NK2RateSet::closeEvent(QCloseEvent *e)
{
    if (m_saveFalg) {
        if (ifSaveExchangeRate() != 2)
            QDialog::closeEvent(e);
    } else
        QDialog::closeEvent(e);
}

// The message goes away after three seconds.
void NK2RateSet::timerEvent(QTimerEvent *)
{
    if (m_message) {
        killTimers();
        QApplication::sendEvent(m_message, new QCloseEvent);    // never deleted
    }
}
