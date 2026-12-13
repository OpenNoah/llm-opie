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
#ifndef QPE_DECORATION_QWS_H__
#define QPE_DECORATION_QWS_H__


#ifdef QWS
#include <qpe/global.h>
#include <qwsdefaultdecoration_qws.h>
#include <qimage.h>
#include <qdatetime.h>
#include <qguardedptr.h>
#include "windowdecorationinterface.h"


#ifndef QT_NO_QWS_QPE_WM_STYLE

class QPEManager;
class QTimer;
#include <qwidget.h>

class QPEDecoration : public QWSDefaultDecoration
{
public:
    QPEDecoration();
    QPEDecoration( const QString &plugin );
    virtual ~QPEDecoration();

    virtual QRegion region(const QWidget *, const QRect &rect, Region);
    /* np1501 vendor override (decoded from libqpe @0x7cef4, size-exact 0xb8):
       base QWSDecoration::buttonRect was added to the vendor Qt vtable;
       QPEDecoration computes it via region() over the widget contents rect. */
    virtual QRect buttonRect(const QWidget *, Region);
    virtual void paint(QPainter *, const QWidget *);
    virtual void paintButton(QPainter *, const QWidget *, Region, int state);

    void maximize( QWidget * );
    void minimize( QWidget * );
    virtual QPopupMenu *menu( const QWidget *, const QPoint & );
    /* np1501 vendor addition (decoded from libqpe @0x84118, size-exact 0x53c
       target): paintButton variant for the NP1000 hardware button strip.
       Vendor vtable appends it BEFORE help (declaration order) and
       paintWindowIcon after help. */
    virtual void np1000PaintButton( QPainter *painter, const QWidget *w, QWSDecoration::Region type, int state );
    virtual void help( QWidget * );

    /* np1501/xLab vendor extension (xLab qpedecoration_qws.h): extra region
       ids for the hardware button strip; UserDefined=100 lives in the vendor
       Qt's QWSDecoration::Region enum. */
    enum QPERegion { Help=LastRegion+1 ,ExtraA=UserDefined+1,
			ExtraB=UserDefined+2, ExtraC=UserDefined+3,
			ExtraD=UserDefined+4, ExtraE=UserDefined+5,
			ExtraF=UserDefined+6, ExtraG=UserDefined+7,
			ExtraH=UserDefined+8, ExtraI=UserDefined+9,
			ExtraJ=UserDefined+10, ExtraK=UserDefined+11,
			ExtraL=UserDefined+12, ExtraM=UserDefined+13,
			ExtraN=UserDefined+14, ExtraO=UserDefined+15,
			ExtraMin=ExtraA, ExtraMax=ExtraO,
			ExtraOK=ExtraMax+1
		};
    void buttonClicked( QPERegion r );

protected:
    virtual int getTitleHeight(const QWidget *);
    virtual const char **menuPixmap();
    virtual const char **closePixmap();
    virtual const char **minimizePixmap();
    virtual const char **maximizePixmap();
    virtual const char **normalizePixmap();
    /* np1501/xLab vendor addition (xLab header line 76; np1501 binary @0x7c698
       is an EMPTY 0x8 stub). Virtual — vendor vtable appends it last, after
       np1000PaintButton and help. */
    virtual void paintWindowIcon(QPainter *painter, const QWidget *w, int titleHeight);

private:
    void windowData( const QWidget *w, WindowDecorationInterface::WindowData &wd ) const;

    bool helpExists() const;

protected:
    QImage imageOk;
    QImage imageClose;
    QImage imageHelp;
    QString helpFile;
    bool helpexists : 1;
    QPEManager *qpeManager;
};


class QPEManager : public QObject
{
    Q_OBJECT
    friend class QPEDecoration;
public:
    QPEManager( QPEDecoration *d, QObject *parent=0 );

    void updateActive();
    const QWidget *activeWidget() const { return (const QWidget *)active; }
    const QWidget *whatsThisWidget() const { return (const QWidget *)whatsThis; }

protected:
    int pointInQpeRegion( QWidget *w, const QPoint &p );
    virtual bool eventFilter( QObject *, QEvent * );
    void drawButton( QWidget *w, QPEDecoration::QPERegion r, int state );
    void drawTitle( QWidget *w );

protected slots:
    void whatsThisTimeout();

protected:
    QPEDecoration *decoration;
    QGuardedPtr<QWidget> active;
    int helpState;
    /* np1501 vendor: the vanilla `QTime pressTime` (write-only — assigned
       QTime::currentTime() in eventFilter, never read) is KEPT at +56
       (pressTime = currentTime(); the ds-store at A's delay slot deposits
       the QTime there). Two NEW zero-init ints at +48/+52 are the
       eventFilter's NMTBI region-tracking state (state0 = pressed Extra
       region, state1 = button state). This pushes wtTimer/... +8 to the
       vendor offsets (wtTimer@60 etc.). Decoded from libqpe ctor @0x7d618
       zero-init stores + eventFilter @0x82cc0 (the +56 store captures the
       pre-A v0 = QTime, NOT the pointInQpeRegion result). */
    int np1501_evState0;
    int np1501_evState1;
    QTime pressTime;
    QTimer *wtTimer;
    bool inWhatsThis : 1;
    QGuardedPtr<QWidget> whatsThis;
    /* np1501 vendor addition (decoded from libqpe QPEManager ctor @0x7d618 /
       whatsThisTimeout @0x7d1f4): extra QString member at offset 72, passed
       as the text arg to QWhatsThis::leaveWhatsThisMode(). */
    QString whatsThisText;
};


#endif // QT_NO_QWS_QPE_WM_STYLE


#endif // QPE_DECORATION_QWS_H__
#endif // QWS
