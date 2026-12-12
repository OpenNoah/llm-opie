/***********************************************************************
* Copyright (C) 2007, Noahtech Inc.
*
* File Name: nmqmessagebox.cpp
* Description:  QMessageBox with NP1000 custom titlebar support.
* Author:  xiangxing(zengxx@noah.com)
* Date:  Jan 20, 2007
*
**********************************************************************/

#include "nmqmessagebox.h"

NMQMessageBox::NMQMessageBox(QWidget *parent, const char *name, bool hasTaskBar)
    : QMessageBox(parent, name)
{
    isTaskBarVisible = hasTaskBar;
}

NMQMessageBox::NMQMessageBox(const QString &caption, const QString &text, Icon icon,
        int button0, int button1, int button2,
        QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : QMessageBox(caption, text, icon, button0, button1, button2,
                  parent, name, modal, f | WStyle_ContextHelp)
{
    isTaskBarVisible = hasTaskBar;
}

NMQMessageBox::~NMQMessageBox()
{
}

bool NMQMessageBox::event(QEvent *e)
{
    return QWidget::event(e);
}