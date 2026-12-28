#include <stdlib.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include "NK2BKViewPic.h"
void NK2BKViewPic::showPic()
{
    m_image.load(m_file);
    m_width = m_image.width();
    m_height = m_image.height();
#ifdef NOAH_HOST_PORT           // keeps the picture's shape
    if (m_width > 320 || m_height > 214) {
        if (m_width * 214 > m_height * 320)
            m_image = m_image.smoothScale(320, QMAX(1, m_height * 320 / m_width));
        else
            m_image = m_image.smoothScale(QMAX(1, m_width * 214 / m_height), 214);
    }
#else
    if (m_width > 320 || m_height > 214)
        m_image = m_image.smoothScale(320, 214);
#endif
    if (m_image.isNull()) {
        m_label->setText(tr("图片装载失败！\n可能图片太大！"));
    } else {
        QPixmap pixmap;
        pixmap.convertFromImage(m_image);
        m_label->setPixmap(pixmap);
    }
}


NK2BKViewPic::NK2BKViewPic(const QString &file, QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f, FALSE), m_file(file)
{
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    qt_vendor_reserved = TRUE;
    SetCustomButtons(1);
    m_label = new QLabel(tr("图片装载中..."), this);
    m_label->setAlignment(AlignCenter);
    m_label->move(0, 0);
    m_label->setFixedWidth(320);
    m_label->setFixedHeight(214);
    m_layout = new QHBoxLayout(this);
    m_layout->addWidget(m_label);
    QTimer::singleShot(500, this, SLOT(showPic()));
}

NK2BKViewPic::~NK2BKViewPic()
{
}

void NK2BKViewPic::to_SaveFileName()
{
    if (tr("图片装载失败！\n可能图片太大！") == m_label->text())
        reject();
    else
        accept();
}

void NK2BKViewPic::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        to_SaveFileName();
        break;
    }
}

QString NK2BKViewPic::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("保存");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

QString NK2BKViewPic::GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const
{
    QString path = QString(getenv("OPIEDIR")) + "/pics/np1000/bokepic/";
    bool pressed = (state & 1) && (state & 2);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        path += QString(pressed ? "save_clk.png" : "save.png");
        break;
    }
    return path;
}
