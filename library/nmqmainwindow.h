/***********************************************************************
* Copyright (C) 2007, Noahtech Inc.
*
* File Name: nmqmainwindow.h
* Description:  QMainWindow with NP1000 custom titlebar support.
* Version: 0.1
* Author:  xiangxing(zengxx@noah.com)
* Date:  Jan 20, 2007
*
**********************************************************************/
#ifndef __NMQMAINWINDOW_H__
#define __NMQMAINWINDOW_H__

#include "qmainwindow.h"
#include "qpe/windowdecorationinterface.h"
#include "nmtitlebuttonsinterface.h"

class NMQMainWindow: public QMainWindow,public NMTitleButtonsInterface
{
  Q_OBJECT

public:
     NMQMainWindow(QWidget *parent=0, const char *name=0, WFlags f = WType_TopLevel  ,bool hasTaskBar = false);
     ~NMQMainWindow();
protected:
	virtual bool event ( QEvent * );
};

#endif /* __NMQMAINWINDOW_H__ */