/***********************************************************************
* Copyright (C) 2007, Noahtech Inc.
*
* File Name: nmtitlebuttonsinterface.h
* File Mark:
* Description:  Interface for widgets that draw NP1000-style custom
*               titlebar buttons (close/help/minimize/... ) on top of
*               the QPEDecoration window decoration.
* Version: 0.1
* Author:  Leon(maliang@noah21cn.com)
* Date:  Jan 20, 2007
*
**********************************************************************/
#ifndef __NMTITLEBUTTONSINTERFACE_H__
#define __NMTITLEBUTTONSINTERFACE_H__

#include "qstring.h"
#include "qpainter.h"
#include "qimage.h"
#include "qpe/windowdecorationinterface.h"
#include "qcache.h"

class NMTitleButtonsInterface
{
public:
    NMTitleButtonsInterface();
    virtual ~NMTitleButtonsInterface();
public:
    void drawButton(WindowDecorationInterface*, WindowDecorationInterface::Button,
            QPainter *, const WindowDecorationInterface::WindowData*, int x, int y, int w, int h,
            QWSButton::State) const;
public:
    void SetTitleVisible(bool isVisible);
    bool IsTitleVisible();
    void SetCustomButtons(unsigned int);
    int GetCustomButtons() const;
    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const;
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    virtual void  ButtonClicked(WindowDecorationInterface::Button);
    virtual int GetButtonWidth(WindowDecorationInterface::Button);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
private:
    QCache<QImage> imagCache;
    unsigned int dwCustomButtons;
    bool bHasTitle;
protected:
    bool isTaskBarVisible;
};

#endif /* __NMTITLEBUTTONSINTERFACE_H__ */