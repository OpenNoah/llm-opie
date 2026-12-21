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
 * np1501 vendor: BlueStorm window decoration, reconstructed from the vendor's
 * libbluestorm.so.1.0.0 (see bluestorm.h). Structure and the plugin glue are
 * the Flat decoration's; the comments mark what the vendor changed.
 */

#include "bluestorm.h"
#include <qpainter.h>
#include <qapplication.h>
#include <qpe/qpeapplication.h>
#include <qpe/config.h>

/* np1501 vendor: libqpe's QPEDecoration::paintButton passes button id 20
   (one past Maximize) instead of Close for windows that show a "back"
   button (see library/qpedecoration_qws.cpp). */
static const int BackButton = 20;

static void colorize( QImage &img, const QColor &c, bool rev )
{
    for ( int i = 0; i < img.numColors(); i++ ) {
	bool sc = (img.color(i) & 0xff000000);
	if ( rev ) sc = !sc;
	img.setColor(i, sc ? c.rgb() : 0x00000000 );
    }
}

BlueStormDecoration::BlueStormDecoration() : buttonCache(16)
{
    buttonCache.setAutoDelete(TRUE);
}

BlueStormDecoration::~BlueStormDecoration()
{
}

static QString cutText( const QString &str, QPainter *p, int width )
{
    QString s = str;
    QFontMetrics fm( p->font() );
    int len = str.length();
    int i;
    for ( i = 0; i < len; i++ ) {
	int w = fm.width( str.left(i) + QString("...") );
	if ( w > width )
	    break;
    }
    if ( i < len )
	s = str.left(i-1) + QString("...");
    return s;
}

void BlueStormDecoration::drawButton( Button b, QPainter *p, const WindowData *wd, int x, int y, int w, int h, QWSButton::State state ) const
{
    QColor c;
    const QColorGroup &cg = wd->palette.active();
    if ( wd->flags & WindowDecorationInterface::WindowData::Active )
	c = cg.color(QColorGroup::HighlightedText);
    else
	c = cg.color(QColorGroup::Foreground);
    bool r = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    int th = metric(TitleHeight, wd);

    QString key( "%1-%2-%3-%4" );
    key = key.arg(b).arg(th).arg(c.name()).arg(r ? "1" : "0");
    QImage *img = buttonCache.find( key );
    if ( !img ) {
	QImage tmp;
	/* np1501 vendor: PNG buttons; "path +=" accumulates into one
	   string, as in the vendor code. */
	QString path = QPEApplication::qpeDir();
	path += "pics/np1000/system/title/";
	/* int: BackButton (20) is outside the Button enum */
	switch ( (int)b ) {
	    case OK:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case Close:
		tmp = QImage( path += r ? "BTN_CLOSE_CLK.png" : "BTN_CLOSE.png" );
		break;
	    case BackButton:
		tmp = QImage( path += r ? "back_clk.png" : "back.png" );
		break;
	    case Help:
		tmp = QImage( path += r ? "HELP_CLK.png" : "HELP.png" );
		break;
	    case Maximize:
		tmp = QImage( path += r ? "title_btn_max_down.png" : "title_btn_max.png" );
		break;
	    case Minimize:
		tmp = QImage( path += r ? "BTN_MIN_CLK.png" : "BTN_MIN.png" );
		break;
	    /* np1501 vendor: every Extra button uses the OK images (the
	       vendor's copy-paste; applications draw their own Extra
	       buttons through NMTitleButtonsInterface). */
	    case ExtraA:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case ExtraB:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case ExtraC:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case ExtraD:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case ExtraE:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case ExtraF:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case ExtraG:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case ExtraH:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case ExtraI:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case ExtraJ:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case ExtraK:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case ExtraL:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case ExtraM:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case ExtraN:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	    case ExtraO:
		tmp = QImage( path += r ? "title_btn_ok_down.png" : "title_btn_ok.png" );
		break;
	}
	colorize( tmp, c, r );
	/* np1501 vendor: no scaleButton(); a null image is not cached (and
	   is leaked, as in the vendor code). */
	img = new QImage( tmp );
	if ( !img->isNull() ) {
	    BlueStormDecoration *that = (BlueStormDecoration *)this;
	    that->buttonCache.insert( key, img, 1 );
	}
    }

    /* np1501 vendor: scaled down to fit the button and centred in it
       (the size is read before the isNull() test, as in the vendor code) */
    int iw = img->width();
    int ih = img->height();
    if ( !img->isNull() ) {
	int sw = QMIN( w, iw );
	int sh = QMIN( h, ih );
	p->drawImage( x + (w - sw) / 2, y + (h - sh) / 2, img->smoothScale( sw, sh ) );
    }
}

int BlueStormDecoration::metric( Metric m, const WindowData *wd ) const
{
    switch ( m ) {
	case TopBorder:
	    return 1;
	    break;
	case LeftBorder:
	case RightBorder:
	    return 2;
	case BottomBorder:
	    return 4;
	case TitleHeight:
	    /* np1501 vendor: fixed 26 (Flat: 18 or 20 by screen height) */
	    return 26;
	case OKWidth:
	case CloseWidth:
	case HelpWidth:
	    /* np1501 vendor: fixed 32 (the button images' width) */
	    return 32;
	case MaximizeWidth:
	case MinimizeWidth:
	case ExtraAWidth: case ExtraBWidth: case ExtraCWidth: case ExtraDWidth:
	case ExtraEWidth: case ExtraFWidth: case ExtraGWidth: case ExtraHWidth:
	case ExtraIWidth: case ExtraJWidth: case ExtraKWidth: case ExtraLWidth:
	case ExtraMWidth: case ExtraNWidth: case ExtraOWidth:
	    {
		/* np1501 vendor: read once per process; DesktopTheme 1000
		   selects the narrow (19 px) buttons. */
		static int btWidth = -1;
		if ( btWidth == -1 ) {
		    Config cfg( "qpe" );
		    cfg.setGroup( "Appearance" );
		    if ( cfg.readNumEntry( "DesktopTheme", 0 ) == 1000 )
			btWidth = 19;
		    else
			btWidth = 26;
		}
		return btWidth;
	    }
	default:
	    return WindowDecorationInterface::metric( m, wd );
	    break;
    }

    return 0;
}

void BlueStormDecoration::drawArea( Area a, QPainter *p, const WindowData *wd ) const
{
    int th = metric( TitleHeight, wd );
    QRect r = wd->rect;

    switch ( a ) {
	case Border:
	    {
		const QColorGroup &cg = wd->palette.active();
		if ( wd->flags & WindowData::Active ) {
		    p->setBrush( cg.color(QColorGroup::Highlight) );
		} else {
		    p->setBrush( cg.color(QColorGroup::Background) );
		}
		p->setPen( cg.foreground() );
		int lb = metric(LeftBorder,wd);
		int rb = metric(RightBorder,wd);
		int tb = metric(TopBorder,wd);
		int bb = metric(BottomBorder,wd);
		p->drawRect( r.x()-lb, r.y()-tb-th, r.width()+lb+rb,
			     r.height()+th+tb+bb );
	    }
	    break;
	case Title:
	    if ( r.height() < 2 ) {
		WindowDecorationInterface::drawArea( a, p, wd );
	    } else {
		/* np1501 vendor: tiled title_bar_bg.png instead of a fill */
		QString path = QPEApplication::qpeDir();
		path += "pics/np1000/system/title/";
		QPixmap pm( path += "title_bar_bg.png" );
		QImage img = pm.convertToImage();
		/* np1501 vendor quirk: the scaled image is discarded, so the
		   pixmap keeps its own height; resize() then crops or pads it
		   to th. */
		img.smoothScale( pm.width(), th );
		pm = img;
		pm.resize( pm.width(), th );
		p->drawTiledPixmap( r.x(), r.y()-th, r.width(), th, pm );
	    }
	    break;
	case TitleText:
	    {
		/* np1501 vendor: the caption is cut with "..." to fit between
		   the help and close buttons (cutText). */
		int hw = metric(HelpWidth,wd);
		int cw = metric(CloseWidth,wd);
		int tw = r.width() - hw - cw - 3;
		p->drawText( r.left()+3, r.top()-th, tw, th,
			     Qt::AlignVCenter, cutText( wd->caption, p, tw ) );
	    }
	    break;
	default:
	    /* Flat quirk kept by the vendor: calls itself (unreachable for
	       the three Area values). */
	    BlueStormDecoration::drawArea( a, p, wd );
	    break;
    }
}

QRegion BlueStormDecoration::mask( const WindowData *wd ) const
{
    return WindowDecorationInterface::mask( wd );
}

QString BlueStormDecoration::name() const
{
    return qApp->translate( "Decoration", "BlueStorm" );
}

QPixmap BlueStormDecoration::icon() const
{
    return QPixmap();
}

QRESULT BlueStormDecoration::queryInterface( const QUuid &uuid, QUnknownInterface **iface )
{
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

Q_EXPORT_INTERFACE()
{
    Q_CREATE_INSTANCE( BlueStormDecoration )
}
