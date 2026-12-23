/***********************************************************************
* Copyright (C) 2007, Noahtech Inc.
*
* File Name: nmtitlebuttonsinterface.cpp
* Description: NP1000 titlebar button interface implementation.
* Author:  Leon(maliang@noah21cn.com)
* Date:  Jan 20, 2007
*
**********************************************************************/

// vendor np1500/1501 code reaches into QImage internals (img.data->bits/w/h)
// and QPalData; compile this TU with relaxed access (layout unchanged).
#define private public
#include "nmtitlebuttonsinterface.h"
#undef private

#include <qcolor.h>
#include <qevent.h>

NMTitleButtonsInterface::NMTitleButtonsInterface()
    : imagCache(16), dwCustomButtons(0), bHasTitle(TRUE)
{
    // (2026-12-21) the members in the initialiser list: the vendor's store order
    // (autodelete flag, dwCustomButtons, bHasTitle); now instruction-identical
    imagCache.setAutoDelete(TRUE);
}

NMTitleButtonsInterface::~NMTitleButtonsInterface()
{
}

void NMTitleButtonsInterface::SetCustomButtons(unsigned int buttons)
{
    dwCustomButtons = buttons;
}

int NMTitleButtonsInterface::GetCustomButtons() const
{
    return dwCustomButtons;
}

int NMTitleButtonsInterface::GetButtonWidth(WindowDecorationInterface::Button)
{
    return -1;
}

int NMTitleButtonsInterface::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

void NMTitleButtonsInterface::SetTitleVisible(bool isVisible)
{
    bHasTitle = isVisible;
}

bool NMTitleButtonsInterface::IsTitleVisible()
{
    return bHasTitle;
}

void NMTitleButtonsInterface::ButtonClicked(WindowDecorationInterface::Button)
{
}

QImage NMTitleButtonsInterface::GetButtonImage(WindowDecorationInterface::Button, int) const
{
    return QImage();
}

QString NMTitleButtonsInterface::GetButtonImageSrc(WindowDecorationInterface::Button, int) const
{
    return QString::null;
}

QString NMTitleButtonsInterface::GetButtonTip(WindowDecorationInterface::Button)
{
    return QString("");
}

/*
 * Draw one NP1000 titlebar button.
 *
 * The button artwork is looked up in imagCache under a key built from
 * button id, title height, the window's active-text color name and the
 * pressed state; on a cache miss the image named by GetButtonImageSrc()
 * is loaded and cached (cost 1, priority 0). The image is centered in
 * the (x,y,w,h) button rect, never upscaled beyond its native size.
 */
/* Not identical to the vendor's: gcc keeps `down` in a register there and the address of
   `img` here; same calls, constants and branches. */
void NMTitleButtonsInterface::drawButton(WindowDecorationInterface* wdi,
        WindowDecorationInterface::Button b, QPainter* p,
        const WindowDecorationInterface::WindowData* wd,
        int x, int y, int w, int h, QWSButton::State state) const
{
    const QColorGroup &cg = wd->palette.active();
    QColor col;
    if (wd->flags & WindowDecorationInterface::WindowData::Active)
        col = cg.color(QColorGroup::HighlightedText);
    else
        col = cg.color(QColorGroup::Foreground);
    /* vendor: computed up front (s8 = state&1 ? (state>>1)&1 : 0), the
       "pressed" cache-key digit needs MouseOver AND Clicked */
    bool down = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    int th = wdi->metric(WindowDecorationInterface::TitleHeight, wd);
    QImage img = GetButtonImage(b, state);
    if (!img.isNull()) {
        int minw = QMIN(w, img.width());
        int minh = QMIN(h, img.height());
        p->drawImage(x + (w - minw) / 2, y + (h - minh) / 2, img);
    } else {
        QString src = GetButtonImageSrc(b, state);
        QString key = QString("%1-%2-%3-%4-%5");
        key = key.arg((long)b).arg((long)th).arg(col.name())
                 .arg(down ? "1" : "0").arg(src);
        QImage* ci = imagCache.find(key);
        if (!ci) {
            ci = new QImage(src);
            const_cast<NMTitleButtonsInterface*>(this)->imagCache.insert(key, ci);
        }
        int iw = ci->width();
        int ih = ci->height();
        if (!ci->isNull()) {
            int minw = QMIN(w, iw);
            int minh = QMIN(h, ih);
            p->drawImage(x + (w - minw) / 2, y + (h - minh) / 2, *ci);
        }
    }
}