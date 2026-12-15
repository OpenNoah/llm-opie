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
    /* Audit 2026-12-15 (qt-opie 2c.1): the vendor calls QMainWindow::event,
     * not QWidget::event (libqpe callee at the NMQMainWindow::event slot;
     * cmp-callseq re-verified). Calling QWidget::event skips QMainWindow's
     * toolbar/menubar layout and child-event handling. */
    return QMainWindow::event(e);
}