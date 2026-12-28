// YccOverMassageBox (see yccovermassagebox.h).

#include "yccovermassagebox.h"
#include <iostream>
#include <qlabel.h>
#include <qmovie.h>
#include <qtimer.h>
#include <qpalette.h>
#include "yccpublic.h"
#include <qpe/noahpage.h>

YccOverMassageBox::YccOverMassageBox(QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize)
{
    QPalette pal(palette());
    pal.setColor(QColorGroup::Foreground, white);
    setPalette(pal);
}

YccOverMassageBox::~YccOverMassageBox()
{
}

void YccOverMassageBox::autoTiShi(QString text, int msec)
{
    QPixmap back(YCC_PIC("bg_popup_large.png"));
    unsigned int w = back.width();
    unsigned int h = back.height();
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parentWidget(), QRect((320 - (int)w) / 2, (240 - (int)h) / 2, w, h)));
#else
    setGeometry((320 - w) / 2, (240 - h) / 2, w, h);
#endif
    setBackgroundPixmap(back);
    m_icon = new QLabel(this);
    QMovie movie(YCC_PIC("deco_answerright.gif"));
    m_icon->setBackgroundOrigin(ParentOrigin);
    m_icon->setBackgroundPixmap(*backgroundPixmap());
    m_icon->setGeometry(10, (back.height() - 37) / 2, 44, 37);
    m_icon->setMovie(movie);
    m_label = new QLabel(YCC_GBK(text), this);
    m_label->setBackgroundOrigin(ParentOrigin);
    m_label->setBackgroundPixmap(*backgroundPixmap());
    m_label->setGeometry(64, 10, back.width() - 74, back.height() - 20);
    int time = 3000;
    if (msec > 0)
        time = msec;
    QTimer *timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(close()));
    timer->start(time, TRUE);
}

void YccOverMassageBox::autoTiShiError(QString text, int msec)
{
    QPixmap back(YCC_PIC("bg_popup_large.png"));
    unsigned int w = back.width();
    unsigned int h = back.height();
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parentWidget(), QRect((320 - (int)w) / 2, (240 - (int)h) / 2, w, h)));
#else
    setGeometry((320 - w) / 2, (240 - h) / 2, w, h);
#endif
    setBackgroundPixmap(back);
    m_icon = new QLabel(this);
    QMovie movie(YCC_PIC("deco_answerwrong.gif"));
    m_icon->setBackgroundOrigin(ParentOrigin);
    m_icon->setBackgroundPixmap(*backgroundPixmap());
    m_icon->setGeometry(10, (back.height() - 37) / 2, 44, 37);
    m_icon->setMovie(movie);
    m_label = new QLabel(YCC_GBK(text), this);
    m_label->setBackgroundOrigin(ParentOrigin);
    m_label->setBackgroundPixmap(*backgroundPixmap());
    m_label->setGeometry(64, 10, back.width() - 74, back.height() - 20);
    int time = 3000;
    if (msec > 0)
        time = msec;
    QTimer *timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(close()));
    timer->start(time, TRUE);
}
