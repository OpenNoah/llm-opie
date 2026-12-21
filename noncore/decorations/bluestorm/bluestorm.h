/**********************************************************************
** Copyright (C) 2000-2002 Trolltech AS.  All rights reserved.
**
** This file is part of the Qtopia Environment.
**
** This file may be distributed and/or modified under the terms of the
** GNU General Public License version 2 as published by the Free Software
** Foundation and appearing in the file LICENSE.GPL included in the
** packaging of this file.
**
** This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
** WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
**
** See http://www.trolltech.com/gpl/ for GPL licensing information.
**
** Contact info@trolltech.com if any conditions of this licensing are
** not clear to you.
**
**********************************************************************/

/*
 * np1501 vendor: the "BlueStorm" window decoration (libbluestorm.so.1), the
 * default [Appearance] Decoration of the NP1501 firmware. No source was
 * published; this is a reconstruction from the vendor binary. The vendor
 * derived it from the Flat decoration (noncore/decorations/flat): same class
 * layout, button cache and plugin glue; the buttons and the title bar are
 * PNG images from $OPIEDIR/pics/np1000/system/title/.
 */

#ifndef BLUESTORM_H
#define BLUESTORM_H

#include <qtopia/windowdecorationinterface.h>
#include <qcache.h>
#include <qimage.h>

class BlueStormDecoration : public WindowDecorationInterface
{
public:
    BlueStormDecoration();
    virtual ~BlueStormDecoration();

    virtual int metric( Metric m, const WindowData * ) const;
    virtual void drawArea( Area a, QPainter *, const WindowData * ) const;
    virtual void drawButton( Button b, QPainter *, const WindowData *, int x, int y, int w, int h, QWSButton::State ) const;
    virtual QRegion mask( const WindowData * ) const;
    virtual QString name() const;
    virtual QPixmap icon() const;

    QRESULT queryInterface( const QUuid&, QUnknownInterface** );
    Q_REFCOUNT

private:
    QCache<QImage> buttonCache;
};

#endif
