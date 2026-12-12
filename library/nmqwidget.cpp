/***********************************************************************
* Copyright (C) 2007, Noahtech Inc.
*
* File Name: nmqwidget.cpp
* Description:  QWidget with NP1000 custom titlebar support.
* Author:  xiangxing(zengxx@noah.com)
* Date:  Jan 20, 2007
*
**********************************************************************/

#include "nmqwidget.h"

NMQWidget::NMQWidget(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : QWidget(parent, name, f | WStyle_ContextHelp)
{
    isTaskBarVisible = hasTaskBar;
}

NMQWidget::~NMQWidget()
{
}

bool NMQWidget::event(QEvent *e)
{
    return QWidget::event(e);
}