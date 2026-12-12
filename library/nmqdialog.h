/***********************************************************************
* Copyright (C) 2007, Noahtech Inc.
*
* File Name: nmqdialog.h
* Description:  QDialog with NP1000 custom titlebar support.
* Version: 0.1
* Author:  xiangxing(zengxx@noah.com)
* Date:  Jan 20, 2007
*
**********************************************************************/
#ifndef __NMQDIALOG_H__
#define __NMQDIALOG_H__

#include "qdialog.h"
#include "qpe/windowdecorationinterface.h"
#include "nmtitlebuttonsinterface.h"

class NMQDialog: public QDialog,public NMTitleButtonsInterface
{
  Q_OBJECT

public:
     NMQDialog(QWidget *parent=0, const char *name=0,bool modal=FALSE, WFlags f=0  ,bool hasTaskBar = false);
     ~NMQDialog();
     int exec(bool);
protected:
	 virtual bool event ( QEvent * );
};

#endif /* __NMQDIALOG_H__ */