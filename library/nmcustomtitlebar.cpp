/***********************************************************************
* Copyright (C) 2007, Noahtech Inc.
*
* File Name: nmcustomtitlebar.cpp
* Description: NP1000 custom titlebar base implementation.
* Author:  Leon(maliang@noah21cn.com)
* Date:  Jan 20, 2007
*
**********************************************************************/

// vendor code reaches into QImage internals (img.data->ncols/ctbl);
// compile this TU with relaxed access (layout unchanged).
#define private public
#include "nmcustomtitlebar.h"
#undef private

#include <qcolor.h>
#include <qevent.h>

NMCustomTiltebar::NMCustomTiltebar(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f | WStyle_ContextHelp), buttonCache(16)
{
    buttonCache.setAutoDelete(TRUE);
    dwCustomButtons = 0;
}

NMCustomTiltebar::~NMCustomTiltebar()
{
}

void NMCustomTiltebar::SetCustomButtons(unsigned int buttons)
{
    dwCustomButtons = buttons;
}

int NMCustomTiltebar::GetCustomButtons() const
{
    return dwCustomButtons;
}

/*
 * Draw one NP1000 titlebar button.
 *
 * Artwork is cached in buttonCache under "%1-%2-%3-%4" (button id,
 * title height, active-text color name, pressed digit). On a miss the
 * image from GetButtonImageSrc() is loaded; its color table is then
 * rewritten: entries whose alpha bit is set (xored with the pressed
 * flag) become col.rgb()|0xff000000, the rest 0 — i.e. the pressed
 * state flips which palette entries stay opaque. A copy is cached,
 * the source image scaled down (never up) to min(w,h) of the button
 * rect and centered inside it.
 */
/* (2026-12-21) not instruction-identical: stack-slot assignment and scheduling (same calls
   and constants). emu.py (16 random seeds): 0 mismatching (coverage 74 %). */
void NMCustomTiltebar::drawButton(WindowDecorationInterface* wdi,
        WindowDecorationInterface::Button b, QPainter* p,
        const WindowDecorationInterface::WindowData* wd,
        int x, int y, int w, int h, QWSButton::State state) const
{
    QColor col;
    if (wd->flags & WindowDecorationInterface::WindowData::Active)
        col = wd->palette.active().color(QColorGroup::HighlightedText);
    else
        col = wd->palette.active().color(QColorGroup::Foreground);
    bool pressed = (state & 1) && (state & 2);
    int th = wdi->metric(WindowDecorationInterface::TitleHeight, wd);
    QString key = QString("%1-%2-%3-%4");
    key = key.arg((long)b).arg((long)th).arg(col.name()).arg(pressed ? "1" : "0");
    QImage* ci = buttonCache.find(key);
    if (!ci) {
        QString src = GetButtonImageSrc(b, state);
        QImage img(src);
        // (2026-12-18) the vendor's loop is the inline QImage API:
        // numColors() re-read per iteration, color() = 0xffffffff for a
        // missing colour table, setColor() skipped without one.
        for (int i = 0; i < img.numColors(); i++) {
            bool on = (img.color(i) & 0xff000000) != 0;
            if (pressed)
                on = !on;
            img.setColor(i, on ? (col.rgb() | 0xff000000) : 0);
        }
        ci = new QImage(img);
        const_cast<NMCustomTiltebar*>(this)->buttonCache.insert(key, ci);
    }
    {
        int cw = ci->data->w;
        int ch = ci->data->h;
        int minw = QMIN(w, cw);
        int minh = QMIN(h, ch);
        QImage scaled = ci->smoothScale(minw, minh);
        p->drawImage(x + (w - minw) / 2, y + (h - minh) / 2, scaled);
    }
}