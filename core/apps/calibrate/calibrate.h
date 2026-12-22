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
    // np1000 vendor (add72 RE): the vendor adds a THIRD QWSPointerCalibration
    // Data @0x17C (between location and crossPos) — the calibration data
    // that is ACTUALLY stored: goodcd = np1000cd (ctor + mouseRelease
    // completion), np1000cd.devPoints receive penPos, np1000cd.screenPoints
    // are the FP-scaled screen points (ctor), xoff/yoff = np1000Off
    // corrections. The QPoint member arrays default-construct (inline
    // zeroing ctors) — matching the vendor ctor's zero-init loops. The
    // upstream cd keeps only the RAW screenPoints (fromDevice targets);
    // cd.devPoints are never used by the vendor. Name unrecoverable
    // (vendor stripped) — np1000cd chosen descriptively.
    QWSPointerCalibrationData np1000cd;
#endif
    QPoint crossPos;
    QPoint penPos;
    QPixmap saveUnder;
    QTimer *timer;
    int dx;
    int dy;
    bool showCross;
    // np1000 vendor (add72 RE): four vendor-added ints @0x204-0x210
    // (after showCross). The ctor FP block: np1000W=(int)(deviceWidth*
    // 71.4/61.2), np1000H=(int)(deviceHeight*53.9/46.0), np1000Off.x=(int)
    // (np1000W*5.2/61.2), np1000Off.y=0. mousePressEvent maps through
    // QSize(np1000W, np1000H); np1000Off feeds np1000cd.screenPoints+xoff/
    // yoff. The offset pair is one QPoint: the vendor ctor zeroes 0x204/
    // 0x208 through one base register (QPoint's inline ctor) and leaves
    // np1000W/H unset. Names unrecoverable — descriptive picks.
    // Not reproduced: the vendor's Qt header gives QWSPointerCalibration
    // Data an inline ctor zeroing xoff/yoff (the vendor ctor stores zero to
    // +80/+84 after each member's QPoint loops). Adding it to our
    // qwsmouse_qws.h shifts gcc's declaration numbering in libqte
    // (qwindowsystem_qws.o: 4 identical functions lost, 3 gained); no
    // behaviour depends on it (np1000cd's offsets are set before
    // goodcd = np1000cd, cd's are never read).
    QPoint np1000Off;
    int np1000W;
    int np1000H;
};

//#endif // _WS_QWS_

