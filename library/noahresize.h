/* noahresize.h - vendor windows laid out for any size, for host-native
 * builds (noah-qws; compiled with -DNOAH_HOST_RESIZE).
 *
 * The device's windows have one size (the 320x240 screen), and the vendor
 * code places their children at fixed positions over a background image
 * of that size.  noah-qws's rootless host windows resize them; a window
 * that keeps a NoahStretch and calls apply() from its resizeEvent lays
 * out "anchor and stretch" (as the host libqte's fallback for windows
 * without one, but for any widget, with chosen stretching children):
 *  - the background pixmap is stretched to the window;
 *  - children marked stretch() (displays, lists) scale with it (or all
 *    of them, stretchAll());
 *  - the other children keep their size, centred where their vendor
 *    centre falls in the stretched window: skinned widgets (pictures with
 *    text) are not scaled, their spacing grows instead.  (Pictures in the
 *    background itself stretch with it.)
 * Or, with repeatRow()/repeatColumn(), nothing scales: the background
 * grows by repeating chosen lines of it (a panel's inside, the edge
 * lines), and the children move with the parts of it they lie on;
 * children marked stretch() grow over repeated lines.
 * At the vendor size (by default the base size), the vendor geometry and
 * background come back.
 *
 * The children's vendor geometry and the background are recorded at the
 * first apply(), before anything is moved; children created later are
 * left alone.
 *
 * Without NOAH_HOST_RESIZE (the device build) nothing here is compiled. */
#ifndef NOAHRESIZE_H
#define NOAHRESIZE_H

#ifdef NOAH_HOST_RESIZE
#include <qwidget.h>
#include <qobjectlist.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qvaluelist.h>
#include <qguardedptr.h>

/* Marks w as laying itself out at host resizes (its resizeEvent), so
 * the host libqte's fallback layout leaves its children alone (libqte's
 * NOAH_QWS_OWN_LAYOUT). */
inline void noahOwnLayout( QWidget *w )
{
    new QObject( w, "noah-qws-own-layout" );
}

/* How far w's window lies from its place on the device, where the
 * vendor's fixed popup positions (screen coordinates) are for: a
 * maximized window's top-left at (0, 26), below the title.  Add it to
 * such a position to follow a moved or resized window. */
inline QPoint noahWindowShift( const QWidget *w )
{
    return w->topLevelWidget()->mapToGlobal( QPoint( 0, 0 ) ) - QPoint( 0, 26 );
}

/* The right edge of w's window, screen coordinates (320 on the device). */
inline int noahWindowRight( const QWidget *w )
{
    const QWidget *t = w->topLevelWidget();
    return t->mapToGlobal( QPoint( t->width(), 0 ) ).x();
}

class NoahStretch
{
public:
    /* base: the size the children's positions and the background are
       for; vendor: the window's size on the device, if it differs (part
       of it off the screen) */
    NoahStretch( QWidget *w, const QSize &base, const QSize &vendor = QSize() )
	: m_w( w ), m_base( base ), m_vendor( vendor.isValid() ? vendor : base ),
	  m_recorded( FALSE ), m_all( FALSE ), m_lines( FALSE ), m_row( -1 ) {}

    /* c's rectangle scales with the window */
    void stretch( QWidget *c ) { m_stretch.append( c ); }
    /* every child's rectangle scales with the window */
    void stretchAll() { m_all = TRUE; }

    /* line mode: the extra height is row y repeated (base coordinates) */
    void repeatRow( int y ) { m_row = y; m_lines = TRUE; }
    /* line mode: in rows [y0, y1), the extra width is column x repeated,
       in proportion to share among the band's repeated columns (give the
       columns of a band in increasing x) */
    void repeatColumn( int y0, int y1, int x, int share = 1 )
    {
	Line l;
	l.y0 = y0; l.y1 = y1; l.x = x; l.share = share;
	m_cols.append( l );
	m_lines = TRUE;
    }

    void apply()
    {
	if ( !m_recorded )
	    record();
	const QSize s = m_w->size();
	const bool base = s == m_vendor;
	if ( m_lines && !base ) {
	    applyLines( s );
	    return;
	}
	if ( !m_bgImage.isNull() ) {
	    QPixmap pm;
	    if ( base )
		pm = m_bg;
	    else
		pm.convertFromImage( m_bgImage.smoothScale( s.width(), s.height() ) );
	    m_w->setBackgroundPixmap( pm );
	}
	QValueList<Child>::Iterator it;
	for ( it = m_children.begin(); it != m_children.end(); ++it ) {
	    QWidget *c = (*it).w;
	    if ( !c )
		continue;
	    const QRect &r = (*it).r;
	    if ( base ) {
		c->setGeometry( r );
	    } else if ( m_all || m_stretch.contains( c ) ) {
		c->setMinimumSize( 0, 0 );      // the vendor's setFixedSize
		c->setMaximumSize( QWIDGETSIZE_MAX, QWIDGETSIZE_MAX );
		c->setGeometry( sx( r.left() ), sy( r.top() ),
				sx( r.right() + 1 ) - sx( r.left() ),
				sy( r.bottom() + 1 ) - sy( r.top() ) );
	    } else {
		c->setGeometry( centred( r ) );
	    }
	}
    }

private:
    struct Line {
	int y0, y1, x, share;
    };

    /* the copies of each repeated column in the band of row y, for the
       extra width dw: (x, n) pairs in the order given */
    QValueList<QPoint> columns( int y, int dw ) const
    {
	QValueList<QPoint> l;
	int total = 0, given = 0, left;
	QValueList<Line>::ConstIterator it;
	for ( it = m_cols.begin(); it != m_cols.end(); ++it )
	    if ( y >= (*it).y0 && y < (*it).y1 )
		total += (*it).share;
	left = total;
	for ( it = m_cols.begin(); it != m_cols.end(); ++it )
	    if ( y >= (*it).y0 && y < (*it).y1 ) {
		left -= (*it).share;
		int n = left ? dw * (*it).share / total : dw - given;
		given += n;
		l.append( QPoint( (*it).x, n ) );
	    }
	return l;
    }
    /* where base column x (an edge: the line left of it) goes */
    static int mapX( int x, const QValueList<QPoint> &cols )
    {
	int d = 0;
	QValueList<QPoint>::ConstIterator it;
	for ( it = cols.begin(); it != cols.end(); ++it )
	    if ( (*it).x() < x )
		d += (*it).y();
	return x + d;
    }
    int mapY( int y, int dh ) const { return m_row >= 0 && m_row < y ? y + dh : y; }

    void applyLines( const QSize &s )
    {
	const int dw = QMAX( 0, s.width() - m_base.width() );
	const int dh = QMAX( 0, s.height() - m_base.height() );
	if ( !m_bgImage.isNull() ) {
	    const int W = m_base.width() + dw, H = m_base.height() + dh;
	    QImage img( W, H, 32 );
	    QArray<int> xs( W );
	    int band = -1;
	    for ( int yd = 0; yd < H; yd++ ) {
		int ys = yd;
		if ( m_row >= 0 && yd > m_row )
		    ys = yd > m_row + dh ? yd - dh : m_row;
		ys = QMIN( ys, m_bgImage.height() - 1 );
		QValueList<QPoint> cols = columns( ys, dw );
		int b = 0;      // the band, by its columns
		QValueList<QPoint>::Iterator c;
		for ( c = cols.begin(); c != cols.end(); ++c )
		    b = b * 31 + (*c).x();
		if ( b != band || yd == 0 ) {
		    band = b;
		    for ( int xd = 0; xd < W; xd++ ) {
			int off = 0, x = -1;
			for ( c = cols.begin(); c != cols.end() && x < 0; ++c ) {
			    if ( xd <= (*c).x() + off )
				x = xd - off;
			    else if ( xd <= (*c).x() + off + (*c).y() )
				x = (*c).x();
			    else
				off += (*c).y();
			}
			if ( x < 0 )
			    x = xd - off;
			xs[xd] = QMIN( QMAX( x, 0 ), m_bgImage.width() - 1 );
		    }
		}
		const QRgb *src = (const QRgb *)m_bgImage.scanLine( ys );
		QRgb *dst = (QRgb *)img.scanLine( yd );
		for ( int xd = 0; xd < W; xd++ )
		    dst[xd] = src[xs[xd]];
	    }
	    QPixmap pm;
	    pm.convertFromImage( img );
	    m_w->setBackgroundPixmap( pm );
	}
	QValueList<Child>::Iterator it;
	for ( it = m_children.begin(); it != m_children.end(); ++it ) {
	    QWidget *c = (*it).w;
	    if ( !c )
		continue;
	    const QRect &r = (*it).r;
	    QValueList<QPoint> cols = columns( r.top(), dw );
	    int x = mapX( r.left(), cols ), y = mapY( r.top(), dh );
	    if ( m_stretch.contains( c ) ) {
		c->setMinimumSize( 0, 0 );      // the vendor's setFixedSize
		c->setMaximumSize( QWIDGETSIZE_MAX, QWIDGETSIZE_MAX );
		c->setGeometry( x, y, mapX( r.right() + 1, cols ) - x,
				mapY( r.bottom() + 1, dh ) - y );
	    } else {
		c->setGeometry( x, y, r.width(), r.height() );
	    }
	}
    }

    struct Child {
	Child() {}
	Child( QWidget *c ) : w( c ), r( c->geometry() ) {}
	QGuardedPtr<QWidget> w;
	QRect r;
    };

    int sx( int x ) const { return x * m_w->width() / m_base.width(); }
    /* r at its size, centred where its vendor centre falls */
    QRect centred( const QRect &r ) const
    {
	return QRect( sx( 2 * r.x() + r.width() ) / 2 - r.width() / 2,
		      sy( 2 * r.y() + r.height() ) / 2 - r.height() / 2,
		      r.width(), r.height() );
    }
    int sy( int y ) const { return y * m_w->height() / m_base.height(); }

    void record()
    {
	m_recorded = TRUE;
	if ( m_w->backgroundPixmap() && !m_w->backgroundPixmap()->isNull() ) {
	    m_bg = *m_w->backgroundPixmap();
	    m_bgImage = m_bg.convertToImage().convertDepth( 32 );
	}
	const QObjectList *ch = m_w->children();
	if ( !ch )
	    return;
	QObjectListIt it( *ch );
	for ( QObject *o; ( o = it.current() ); ++it )
	    if ( o->isWidgetType() && !((QWidget *)o)->isTopLevel() )
		m_children.append( Child( (QWidget *)o ) );
    }

    QWidget *m_w;
    QSize m_base, m_vendor;
    bool m_recorded, m_all, m_lines;
    int m_row;
    QValueList<Line> m_cols;
    QPixmap m_bg;
    QImage m_bgImage;
    QValueList<Child> m_children;
    QValueList<QWidget *> m_stretch;
};

#endif /* NOAH_HOST_RESIZE */
#endif /* NOAHRESIZE_H */
