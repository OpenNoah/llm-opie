// YccChoiceExe (see yccchoiceexe.h).

#include "yccchoiceexe.h"
#include <iostream>
#include <stdio.h>
#include <qlabel.h>
#include <qlineedit.h>
#include "yccpublic.h"
#include <qpe/noahpage.h>
#include "yccfileread.h"
#include "yccbutton.h"

int topicNum;                       // so many exercises were asked for

YccChoiceExe::YccChoiceExe(QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    QFont font("times", 12);
    QPixmap back, normal, pressed, disabled;
    clearWFlags(WStyle_ContextHelp);
    m_return = 0;
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parentWidget(), QRect(80, 55, 192, 110)));
#else
    setGeometry(80, 55, 192, 110);
#endif
    unsigned int w = width();
    unsigned int h = height();
    setCaption(YCC_GBK("请选择题目数"));
    m_label = new QLabel(this);
    m_label->setText(YCC_GBK("题数:"));
    m_label->setGeometry(w / 20, h / 5, w / 4, h / 5);
    YCC_LOAD(normal, "ARROW_LEFT_NOR.png");
    YCC_LOAD(pressed, "ARROW_LEFT_CLK.png");
    YCC_LOAD(disabled, "ARROW_LEFT_GRY.png");
    m_dec = new yccButton(normal, pressed, disabled, "", this);
    m_dec->setGeometry(w / 20 + m_label->width(), h / 5, normal.width(), normal.height());
    connect(m_dec, SIGNAL(pressed ()), this, SLOT(clickDec()));
    yfi.xt.total = 10;
#ifndef __mips__
    if (yfi.xt.num < 10)            // vendor: no check, the first question is asked again and again
        yfi.xt.total = yfi.xt.num;
#endif
    m_edit = new QLineEdit(this);
    m_edit->setGeometry(m_label->width() + normal.width() + w / 20 + 5, h / 5, 60, 20);
    m_edit->setAlignment(AlignHCenter);
    m_edit->setText(QString::number(yfi.xt.total));
    m_edit->setReadOnly(TRUE);
    YCC_LOAD(normal, "ARROW_RIGHT_NOR.png");
    YCC_LOAD(pressed, "ARROW_RIGHT_CLK.png");
    YCC_LOAD(disabled, "ARROW_RIGHT_GRY.png");
    m_add = new yccButton(normal, pressed, disabled, "", this);
    m_add->setGeometry(m_label->width() + normal.width() + w / 20 + 70, h / 5, normal.width(), normal.height());
    connect(m_add, SIGNAL(pressed ()), this, SLOT(clickAdd()));
    YCC_LOAD(normal, "button1_nor.png");
    YCC_LOAD(pressed, "button1_clk.png");
    m_ok = new yccButton(normal, pressed, "确定", this);
    m_ok->setGeometry(w / 4 - 12, h - normal.height() - 10, normal.width(), normal.height());
    connect(m_ok, SIGNAL(pressed ()), this, SLOT(clickOK()));
    m_cancel = new yccButton(normal, pressed, "取消", this);
    m_cancel->setGeometry(w - w / 4 - normal.width() + 12, h - normal.height() - 10, normal.width(), normal.height());
    connect(m_cancel, SIGNAL(pressed ()), this, SLOT(close()));
}

YccChoiceExe::~YccChoiceExe()
{
}

void YccChoiceExe::clickOK()
{
    bool ok;
    QString text = m_edit->text();
    topicNum = text.toInt(&ok);
    if (!ok)
        printf("wrong number~\n");
    m_return = 1;
    close();
}

void YccChoiceExe::clickDec()
{
    if (yfi.xt.total > 1)
        yfi.xt.total--;
    m_edit->setText(QString::number(yfi.xt.total));
    setButEnabel();
}

void YccChoiceExe::clickAdd()
{
    if (yfi.xt.total < yfi.xt.num && yfi.xt.total < 15)
        yfi.xt.total++;
    m_edit->setText(QString::number(yfi.xt.total));
    setButEnabel();
}

void YccChoiceExe::setButEnabel()
{
    if (yfi.xt.total == yfi.xt.num || yfi.xt.total == 15)
        m_add->setEnabled(FALSE);
    else
        m_add->setEnabled(TRUE);
    if (yfi.xt.total == 1)
        m_dec->setEnabled(FALSE);
    else
        m_dec->setEnabled(TRUE);
}

int YccChoiceExe::getReturn()
{
    return m_return;
}
