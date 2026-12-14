/**********************************************************************
** Copyright (C) 2000 Trolltech AS.  All rights reserved.
**
** This file is part of Qtopia Environment.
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
/**********************************************************************
 ** BatteryStatus — np1000 battery-status widget. The vendor qpe MERGED
 ** this from core/applets/batteryapplet (the applet source is the base;
 ** the vendor's method set matches the tree's exactly: drawSegment /
 ** getProcApmStatusIpaq / paintEvent / sizeHint / statusText /
 ** statusTextIpaq / UpdateBatteryStatus — the vendor build inlined or
 ** dropped the ctor + updatePercent symbols). Copied here for the qpe
 ** (launcher) build; np1000 deltas to be RE'd via build+compare.
 **
 ** RE-FINE (np1501 06-opie round 27z): the vendor BatteryStatus carries
 ** a SECOND vptr at object offset 36 (offset-to-top -36 == sizeof
 **(QObject)) — same vendor-internal secondary-base mystery as
 ** NMQPowerOff/NMQShutDown/ChargeWidget (see nmqpoweroff.h). Declared
 ** here single-inheritance (QFrame); the secondary is not reproduced.
 **********************************************************************/
#ifndef BATTERY_STATUS_H
#define BATTERY_STATUS_H

#include <qframe.h>

class PowerStatus;

class BatteryStatus : public QFrame
{
    Q_OBJECT
public:
    BatteryStatus( const PowerStatus *s, QWidget *parent=0, WFlags f = 0 );
    ~BatteryStatus();
    void UpdateBatteryStatus();
    void updatePercent( int );
    QSize sizeHint() const;
protected:
    void drawSegment( QPainter *p, const QRect &r, const QColor &topgrad, const QColor &botgrad, const QColor &highlight, int hightlight_height );
    void paintEvent( QPaintEvent *pe );
    bool getProcApmStatusIpaq();

private:
    QString  statusText() const;
    QString  statusTextIpaq() const;
    const PowerStatus *ps;
    int percent;
    int ipaqPercent;
    int jackPercent;
    int jackMinutes;
    QString perc1;
    QString sec1;
    QString perc2;
    QString sec2;
    QString ipaqStatus;
    QString jackStatus;
    QString ipaqChem;
    QString jackChem;
    bool bat2;
    bool bat2inserted;
    int screenWidth;
    int screenHeight;
};

#endif

