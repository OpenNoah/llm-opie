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
    : QObject( parent ), decoration( d ), helpState(0), inWhatsThis(FALSE)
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

    for (int i = QWSDecoration::LastRegion; i >= QWSDecoration::Title; i--) {
	if (decoration->region(w, rect, (QWSDecoration::Region)i).contains(p))
	    return (QWSDecoration::Region)i;
    }

    return QWSDecoration::None;
}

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
#ifdef WHATSTHIS_MODE
		if ( !w->geometry().contains(p) && QWhatsThis::inWhatsThisMode() ) {
		    QString text;
		    switch ( inRegion ) {
			case QWSDecoration::Close:
			    if ( ((DecorHackWidget*)w)->needsOk() )
				text = tr("Click to close this window, discarding changes.");
			    else
				text = tr("Click to close this window.");
			    break;
			case QWSDecoration::Minimize:
			    text = tr("Click to close this window and apply changes.");
			    break;
			case QWSDecoration::Maximize:
			    if ( w->isMaximized() )
				text = tr("Click to make this window movable.");
			    else
				text = tr("Click to make this window use all available screen area.");
			    break;
			default:
			    break;
		    }
		    QWhatsThis::leaveWhatsThisMode( text );
		    whatsThisTimeout();
		    helpState = 0;
		    return true;
		}
#endif
		if ( inRegion == QPEDecoration::Help ) {
#ifdef WHATSTHIS_MODE
		    wtTimer->start( 400, TRUE );
#endif
		    helpState = QWSButton::Clicked|QWSButton::MouseOver;
		    drawButton( w, QPEDecoration::Help, helpState );
		    return true;
		}
	    }
	    break;
	case QEvent::MouseButtonRelease:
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
    QPainter painter(w);
    QRegion rgn = ((TLWidget *)w)->topExtra()->decor_allocated_region;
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
    if ( !QWhatsThis::inWhatsThisMode() ) {
	if ( inWhatsThis ) {
	    if ( whatsThis ) {
		QWidget *w = whatsThis;
		whatsThis = 0;
		drawTitle( w );
	    }
	    wtTimer->stop();
	} else {
	    QWhatsThis::enterWhatsThisMode( 1, 0 );
	    helpState = 0;
	    updateActive();
	    if ( active ) {
		whatsThis = active;
		drawTitle( active );
		// check periodically to see if we've left whats this mode
		wtTimer->start( 250 );
	    }
	}
	inWhatsThis = !inWhatsThis;
    }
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
	       operator+(const QString&, const char*) (copy+fromLatin1+operator+=
	       temp pattern verified in the binary). Final call: the 9-param
	       drawText(x,y,w,h,flags,t,len=-1,br=0,internal=0) with the
	       defaults materialized; AlignVCenter = 0x20 = 32. */
	    int availW = r.width()-metric(OKWidth,wd)-metric(CloseWidth,wd)-3;
	    QFontMetrics fm( p->font() );
	    QString text = wd->caption;
	    int len = wd->caption.length();
	    for ( int i = 0; i < len; ++i ) {
		int w = fm.width( wd->caption.left(i) + "..." );
		if ( availW < w ) {
		    text = wd->caption.left(i-1) + "...";
		    break;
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
	return he;
    }
    return helpexists;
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
   NOTE: the vendor binary's inherits() strings are corrupted .rodata
   fragments (mid-string pointers into the qcop name table), so the checks
   always failed there and the helper always returned 0; the real class
   names are recovered from the base-class offsets. */
static __attribute__((noinline)) NMTitleButtonsInterface *np1000_titleButtons( const QWidget *w )
{
    if ( w->inherits( "NMQWidget" ) )
        return (NMTitleButtonsInterface *)((char *)w + 156);
    if ( w->inherits( "NMQDialog" ) )
        return (NMTitleButtonsInterface *)((char *)w + 168);
    if ( w->inherits( "NMQMessageBox" ) )
        return (NMTitleButtonsInterface *)((char *)w + 184);
    if ( w->inherits( "NMQMainWindow" ) )
        return (NMTitleButtonsInterface *)((char *)w + 160);
    return 0;
}

int QPEDecoration::getTitleHeight( const QWidget *w )
{
    WindowDecorationInterface::WindowData wd;
    windowData( w, wd );
    return wdiface->metric(WindowDecorationInterface::TitleHeight,&wd);
}

/*
    If rect is empty, no frame is added. (a hack, really)
*/
QRegion QPEDecoration::region(const QWidget *widget, const QRect &rect, QWSDecoration::Region type)
{
    qpeManager->updateActive();

    WindowDecorationInterface::WindowData wd;
    windowData( widget, wd );
    wd.rect = rect;

    int titleHeight = wdiface->metric(WindowDecorationInterface::TitleHeight,&wd);
    int okWidth = wdiface->metric(WindowDecorationInterface::OKWidth,&wd);
    int closeWidth = wdiface->metric(WindowDecorationInterface::CloseWidth,&wd);
    int helpWidth = wdiface->metric(WindowDecorationInterface::HelpWidth,&wd);
    int grab = wdiface->metric(WindowDecorationInterface::CornerGrabSize,&wd);

    QRegion region;

    switch ((int)type) {
	case Menu:
	    break;
	case Maximize:
	    if ( !widget->inherits( "QDialog" ) && qApp->desktop()->width() > 350 ) {
		int maximizeWidth = wdiface->metric(WindowDecorationInterface::MaximizeWidth,&wd);
		int left = rect.right() - maximizeWidth - closeWidth;
		if ( ((DecorHackWidget *)widget)->needsOk() )
		    left -= okWidth;
		QRect r(left, rect.top() - titleHeight, closeWidth, titleHeight);
		region = r;
	    }
	    break;
	case Minimize:
	    if ( ((DecorHackWidget *)widget)->needsOk() ) {
		QRect r(rect.right() - okWidth,
		    rect.top() - titleHeight, okWidth, titleHeight);
		if (r.left() > rect.left() + titleHeight)
		    region = r;
	    }
	    break;
	case Close:
	    {
		int left = rect.right() - closeWidth;
		if ( ((DecorHackWidget *)widget)->needsOk() )
		    left -= okWidth;
		QRect r(left, rect.top() - titleHeight, closeWidth, titleHeight);
		region = r;
	    }
	    break;
    	case Title:
	    if ( !widget->isMaximized() ) {
		int width = rect.width() - helpWidth - closeWidth;
		if ( ((DecorHackWidget *)widget)->needsOk() )
		    width -= okWidth;
		QRect r(rect.left()+helpWidth, rect.top() - titleHeight,
			width, titleHeight);
		if (r.width() > 0)
		    region = r;
	    }
	    break;
	case Help:
	    if ( helpExists() || widget->testWFlags(Qt::WStyle_ContextHelp) ) {
		QRect r(rect.left(), rect.top() - titleHeight,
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
	default:
	    region = QWSDefaultDecoration::region(widget, rect, type);
	    break;
    }

    return region;
}

void QPEDecoration::paint(QPainter *painter, const QWidget *widget)
{
    WindowDecorationInterface::WindowData wd;
    windowData( widget, wd );

    int titleWidth = getTitleWidth(widget);
    int titleHeight = wdiface->metric(WindowDecorationInterface::TitleHeight,&wd);

    QRect rect(widget->rect());

    // title bar rect
    QRect tbr( rect.left(), rect.top() - titleHeight, rect.width(), titleHeight );

#ifndef QT_NO_PALETTE
    QRegion oldClip = painter->clipRegion();
    painter->setClipRegion( oldClip - QRegion( tbr ) );	// reduce flicker
    wdiface->drawArea( WindowDecorationInterface::Border, painter, &wd );
    painter->setClipRegion( oldClip );

    if (titleWidth > 0) {
	const QColorGroup &cg = widget->palette().active();
	QBrush titleBrush;
	QPen   titlePen;

	if ( wd.flags & WindowDecorationInterface::WindowData::Active ) {
	    titleBrush = cg.brush(QColorGroup::Highlight);
	    titlePen   = cg.color(QColorGroup::HighlightedText);
	} else {
	    titleBrush = cg.brush(QColorGroup::Background);
	    titlePen   = cg.color(QColorGroup::Text);
	}

	wdiface->drawArea( WindowDecorationInterface::Title, painter, &wd );

	// Draw caption
	painter->setPen(titlePen);
	QFont f( QApplication::font() );
	f.setWeight( QFont::Bold );
	painter->setFont(f);
	wdiface->drawArea( WindowDecorationInterface::TitleText, painter, &wd );
    }
#endif //QT_NO_PALETTE

    paintButton( painter, widget, (QWSDecoration::Region)Help, 0 );
}

/* np1501 vendor rewrite (decoded from libqpe.so.1.5.0 @0x83b48, 0x5d0):
   the vendor REPLACED paintButton with the np1000PaintButton structure —
   same 106-case switch on Region-11 (own table @0x180668), same NMTBI
   dispatch (nm && ExtraA<=b<Maximize), same np1000-special Close
   (lbu w[48] -> b=20, li in the delay slot), same ExtraOK stale-mask
   artifact (widget_state & Reserved1 with the mask materialization
   parked on the other branch) and the same dead NMTBI path (the helper's
   inherits strings are corrupted in the vendor .rodata -> nm always 0;
   NMTBI::drawButton here is a DIRECT call, GOT-prefilled 0x13e458).
   But — unlike np1000PaintButton — paintButton KEEPS the vanilla tail:
   - drawButton on BOTH paths uses vanilla coords (brect.x(), brect.y(),
     brect.width(), brect.height(), state): NO titleHeight+brect.y(),
     NO +1s, NO nm+1 garbage width (NMTBI h = y2-y1+1 computed inline);
   - the vanilla flicker-clip logic is kept (np1000 dropped it):
     oldClip = clipRegion(); setClipRegion(QRect(brect.x(), tbr.y(),
     brect.width(), tbr.height())); ... setClipRegion(oldClip).
     QWidget::rect() is 0-based (QRect(0,0,cw,ch)), so tbr.y() folds to
     -titleHeight (a bare negu) and tbr.height() = titleHeight; tbr's
     left()/width() are dead and eliminated. The clip QRegion is built
     via QRegion(const QRect&, RegionType=0=Replace); the gcc delay-slot
     reassignment of the width register (s2 = a3+1 after the QRegion
     ctor) is reused by both drawButton paths. */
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
           titleHeight+brect.y(), +1s and the nm+1 garbage width). */
        nm->drawButton( wdiface, b, painter, &wd, brect.x(), brect.y(),
                        brect.width(), brect.height(), (QWSButton::State)state );
    } else {
        /* np1000 special Close: widget's qt_vendor_reserved low byte
           (QWidget@48) set -> button id 20 instead of WDI::Close(1). */
        if ( b == WindowDecorationInterface::Close ) {
            if ( ((const unsigned char *)w)[48] )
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
     NMTitleButtonsInterface::drawButton (dead in the vendor binary: its
     finder helper's inherits() strings are corrupted -> nm always 0),
   - the ExtraOK/nm==0 path contains two vendor artifacts reproduced here:
     (1) a widget_state test whose mask register holds a stale value
         (lui v1,0x1 = WState_Reserved1 materialization parked on the other
         branch), (2) an uninitialized width argument on the NMTBI path. */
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
        /* vendor artifact: the width argument evaluates to nm+1 (an
           uninitialized variable in the vendor source landed in the register
           holding nm; dead path — the vendor helper always returned 0).
           Reproduced deterministically; an uninitialized local here instead
           poisons the whole argument list in gcc 4.1.2.
           NOTE: gcc 4.1.2 CSEs this arm's brect.height() subu with call-A's
           and sinks it BELOW the branch (producer not dominating this arm —
           a live-range bug), leaving the function 2 bytes (1 h-store setup
           pair) smaller than the vendor's. Function has no callers anywhere
           (dead export) and the arm is unreachable in the vendor binary, so
           the residual is cosmetic. asm barriers do not defeat the CSE. */
        nm->drawButton( wdiface, b, painter, &wd, brect.x(),
                        titleHeight + brect.y(), (int)nm + 1,
                        brect.height(), (QWSButton::State)state );
    } else {
        /* np1000 special Close: when the widget's qt_vendor_reserved low
           byte (QWidget@48) is set, the Close button is drawn with button
           id 20 instead of WDI::Close(1). The vendor's `li s3,20` lives in
           the delay slot of the branch to the shared drawButton call —
           reproduced with the if/else-goto form below. */
        if ( b == WindowDecorationInterface::Close ) {
            if ( ((const unsigned char *)w)[48] )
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
    void acceptIt() {
	if ( isA( "QMessageBox" ) )
	    qApp->postEvent( this, new QKeyEvent( QEvent::KeyPress, Key_Enter, '\n', 0, "\n" ) );
	else
	    accept();
    }
};
#endif


void QPEDecoration::minimize( QWidget *widget )
{
#ifndef QT_NO_DIALOG
    // We use the minimize button as an "accept" button.
    if ( widget->inherits( "QDialog" ) ) {
        HackDialog *d = (HackDialog *)widget;
        d->acceptIt();
    }
#endif
    else if ( ((DecorHackWidget *)widget)->needsOk() ) {
	QSignal s;
	s.connect( widget, SLOT( accept() ) );
	s.activate();
    } else {
	help( widget );
    }
}

void QPEDecoration::help( QWidget *w )
{
    if ( helpExists() ) {
	QString hf = helpFile;
	QString localHelpFile = QString(qApp->argv()[0]) + "-" + w->name() + ".html";
	QStringList helpPath = Global::helpPath();
	for (QStringList::ConstIterator it=helpPath.begin(); it!=helpPath.end(); ++it) {
	    if ( QFile::exists( *it + "/" + localHelpFile ) ) {
		hf = localHelpFile;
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
    if ( qpeManager->whatsThisWidget() == w )
        wd.caption = QObject::tr( "What's this..." );
    else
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
