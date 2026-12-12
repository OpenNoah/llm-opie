/***********************************************************************
* Copyright (C) 2007, Noahtech Inc.
*
* File Name: nmqmainwindow.cpp
* Description:  QMainWindow with NP1000 custom titlebar support.
* Author:  xiangxing(zengxx@noah.com)
* Date:  Jan 20, 2007
*
**********************************************************************/

#include "nmqmainwindow.h"

NMQMainWindow::NMQMainWindow(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : QMainWindow(parent, name, f | WStyle_ContextHelp)
{
    isTaskBarVisible = hasTaskBar;
}

NMQMainWindow::~NMQMainWindow()
{
}

bool NMQMainWindow::event(QEvent *e)
{
    return QWidget::event(e);
}