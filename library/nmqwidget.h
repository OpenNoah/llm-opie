/***********************************************************************
* Copyright (C) 2007, Noahtech Inc.
*
* File Name: nmqwidget.h
* Description:  QWidget with NP1000 custom titlebar support
*               (NMTitleButtonsInterface) + taskbar visibility state.
* Version: 0.1
* Author:  xiangxing(zengxx@noah.com)
* Date:  Jan 20, 2007
*
**********************************************************************/
#ifndef __NMQWIDGET_H__
#define __NMQWIDGET_H__

#include "qwidget.h"
#include "qpe/windowdecorationinterface.h"
#include "nmtitlebuttonsinterface.h"

class NMQWidget: public QWidget,public NMTitleButtonsInterface
{
  Q_OBJECT

public:
     NMQWidget(QWidget *parent=0, const char *name=0, WFlags f=0  ,bool hasTaskBar = false);
     ~NMQWidget();
protected:
	 virtual bool event ( QEvent * );
};

#endif /* __NMQWIDGET_H__ */