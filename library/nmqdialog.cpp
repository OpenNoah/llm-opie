/***********************************************************************
* Copyright (C) 2007, Noahtech Inc.
*
* File Name: nmqdialog.cpp
* Description:  QDialog with NP1000 custom titlebar support.
* Author:  xiangxing(zengxx@noah.com)
* Date:  Jan 20, 2007
*
**********************************************************************/

// vendor exec(bool) reaches into QDialog's private in_loop flag
// (same pattern as QDialog::exec() itself); layout unchanged.
#define private public
#include "nmqdialog.h"
#undef private

#include <qapplication.h>

NMQDialog::NMQDialog(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : QDialog(parent, name, modal, f | WStyle_ContextHelp)
{
    isTaskBarVisible = hasTaskBar;
}

NMQDialog::~NMQDialog()
{
}

bool NMQDialog::event(QEvent *e)
{
    return QWidget::event(e);
}

/*
 * QDialog::exec() variant: the argument selects sysShow() (true) or
 * show() (false) instead of the plain show(); the QWS event loop is
 * entered once (in_loop guard) and the dialog result is returned.
 */
int NMQDialog::exec(bool b)
{
    if (b)
        sysShow();
    else
        show();

#ifdef _WS_QWS_
    if ( !in_loop ) {
        in_loop = TRUE;
        qApp->enter_loop();
    }
#endif

    return result();
}