// YccAnswerError (see yccanswererror.h).

#include <qlabel.h>
#include <iostream>
#include <qmovie.h>
#include "yccanswererror.h"
#include "nk2window.h"          // not needed; with it the compiler makes the same code as the vendor's
#include "yccpublic.h"
#include <qpe/noahpage.h>
#include "yccbutton.h"

void YccAnswerError::ifRedoOrLookParse()
{
    m_return = 0;
    QPixmap normal1(YCC_PIC("REDO_BTN_NOR.png"));
    QPixmap pressed1(YCC_PIC("REDO_BTN_CLK.png"));
    QPixmap normal2(YCC_PIC("SEE_PARSE_BTN_NOR.png"));
    QPixmap pressed2(YCC_PIC("SEE_PARSE_BTN_CLK.png"));
    QMovie movie(YCC_PIC("deco_answerwrong.gif"));
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parentWidget(), QRect(80, 55, 192, 110)));
#else
    setGeometry(80, 55, 192, 110);
#endif
    int w = width();
    int h = height();
    QLabel *icon = new QLabel(this);
    icon->setGeometry(10, (h - normal1.height() - 57) / 2, 44, 37);
    icon->setBackgroundMode(NoBackground);
    icon->setMovie(movie);
    QLabel *label = new QLabel(YCC_GBK("很遗憾，答错了!"), this);
    label->setGeometry(64, 10, w - 74, h - normal1.height() - 30);
    label->setBackgroundOrigin(ParentOrigin);
    m_redo = new yccButton(normal1, pressed1, "", this);
    m_redo->setGeometry((w - normal1.width() - normal2.width()) / 3, h - normal1.height() - 10, normal1.width(), normal1.height());
    connect(m_redo, SIGNAL(pressed ()), this, SLOT(click_redo()));
    m_look = new yccButton(normal2, pressed2, "", this);
    m_look->setGeometry((w - normal1.width() - normal2.width()) / 3 * 2 + normal1.width(), h - normal2.height() - 10,
                        normal2.width(), normal2.height());
    connect(m_look, SIGNAL(pressed ()), this, SLOT(click_look()));
}

int YccAnswerError::getReturn()
{
    return m_return;
}

void YccAnswerError::ifPutin()
{
    m_return = 0;
    QPixmap normal1(YCC_PIC("button1_nor.png"));
    QPixmap pressed1(YCC_PIC("button1_clk.png"));
    QPixmap normal2(YCC_PIC("button1_nor.png"));
    QPixmap pressed2(YCC_PIC("button1_clk.png"));
    QPixmap iconPix(YCC_PIC("doubt.png"));
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parentWidget(), QRect(80, 55, 192, 110)));
#else
    setGeometry(80, 55, 192, 110);
#endif
    int w = width();
    int h = height();
    QLabel *icon = new QLabel(this);
    icon->setGeometry(10, (h - iconPix.height() - normal1.height() - 20) / 2, iconPix.width(), iconPix.height());
    icon->setPixmap(iconPix);
    QLabel *label = new QLabel(YCC_GBK("答题时间到!"), this);
    label->setGeometry(iconPix.width() + 20, 10, w - iconPix.width() - 30, h - normal1.height() - 30);
    label->setBackgroundOrigin(ParentOrigin);
    m_redo = new yccButton(normal1, pressed1, "继续", this);
    m_redo->setGeometry((w - normal1.width() - normal2.width()) / 3, h - normal1.height() - 10, normal1.width(), normal1.height());
    connect(m_redo, SIGNAL(pressed ()), this, SLOT(click_redo()));
    m_look = new yccButton(normal2, pressed2, "提交", this);
    m_look->setGeometry((w - normal1.width() - normal2.width()) / 3 * 2 + normal1.width(), h - normal2.height() - 10,
                        normal2.width(), normal2.height());
    connect(m_look, SIGNAL(pressed ()), this, SLOT(click_look()));
}

void YccAnswerError::click_redo()
{
    m_return = 2;
    close();
}

YccAnswerError::YccAnswerError(QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    setCaption(YCC_GBK(title));
    clearWFlags(WStyle_ContextHelp);
}

YccAnswerError::~YccAnswerError()
{
}

void YccAnswerError::deleteAsk(QString text)
{
    m_return = 0;
    QPixmap normal1(YCC_PIC("button1_nor.png"));
    QPixmap pressed1(YCC_PIC("button1_clk.png"));
    QPixmap normal2(YCC_PIC("button1_nor.png"));
    QPixmap pressed2(YCC_PIC("button1_clk.png"));
    QPixmap iconPix(YCC_PIC("doubt.png"));
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parentWidget(), QRect(80, 55, 192, 110)));
#else
    setGeometry(80, 55, 192, 110);
#endif
    int w = width();
    int h = height();
    QLabel *icon = new QLabel(this);
    icon->setGeometry(10, (h - iconPix.height() - normal1.height() - 20) / 2, iconPix.width(), iconPix.height());
    icon->setPixmap(iconPix);
    QLabel *label = new QLabel(YCC_GBK(text), this);
    label->setGeometry(iconPix.width() + 20, 10, w - iconPix.width() - 30, h - normal1.height() - 30);
    label->setBackgroundOrigin(ParentOrigin);
    m_redo = new yccButton(normal1, pressed1, "是", this);
    m_redo->setGeometry((w - normal1.width() - normal2.width()) / 3, h - normal1.height() - 10, normal1.width(), normal1.height());
    connect(m_redo, SIGNAL(pressed ()), this, SLOT(click_redo()));
    m_look = new yccButton(normal2, pressed2, "否", this);
    m_look->setGeometry((w - normal1.width() - normal2.width()) / 3 * 2 + normal1.width(), h - normal2.height() - 10,
                        normal2.width(), normal2.height());
    connect(m_look, SIGNAL(pressed ()), this, SLOT(click_look()));
}

void YccAnswerError::click_look()
{
    m_return = 1;
    close();
}
