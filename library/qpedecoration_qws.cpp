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
#ifdef QWS
#define QTOPIA_INTERNAL_LANGLIST
#include <qapplication.h>
#include <qstyle.h>
#include <qwidget.h>
#include <qpainter.h>
#include <qfontmetrics.h>  // np1501: WDI::drawArea TitleText ellipsis scan
#include <qtimer.h>
#include <qwhatsthis.h>
#include <qpopupmenu.h>
#include "qcopenvelope_qws.h"
#include "qpedecoration_qws.h"
#include <qdialog.h>
#include <qdrawutil.h>
#include <qgfx_qws.h>
#include "qpeapplication.h"
#include "resource.h"
#include "global.h"
#include "qlibrary.h"
#include "windowdecorationinterface.h"
#include "nmtitlebuttonsinterface.h"
#include "nmqwidget.h"
#include "nmqdialog.h"
#include "nmqmessagebox.h"
#include "nmqmainwindow.h"
#include <qpe/qlibrary.h>
#include <qfile.h>
#include <qsignal.h>

#include <stdlib.h>

extern Q_EXPORT QRect qt_maxWindowRect;

#define WHATSTHIS_MODE

#ifndef QT_NO_QWS_QPE_WM_STYLE

#ifndef QT_NO_IMAGEIO_XPM

/* XPM */
static const char * const qpe_close_xpm[] = {
"16 16 3 1",
"       c None",
".      c #FFFFFF",
"+      c #000000",
"                ",
"                ",
"      .....     ",
"    ..+++++..   ",
"   .+++++++++.  ",
"   .+..+++..+.  ",
"  .++...+...++. ",
"  .+++.....+++. ",
"  .++++...++++. ",
"  .+++.....+++. ",
"  .++...+...++. ",
"   .+..+++..+.  ",
"   .+++++++++.  ",
"    ..+++++..   ",
"      .....     ",
"                "};

/* XPM */
static const char * const qpe_accept_xpm[] = {
"16 16 3 1",
"       c None",
".      c #FFFFFF",
"+      c #000000",
"                ",
"                ",
"      .....     ",
"    ..+++++..   ",
"   .+++++++++.  ",
"   .+++++++++.  ",
"  .+++++++..++. ",
"  .++.+++...++. ",
"  .+...+...+++. ",
"  .+......++++. ",
"  .++....+++++. ",
"   .++..+++++.  ",
"   .+++++++++.  ",
"    ..+++++..   ",
"      .....     ",
"                "};

#endif // QT_NO_IMAGEIO_XPM

class DecorHackWidget : public QWidget
{
public:
    bool needsOk() {
	return (getWState() & WState_Reserved1 ) ||
		 (inherits("QDialog") && !inherits("QMessageBox")
		  && !inherits("QWizard") );
    }
    /* np1501: public state accessor for QPEDecoration::np1000PaintButton's
       decoded WState_Reserved1 test (vendor read widget_state@56 directly). */
    uint wstate() const { return getWState(); }
};

static QImage scaleButton( const QImage &img, int height )
{
    //ML: We don't want to scale if the difference is less than 4 pixels to prevent blurring
    if ( img.height() != 0 && ::abs( img.height()-height ) > 4 ) {
	return img.smoothScale( img.width()*height/img.height(), height );
    } else {
	return img;
    }
}

class TLWidget : public QWidget
{
public:
    QWSManager *manager()
    {
	return topData()->qwsManager;
    }

    QTLWExtra *topExtra()
    {
	return topData();
    }

    void setWState( uint s ) { QWidget::setWState( s ); }
    void clearWState( uint s ) { QWidget::clearWState( s ); }
};


QPEManager::QPEManager( QPEDecoration *d, QObject *parent )
    : QObject( parent ), decoration( d ), helpState(0),
      np1501_evState0(0), np1501_evState1(0),
      inWhatsThis(FALSE)
{
    wtTimer = new QTimer( this );
    connect( wtTimer, SIGNAL(timeout()), this, SLOT(whatsThisTimeout()) );
}


void QPEManager::updateActive()
{
    QWidget *newActive = qApp->activeWindow();
    if ( newActive && (QWidget*)active == newActive )
	return;

    if ( active && (!newActive || ((TLWidget *)newActive)->manager()) ) {
	((TLWidget *)(QWidget*)active)->manager()->removeEventFilter( this );
    }

    if ( newActive && ((TLWidget *)newActive)->manager() ) {
	active = newActive;
	((TLWidget *)(QWidget*)active)->manager()->installEventFilter( this );
    } else if ( !newActive ) {
	active = 0;
    }
}

int QPEManager::pointInQpeRegion( QWidget *w, const QPoint &p )
{
    QRect rect(w->geometry());

    if ( decoration->region( w, rect,
		(QWSDecoration::Region)QPEDecoration::Help ).contains(p) )
	return QPEDecoration::Help;

    /* np1501 vendor (decoded from libqpe @0x7c9f4): Minimize and the NMTBI
       hardware-button-strip regions (ExtraOK, ExtraA..ExtraO) are checked
       BEFORE the generic LastRegion..Title loop. */
    if ( decoration->region( w, rect, QWSDecoration::Minimize ).contains(p) )
	return QWSDecoration::Minimize;

    if ( decoration->region( w, rect,
		(QWSDecoration::Region)QPEDecoration::ExtraOK ).contains(p) )
	return QPEDecoration::ExtraOK;

    for ( int i = QPEDecoration::ExtraA; i != QPEDecoration::ExtraOK; i++ ) {
	if ( decoration->region( w, rect, (QWSDecoration::Region)i ).contains(p) )
	    return i;
    }

    for (int i = QWSDecoration::LastRegion; i >= QWSDecoration::Title; i--) {
	if (decoration->region(w, rect, (QWSDecoration::Region)i).contains(p))
	    return (QWSDecoration::Region)i;
    }

    return QWSDecoration::None;
}

static NMTitleButtonsInterface *np1000_titleButtons( const QWidget *w );

/* np1501 vendor eventFilter (decoded from libqpe @0x82cc0, 0xba4): vanilla
   helpState Press/Release/Move skeleton + the NMTBI hardware-button-strip
   feature layered on it. Key vendor quirks, all reproduced:
    - Press: `pressTime = QTime::currentTime()` -- the write-only QTime
      member at +56 (NOT dead: gcc schedules the pressTime store into the
      pointInQpeRegion call's DELAY SLOT, capturing the pre-A v0 = QTime;
      hence the `lw v0,176(sp)` sret-buffer reload).
    - Press: `inRegion = pointInQpeRegion(w,p)` = the REGION; contains()
      is ONLY the !contains branch. ds-capture: the `move s4,v0` in the
      contains call's delay slot captures the PRE-call v0 = inRegion (A),
      so s4 = the region (switch/Help/Extra/state0 key off it). No
      "bool bug" -- an earlier reading was a delay-slot misread.
   - Release: wtTimer->stop() moved BEFORE the helpState check
     (unconditional) and duplicated inside the vanilla block.
   - Release NMTBI: state0 && (state1&Clicked) → drawTitle +
     nm->ButtonClicked(state0-97) + clear state0.
   - Release Minimize: argv[0] basename → QCop "hide()" to
     "QPE/Application/<prog>"; ExtraOK: QSignal accept() hack.
   - DblClick/KeyPress/KeyRelease: wtTimer->stop() + default (vendor). */
/* (2026-12-21) not instruction-identical: block order. emu.py with the event type pinned
   (0-19): 0 mismatching (coverage 4-37 %); add128 audit; VM shots equal. */
bool QPEManager::eventFilter( QObject *o, QEvent *e )
{
    QWSManager *mgr = (QWSManager *)o;
    QWidget *w = mgr->widget();
    switch ( e->type() ) {
	case QEvent::MouseButtonPress:
	    {
		pressTime = QTime::currentTime();
		QPoint p = ((QMouseEvent*)e)->globalPos();
		int inRegion = pointInQpeRegion( w, p );
		if ( !w->geometry().contains( p ) ) {
		    whatsThisText = QString( "" );
		    switch ( inRegion ) {
			case QWSDecoration::Minimize:
			    whatsThisText = tr( "Click to minimize this window." );
			    break;
			case QWSDecoration::Maximize:
			    if ( w->isMaximized() )
				whatsThisText = tr( "Click to make this window movable." );
			    else
				whatsThisText = tr( "Click to make this window use all available screen area." );
			    break;
			case QWSDecoration::Close:
			    if ( !np1000_titleButtons( w )
				 && ((DecorHackWidget*)w)->needsOk() )
				whatsThisText = tr( "Click to close this window, discarding changes." );
			    else if ( w->qt_vendor_reserved )
				whatsThisText = tr( "Click to back to the prev window." );
			    else
				whatsThisText = tr( "Click to close this window." );
			    break;
			default:
			    NMTitleButtonsInterface *nm = np1000_titleButtons( w );
			    if ( nm )
				whatsThisText = nm->GetButtonTip(
				    (WindowDecorationInterface::Button)(inRegion - 97) );
			    break;
		    }
		    if ( inRegion != QWSDecoration::Close )
			wtTimer->start( 1200, TRUE );
		    helpState = 0;
		    np1501_evState0 = 0;
		    np1501_evState1 = 0;
		}
		if ( inRegion == QPEDecoration::Help ) {
		    helpState = QWSButton::Clicked|QWSButton::MouseOver;
		    drawButton( w, QPEDecoration::Help, helpState );
		    return true;
		}
		if ( inRegion >= QPEDecoration::ExtraA
		     && inRegion <= QPEDecoration::ExtraO ) {
		    np1501_evState1 = QWSButton::Clicked|QWSButton::MouseOver;
		    np1501_evState0 = inRegion;
		    drawButton( w, (QPEDecoration::QPERegion)inRegion,
				np1501_evState1 );
		    return true;
		}
	    }
	    break;
	case QEvent::MouseButtonDblClick:
	case QEvent::KeyPress:
	case QEvent::KeyRelease:
	    wtTimer->stop();
	    break;
	case QEvent::MouseButtonRelease:
	    {
		wtTimer->stop();
		if ( helpState & QWSButton::Clicked ) {
		    wtTimer->stop();
		    helpState = 0;
		    drawButton( w, QPEDecoration::Help, helpState );
		    QPoint p = ((QMouseEvent*)e)->globalPos();
		    if ( pointInQpeRegion( w, p ) == QPEDecoration::Help ) {
			decoration->help( w );
		    }
		    return true;
		}
		if ( np1501_evState0 && (np1501_evState1 & QWSButton::Clicked) ) {
		    drawTitle( w );
		    np1501_evState1 = 0;
		    NMTitleButtonsInterface *nm = np1000_titleButtons( w );
		    if ( nm )
			nm->ButtonClicked(
			    (WindowDecorationInterface::Button)(np1501_evState0 - 97) );
		    np1501_evState0 = 0;
		    return true;
		}
		{
		/* own scope: the vendor shares one stack slot between this p
		   and the help block's p, so neither encloses the other */
		QPoint p = ((QMouseEvent*)e)->globalPos();
		if ( pointInQpeRegion( w, p ) == QWSDecoration::Minimize ) {
		    QString appName( qApp->argv()[0] );
		    int pos = appName.findRev( '/', -1, TRUE );
		    if ( pos >= 0 )
			appName = appName.mid( pos + 1 );
		    /* vendor: the operator+(const char*, QString) temporary dies
		       right after channel is built; the envelope and its
		       "hide()" QCString are one full-expression temporary
		       (destroyed envelope first, then "hide()", then channel) */
		    QCString channel = ( "QPE/Application/" + appName ).latin1();
		    QCopEnvelope( channel, "hide()" );
		    return true;
		}
		if ( pointInQpeRegion( w, p ) == QPEDecoration::ExtraOK ) {
		    QSignal s;
		    s.connect( w, SLOT( accept() ) );
		    s.activate();
		    return true;
		}
		}
	    }
	    break;
	case QEvent::MouseMove:
	    if ( helpState & QWSButton::Clicked ) {
		int oldState = helpState;
		QPoint p = ((QMouseEvent*)e)->globalPos();
		if ( pointInQpeRegion( w, p ) == QPEDecoration::Help ) {
		    helpState = QWSButton::Clicked|QWSButton::MouseOver;
		} else {
		    helpState = 0;
		}
		if ( helpState != oldState )
		    drawButton( w, QPEDecoration::Help, helpState );
	    }
	    if ( np1501_evState0 ) {
		int oldState = np1501_evState1;
		QPoint p = ((QMouseEvent*)e)->globalPos();
		if ( pointInQpeRegion( w, p ) == np1501_evState0 ) {
		    np1501_evState1 = QWSButton::Clicked|QWSButton::MouseOver;
		} else {
		    np1501_evState1 = 0;
		}
		if ( np1501_evState1 != oldState )
		    drawButton( w, (QPEDecoration::QPERegion)np1501_evState0,
				np1501_evState1 );
	    }
	    break;
	default:
	    break;
    }
    return QObject::eventFilter( o, e );
}

void QPEManager::drawButton( QWidget *w, QPEDecoration::QPERegion r, int state )
{
    QPainter painter(w);
    QRegion rgn = ((TLWidget *)w)->topExtra()->decor_allocated_region;
    painter.internalGfx()->setWidgetDeviceRegion( rgn );
    painter.setClipRegion(decoration->region(w, w->rect(),QWSDecoration::All));
    decoration->paintButton( &painter, w, (QWSDecoration::Region)r, state );
}

void QPEManager::drawTitle( QWidget *w )
{
    // np1501 vendor @0x7cfac: returns at once for a null widget, and after the
    // painter for a null top-level extra.
    if ( !w )
        return;
    QPainter painter(w);
    QTLWExtra *top = ((TLWidget *)w)->topExtra();
    if ( !top )
        return;
    QRegion rgn = top->decor_allocated_region;
    painter.internalGfx()->setWidgetDeviceRegion( rgn );
    painter.setClipRegion(decoration->region(w, w->rect(),QWSDecoration::All));
    decoration->paint( &painter, w );
    decoration->paintButton(&painter, w, QWSDecoration::Menu, 0);
    decoration->paintButton(&painter, w, QWSDecoration::Close, 0);
    decoration->paintButton(&painter, w, QWSDecoration::Minimize, 0);
    decoration->paintButton(&painter, w, QWSDecoration::Maximize, 0);
}

void QPEManager::whatsThisTimeout()
{
    /* np1501 vendor rewrite (decoded from libqpe @0x7d1f4, 0x94): the whole
       inWhatsThis/wtTimer/pressTime toggle state machine is REPLACED by an
       unconditional enter→leave(whatsThisText, cursor pos)→drawTitle(active).
       leaveWhatsThisMode's pos default arg = QCursor::pos(); drawTitle(active)
       compiles to the QGuardedPtr deref [[this+40]+40] (object() is inline). */
    QWhatsThis::enterWhatsThisMode( 1, 0 );
    QWhatsThis::leaveWhatsThisMode( whatsThisText );
    drawTitle( active );
}

//===========================================================================
#define IMAGE_METHOD( methodName, imageName )                             \
static QImage* methodName( int th ) {                                     \
    static QImage *i = 0;                                                 \
     if ( !i || ::abs( i->height()-th ) > 4 ) {                           \
         delete i;                                                        \
         i = new QImage(scaleButton(Resource::loadImage(#imageName),th)); \
     }                                                                    \
                                                                          \
     return i;                                                            \
}

IMAGE_METHOD(okImage,      OKButton       );
IMAGE_METHOD(closeImage,   CloseButton    );
IMAGE_METHOD(helpImage,    HelpButton     );
IMAGE_METHOD(maximizeImage,MaximizeButton );

/* np1501 vendor rewrite (decoded from libqpe.so.1.5.0 @0x7dda8, body 0x1d0
   — the dynsym size 0x2f8 also swallows a local static-QString helper
   cluster @0x7df78+thunks the vendor linker lumped in; OURS is separate):
   26-case switch (sltiu-26 + gp-relative table @0x180590). The xLab
   Extra*Width metrics (11-25) share the okImage body; MinimizeWidth (9)
   shares the CLOSE image body (vendor quirk — no minimizeImage width was
   ever wired into metric). Bodies otherwise vanilla: TitleHeight 19/15 on
   desktop height >320, borders 4, CornerGrabSize 16, widths via
   xxxImage(metric(TitleHeight,wd))->width(). */
int WindowDecorationInterface::metric( Metric m, const WindowData *wd ) const
{
    switch ( m ) {
	case TitleHeight:
	    if ( QApplication::desktop()->height() > 320 )
		return 19;
	    else
		return 15;
	case LeftBorder:
	case RightBorder:
	case TopBorder:
	case BottomBorder:
	    return 4;
	case OKWidth:
	case ExtraAWidth:
	case ExtraBWidth:
	case ExtraCWidth:
	case ExtraDWidth:
	case ExtraEWidth:
	case ExtraFWidth:
	case ExtraGWidth:
	case ExtraHWidth:
	case ExtraIWidth:
	case ExtraJWidth:
	case ExtraKWidth:
	case ExtraLWidth:
	case ExtraMWidth:
	case ExtraNWidth:
	case ExtraOWidth:
	    return okImage(metric(TitleHeight,wd))->width();
	case CloseWidth:
	case MinimizeWidth:
	    return closeImage(metric(TitleHeight,wd))->width();
	case HelpWidth:
	    return helpImage(metric(TitleHeight,wd))->width();
	case MaximizeWidth:
	    return maximizeImage(metric(TitleHeight,wd))->width();
	case CornerGrabSize:
	    return 16;
    }

    return 0;
}

/* (2026-12-21) not instruction-identical: register/scheduling. emu.py with the area pinned
   (0-2): 0 mismatching; VM shots equal. */
void WindowDecorationInterface::drawArea( Area a, QPainter *p, const WindowData *wd ) const
{
    int th = metric( TitleHeight, wd );
    QRect r = wd->rect;

    switch ( a ) {
	case Border:
	    {
		const QColorGroup &cg = wd->palette.active();
		qDrawWinPanel(p, r.x()-metric(LeftBorder,wd),
			r.y()-th-metric(TopBorder,wd),
			r.width()+metric(LeftBorder,wd)+metric(RightBorder,wd),
			r.height()+th+metric(TopBorder,wd)+metric(BottomBorder,wd),
			cg, FALSE, &cg.brush(QColorGroup::Background));
	    }
	    break;
	case Title:
	    {
		const QColorGroup &cg = wd->palette.active();
		QBrush titleBrush;
		QPen   titleLines;

		if ( wd->flags & WindowData::Active ) {
		    titleBrush = cg.brush(QColorGroup::Highlight);
		    titleLines = titleBrush.color().dark();
		} else {
		    titleBrush = cg.brush(QColorGroup::Background);
		    titleLines = titleBrush.color();
		}

		p->fillRect( r.x(), r.y()-th, r.width(), th, titleBrush);

		p->setPen( titleLines );
		for ( int i = r.y()-th; i < r.y(); i += 2 )
		    p->drawLine( r.left(), i, r.right(), i );
	    }
	    break;
	case TitleText:
	    {
	    /* np1501 vendor rewrite (decoded from libqpe.so.1.5.0 @0x7f3b8):
	       ellipsis-truncated caption instead of the plain clipped drawText.
	       availW = r.width()-metric(OKWidth)-metric(CloseWidth)-3 (the -3
	       moves from the vanilla x offset into the width); x = r.x()+3
	       (NO HelpWidth in the vendor version). Greedy scan: the first i
	       where fm.width(caption.left(i)+"...") exceeds availW truncates
	       to caption.left(i-1)+"..." (i-1 can be -1 at i=0 -> left((uint)-1)
	       -> whole string + "..." — vendor edge case kept verbatim); if the
	       whole caption fits it is drawn unchanged. The caption copy is
	       built with QString(const QString&) and the truncation with
	       operator+(const QString&, const QString&) on an explicit
	       QString("...") (the vendor calls QString(const char*), not
	       fromLatin1). The QFontMetrics lives in an inner block: the vendor
	       destroys it before drawText. Final call: the 9-param
	       drawText(x,y,w,h,flags,t,len=-1,br=0,internal=0) with the
	       defaults materialized; AlignVCenter = 0x20 = 32. */
	    int availW = r.width()-metric(OKWidth,wd)-metric(CloseWidth,wd)-3;
	    QString text = wd->caption;
	    {
		QFontMetrics fm( p->font() );
		int len = wd->caption.length();
		for ( int i = 0; i < len; ++i ) {
		    int w = fm.width( wd->caption.left(i) + QString( "..." ) );
		    if ( availW < w ) {
			text = wd->caption.left(i-1) + QString( "..." );
			break;
		    }
		}
	    }
	    p->drawText( r.x()+3, r.y()-th, availW, th,
			 QPainter::AlignVCenter, text );
	    }
	    break;
    }
}

/* np1501 vendor addition (decoded from libqpe.so.1.5.0 @0x7f85c — placed
   here, between drawArea and drawButton, matching the vendor's function
   layout): a fifth IMAGE_METHOD for the hardware Minimize button. */
IMAGE_METHOD(minimizeImage,MinimizeButton );

/* np1501 vendor rewrite (decoded from libqpe.so.1.5.0 @0x7f9e8, 0x240):
   20-case switch (sltiu-20 + gp-relative jump table @0x1805f8): OK AND
   ExtraA..ExtraO (16 table entries) share the okImage body; Close/Help/
   Minimize/Maximize each get their own. The tail is unchanged vanilla —
   the 3-arg drawImage calls compile to the 7-param overload with the
   (0,0,-1,-1) defaults, and the `li v0,-1` in the bnez delay slot feeds
   BOTH arms (verified: the pressed path at 0x7fc04 receives v0=-1, not
   the state&2 value). */
void WindowDecorationInterface::drawButton( Button b, QPainter *p, const WindowData *wd, int x, int y, int, int, QWSButton::State state ) const
{
    QImage *img = 0;
    switch ( b ) {
	case OK:
	case ExtraA:
	case ExtraB:
	case ExtraC:
	case ExtraD:
	case ExtraE:
	case ExtraF:
	case ExtraG:
	case ExtraH:
	case ExtraI:
	case ExtraJ:
	case ExtraK:
	case ExtraL:
	case ExtraM:
	case ExtraN:
	case ExtraO:
	    img = okImage(metric(TitleHeight,wd));
	    break;
	case Close:
	    img = closeImage(metric(TitleHeight,wd));
	    break;
	case Help:
	    img = helpImage(metric(TitleHeight,wd));
	    break;
	case Minimize:
	    img = minimizeImage(metric(TitleHeight,wd));
	    break;
	case Maximize:
	    img = maximizeImage(metric(TitleHeight,wd));
	    break;
    }

    if ( img ) {
	if ((state & QWSButton::MouseOver) && (state & QWSButton::Clicked))
	    p->drawImage(x+2, y+2, *img);
	else
	    p->drawImage(x+1, y+1, *img);
    }
}

QRegion WindowDecorationInterface::mask( const WindowData *wd ) const
{
    int th = metric(TitleHeight,wd);
    QRect rect( wd->rect );
    QRect r(rect.left() - metric(LeftBorder,wd),
	    rect.top() - th - metric(TopBorder,wd),
	    rect.width() + metric(LeftBorder,wd) + metric(RightBorder,wd),
	    rect.height() + th + metric(TopBorder,wd) + metric(BottomBorder,wd));
    return QRegion(r) - rect;
}

class DefaultWindowDecoration : public WindowDecorationInterface
{
public:
    DefaultWindowDecoration(){}
    QString name() const {
	return qApp->translate("WindowDecoration", "Default",
		"List box text for default window decoration");
    }
    QPixmap icon() const {
	return QPixmap();
    }
    QRESULT queryInterface( const QUuid &uuid, QUnknownInterface **iface ) {
	*iface = 0;
	if ( uuid == IID_QUnknown )
	    *iface = this;
	else if ( uuid == IID_WindowDecoration )
	    *iface = this;
        else
            return QS_FALSE;

	if ( *iface )
	    (*iface)->addRef();
	return QS_OK;
    }
    Q_REFCOUNT

};

static WindowDecorationInterface *wdiface = 0;
static QLibrary* wdlib = 0;
static QString libname;

//===========================================================================
/* np1501 vendor (decoded @0x80510): the lookup still runs once and caches
   helpFile/helpexists, but the function has a single epilogue that
   returns the constant TRUE (`li v0,1` @0x80588), on the first call and on
   every later one. So the Help button region exists whenever the widget
   has WStyle_ContextHelp, help file or not (corrected 2026-12-19; ours
   returned the lookup result). helpexists is written but never read. */
bool QPEDecoration::helpExists() const
{
    if ( helpFile.isNull() ) {
	QStringList helpPath = Global::helpPath();
	QString hf = QString(qApp->argv()[0]) + ".html";
	bool he = FALSE;
	for (QStringList::ConstIterator it=helpPath.begin(); it!=helpPath.end() && !he; ++it)
	    he = QFile::exists( *it + "/" + hf );
	((QPEDecoration*)this)->helpFile = hf;
	((QPEDecoration*)this)->helpexists = he;
    }
    return TRUE;
}

QPEDecoration::QPEDecoration()
    : QWSDefaultDecoration()
{
    if ( wdlib ) {
	delete wdlib;
	wdlib = 0;
    } else {
	delete wdiface;
    }
    wdiface = new DefaultWindowDecoration;

    helpexists = FALSE; // We don't know (flagged by helpFile being null)
    qpeManager = new QPEManager( this );
    imageOk = Resource::loadImage( "OKButton" );
    imageClose = Resource::loadImage( "CloseButton" );
    imageHelp = Resource::loadImage( "HelpButton" );
}

QPEDecoration::QPEDecoration( const QString &plugin )
    : QWSDefaultDecoration()
{
    libname = plugin;

    if ( wdlib ) {
        wdiface->release();
        wdlib->unload();
        delete wdlib;
        wdlib = 0;
    } else {
        delete wdiface;
    }

    WindowDecorationInterface *iface = 0;
    QString path = QPEApplication::qpeDir() + "plugins/decorations/";

#ifdef Q_OS_MACX
    if ( plugin.find( ".dylib" ) > 0 ) {
#else
    if ( plugin.find( ".so" ) > 0 ) {
#endif
        // full library name supplied
        path += plugin;
    } else {
#ifdef Q_OS_MACX
        path += "lib" + plugin.lower() + ".dylib"; // compatibility
#else
        path += "lib" + plugin.lower() + ".so"; // compatibility
#endif
    }

    QLibrary *lib = new QLibrary( path );
    if ( lib->queryInterface( IID_WindowDecoration, (QUnknownInterface**)&iface ) == QS_OK && iface ) {
	wdiface = iface;
	wdlib = lib;
    } else {
	delete lib;
	wdiface = new DefaultWindowDecoration;
    }



    helpexists = FALSE; // We don't know (flagged by helpFile being null)
    qpeManager = new QPEManager( this );
}

QPEDecoration::~QPEDecoration()
{
    delete qpeManager;
}

const char **QPEDecoration::menuPixmap()
{
    return (const char **)0;
}

const char **QPEDecoration::closePixmap()
{
    return (const char **)qpe_close_xpm;
}

const char **QPEDecoration::minimizePixmap()
{
    return (const char **)qpe_accept_xpm;
}

const char **QPEDecoration::maximizePixmap()
{
    return (const char **)0;
}

const char **QPEDecoration::normalizePixmap()
{
    return (const char **)0;
}

/* np1501 vendor addition (decoded from libqpe.so.1.5.0 @0x7c698): EMPTY stub,
   size-exact 0x8 (jr ra; nop). Declared virtual (xLab header); the vendor
   never filled it in. */
void QPEDecoration::paintWindowIcon(QPainter*, const QWidget*, int)
{
}

/* np1501 vendor override (decoded from libqpe.so.1.5.0 @0x7cef4, size-exact
   0xb8): region() over the widget's contents rect (w->rect() ==
   QRect(0,0,crect.width(),crect.height())), then boundingRect(). */
QRect QPEDecoration::buttonRect(const QWidget *w, Region r)
{
    return region( w, w->rect(), r ).boundingRect();
}

/* np1501 vendor local helper (decoded @0x7c6a0 — vendor .text position
   right after paintWindowIcon). Locates the NMTitleButtonsInterface that
   the NMQ* classes carry as SECOND base class:
     NMQWidget     : QWidget(156)     + NMTBI @156
     NMQDialog     : QDialog(168)     + NMTBI @168
     NMQMessageBox : QMessageBox(184) + NMTBI @184
     NMQMainWindow : QMainWindow(160) + NMTBI @160
   The vendor's inherits() strings are "NMQWidget" @0x1801E0, "NMQDialog"
   @0x1801EC, "NMQMessageBox" @0x1801F8 and "NMQMainWindow" @0x180208, so
   the helper works and every NMTBI path below is LIVE (VLE's title-bar
   menu and tool icons go through them). (Corrected 2026-12-19: these
   were once read as corrupted mid-string pointers and the paths as
   dead.) */
static __attribute__((noinline)) NMTitleButtonsInterface *np1000_titleButtons( const QWidget *w )
{
    /* The vendor adds the NMTitleButtonsInterface base offsets of its
       32-bit layout (NMQWidget 156, NMQDialog 168, NMQMessageBox 184,
       NMQMainWindow 160); the casts give the same on any ABI. They go
       through references: a pointer static_cast to a base at a non-zero
       offset adds a NULL test, which the vendor code does not have (w is
       never NULL here). */
    QWidget *ww = const_cast<QWidget *>( w );
    if ( w->inherits( "NMQWidget" ) )
        return &static_cast<NMTitleButtonsInterface &>( *(NMQWidget *)ww );
    if ( w->inherits( "NMQDialog" ) )
        return &static_cast<NMTitleButtonsInterface &>( *(NMQDialog *)ww );
    if ( w->inherits( "NMQMessageBox" ) )
        return &static_cast<NMTitleButtonsInterface &>( *(NMQMessageBox *)ww );
    if ( w->inherits( "NMQMainWindow" ) )
        return &static_cast<NMTitleButtonsInterface &>( *(NMQMainWindow *)ww );
    return 0;
}

int QPEDecoration::getTitleHeight( const QWidget *w )
{
    /* np1501 vendor (decoded from libqpe.so.1.5.0 @0x7fc28, 0x1c8): the
       title height collapses to 0 when the widget's NMTBI strip says the
       title is hidden (bHasTitle == false, byte @40 of NMTitleButtons-
       Interface). np1000_titleButtons() is called FIRST (before the
       WindowData inits); the metric result is kept in a callee-saved reg
       across the IsTitleVisible() call (delay-slot capture move s0,v0). */
    NMTitleButtonsInterface *nm = np1000_titleButtons( w );
    WindowDecorationInterface::WindowData wd;
    windowData( w, wd );
    int th = wdiface->metric(WindowDecorationInterface::TitleHeight,&wd);
    if ( th > 0 && nm && !nm->IsTitleVisible() )
	th = 0;
    return th;
}

/*
    If rect is empty, no frame is added. (a hack, really)
*/
/* np1501 vendor rewrite (decoded from libqpe.so.1.5.0 @0x84654, 0x3518 —
   the sret QRegion ABI: hidden a0; a1=this a2=widget a3=rect [16]=type):
   switch(type) over 0..116 (sltiu-117 + 117-entry gp-relative table
   @0x1809B8). Prologue: nm = np1000_titleButtons(widget) captured across
   qpeManager->updateActive() in the CALL's DELAY SLOT (move s0,v0 — the
   vendor gcc loves delay-slot captures); WindowData + wdiface metrics
   th/ok/close/help + a DEAD metric(MinimizeWidth) call + grab +
   extraW[0..14] = wdiface ExtraAWidth..ExtraOWidth; if nm: pass1
   extraW[i] = nm->GetButtonWidth(ExtraA+i) when > 0 (double-call guard —
   the vendor source calls twice), pass2 rawW[0..14] =
   nm->GetButtonIntervalWidth(ExtraA..ExtraO) clamped at 0 (corrected
   2026-12-18; was read as GetButtonWidth); else rawW[] zeroed. rawW[0..10]
   live in stack slots, rawW[11..14] in s7/s8/s2/s1.
   Bodies: borders Top/Left/Right/Bottom/TopLeft/TopRight/BottomLeft/
   BottomRight + All are PURE VANILLA (verified instruction-shape).
   Title/Close/Maximize: vanilla position math but the needsOk() adjust
   (which expands to wstate&WState_Reserved1 || QDialog&&!QMessageBox&&
   !QWizard; region reads the strings at 0x1800C0/C8/D4 directly, 61
   inherits() calls in all; corrected 2026-12-19: an earlier note said
   it used "corrupted" copies at 0x1801C0..D4, but no instruction here
   references those) is gated by !np1000_titleButtons(widget) (re-called per body,
   result delay-slot-captured). Minimize: vendor DROPPED the vanilla
   needsOk logic → empty region (shares the cleanup+return body with
   Menu). Maximize keeps the vanilla QDialog + desktop>350 gates. Help:
   gate changed || → && (helpExists() && testWFlags(WStyle_ContextHelp)),
   position moved to rect.right()-helpWidth-closeWidth. ExtraA..ExtraO
   (101..115): region only if nm && nm->GetCustomButtons() > k (k =
   button-4); x = rect.right()-extraW[k] (delay-slot capture across the
   per-body helper re-call); needsOk-gated -okWidth; helpExists&&Context-
   Help-gated -helpWidth; x1 = x - closeWidth - Σ(i<k)extraW[i] -
   Σ(i≤k)rawW[i] (ExtraO subtracts 14 extraW + 15 rawW, the last four
   being s7/s8/s2/s1; corrected 2026-12-19, the sum used to stop at
   rawW[10]); r = (x1, rect.top()-th, extraW[k], th); region = r.
   ExtraOK (116): INVERTED gate — region only when the helper returns 0
   (non-NMQ widget) && needsOk(); then the vanilla Minimize body with
   closeWidth: r = (right-closeWidth, rect.top()-th, closeWidth, th),
   region = r if r.left() > rect.left()+titleHeight.
   All bodies use upstream's named `QRect r(...); region = r;` (the vendor
   shares one QRect slot, sp+332, and has a 552-byte frame; temporaries
   gave us 856). */
/* (2026-12-21) not instruction-identical: register allocation and block order over the
   whole switch (same calls). emu.py with each region pinned (0-20, 97-112): 0 mismatching;
   VM shots equal. The order search over this file found no improving move. */
QRegion QPEDecoration::region(const QWidget *widget, const QRect &rect, QWSDecoration::Region type)
{
    NMTitleButtonsInterface *nm = np1000_titleButtons( widget );
    qpeManager->updateActive();

    WindowDecorationInterface::WindowData wd;
    windowData( widget, wd );
    wd.rect = rect;

    int titleHeight = wdiface->metric(WindowDecorationInterface::TitleHeight,&wd);
    int okWidth = wdiface->metric(WindowDecorationInterface::OKWidth,&wd);
    int closeWidth = wdiface->metric(WindowDecorationInterface::CloseWidth,&wd);
    int helpWidth = wdiface->metric(WindowDecorationInterface::HelpWidth,&wd);
    wdiface->metric(WindowDecorationInterface::MinimizeWidth,&wd); // dead vendor remnant
    int grab = wdiface->metric(WindowDecorationInterface::CornerGrabSize,&wd);
    int extraW[15];
    extraW[0] = wdiface->metric(WindowDecorationInterface::ExtraAWidth,&wd);
    extraW[1] = wdiface->metric(WindowDecorationInterface::ExtraBWidth,&wd);
    extraW[2] = wdiface->metric(WindowDecorationInterface::ExtraCWidth,&wd);
    extraW[3] = wdiface->metric(WindowDecorationInterface::ExtraDWidth,&wd);
    extraW[4] = wdiface->metric(WindowDecorationInterface::ExtraEWidth,&wd);
    extraW[5] = wdiface->metric(WindowDecorationInterface::ExtraFWidth,&wd);
    extraW[6] = wdiface->metric(WindowDecorationInterface::ExtraGWidth,&wd);
    extraW[7] = wdiface->metric(WindowDecorationInterface::ExtraHWidth,&wd);
    extraW[8] = wdiface->metric(WindowDecorationInterface::ExtraIWidth,&wd);
    extraW[9] = wdiface->metric(WindowDecorationInterface::ExtraJWidth,&wd);
    extraW[10] = wdiface->metric(WindowDecorationInterface::ExtraKWidth,&wd);
    extraW[11] = wdiface->metric(WindowDecorationInterface::ExtraLWidth,&wd);
    extraW[12] = wdiface->metric(WindowDecorationInterface::ExtraMWidth,&wd);
    extraW[13] = wdiface->metric(WindowDecorationInterface::ExtraNWidth,&wd);
    extraW[14] = wdiface->metric(WindowDecorationInterface::ExtraOWidth,&wd);
    int rawW[15];
    if ( nm ) {
        /* pass 1: NMTBI button widths override the theme widths when > 0
           (the vendor calls GetButtonWidth TWICE per element — guard +
           store; gcc cannot CSE calls) */
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraA) > 0 )
            extraW[0] = nm->GetButtonWidth(WindowDecorationInterface::ExtraA);
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraB) > 0 )
            extraW[1] = nm->GetButtonWidth(WindowDecorationInterface::ExtraB);
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraC) > 0 )
            extraW[2] = nm->GetButtonWidth(WindowDecorationInterface::ExtraC);
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraD) > 0 )
            extraW[3] = nm->GetButtonWidth(WindowDecorationInterface::ExtraD);
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraE) > 0 )
            extraW[4] = nm->GetButtonWidth(WindowDecorationInterface::ExtraE);
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraF) > 0 )
            extraW[5] = nm->GetButtonWidth(WindowDecorationInterface::ExtraF);
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraG) > 0 )
            extraW[6] = nm->GetButtonWidth(WindowDecorationInterface::ExtraG);
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraH) > 0 )
            extraW[7] = nm->GetButtonWidth(WindowDecorationInterface::ExtraH);
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraI) > 0 )
            extraW[8] = nm->GetButtonWidth(WindowDecorationInterface::ExtraI);
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraJ) > 0 )
            extraW[9] = nm->GetButtonWidth(WindowDecorationInterface::ExtraJ);
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraK) > 0 )
            extraW[10] = nm->GetButtonWidth(WindowDecorationInterface::ExtraK);
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraL) > 0 )
            extraW[11] = nm->GetButtonWidth(WindowDecorationInterface::ExtraL);
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraM) > 0 )
            extraW[12] = nm->GetButtonWidth(WindowDecorationInterface::ExtraM);
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraN) > 0 )
            extraW[13] = nm->GetButtonWidth(WindowDecorationInterface::ExtraN);
        if ( nm->GetButtonWidth(WindowDecorationInterface::ExtraO) > 0 )
            extraW[14] = nm->GetButtonWidth(WindowDecorationInterface::ExtraO);
        /* pass 2 (corrected 2026-12-18): GetButtonIntervalWidth (vptr+24)
         * for all fifteen extras, each clamped at 0 (bltz -> store 0);
         * this was read as unguarded GetButtonWidth (vptr+20). A..K live
         * in the stack slots 484..444, L..O in s7/s8/s2/s1. All fifteen
         * are read: ExtraL..ExtraO subtract s7, s8, s2, s1 (corrected
         * 2026-12-19; they were thought never read and the sum stopped at
         * K). ExtraO's clamp is blez, i.e. <= 0 (same result). */
        rawW[0] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraA);
        if ( rawW[0] < 0 ) rawW[0] = 0;
        rawW[1] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraB);
        if ( rawW[1] < 0 ) rawW[1] = 0;
        rawW[2] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraC);
        if ( rawW[2] < 0 ) rawW[2] = 0;
        rawW[3] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraD);
        if ( rawW[3] < 0 ) rawW[3] = 0;
        rawW[4] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraE);
        if ( rawW[4] < 0 ) rawW[4] = 0;
        rawW[5] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraF);
        if ( rawW[5] < 0 ) rawW[5] = 0;
        rawW[6] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraG);
        if ( rawW[6] < 0 ) rawW[6] = 0;
        rawW[7] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraH);
        if ( rawW[7] < 0 ) rawW[7] = 0;
        rawW[8] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraI);
        if ( rawW[8] < 0 ) rawW[8] = 0;
        rawW[9] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraJ);
        if ( rawW[9] < 0 ) rawW[9] = 0;
        rawW[10] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraK);
        if ( rawW[10] < 0 ) rawW[10] = 0;
        rawW[11] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraL);
        if ( rawW[11] < 0 ) rawW[11] = 0;
        rawW[12] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraM);
        if ( rawW[12] < 0 ) rawW[12] = 0;
        rawW[13] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraN);
        if ( rawW[13] < 0 ) rawW[13] = 0;
        rawW[14] = nm->GetButtonIntervalWidth(WindowDecorationInterface::ExtraO);
        if ( rawW[14] <= 0 ) rawW[14] = 0;
    } else {
        rawW[0] = 0; rawW[1] = 0; rawW[2] = 0; rawW[3] = 0;
        rawW[4] = 0; rawW[5] = 0; rawW[6] = 0; rawW[7] = 0;
        rawW[8] = 0; rawW[9] = 0; rawW[10] = 0; rawW[11] = 0;
        rawW[12] = 0; rawW[13] = 0; rawW[14] = 0;
    }

    QRegion region;

/* the sums are spelled out with constant indices (no loop): the vendor
   bodies are straight-line and keep rawW[11..14] in registers */
#define NP_W(i, k) if ( (i) < (k) ) x1 -= extraW[i];
#define NP_R(i, k) if ( (i) <= (k) ) x1 -= rawW[i];
#define NP_SUB_W(k) NP_W(0,k) NP_W(1,k) NP_W(2,k) NP_W(3,k) NP_W(4,k) \
    NP_W(5,k) NP_W(6,k) NP_W(7,k) NP_W(8,k) NP_W(9,k) NP_W(10,k) \
    NP_W(11,k) NP_W(12,k) NP_W(13,k)
#define NP_SUB_R(k) NP_R(0,k) NP_R(1,k) NP_R(2,k) NP_R(3,k) NP_R(4,k) \
    NP_R(5,k) NP_R(6,k) NP_R(7,k) NP_R(8,k) NP_R(9,k) NP_R(10,k) \
    NP_R(11,k) NP_R(12,k) NP_R(13,k) NP_R(14,k)
#define NP_EXTRA_REGION(k) \
    if ( nm && nm->GetCustomButtons() > (k) ) { \
        NMTitleButtonsInterface *nm2 = np1000_titleButtons( widget ); \
        int x = rect.right() - extraW[k]; \
        if ( !nm2 && ((DecorHackWidget *)widget)->needsOk() ) \
            x -= okWidth; \
        if ( helpExists() && widget->testWFlags( Qt::WStyle_ContextHelp ) ) \
            x -= helpWidth; \
        int x1 = x - closeWidth; \
        NP_SUB_W(k) \
        NP_SUB_R(k) \
        QRect r( x1, rect.top() - titleHeight, extraW[k], titleHeight ); \
        region = r; \
    } \
    break;

    switch ((int)type) {
	case Menu:
	    break;
	case Maximize:
	    if ( !widget->inherits( "QDialog" ) && qApp->desktop()->width() > 350 ) {
		int maximizeWidth = wdiface->metric(WindowDecorationInterface::MaximizeWidth,&wd);
		int left = rect.right() - maximizeWidth - closeWidth;
		NMTitleButtonsInterface *nm2 = np1000_titleButtons( widget );
		if ( !nm2 && ((DecorHackWidget *)widget)->needsOk() )
		    left -= okWidth;
		QRect r(left, rect.top() - titleHeight, closeWidth, titleHeight);
		region = r;
	    }
	    break;
	case Minimize:
	    break;
	case Close:
	    {
		int left = rect.right() - closeWidth;
		NMTitleButtonsInterface *nm2 = np1000_titleButtons( widget );
		if ( !nm2 && ((DecorHackWidget *)widget)->needsOk() )
		    left -= okWidth;
		QRect r(left, rect.top() - titleHeight, closeWidth, titleHeight);
		region = r;
	    }
	    break;
    	case Title:
	    if ( !widget->isMaximized() ) {
		int width = rect.width() - helpWidth - closeWidth;
		NMTitleButtonsInterface *nm2 = np1000_titleButtons( widget );
		if ( !nm2 && ((DecorHackWidget *)widget)->needsOk() )
		    width -= okWidth;
		QRect r(rect.left()+helpWidth, rect.top() - titleHeight,
			width, titleHeight);
		if (r.width() > 0)
		    region = QRegion( r );
	    }
	    break;
	case Help:
	    if ( helpExists() && widget->testWFlags( Qt::WStyle_ContextHelp ) ) {
		NMTitleButtonsInterface *nm2 = np1000_titleButtons( widget );
		int x = rect.right() - helpWidth;
		if ( !nm2 && ((DecorHackWidget *)widget)->needsOk() )
		    x -= okWidth;
		QRect r(x - closeWidth, rect.top() - titleHeight,
			helpWidth, titleHeight);
		region = r;
	    }
	    break;
	case Top:
	    if ( !widget->isMaximized() ) {
		QRegion m = wdiface->mask(&wd);
		QRect br = m.boundingRect();
		int b = wdiface->metric(WindowDecorationInterface::TopBorder,&wd);
		region = m & QRect( br.left()+grab, br.top(),
				    br.width()-2*grab, b );
	    }
	    break;
	case Left:
	    if ( !widget->isMaximized() ) {
		QRegion m = wdiface->mask(&wd);
		QRect br = m.boundingRect();
		int b = wdiface->metric(WindowDecorationInterface::LeftBorder,&wd);
		region = m & QRect( br.left(), br.top()+grab,
				    b, br.height()-2*grab );
	    }
	    break;
	case Right:
	    if ( !widget->isMaximized() ) {
		QRegion m = wdiface->mask(&wd);
		QRect br = m.boundingRect();
		int b = wdiface->metric(WindowDecorationInterface::RightBorder,&wd);
		region = m & QRect( rect.right(), br.top()+grab,
				    b, br.height()-2*grab );
	    }
	    break;
	case Bottom:
	    if ( !widget->isMaximized() ) {
		QRegion m = wdiface->mask(&wd);
		QRect br = m.boundingRect();
		int b = wdiface->metric(WindowDecorationInterface::BottomBorder,&wd);
		region = m & QRect( br.left()+grab, rect.bottom(),
				    br.width()-2*grab, b );
	    }
	    break;
	case TopLeft:
	    if ( !widget->isMaximized() ) {
		QRegion m = wdiface->mask(&wd);
		QRect br = m.boundingRect();
		int tb = wdiface->metric(WindowDecorationInterface::TopBorder,&wd);
		int lb = wdiface->metric(WindowDecorationInterface::LeftBorder,&wd);
		QRegion crgn( br.left(), br.top(), grab, tb );
		crgn |= QRect( br.left(), br.top(), lb, grab );
		region = m & crgn;
	    }
	    break;
	case TopRight:
	    if ( !widget->isMaximized() ) {
		QRegion m = wdiface->mask(&wd);
		QRect br = m.boundingRect();
		int tb = wdiface->metric(WindowDecorationInterface::TopBorder,&wd);
		int rb = wdiface->metric(WindowDecorationInterface::RightBorder,&wd);
		QRegion crgn( br.right()-grab, br.top(), grab, tb );
		crgn |= QRect( br.right()-rb, br.top(), rb, grab );
		region = m & crgn;
	    }
	    break;
	case BottomLeft:
	    if ( !widget->isMaximized() ) {
		QRegion m = wdiface->mask(&wd);
		QRect br = m.boundingRect();
		region = m & QRect( br.left(), br.bottom()-grab, grab, grab );
	    }
	    break;
	case BottomRight:
	    if ( !widget->isMaximized() ) {
		QRegion m = wdiface->mask(&wd);
		QRect br = m.boundingRect();
		region = m & QRect( br.right()-grab, br.bottom()-grab, grab, grab );
	    }
	    break;
    case All:
	if ( widget->isMaximized() )
	    region = QWSDefaultDecoration::region(widget, rect, type);
	else
	    region = wdiface->mask(&wd) - rect;
	    break;
    case ExtraA: NP_EXTRA_REGION(0)
    case ExtraB: NP_EXTRA_REGION(1)
    case ExtraC: NP_EXTRA_REGION(2)
    case ExtraD: NP_EXTRA_REGION(3)
    case ExtraE: NP_EXTRA_REGION(4)
    case ExtraF: NP_EXTRA_REGION(5)
    case ExtraG: NP_EXTRA_REGION(6)
    case ExtraH: NP_EXTRA_REGION(7)
    case ExtraI: NP_EXTRA_REGION(8)
    case ExtraJ: NP_EXTRA_REGION(9)
    case ExtraK: NP_EXTRA_REGION(10)
    case ExtraL: NP_EXTRA_REGION(11)
    case ExtraM: NP_EXTRA_REGION(12)
    case ExtraN: NP_EXTRA_REGION(13)
    case ExtraO: NP_EXTRA_REGION(14)
    case ExtraOK:
	/* the vanilla Minimize body (OK button), moved here with okWidth
	   replaced by closeWidth; r is built before the left-edge test */
	if ( !np1000_titleButtons( widget )
	     && ((DecorHackWidget *)widget)->needsOk() ) {
	    QRect r(rect.right() - closeWidth,
		rect.top() - titleHeight, closeWidth, titleHeight);
	    if (r.left() > rect.left() + titleHeight)
		region = r;
	}
	break;
	default:
	    region = QWSDefaultDecoration::region(widget, rect, type);
	    break;
    }

    return region;
}


/* (2026-12-21) not instruction-identical: the vendor duplicates a tail with a
   QColorGroup::brush call. emu.py (16 random seeds): 0 mismatching (coverage 80 %); VM
   shots equal. */
void QPEDecoration::paint(QPainter *painter, const QWidget *widget)
{
    WindowDecorationInterface::WindowData wd;
    windowData( widget, wd );

    /* np1501 vendor: the virtual getTitleWidth() call is kept but its
       result is unused; the vanilla `if (titleWidth > 0)` gate around the
       title brush/pen/font/TitleText block is gone (no compare in the
       vendor), so the caption is drawn even on windows narrower than
       4*titleHeight+4 (corrected 2026-12-19) */
    getTitleWidth(widget);
    int titleHeight = wdiface->metric(WindowDecorationInterface::TitleHeight,&wd);

    /* np1501 vendor (decoded @0x81a74): np1000 title-bar background. Load
       title_bar_bg.png, scale it to the title height, overlay the NMTBI
       custom-button strip on a 2nd QPainter, then composite the result onto
       the title bar. Vendor SCOPE: npbg/npbgpm/npp are FUNCTION-scope
       locals — ~QPainter/~QPixmap/~QImage run at function end (0x8226c-
       0x8229c, after ~QRegion(oldClip), before ~QPalette) and drawPixmap
       runs before them. The path uses the const-char* operator+ overload
       (qpeDir → QString copy → fromLatin1 → +=, 0x81bd4-0x81c0c); the
       concat temp is destroyed right after the QImage ctor (0x81cb4/
       0x81cfc). Fully decoded — no first-draft uncertainty left. */
    NMTitleButtonsInterface *npnm = np1000_titleButtons( widget );
    int npbuttons = npnm ? npnm->GetCustomButtons() : 0;
    QImage npbg( QPEApplication::qpeDir()
                 + "pics/np1000/system/title/title_bar_bg.png", (const char *)0 );
    QPixmap npbgpm;
    npbgpm.convertFromImage( npbg.smoothScale( 320, titleHeight ),
                             (QPixmap::ColorMode)0 );
    QPainter npp( &npbgpm );
    /* np1000 title button strip: draw the ExtraA..ExtraO custom
       buttons (QWSDecoration::Region UserDefined+1..+15 = 101..115)
       onto the background pixmap via the virtual np1000PaintButton
       (vtable slot confirmed = _ZTV+80), gated by the custom-button
       count. (vendor compiles this as a scattered 15-case cascade;
       the call sites are verified exact against the diff.) */
    /* np1501 vendor: the strip is 15 EXPLICIT gated calls, NOT a
       loop. Verified: gcc 4.1.2 -O2 does NOT unroll a constant-
       trip loop containing a virtual call (keeps a rotated loop
       w/ runtime region compute — both loop forms tested). The
       vendor's 17-call-site cascade (k=1 `blez` inline @0x81d88,
       k=2 `slti 2`/bnez inline @0x81dac, k=3-15 `slti K`/beqz →
       scattered cold blocks @0x82344+, gate chain w/ move-a0
       between gates @0x81de0-0x81e48) is EXACTLY what 15 explicit
       `if (npbuttons>=K)` calls compile to (standalone test:
       blez / slti+bnez / slti+beqz chain + scattered blocks). */
    if ( npbuttons >= 1 )  np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraA, 0 );
    if ( npbuttons >= 2 )  np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraB, 0 );
    if ( npbuttons >= 3 )  np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraC, 0 );
    if ( npbuttons >= 4 )  np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraD, 0 );
    if ( npbuttons >= 5 )  np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraE, 0 );
    if ( npbuttons >= 6 )  np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraF, 0 );
    if ( npbuttons >= 7 )  np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraG, 0 );
    if ( npbuttons >= 8 )  np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraH, 0 );
    if ( npbuttons >= 9 )  np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraI, 0 );
    if ( npbuttons >= 10 ) np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraJ, 0 );
    if ( npbuttons >= 11 ) np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraK, 0 );
    if ( npbuttons >= 12 ) np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraL, 0 );
    if ( npbuttons >= 13 ) np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraM, 0 );
    if ( npbuttons >= 14 ) np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraN, 0 );
    if ( npbuttons >= 15 ) np1000PaintButton( &npp, widget, (QWSDecoration::Region)ExtraO, 0 );
    /* Help(=QPERegion 16) + Close(=11) are drawn unconditionally
       (the vendor's npbuttons-gated cascade falls through to them). */
    np1000PaintButton( &npp, widget, (QWSDecoration::Region)Help, 0 );
    np1000PaintButton( &npp, widget, Close, 0 );
    npp.end();
    /* y = rect.top() - titleHeight with rect = widget->rect() (top 0);
       the vendor builds rect only after this call (crect read late) */
    painter->drawPixmap( 0, widget->rect().top() - titleHeight, npbgpm );

#ifndef QT_NO_PALETTE
    // title bar rect (vendor: built after the drawPixmap, not up front)
    QRect rect(widget->rect());
    QRect tbr( rect.left(), rect.top() - titleHeight, rect.width(), titleHeight );

    QRegion oldClip = painter->clipRegion();
    painter->setClipRegion( oldClip - QRegion( tbr ) );	// reduce flicker
    wdiface->drawArea( WindowDecorationInterface::Border, painter, &wd );
    painter->setClipRegion( oldClip );

    {
	const QColorGroup &cg = widget->palette().active();
	QBrush titleBrush;
	QPen   titlePen;

	/* np1501 vendor (decoded @0x8201c-0x82198): the title pen is the
	   GLOBAL Qt::white on BOTH branches — QPen(white, 0, SolidLine) via
	   the implicit converting ctor (temp@sp+48 + operator= + ~QPen at
	   0x82058-0x820a0), NOT the palette's HighlightedText/Text. The
	   old "zero-slot pen-color global" mystery is RESOLVED: the slot is
	   Qt::white (_ZN2Qt5whiteE), a QColor& static member of class Qt,
	   so the toolchain emits GOT double-indirection (lw v0,GOT[ref];
	   lw a1,0(v0)) — the identical pattern our build emits for
	   ImageEdit::setPixmap's fill(white) (vendor 0x78818 / ours 0x78958,
	   same imm 0x868c/0x8688 @ gp-const). Brush roles unchanged:
	   Highlight=12 (active, 0x8202c) / Background=10 (else, 0x82340) —
	   the vendor's scattered 12/10 immediates ARE these enums
	   (qpalette.h: ColorRole { Foreground,Button,Light,Midlight,Dark,Mid,
	   Text,BrightText,ButtonText,Base,Background,Shadow,Highlight,
	   HighlightedText }). The drawArea(Title) call is GONE: the vendor
	   paint has ONLY the Border (0x81fc0, a1=0) and TitleText (0x82198,
	   a1=2) drawArea calls — the image pipeline above replaces the
	   title area. */
	// vendor 0x8201c (2026-12-18): one brush() call with the role picked
	// by a conditional, then one pen assignment.
	titleBrush = cg.brush( ( wd.flags & WindowDecorationInterface::WindowData::Active )
			       ? QColorGroup::Highlight : QColorGroup::Background );
	titlePen   = Qt::white;

	// Draw caption
	painter->setPen(titlePen);
	QFont f( "noah", 16, QFont::Normal, FALSE );   // np1501 vendor: noah title font
	f.setWeight( QFont::Bold );
	painter->setFont(f);
	wdiface->drawArea( WindowDecorationInterface::TitleText, painter, &wd );
    }
#endif //QT_NO_PALETTE

    /* np1501 vendor tail: paint the window icon + the Minimize and ExtraOK
       buttons on the main painter. The vanilla paintButton(Help) is GONE —
       Help (=QPERegion 16) is painted in the np1000 title-button strip
       above via np1000PaintButton (region 16), so the tail only adds
       paintWindowIcon + Minimize(12) + ExtraOK(116). */
    paintWindowIcon( painter, widget, titleHeight );
    paintButton( painter, widget, Minimize, 0 );
    paintButton( painter, widget, (QWSDecoration::Region)ExtraOK, 0 );
}

/* np1501 vendor rewrite (decoded from libqpe.so.1.5.0 @0x83b48, 0x5d0):
   the vendor REPLACED paintButton with the np1000PaintButton structure —
   same 106-case switch on Region-11 (own table @0x180668), same NMTBI
   dispatch (nm && ExtraA<=b<Maximize), same np1000-special Close
   (lbu w[48] -> b=20, li in the delay slot), same ExtraOK
   widget_state & WState_Reserved1 test (the mask's lui sits in the
   delay slot of the preceding beqz, so it is always set) and the same NMTBI path (live for NMQ*
   widgets; NMTBI::drawButton here is a DIRECT call, GOT-prefilled
   0x13e458).
   But — unlike np1000PaintButton — paintButton KEEPS the vanilla tail:
   - drawButton on BOTH paths uses vanilla coords (brect.x(), brect.y(),
     brect.width(), brect.height(), state): NO titleHeight+brect.y(),
     NO +1s (NMTBI h = y2-y1+1 computed inline);
   - the vanilla flicker-clip logic is kept (np1000 dropped it):
     oldClip = clipRegion(); setClipRegion(QRect(brect.x(), tbr.y(),
     brect.width(), tbr.height())); ... setClipRegion(oldClip).
     QWidget::rect() is 0-based (QRect(0,0,cw,ch)), so tbr.y() folds to
     -titleHeight (a bare negu) and tbr.height() = titleHeight; tbr's
     left()/width() are dead and eliminated. The clip QRegion is built
     via QRegion(const QRect&, RegionType=0=Replace); the gcc delay-slot
     reassignment of the width register (s2 = a3+1 after the QRegion
     ctor) is reused by both drawButton paths. */
/* (2026-12-21) not instruction-identical (also np1000PaintButton): scheduling. emu.py with
   every region pinned (0-20, 97-112): 0 mismatching; VM shots of the title buttons equal. */
void QPEDecoration::paintButton(QPainter *painter, const QWidget *w,
                                QWSDecoration::Region type, int state)
{
    NMTitleButtonsInterface *nm = np1000_titleButtons( w );
    WindowDecorationInterface::Button b;
    switch ( (int)type ) {
    case Close:
        b = WindowDecorationInterface::Close;
        break;
    case Minimize:
        b = WindowDecorationInterface::Minimize;
        break;
    case Maximize:
        b = WindowDecorationInterface::Maximize;
        break;
    case Help:
        b = WindowDecorationInterface::Help;
        break;
    case ExtraA: b = WindowDecorationInterface::ExtraA; break;
    case ExtraB: b = WindowDecorationInterface::ExtraB; break;
    case ExtraC: b = WindowDecorationInterface::ExtraC; break;
    case ExtraD: b = WindowDecorationInterface::ExtraD; break;
    case ExtraE: b = WindowDecorationInterface::ExtraE; break;
    case ExtraF: b = WindowDecorationInterface::ExtraF; break;
    case ExtraG: b = WindowDecorationInterface::ExtraG; break;
    case ExtraH: b = WindowDecorationInterface::ExtraH; break;
    case ExtraI: b = WindowDecorationInterface::ExtraI; break;
    case ExtraJ: b = WindowDecorationInterface::ExtraJ; break;
    case ExtraK: b = WindowDecorationInterface::ExtraK; break;
    case ExtraL: b = WindowDecorationInterface::ExtraL; break;
    case ExtraM: b = WindowDecorationInterface::ExtraM; break;
    case ExtraN: b = WindowDecorationInterface::ExtraN; break;
    case ExtraO: b = WindowDecorationInterface::ExtraO; break;
    case ExtraOK:
        /* second helper call (entry call feeds the dispatch, this one the
           ExtraOK decision) — same as np1000PaintButton. */
        if ( np1000_titleButtons( w ) ) {
            if ( !helpExists() )
                return;
            b = WindowDecorationInterface::Help;
        } else {
            /* the OK store lands in the bnez delay slot (executes on BOTH
               arms — the goto path gets b=OK too). */
            b = WindowDecorationInterface::OK;
            if ( ((DecorHackWidget *)w)->wstate() & Qt::WState_Reserved1 )
                goto pbDraw;
            if ( w->inherits( "QDialog" ) && !w->inherits( "QMessageBox" )
                 && !w->inherits( "QWizard" ) )
                b = WindowDecorationInterface::OK;
            else {
                if ( !helpExists() )
                    return;
                b = WindowDecorationInterface::Help;
            }
        }
        break;
    default:
        return;
    }
pbDraw:
    WindowDecorationInterface::WindowData wd;
    windowData( w, wd );

    int titleHeight = wdiface->metric(WindowDecorationInterface::TitleHeight,&wd);
    QRect rect(w->rect());
    QRect tbr( rect.left(), rect.top() - titleHeight, rect.width(), titleHeight );
    QRect brect = region( w, w->rect(), type ).boundingRect();

    const QColorGroup &cg = w->palette().active();
    if ( wd.flags & WindowDecorationInterface::WindowData::Active )
        painter->setPen( cg.color(QColorGroup::HighlightedText) );
    else
        painter->setPen( cg.color(QColorGroup::Text) );

    QRegion oldClip = painter->clipRegion();
    painter->setClipRegion( QRect(brect.x(), tbr.y(), brect.width(), tbr.height()) ); // reduce flicker
    wdiface->drawArea( WindowDecorationInterface::Title, painter, &wd );
    if ( nm && b >= WindowDecorationInterface::ExtraA
         && b < WindowDecorationInterface::Maximize ) {
        /* vendor coords here are VANILLA (np1000PaintButton uses
           titleHeight+brect.y() and the +1s). */
        nm->drawButton( wdiface, b, painter, &wd, brect.x(), brect.y(),
                        brect.width(), brect.height(), (QWSButton::State)state );
    } else {
        /* np1000 special Close: widget's qt_vendor_reserved flag set ->
           button id 20 instead of WDI::Close(1). The vendor reads the byte
           at QWidget+48 (lbu) on MIPS; qt_vendor_reserved is the vendor's
           public bool QWidget member at that offset (np1500 Qt/E addition,
           qwidget.h), so the typed access is the same load and stays
           correct for other layouts (e.g. 64-bit hosts). */
        if ( b == WindowDecorationInterface::Close ) {
            if ( w->qt_vendor_reserved )
                b = (WindowDecorationInterface::Button)20;
            else
                goto pbDrawButton;
        }
      pbDrawButton:
        wdiface->drawButton( b, painter, &wd, brect.x(), brect.y(),
                             brect.width(), brect.height(), (QWSButton::State)state );
    }
    painter->setClipRegion( oldClip );
}

/* np1501 vendor addition (decoded from libqpe.so.1.5.0 @0x84118, size-exact
   0x53c target): paintButton variant for the NP1000 hardware button strip.
   Structure = paintButton's tail (WindowData/metric/brect/pen/drawArea) but:
   - switch covers Close/Minimize/Maximize/QPERegion::Help + ExtraA..ExtraO
     + ExtraOK (106-entry jump table on type-11),
   - NO setClipRegion flicker reduction (oldClip saved+destroyed only),
   - drawButton y = titleHeight + brect.y(), w/h get +1,
   - for ExtraA..ExtraO buttons it delegates to the embedded
     NMTitleButtonsInterface::drawButton (live: paint() draws the NMQ*
     custom title buttons this way),
   - the ExtraOK/nm==0 path tests widget_state & WState_Reserved1 (the
     mask's lui v1,0x1 @0x841c4 is in the delay slot of the beqz before
     it, so it always executes; once misread as a stale register). */
void QPEDecoration::np1000PaintButton( QPainter *painter, const QWidget *w,
                                       QWSDecoration::Region type, int state )
{
    NMTitleButtonsInterface *nm = np1000_titleButtons( w );
    WindowDecorationInterface::Button b;
    switch ( (int)type ) {
    case Close:
        b = WindowDecorationInterface::Close;
        break;
    case Minimize:
        b = WindowDecorationInterface::Minimize;
        break;
    case Maximize:
        b = WindowDecorationInterface::Maximize;
        break;
    case Help:
        b = WindowDecorationInterface::Help;
        break;
    case ExtraA: b = WindowDecorationInterface::ExtraA; break;
    case ExtraB: b = WindowDecorationInterface::ExtraB; break;
    case ExtraC: b = WindowDecorationInterface::ExtraC; break;
    case ExtraD: b = WindowDecorationInterface::ExtraD; break;
    case ExtraE: b = WindowDecorationInterface::ExtraE; break;
    case ExtraF: b = WindowDecorationInterface::ExtraF; break;
    case ExtraG: b = WindowDecorationInterface::ExtraG; break;
    case ExtraH: b = WindowDecorationInterface::ExtraH; break;
    case ExtraI: b = WindowDecorationInterface::ExtraI; break;
    case ExtraJ: b = WindowDecorationInterface::ExtraJ; break;
    case ExtraK: b = WindowDecorationInterface::ExtraK; break;
    case ExtraL: b = WindowDecorationInterface::ExtraL; break;
    case ExtraM: b = WindowDecorationInterface::ExtraM; break;
    case ExtraN: b = WindowDecorationInterface::ExtraN; break;
    case ExtraO: b = WindowDecorationInterface::ExtraO; break;
    case ExtraOK:
        /* vendor calls the finder helper a SECOND time here (its entry call
           result feeds the later drawButton branch; this one feeds only the
           ExtraOK decision) — two call sites, reproduced. */
        if ( np1000_titleButtons( w ) ) {
            if ( !helpExists() )
                return;
            b = WindowDecorationInterface::Help;
        } else {
            /* vendor: this store lands in the bnez delay slot (executes on
               BOTH arms — the goto path gets b=OK too, not garbage). */
            b = WindowDecorationInterface::OK;
            if ( ((DecorHackWidget *)w)->wstate() & Qt::WState_Reserved1 )
                goto np1000Draw;
            if ( w->inherits( "QDialog" ) && !w->inherits( "QMessageBox" )
                 && !w->inherits( "QWizard" ) )
                b = WindowDecorationInterface::OK;
            else {
                if ( !helpExists() )
                    return;
                b = WindowDecorationInterface::Help;
            }
        }
        break;
    default:
        return;
    }
np1000Draw:
    WindowDecorationInterface::WindowData wd;
    windowData( w, wd );

    int titleHeight = wdiface->metric(WindowDecorationInterface::TitleHeight,&wd);
    QRect brect = region( w, w->rect(), type ).boundingRect();

    const QColorGroup &cg = w->palette().active();
    if ( wd.flags & WindowDecorationInterface::WindowData::Active )
        painter->setPen( cg.color(QColorGroup::HighlightedText) );
    else
        painter->setPen( cg.color(QColorGroup::Text) );

    QRegion oldClip = painter->clipRegion();
    wdiface->drawArea( WindowDecorationInterface::Title, painter, &wd );
    if ( nm && b >= WindowDecorationInterface::ExtraA
         && b < WindowDecorationInterface::Maximize ) {
        /* LIVE path: paint() draws the custom title buttons (VLE's menu
           and tool icons) through here. The width is brect.width(): the
           vendor computes x2 - x1 in the delay slot of the bnez at 0x8439c
           and adds 1 at 0x84564. (Corrected 2026-12-19: this was read as
           "nm + 1" on a path believed dead, which centred every custom
           button image far off-screen.) */
        nm->drawButton( wdiface, b, painter, &wd, brect.x(),
                        titleHeight + brect.y(), brect.width(),
                        brect.height(), (QWSButton::State)state );
    } else {
        /* np1000 special Close: when the widget's qt_vendor_reserved flag
           is set, the Close button is drawn with button id 20 instead of
           WDI::Close(1). The vendor reads the byte at QWidget+48 (lbu);
           that is the public bool QWidget::qt_vendor_reserved (np1500 Qt/E
           addition), accessed by name so other layouts (64-bit hosts) are
           right too. The vendor's `li s3,20` lives in the delay slot of the
           branch to the shared drawButton call — reproduced with the
           if/else-goto form below. */
        if ( b == WindowDecorationInterface::Close ) {
            if ( w->qt_vendor_reserved )
                b = (WindowDecorationInterface::Button)20;
            else
                goto np1000DrawButton;
        }
      np1000DrawButton:
        wdiface->drawButton( b, painter, &wd, brect.x(),
                             titleHeight + brect.y(), brect.width(),
                             brect.height(), (QWSButton::State)state );
    }
}

//#define QPE_DONT_SHOW_TITLEBAR

void QPEDecoration::maximize( QWidget *widget )
{
#ifdef QPE_DONT_SHOW_TITLEBAR
    if ( !widget->inherits( "QDialog" ) ) {
	widget->setGeometry( qt_maxWindowRect );
    } else
#endif
	{
	QWSDecoration::maximize( widget );
    }
}

QPopupMenu *QPEDecoration::menu( const QWidget *, const QPoint & )
{
    QPopupMenu *m = new QPopupMenu();

    m->insertItem(QPEManager::tr("Restore"), (int)Normalize);
    m->insertItem(QPEManager::tr("Move"), (int)Title);
    m->insertItem(QPEManager::tr("Size"), (int)BottomRight);
    m->insertItem(QPEManager::tr("Maximize"), (int)Maximize);
    m->insertSeparator();
    m->insertItem(QPEManager::tr("Close"), (int)Close);

    return m;
}

#ifndef QT_NO_DIALOG
class HackDialog : public QDialog
{
public:
    /* np1501 vendor (decoded from libqpe.so.1.5.0): the vendor's
       minimize() hoisted the QMessageBox isA()-gate + synthetic
       KeyPress(Key_Enter) postEvent OUT of acceptIt() (the vendor lib
       contains exactly ONE QKeyEvent construction — inside minimize;
       the vanilla acceptIt body with isA+postEvent+accept would have
       inlined a SECOND copy into minimize). The vendor's acceptIt is
       the trivial accept() wrapper — inlined into minimize's else
       branch as the QDialog::accept() virtual call (vtable+404). */
    void acceptIt() {
	accept();
    }
};
#endif


/* (2026-12-21) not instruction-identical: the inlined needsOk() inherits chain is placed
   after the QSignal block in the vendor (block order; three branch forms tried, same
   result). emu.py (16 random seeds): 0 mismatching (coverage 73 %). */
void QPEDecoration::minimize( QWidget *widget )
{
#ifndef QT_NO_DIALOG
    // We use the minimize button as an "accept" button.
    /* np1501 vendor (decoded from libqpe.so.1.5.0 @0x83864, 0x2e4):
       QDialog branch gains an isA("QMessageBox") gate — QMessageBoxes
       get a SYNTHETIC KeyPress(Qt::Key_Enter,'\n',text="\n") posted
       (their default button = OK accepts) instead of acceptIt(); other
       dialogs keep acceptIt(). The non-dialog branch gains an
       np1000_titleButtons() test FIRST: NMTBI widgets (nm != 0) go
       straight to help(widget); everything else follows the vanilla
       needsOk()/QSignal/help() split (needsOk inlines to wstate&0x10000
       || the full inherits chain — the chain is re-checked here even
       though !QDialog is known: dead-but-present). The connect() member
       string @0x1801D4 is "1accept()", which is exactly what
       SLOT(accept()) expands to (corrected 2026-12-19; it was once
       read as a corrupted fragment). */
    if ( widget->inherits( "QDialog" ) ) {
	if ( widget->isA( "QMessageBox" ) ) {
	    qApp->postEvent( widget,
			     new QKeyEvent( QEvent::KeyPress, Qt::Key_Enter, '\n', 0,
					    "\n" ) );
	} else {
	    HackDialog *d = (HackDialog *)widget;
	    d->acceptIt();
	}
    }
#endif
    else {
	NMTitleButtonsInterface *nm = np1000_titleButtons( widget );
	if ( !nm && ((DecorHackWidget *)widget)->needsOk() ) {
	    QSignal s;
	    s.connect( widget, SLOT( accept() ) );
	    s.activate();
	} else {
	    help( widget );
	}
    }
}

void QPEDecoration::help( QWidget *w )
{
    if ( helpExists() ) {
	QString hf = helpFile;
	QString localHelpFile = QString(qApp->argv()[0]) + "-" + w->name() + ".html";
	/* np1501 vendor (decoded from libqpe.so.1.5.0 @0x80c90, 0xde4):
	   a second candidate help file — the BARE widget name + ".html"
	   (no app-name prefix, no '-') — is checked as a fallback inside
	   the helpPath loop (second QFile::exists per iteration; hit →
	   hf = localHelpFile2 + break). Built right after localHelpFile:
	   QString(w->name()) ctor + operator+(QString,const char*)
	   (copy + fromLatin1(".html") + +=), temps freed before the
	   helpPath() call. */
	QString localHelpFile2 = QString(w->name()) + ".html";
	QStringList helpPath = Global::helpPath();
	for (QStringList::ConstIterator it=helpPath.begin(); it!=helpPath.end(); ++it) {
	    if ( QFile::exists( *it + "/" + localHelpFile ) ) {
		hf = localHelpFile;
		break;
	    }
	    if ( QFile::exists( *it + "/" + localHelpFile2 ) ) {
		hf = localHelpFile2;
		break;
	    }
	}
	Global::execute( "helpbrowser", hf );
    } else if ( w && w->testWFlags(Qt::WStyle_ContextHelp) ) {
	QWhatsThis::enterWhatsThisMode( 1, 0 );
        QWhatsThis::leaveWhatsThisMode( QObject::tr(
	    "<Qt>Comprehensive help is not available for this application, "
	    "however there is context-sensitive help.<p>To use context-sensitive help:<p>"
	    "<ol><li>click and hold the help button."
	    "<li>when the title bar shows <b>What's this...</b>, "
	    "click on any control.</ol></Qt>" ) );
    }
}

void QPEDecoration::windowData( const QWidget *w, WindowDecorationInterface::WindowData &wd ) const
{
    wd.rect = w->rect();
    /* np1501 vendor (decoded from libqpe.so.1.5.0 @0x7e0a0, 0x198): the
       whatsThis caption branch is REMOVED — wd.caption = w->caption()
       unconditionally (QString sret + operator= + temp cleanup). The rest
       is vanilla: QApplication::palette() is STATIC with default arg 0
       (a0=sret, a1=NULL), isMaximized() a real call, testWFlags
       (WStyle_Dialog=0x2000) and activeWidget() (qm->active.d->o) inlined
       into the flags computation. */
    wd.caption = w->caption();
    wd.palette = qApp->palette();
    wd.flags = 0;
    wd.flags |= w->isMaximized() ? WindowDecorationInterface::WindowData::Maximized : 0;
    wd.flags |= w->testWFlags(Qt::WStyle_Dialog) ? WindowDecorationInterface::WindowData::Dialog : 0;
    const QWidget *active = qpeManager->activeWidget();
    wd.flags |= w == active ? WindowDecorationInterface::WindowData::Active : 0;
    wd.reserved = 1;
}

/*
#ifndef QT_NO_POPUPMENU
QPopupMenu *QPEDecoration::menu(QWSManager*, const QWidget*, const QPoint&)
{
    return 0;
}
#endif
*/




#endif // QT_NO_QWS_QPE_WM_STYLE
#endif
