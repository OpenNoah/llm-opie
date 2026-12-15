/*
 * NMTurnonLabel -- see nmturnonlabel.h. Reconstructed from libnmturnon.so.1; the base is
 * the Qt 2.3.10 QLabel source (qt/src/widgets/qlabel.cpp). Differences from stock are
 * marked RE: (vendor behaviour kept as found in the binary).
 */
#include "nmturnonlabel.h"

#ifndef QT_NO_LABEL
#include "qbitmap.h"
#include "qpainter.h"
#include "qdrawutil.h"
#include "qaccel.h"
#include "qmovie.h"
#include <ctype.h>
#include "qimage.h"
#include "qbitmap.h"
#include "qapplication.h"
#include "qsimplerichtext.h"
#include "qstylesheet.h"
#include "qlineedit.h"


class QLabelPrivate
{
public:
    QLabelPrivate()
	:minimumWidth(0), img(0), pix(0)
    {}
    int minimumWidth; // for richtext
    QImage* img; // for scaled contents
    QPixmap* pix; // for scaled contents
    bool shDirty;
    QSize sh;
    int fw;;
};


NMTurnonLabel::NMTurnonLabel( QWidget *parent, const char *name, WFlags f )
    : QFrame( parent, name, f | WRepaintNoErase | WMouseNoMask, TRUE )	// RE: 0xa00000
{
    init();
}


NMTurnonLabel::NMTurnonLabel( const QString &text, QWidget *parent, const char *name,
		WFlags f )
	: QFrame( parent, name, f | WRepaintNoErase | WMouseNoMask, TRUE )
{
    init();
    setText( text );
}


NMTurnonLabel::NMTurnonLabel( QWidget *buddy,  const QString &text,
		QWidget *parent, const char *name, WFlags f )
    : QFrame( parent, name, f | WRepaintNoErase | WMouseNoMask, TRUE )
{
    init();
    setBuddy( buddy );
    setText( text );
}

NMTurnonLabel::~NMTurnonLabel()
{
    clearContents();
    delete d;
}


void NMTurnonLabel::init()
{
    loop = FALSE;
    lmovie = 0;
    lbuddy = 0;
    accel = 0;
    lpixmap = 0;
    align = AlignLeft | AlignVCenter | ExpandTabs;
    extraMargin= -1;
    autoresize = FALSE;
    scaledcontents = FALSE;
    textformat = Qt::AutoText;
    doc = 0;

    setSizePolicy( QSizePolicy( QSizePolicy::Minimum, QSizePolicy::Minimum ) );
    d = new QLabelPrivate;
    d->shDirty = TRUE;
    d->fw = frameWidth();
}


void NMTurnonLabel::setText( const QString &text )
{
    if ( ltext == text )
	return;
    QSize osh = sizeHint();
    clearContents();
    ltext = text;
    int p = QAccel::shortcutKey( ltext );
    if ( p ) {
	if ( !accel )
	    accel = new QAccel( this, "accel label accel" );
	accel->connectItem( accel->insertItem( p ),
			    this, SLOT(acceleratorSlot()) );
    }
    updateRichText();

    updateLabel( osh );
}

void NMTurnonLabel::updateRichText()
{
    if ( textformat == RichText ||
	 ( textformat == AutoText && QStyleSheet::mightBeRichText(ltext) ) ) {
	delete doc;
	doc = new QSimpleRichText( ltext, font() );
	doc->setWidth( 10 );
	d->minimumWidth = doc->widthUsed();
    }
}


void NMTurnonLabel::clear()
{
    setText( QString::fromLatin1("") );
}


void NMTurnonLabel::setPixmap( const QPixmap &pixmap )
{
    QSize osh = sizeHint();
    if ( !lpixmap || lpixmap->serialNumber() != pixmap.serialNumber() ) {
	clearContents();
	lpixmap = new QPixmap( pixmap );
    }

    if ( lpixmap->depth() == 1 && !lpixmap->mask() )
	lpixmap->setMask( *((QBitmap *)lpixmap) );

    updateLabel( osh );
}


void NMTurnonLabel::setNum( int num )
{
    QString str;
    str.setNum( num );
	setText( str );
}

void NMTurnonLabel::setNum( double num )
{
    QString str;
    str.setNum( num );
	setText( str );
}


void NMTurnonLabel::setAlignment( int alignment )
{
    if ( alignment == align )
	return;
    QSize osh = sizeHint();
    if ( lbuddy )
	align = alignment | ShowPrefix;
    else
	align = alignment;

    updateLabel( osh );
}


void NMTurnonLabel::setIndent( int indent )
{
    extraMargin = indent;
    updateLabel( QSize( -1, -1 ) );
}


void NMTurnonLabel::setAutoResize( bool enable )
{
    if ( (bool)autoresize != enable ) {
	autoresize = enable;
	if ( autoresize )
	    adjustSize();			// calls resize which repaints
    }
}


QSize NMTurnonLabel::sizeForWidth( int w ) const
{
    QFontMetrics fm = fontMetrics();
    QRect br;
    QPixmap *pix = pixmap();
    QMovie *mov = movie();
    int fw = frameWidth();
    int m  = 2*indent();
    if ( m < 0 ) {
	if ( fw > 0 )
	    m = fm.width( 'x' );
	else
	    m = 0;
    }
    if ( pix ) {
	br = pix->rect();
    }
    else if ( mov ) {
	br = mov->framePixmap().rect();
    }
    else if ( doc ) {
	if ( w < 0 )
	    doc->adjustSize();
	else {
	    w -= 2*fw + m;
	    doc->setWidth( w );
	}
	br = QRect( 0, 0, doc->widthUsed(), doc->height() );
    }
    else
    {
	bool tryWidth = (w < 0) && (align & WordBreak);
	if ( tryWidth )
	    w = fm.width( 'x' ) * 80;
	else if ( w < 0 )
	    w = 2000;
	br = fm.boundingRect( 0, 0, w ,2000, alignment(), text() );
	if ( tryWidth && br.height() < 4*fm.lineSpacing() && br.width() > w/2 )
	    	br = fm.boundingRect( 0, 0, w/2, 2000, alignment(), text() );
	if ( tryWidth && br.height() < 2*fm.lineSpacing() && br.width() > w/4 )
	    br = fm.boundingRect( 0, 0, w/4, 2000, alignment(), text() );
	// adjust so "Yes" and "yes" will have the same height
	int h = fm.lineSpacing();
	if ( h <= 0 ) // for broken fonts....
	    h = 14;
	br.setHeight( ((br.height() + h-1) / h)*h - fm.leading() );
	if ( indent() > 0 ) {
	    if ( (align & AlignLeft) || (align & AlignRight ) )
		br.setWidth( br.width() + indent() );
	    else if ( (align & AlignTop) || (align & AlignBottom ) )
		br.setHeight( br.height() + indent() );
	}
    }
    int wid = br.width() + m + 2*fw;
    int hei = br.height() + m + 2*fw;

    return QSize( wid, hei );
}


int NMTurnonLabel::heightForWidth( int w ) const
{
    if ( doc || align & WordBreak )
	return sizeForWidth( w ).height();
    return QWidget::heightForWidth( w );
}


QSize NMTurnonLabel::sizeHint() const
{
    if (d->shDirty || d->fw != frameWidth()) {
	d->sh = sizeForWidth( -1 );
	d->fw = frameWidth();
	d->shDirty = FALSE;
    }
    return d->sh;
}


QSize NMTurnonLabel::minimumSizeHint() const
{
    if ( doc )
	return QSize( d->minimumWidth, -1 );
    return QSize( -1, -1 );
}


QSizePolicy NMTurnonLabel::sizePolicy() const
{
    return QWidget::sizePolicy();
}


void NMTurnonLabel::resizeEvent( QResizeEvent* e )
{
    QFrame::resizeEvent( e );

    // optimize for standard labels
    if ( frameShape() == NoFrame && (align & WordBreak) == 0 && !doc &&
	 ( e->oldSize().width() >= e->size().width() && (align & AlignLeft ) == AlignLeft )
	 && ( e->oldSize().height() >= e->size().height() && (align & AlignTop ) == AlignTop ) ) {
	setWFlags( WResizeNoErase );
	return;
    }

    clearWFlags( WResizeNoErase );
    QRect cr = contentsRect();
    if ( !lpixmap ||  !cr.isValid() ||
	 // masked pixmaps can only reduce flicker when being top/left
	 // aligned and when we do not perform scaled contents
	 ( lpixmap->hasAlpha() && ( scaledcontents || ( ( align & (AlignLeft|AlignTop) ) != (AlignLeft|AlignTop) ) ) ) )
	return;

    setWFlags( WResizeNoErase );

    if ( !scaledcontents ) {
	// don't we all love QFrame? Reduce pixmap flicker
	QRegion reg = QRect( QPoint(0, 0), e->size() );
	reg = reg.subtract( cr );
	int x = cr.x();
	int y = cr.y();
	int w = lpixmap->width();
	int h = lpixmap->height();
	if ( (align & Qt::AlignVCenter) == Qt::AlignVCenter )
	    y += cr.height()/2 - h/2;
	else if ( (align & Qt::AlignBottom) == Qt::AlignBottom)
	    y += cr.height() - h;
	if ( (align & Qt::AlignRight) == Qt::AlignRight )
	    x += cr.width() - w;
	else if ( (align & Qt::AlignHCenter) == Qt::AlignHCenter )
	    x += cr.width()/2 - w/2;
	if ( x > cr.x() )
	    reg = reg.unite( QRect( cr.x(), cr.y(), x - cr.x(), cr.height() ) );
	if ( y > cr.y() )
	    reg = reg.unite( QRect( cr.x(), cr.y(), cr.width(), y - cr.y() ) );

	if ( x + w < cr.right() )
	    reg = reg.unite( QRect( x + w, cr.y(),  cr.right() - x - w, cr.height() ) );
	if ( y + h < cr.bottom() )
	    reg = reg.unite( QRect( cr.x(), y +  h, cr.width(), cr.bottom() - y - h ) );

	erase( reg );
    }
}


void NMTurnonLabel::drawContents( QPainter *p )
{
    QRect cr = contentsRect();

    QMovie *mov = movie();

    int m = indent();
    if ( m < 0 && !mov ) {
	// This is ugly.
	if ( frameWidth() > 0 )
	    m = p->fontMetrics().width('x')/2;
	else
	    m = 0;
    }
    if ( m > 0 ) {
	if ( align & AlignLeft )
	    cr.setLeft( cr.left() + m );
	if ( align & AlignRight )
	    cr.setRight( cr.right() - m );
	if ( align & AlignTop )
	    cr.setTop( cr.top() + m );
	if ( align & AlignBottom )
	    cr.setBottom( cr.bottom() - m );
    }

    if ( mov ) {
	// RE: vendor draws the movie frame scaled to the whole widget
	QImage scaled = mov->framePixmap().convertToImage().smoothScale( width(), height() );
	p->drawImage( 0, 0, scaled );
	return;
    }
    if ( doc ) {
	doc->setWidth(p, cr.width() );
	int rw = doc->widthUsed();
	int rh = doc->height();
	int xo = 0;
	int yo = 0;
	if ( align & AlignVCenter )
	    yo = (cr.height()-rh)/2;
	else if ( align & AlignBottom )
	    yo = cr.height()-rh;
	if ( align & AlignRight )
	    xo = cr.width()-rw;
	else if ( align & AlignHCenter )
	    xo = (cr.width()-rw)/2;
	if ( style() == WindowsStyle && !isEnabled() ) {
	    QColorGroup cg = colorGroup();
	    cg.setColor( QColorGroup::Text, cg.light() );
	    doc->draw(p, cr.x()+xo+1, cr.y()+yo+1, cr, cg, 0);
	}
	doc->draw(p, cr.x()+xo, cr.y()+yo, cr, colorGroup(), 0);
    } else {
	QPixmap* pix = lpixmap;
	if ( scaledcontents && lpixmap ) {
	    if ( !d->img )
		d->img = new QImage( lpixmap->convertToImage() );
	    if ( !d->pix )
		d->pix = new QPixmap;
	    if ( d->pix->size() != cr.size() )
		d->pix->convertFromImage( d->img->smoothScale( cr.width(), cr.height() ) );
	    pix = d->pix;
	}
	// ordinary text or pixmap label
	style().drawItem( p, cr.x(), cr.y(), cr.width(), cr.height(),
			  align, colorGroup(), isEnabled(),
			  pix, ltext );
    }
}


void NMTurnonLabel::setAutoMask(bool b)
{
    if ( b )
	setBackgroundMode( PaletteText );
    else
	setBackgroundMode( PaletteBackground );
    QFrame::setAutoMask( b );
}


void NMTurnonLabel::drawContentsMask( QPainter *p )
{
    QRect cr = contentsRect();
    int m = indent();
    if ( m < 0 ) {
	if ( frameWidth() > 0 )
	    m = p->fontMetrics().width('x')/2;
	else
	    m = 0;
    }
    if ( m > 0 ) {
	if ( align & AlignLeft )
	    cr.setLeft( cr.left() + m );
	if ( align & AlignRight )
	    cr.setRight( cr.right() - m );
	if ( align & AlignTop )
	    cr.setTop( cr.top() + m );
	if ( align & AlignBottom )
	    cr.setBottom( cr.bottom() - m );
    }

    QMovie *mov = movie();
    if ( mov ) {
	QRect r = style().itemRect( p,
				    cr.x(), cr.y(), cr.width(), cr.height(),
				    align, isEnabled(), &(mov->framePixmap()),
				    QString::null );
	QPixmap pm = mov->framePixmap();
	if ( pm.mask() ) {
	    p->setPen( color1);
	    p->drawPixmap(r.x(), r.y(), *pm.mask() );
	}
	else
	    p->fillRect( r, color1 );
	return;
    }
    QColorGroup g( color1, color1, color1, color1, color1, color1, color1,
		   color1, color0);

    QBitmap bm;
    QPixmap* pix = lpixmap;
    if ( scaledcontents && lpixmap ) {
	if ( !d->img )
	    d->img = new QImage( lpixmap->convertToImage() );
	if ( !d->pix )
	    d->pix = new QPixmap;
	if ( d->pix->size() != cr.size() )
	    d->pix->convertFromImage( d->img->smoothScale( cr.width(), cr.height() ) );
	pix = d->pix;
    }
    if (pix ) {
	if (pix->mask()) {
	    bm = *pix->mask();
	}
	else {
	    bm.resize( pix->size() );
	    bm.fill(color1);
	}
    }

    if ( doc ) {
	doc->setWidth(p, cr.width() );
	int rw = doc->widthUsed();
	int rh = doc->height();
	int xo = 0;
	int yo = 0;
	if ( align & AlignVCenter )
	    yo = (cr.height()-rh)/2;
	else if ( align & AlignBottom )
	    yo = cr.height()-rh;
	if ( align & AlignRight )
	    xo = cr.width()-rw;
	else if ( align & AlignHCenter )
	    xo = (cr.width()-rw)/2;
	if ( style() == WindowsStyle && !isEnabled() ) {
	    doc->draw(p, cr.x()+xo+1, cr.y()+yo+1, cr, g, 0);
	}
	doc->draw(p, cr.x()+xo, cr.y()+yo, cr, g, 0);
    } else {
	style().drawItem( p, cr.x(), cr.y(), cr.width(), cr.height(),
			  align, g, isEnabled(), bm.isNull()?0:&bm, ltext );
    }
}


void NMTurnonLabel::updateLabel( QSize oldSizeHint )
{
    d->shDirty = TRUE;
    QSizePolicy policy = sizePolicy();
    if (
	doc ||
	(align & WordBreak) ) {
	if ( policy == QSizePolicy( QSizePolicy::Minimum,
				    QSizePolicy::Minimum ) )
	    policy = QSizePolicy( QSizePolicy::Preferred,
				  QSizePolicy::Preferred, TRUE );
	else
	    policy.setHeightForWidth( TRUE );
    } else {
	policy.setHeightForWidth( FALSE );
    }
    setSizePolicy( policy );
    QRect cr = contentsRect();
    if ( sizeHint() != oldSizeHint )
	updateGeometry();
    if ( autoresize ) {
	adjustSize();
        update(cr.x(), cr.y(), cr.width(), cr.height());
    } else {
        update(cr.x(), cr.y(), cr.width(), cr.height());
	if ( autoMask() )
	    updateMask();
    }
}


void NMTurnonLabel::acceleratorSlot()
{
    if ( !lbuddy )
	return;
    QWidget * w = lbuddy;
    while ( w->focusProxy() )
	w = w->focusProxy();
    if ( !w->hasFocus() &&
	 w->isEnabled() &&
	 w->isVisible() &&
	 w->focusPolicy() != NoFocus ) {
	w->setFocus();
	if ( w->inherits( "QLineEdit" ) )
	    ( (QLineEdit*)w )->selectAll();
    }
}


void NMTurnonLabel::buddyDied()
{
    lbuddy = 0;
}


void NMTurnonLabel::setBuddy( QWidget *buddy )
{
    if ( buddy )
	setAlignment( alignment() | ShowPrefix );
    else
	setAlignment( alignment() & ~ShowPrefix );

    if ( lbuddy )
	disconnect( lbuddy, SIGNAL(destroyed()), this, SLOT(buddyDied()) );

    lbuddy = buddy;

    if ( !lbuddy )
	return;

    int p = QAccel::shortcutKey( ltext );
    if ( p ) {
	if ( !accel )
	    accel = new QAccel( this, "accel label accel" );
	accel->connectItem( accel->insertItem( p ),
			    this, SLOT(acceleratorSlot()) );
    }

    connect( lbuddy, SIGNAL(destroyed()), this, SLOT(buddyDied()) );
}


QWidget * NMTurnonLabel::buddy() const
{
    return lbuddy;
}


void NMTurnonLabel::movieUpdated(const QRect&)
{
    // RE: the vendor repaints the whole widget (the rect argument is not used).
    repaint( 0, 0, width(), height(), FALSE );
}


void NMTurnonLabel::movieResized( const QSize& size )
{
    if ( autoresize )
	adjustSize();
    movieUpdated( QRect( QPoint(0,0), size ) );
    updateGeometry();
}


void NMTurnonLabel::movieStatus( int status )
{
    // RE: vendor addition. A movie that ends (status 3) without loop is paused and left
    // on its last frame.
    if ( status == 3 && !loop ) {
	lmovie->pause();
	lmovie->step( lmovie->steps() );
    }
}


void NMTurnonLabel::setMovie( const QMovie& movie )
{
    QSize osh = sizeHint();
    clearContents();

    lmovie = new QMovie( movie );
    lmovie->connectResize(this, SLOT(movieResized(const QSize&)));
    lmovie->connectUpdate(this, SLOT(movieUpdated(const QRect&)));
    lmovie->connectStatus(this, SLOT(movieStatus(int)));
    lmovie->unpause();

    if ( !lmovie->running() )	// Assume that if the movie is running,
	updateLabel( osh );	// resize/update signals will come soon enough
}


void NMTurnonLabel::clearContents()
{
    delete doc;
    doc = 0;

    delete lpixmap;
    lpixmap = 0;
    delete d->img;
    d->img = 0;
    delete d->pix;
    d->pix = 0;

    ltext = QString::null;
    if ( accel )
	accel->clear();
    if ( lmovie ) {
	lmovie->disconnectResize(this, SLOT(movieResized(const QSize&)));
	lmovie->disconnectUpdate(this, SLOT(movieUpdated(const QRect&)));
	delete lmovie;
	lmovie = 0;
    }
}


QMovie* NMTurnonLabel::movie() const
{
    return lmovie;
}


Qt::TextFormat NMTurnonLabel::textFormat() const
{
    return textformat;
}


void NMTurnonLabel::setTextFormat( Qt::TextFormat format )
{
    if ( format != textformat ) {
	textformat = format;
	updateRichText();
	d->shDirty = TRUE;
	if ( !ltext.isEmpty() )
	    updateLabel( QSize( -1, -1 ) );
    }
}


void NMTurnonLabel::fontChange( const QFont & )
{
    if ( !ltext.isEmpty() )
	updateLabel( QSize( -1, -1 ) );
}


bool NMTurnonLabel::hasScaledContents() const
{
    return scaledcontents;
}


void NMTurnonLabel::setScaledContents( bool enable )
{
    if ( (bool)scaledcontents == enable )
	return;
    scaledcontents = enable;
    if ( !enable ) {
	delete d->img;
	d->img = 0;
	delete d->pix;
	d->pix = 0;
    }
    if ( autoMask() )
	updateMask();
    update();
}

#endif // QT_NO_LABEL

// (The moc output is compiled as a separate translation unit, moc_nmturnonlabel.cpp,
// as in the vendor -- audit 2026-12-15 2a; it is no longer #included here.)
