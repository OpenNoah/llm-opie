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

#include <math.h>

#include "calibrate.h"

#include <qpe/resource.h>
#include <qpe/qcopenvelope_qws.h>
#include <qapplication.h>

#include <qpixmap.h>
#include <qimage.h>
#include <qpainter.h>
#include <qtimer.h>
#include <qwindowsystem_qws.h>
#include <qgfx_qws.h>
// np1000 vendor (add55): i18n load + USB-HID scan in the ctor, QCop slot
#include <qdatastream.h>
#include <qtranslator.h>
#include <qtextcodec.h>
#include <qtopia/qpeapplication.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>   // np1000 vendor (add72): system("sync") in store()
#include <qfont.h>    // np1000 vendor (add72): the paintEvent font block


// np1000 vendor (add55): vendor FUN @0x44a808 — scans
// /proc/bus/usb/devices for the USB-HID interface line (the needle sits
// directly before this class's moc strings in the vendor's .rodata —
// same TU).
static int np1000_usbHidDetected()
{
    char buf[2048];
    memset( buf, 0, sizeof( buf ) );
    FILE* f = fopen( "/proc/bus/usb/devices", "r" );
    if ( f ) {
        while ( fgets( buf, 250, f ) ) {
            if ( strstr( buf, "Cls=03(HID  ) Sub=01 Prot=02 Driver=usbhid" ) ) {
                fclose( f );
                return 1;
            }
        }
        fclose( f );
    }
    return 0;
}

// np1000 vendor (add55): the vendor BSS byte @0x4d38e0 — written by the
// Calibrate ctor. add72 UPDATE: NOT write-only — paintEvent branches on it
// (USB-Mouse text instead of the crosshair instructions) and
// mousePressEvent... mouseReleaseEvent gates on it (a tap just hides the
// dialog — calibration is impossible with an uncalibrated USB-HID mouse).
// UNSIGNED char (add76 RE fix): the vendor's two test-loads are lbu
// (0x44a928 paintEvent / 0x44b19c mouseRelease — `lbu v1,14560(v0)` via
// the data base; the writes are sb) — a signed char would emit lb. Same
// size either way (EE's sizes matched), but the encoding must match.
static unsigned char s_np1000HidUncalibrated;

// np1000 vendor (add72 RE): the show()-created QCop channel (vendor BSS
// @0x4d38e4 — right after the flag) wired to qcopReceive; hide() deletes
// it. Name unrecoverable (vendor stripped).
static QCopChannel *s_qcopChannel = 0;


Calibrate::Calibrate( QWidget* parent, const char * name, WFlags wf ) :
		QDialog( parent, name, TRUE, wf | WStyle_Tool | WStyle_Customize | WStyle_StaysOnTop )
{
#ifdef QWS
	showCross = TRUE;
	const int offset = 30;
	QRect desk = qApp->desktop() ->geometry();
	setGeometry( 0, 0, desk.width(), desk.height() );
	// np1000 vendor (add72 RE, decompiled @0x44b7e8, 3032B): the vendor
	// REPLACES the upstream crosshair/firstuse Resource::loadImage pair
	// with np1000 PNG file loads — crosshair gets the 3-arg
	// QPixmap::load(QString, char*=0, ColorMode=Auto) of target.png (the
	// vendor-only UNDEF import; the (0,0) are the header defaults) and the
	// background is a TEMP QPixmap built the same way from calibrate.png.
	// The splash member stays default-constructed (null) — upstream's
	// splash.convertFromImage(...smoothScale)/setBackgroundPixmap(splash)
	// pair is GONE.
	crosshair.load( QPEApplication::qpeDir() + "/pics/np1000/system/target.png" );
	QPixmap pixmap( QPEApplication::qpeDir() + "/pics/np1000/system/calibrate.png" );
	setBackgroundPixmap( pixmap );

	cd.screenPoints[ QWSPointerCalibrationData::TopLeft ] = QPoint( offset, offset );
	cd.screenPoints[ QWSPointerCalibrationData::BottomLeft ] = QPoint( offset, qt_screen->deviceHeight() - offset );
	cd.screenPoints[ QWSPointerCalibrationData::BottomRight ] = QPoint( qt_screen->deviceWidth() - offset, qt_screen->deviceHeight() - offset );
	cd.screenPoints[ QWSPointerCalibrationData::TopRight ] = QPoint( qt_screen->deviceWidth() - offset, offset );
	cd.screenPoints[ QWSPointerCalibrationData::Center ] = QPoint( qt_screen->deviceWidth() / 2, qt_screen->deviceHeight() / 2 );
	// np1000 vendor (add72 RE): the FP scaling block (doubles 71.4/61.2,
	// 53.9/46.0, 5.2 — the vendor's .rodata; the double→int casts emit the
	// FPCR ROUND/FLOOR dance) + np1000cd init + goodcd = np1000cd (NOT cd —
	// the stored calibration is the SCALED set). np1000cd.screenPoints
	// mirror cd's pattern with the offset np1000Off and raw W/H mixed in
	// (BottomRight/TopRight use the RAW width — vendor quirk, reproduced).
	np1000W = (int)( qt_screen->deviceWidth() * 71.4 / 61.2 );
	np1000H = (int)( qt_screen->deviceHeight() * 53.9 / 46.0 );
	// The statement forms and operand order below follow the vendor's code (it
	// reads the screen size again for every point).
	int ox = (int)( np1000W * 5.2 / 61.2 );
	np1000Off.rx() = ox;
	np1000Off.ry() = 0;
	np1000cd.screenPoints[ QWSPointerCalibrationData::TopLeft ] = QPoint( np1000Off.x() + offset, offset );
	np1000cd.screenPoints[ QWSPointerCalibrationData::BottomLeft ] = QPoint( np1000cd.screenPoints[ QWSPointerCalibrationData::TopLeft ].x(), np1000Off.y() + qt_screen->deviceHeight() - offset );
	np1000cd.screenPoints[ QWSPointerCalibrationData::BottomRight ] = QPoint( np1000Off.x() + qt_screen->deviceWidth() - offset, np1000Off.y() + qt_screen->deviceHeight() - offset );
	np1000cd.screenPoints[ QWSPointerCalibrationData::TopRight ] = QPoint( np1000Off.x() + qt_screen->deviceWidth() - offset, offset );
	np1000cd.screenPoints[ QWSPointerCalibrationData::Center ] = QPoint( np1000W / 2, np1000H / 2 - np1000Off.y() );
	np1000cd.offset.rx() = np1000Off.rx();
	np1000cd.offset.ry() = np1000Off.ry();
	goodcd = np1000cd;
	reset();

	timer = new QTimer( this );
	connect( timer, SIGNAL( timeout() ), this, SLOT( timeout() ) );
#endif

    // np1000 vendor (add55): the vendor ctor (C1 @0x44b7e8) appends an
    // i18n load — the same idiom as IrServer::IrServer /
    // FirstUse::reloadLanguages (the operator+ chain is what compiles to
    // the vendor's copy+fromLatin1+operator+= sequence, tree-verified via
    // IrServer's codegen) — and then sets the USB-HID/pointercal flag
    // (add72: NOT write-only — paintEvent + mouseReleaseEvent read it).
    QTranslator* trans = new QTranslator( qApp );
    QString tfn = QPEApplication::qpeDir() + "i18n/" + QTextCodec::locale()
                  + "/calibrate.qm";
    if ( trans->load( tfn ) )
        qApp->installTranslator( trans );
    else
        delete trans;

    // np1000 vendor (add102 RE, Calibrate ctor): the flag is cleared first,
    // then BOTH probes run unconditionally (access, then np1000_usbHidDetected)
    // and only then combined — no short-circuit (decomp @0x44b7e8: store 0,
    // access(...,0), np1000_usbHidDetected(), flag = hid != 0 && rc == 0).
    s_np1000HidUncalibrated = 0;
    int pointercalRc = ::access( "/Settings/pointercal", F_OK );
    bool hidDetected = np1000_usbHidDetected();
    s_np1000HidUncalibrated = ( hidDetected && pointercalRc == 0 );
}

Calibrate::~Calibrate()
{
	store();
}

void Calibrate::show()
{
#ifdef QWS
	// np1000 vendor (add72 RE, decompiled @0x44ad08): show() CREATES the
	// QCop channel and wires it to qcopReceive — new QCopChannel
	// ("QPE/System", this) into the file-static (bss @0x4d38e4) + connect
	// (SIGNAL received(const QCString&,const QByteArray&) → SLOT
	// qcopReceive(...)). The add55 note "nothing inside qpe connects
	// qcopReceive" is RETRACTED — show() is the connection point.
	s_qcopChannel = new QCopChannel( "QPE/System", this );
	connect( s_qcopChannel, SIGNAL( received(const QCString&,const QByteArray&) ),
		 this, SLOT( qcopReceive(const QCString&,const QByteArray&) ) );
	grabMouse();
	QWSServer::mouseHandler() ->getCalibration( &goodcd );
	QWSServer::mouseHandler() ->clearCalibration();
	QDialog::show();
#endif
}

void Calibrate::store()
{
#ifdef QWS
	QWSServer::mouseHandler() ->calibrate( &goodcd );
	// np1000 vendor (add72 RE): releaseMouse + the "sync" system() added
	// (vendor @0x44a594: calibrate → releaseMouse → system("sync")).
	releaseMouse();
	system( "sync" );
#endif
}

void Calibrate::hide()
{
	if ( isVisible()) {
		store();

		// hack - calibrate is a launcher dialog, but treated like a standalone app
		{
			QCopEnvelope e( "QPE/System", "closing(QString)" );
			e << QString ( "calibrate" );
		}
		// np1000 vendor (add72 RE): tear down the show()-created channel
		// (vendor: vtable[1] = deleting dtor call + the global zeroed).
		delete s_qcopChannel;
		s_qcopChannel = 0;
	}
	QDialog::hide();
}

void Calibrate::reset()
{
#ifdef QWS
	penPos = QPoint();
	location = QWSPointerCalibrationData::TopLeft;
	crossPos = fromDevice( cd.screenPoints[ location ] );
#endif
}

QPoint Calibrate::fromDevice( const QPoint &p )
{
#ifdef QWS
	return qt_screen->mapFromDevice ( p, QSize( qt_screen->deviceWidth ( ), qt_screen->deviceHeight() ) );
#else
        return QPoint();
#endif

}

bool Calibrate::sanityCheck()
{
#ifdef QWS
	// np1000 vendor (add72 RE): the vendor's sanityCheck reads/writes
	// np1000cd.devPoints (@0x17C region — same code size 0x46c, different
	// member base), NOT cd.devPoints.
	QPoint tl = np1000cd.devPoints[QWSPointerCalibrationData::TopLeft];
	QPoint tr = np1000cd.devPoints[QWSPointerCalibrationData::TopRight];
	QPoint bl = np1000cd.devPoints[QWSPointerCalibrationData::BottomLeft];
	QPoint br = np1000cd.devPoints[QWSPointerCalibrationData::BottomRight];

	// not needed anywhere .. just calculate it, so it's there
	np1000cd.devPoints[QWSPointerCalibrationData::Center] = QRect( tl, br ).normalize().center();

	int dlx = QABS( bl. x ( ) - tl. x ( ));
	int dly = QABS( bl. y ( ) - tl. y ( ));
	int drx = QABS( br. x ( ) - tr. x ( ));
	int dry = QABS( br. y ( ) - tr. y ( ));
	int dtx = QABS( tr. x ( ) - tl. x ( ));
	int dty = QABS( tr. y ( ) - tl. y ( ));
	int dbx = QABS( br. x ( ) - bl. x ( ));
	int dby = QABS( br. y ( ) - bl. y ( ));

	int dl = (int) ::sqrt (( dlx * dlx ) + ( dly * dly )); // calculate vector lengths for all sides
	int dr = (int) ::sqrt (( drx * drx ) + ( dry * dry ));
	int dt = (int) ::sqrt (( dtx * dtx ) + ( dty * dty ));
	int db = (int) ::sqrt (( dbx * dbx ) + ( dby * dby ));

	// Calculate leeway for x/y (we do not care if diff1/diff2 is for x or y here !)
	int diff1 = QABS( dl - dr );
	int avg1  = ( dl + dr ) / 2;
	int diff2 = QABS( dt - db );
	int avg2 = ( dt + db ) / 2;

	// Calculate leeway for "real" vector length against "manhattan" vector length
	// This is a check, if the rect is rotated (other then 0/90/180/270)
	// It needs to be performed only for the triange (bl, tl, tr)
	int diff3 = QABS(( dlx + dly + dtx + dty ) - ( dl + dt ));
	int avg3 = (( dlx + dly + dtx + dty ) + ( dl + dt )) / 2;

	if (( diff1 > ( avg1 / 20 )) || // 5% leeway
	    ( diff2 > ( avg2 / 20 )) ||
	    ( diff3 > ( avg3 / 20 )))
		return false;
	else
		return true;
#else
return true;
#endif
}

void Calibrate::moveCrosshair( QPoint pt )
{
	showCross = FALSE;
	repaint( crossPos.x() - 14, crossPos.y() - 14, 28, 28 );
	showCross = TRUE;
	crossPos = pt;
	repaint( crossPos.x() - 14, crossPos.y() - 14, 28, 28 );
}

void Calibrate::paintEvent( QPaintEvent * )
{
	QPainter p( this );
	int y = height() / 3;

	// np1000 vendor (@0x44b098): the font is a copy of the painter's current
	// font, QFont f = p.font() (the inline accessor returns QPainter::cfont at
	// painter+28; the copy source is sp+116 with the painter at sp+88). The
	// add72 note called this an uninitialised buffer; it is not (corrected
	// 2026-12-18, call sweep).
	QFont f = p.font();
	f.setPointSize( 16 );
	f.setItalic( FALSE );
	f.setWeight( 50 );
	p.setFont( f );

	// np1000 vendor (add72 RE): the HID-uncalibrated branch — the vendor
	// splits on s_np1000HidUncalibrated: the normal path draws the upstream
	// text + the crosshair; the HID path draws different text ("postion"
	// typo is the vendor's) and NO crosshair. The +30 on the drawText y is
	// the vendor's (both branches). The crosshair drawing is the upstream
	// #if 0'd block, ENABLED by the vendor (isNull check + the drawPixmap
	// else-branch at (x-12, y-12) — the target.png replaces the vector
	// crosshair when loaded).
	if ( s_np1000HidUncalibrated ) {   // vendor branch order (USB-mouse text first)
		p.drawText( 0, y + height() / 8 + 30, width(), height() - y, AlignHCenter,
		            tr( "You are using USB Mouse\ntouch any postion to exit." ) );
	} else {
		p.drawText( 0, y + height() / 8 + 30, width(), height() - y, AlignHCenter,
		            tr( "Touch the crosshairs firmly and\n"
		                "accurately to calibrate your screen." ) );

		if ( showCross ) {
			if ( crosshair.isNull() ) {
				p.setPen( QColor( 0, 0, 155 ) );
				p.drawEllipse( crossPos.x()-8, crossPos.y()-8, 16, 16 );
				p.setPen( QColor( 250, 220, 220 ) );
				p.drawRoundRect( crossPos.x()-12, crossPos.y()-12, 24, 24, 75, 75 );
				p.setPen( QColor( 0, 0, 120 ) );
				p.drawRect( crossPos.x() - 1, crossPos.y() - 14, 2, 13 );
				p.drawRect( crossPos.x() - 1, crossPos.y() + 1, 2, 13 );
				p.drawRect( crossPos.x() - 14, crossPos.y() - 1, 13, 2 );
				p.drawRect( crossPos.x() + 1, crossPos.y() - 1, 13, 2 );
			}
			else p.drawPixmap( crossPos.x()-12, crossPos.y()-12, crosshair );
		}
	}
}

void Calibrate::mousePressEvent( QMouseEvent *e )
{
#ifdef QWS
	// map to device coordinates
	// np1000 vendor (add72 RE): the QSize comes from the ctor's FP-scaled
	// np1000W/np1000H members (vendor decompile @0x44aae4), not
	// qt_screen->width()/height().
	QPoint devPos = qt_screen->mapToDevice( e->pos(), QSize( np1000W, np1000H ) );
	if ( penPos.isNull() )
		penPos = devPos;
	else
		penPos = QPoint( ( penPos.x() + devPos.x() ) / 2,
		                 ( penPos.y() + devPos.y() ) / 2 );
#endif
}

void Calibrate::mouseReleaseEvent( QMouseEvent * )
{
#ifdef QWS
	// np1000 vendor (add72 RE): the HID-uncalibrated gate — when the flag
	// is set, ANY tap just hides the dialog (calibration impossible with
	// an uncalibrated USB-HID mouse; the vendor calls hide() through
	// vtable[40] = the virtual Calibrate::hide).
	if ( s_np1000HidUncalibrated ) {
		hide();
		return;
	}
	if ( timer->isActive() )
		return ;

	bool doMove = TRUE;

	// np1000 vendor (add72 RE): penPos goes into np1000cd.devPoints (NOT
	// cd) — np1000cd is the stored calibration.
	np1000cd.devPoints[ location ] = penPos;
	if ( location < QWSPointerCalibrationData::TopRight ) {
		location = (QWSPointerCalibrationData::Location) ( int( location ) + 1 );
	}
	else {
		if ( sanityCheck() ) {
			reset();
			goodcd = np1000cd;
			hide();
			emit accept();
			doMove = FALSE;
		}
		else {
			location = QWSPointerCalibrationData::TopLeft;
		}
	}

	if ( doMove ) {
		QPoint target = fromDevice( cd.screenPoints[ location ] );
		dx = ( target.x() - crossPos.x() ) / 10;
		dy = ( target.y() - crossPos.y() ) / 10;
		timer->start( 30 );
	}
#endif
}

void Calibrate::timeout()
{
#ifdef QWS
	QPoint target = fromDevice( cd.screenPoints[ location ] );

	bool doneX = FALSE;
	bool doneY = FALSE;
	QPoint newPos( crossPos.x() + dx, crossPos.y() + dy );

	if ( QABS( crossPos.x() - target.x() ) <= QABS( dx ) ) {
		newPos.setX( target.x() );
		doneX = TRUE;
	}

	if ( QABS( crossPos.y() - target.y() ) <= QABS( dy ) ) {
		newPos.setY( target.y() );
		doneY = TRUE;
	}

	if ( doneX && doneY ) {
		penPos = QPoint();
		timer->stop();
	}

	moveCrosshair( newPos );
#endif
}

// np1000 vendor (add55): QCop slot (vendor @0x44ae7c). Decoded:
// msg == "setMouseMount(QString)" → read a QString from the payload and
// hide() when it is "on". The vendor calls operator==(const char*,
// const QString&) (qstring.h:761 — hence the literal-first spelling;
// that overload is in the vendor's dynsym), and the hide() is the
// virtual slot-40 dispatch = Calibrate::hide (the vendor's vtable holds
// it there — which is why show/hide are virtual).
// add72 UPDATE: the add55 note "nothing inside qpe connects it" is
// RETRACTED — Calibrate::show() creates the QCopChannel("QPE/System") and
// connects received() → this slot (verified via the decomp @0x44ad08).
void Calibrate::qcopReceive( const QCString& msg, const QByteArray& data )
{
    if ( "setMouseMount(QString)" == msg ) {   // vendor operand order (strcmp(lit, msg))
        QString s;
        QDataStream stream( data, IO_ReadOnly );
        stream >> s;
        if ( "on" == s )
            hide();
    }
}

//#endif // _WS_QWS_
