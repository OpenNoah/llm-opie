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

#include <qwsmouse_qws.h>

//#if defined(Q_WS_QWS) || defined(_WS_QWS_)

#include <qdialog.h>
#include <qpixmap.h>

class QTimer;

class Calibrate : public QDialog
{
    Q_OBJECT
public:
    Calibrate(QWidget* parent=0, const char * name=0, WFlags=0);
    ~Calibrate();

    // np1000 vendor (add55): VIRTUAL in the vendor — its Calibrate vtable
    // (@0x4d0a00) holds Calibrate::show/hide directly in slots 39/40 as
    // statically-filled entries (no relocs — they are local symbols),
    // i.e. they override QWidget::show/hide. Non-virtual declarations
    // would leave slots 39/40 = QWidget's (relocated imports).
    virtual void show();
    virtual void hide();

private:
    QPoint fromDevice( const QPoint &p );
    bool sanityCheck();
    void moveCrosshair( QPoint pt );
    void paintEvent( QPaintEvent * );
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );

private slots:
    void timeout();
    // np1000 vendor (add55): QCop slot — vendor @0x44ae7c, its moc string
    // "1qcopReceive(const QCString&,const QByteArray&)" is in this class's
    // meta-object. Nothing inside qpe connects it (the GOT slot @0x4d2730
    // is never loaded by any code) — reachable by name only.
    void qcopReceive( const QCString& msg, const QByteArray& data );

private:
    void store();
    void reset();
    QPixmap splash;
    QPixmap crosshair;
#ifdef QWS
    QWSPointerCalibrationData goodcd,cd;
    QWSPointerCalibrationData::Location location;
#endif
    QPoint crossPos;
    QPoint penPos;
    QPixmap saveUnder;
    QTimer *timer;
    int dx;
    int dy;
    bool showCross;
};

//#endif // _WS_QWS_

