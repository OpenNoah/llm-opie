/***********************************************************************
* Copyright (C) 2007, Noahtech Inc.
*
* File Name: nmqmessagebox.h
* Description:  QMessageBox with NP1000 custom titlebar support.
* Version: 0.1
* Author:  xiangxing(zengxx@noah.com)
* Date:  Jan 20, 2007
*
**********************************************************************/
#ifndef __NMQMESSAGEBOX_H__
#define __NMQMESSAGEBOX_H__

#include "qmessagebox.h"
#include "qpe/windowdecorationinterface.h"
#include "nmtitlebuttonsinterface.h"

class NMQMessageBox: public QMessageBox,public NMTitleButtonsInterface
{
  Q_OBJECT

public:
     NMQMessageBox(QWidget *parent=0, const char *name=0 ,bool hasTaskBar = false);
     NMQMessageBox( const QString & caption, const QString & text, Icon icon, int button0, int button1, int button2, QWidget * parent=0, const char * name=0, bool modal=TRUE, WFlags f=WStyle_DialogBorder  ,bool hasTaskBar = false);
     ~NMQMessageBox();
protected:
	virtual bool event ( QEvent * );
};

#endif /* __NMQMESSAGEBOX_H__ */