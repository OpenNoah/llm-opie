/***********************************************************************
* Copyright (C) 2007, Noahtech Inc.
*
* File Name: nmcustomtitlebar.h
* File Mark:
* Description:  Base widget for custom-drawn NP1000 titlebars with
*               per-button artwork (class name misspelled "Tiltebar"
*               in the vendor tree — kept for symbol compatibility).
* Version: 0.1
* Author:  Leon(maliang@noah21cn.com)
* Date:  Jan 20, 2007
*
**********************************************************************/
#ifndef __NMCUSTOMTITLEBAR_H__
#define __NMCUSTOMTITLEBAR_H__

#include "qwidget.h"
#include "qstring.h"
#include "qpainter.h"
#include "qimage.h"
#include "qpe/windowdecorationinterface.h"
#include "qcache.h"

class NMCustomTiltebar: public QWidget
{
  Q_OBJECT

public:
     NMCustomTiltebar(QWidget *parent=0, const char *name=0, WFlags f=0 );
     ~NMCustomTiltebar();
public:
     virtual void drawButton(WindowDecorationInterface*, WindowDecorationInterface::Button,
          QPainter *, 	const WindowDecorationInterface::WindowData*, int x, int y, int, int,
          QWSButton::State) const;
public:
     void SetCustomButtons(unsigned int);
     int GetCustomButtons() const;
     virtual QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const =0;
     virtual void  ButtonClicked(WindowDecorationInterface::Button) =0;
private:
    QCache<QImage> buttonCache;
    unsigned int dwCustomButtons;
};

#endif /* __NMCUSTOMTITLEBAR_H__ */