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
	  m_recorded( FALSE ), m_all( FALSE ) {}

    /* c's rectangle scales with the window */
    void stretch( QWidget *c ) { m_stretch.append( c ); }
    /* every child's rectangle scales with the window */
    void stretchAll() { m_all = TRUE; }

    void apply()
    {
	if ( !m_recorded )
	    record();
	const QSize s = m_w->size();
	const bool base = s == m_vendor;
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
	    m_bgImage = m_bg.convertToImage();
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
    bool m_recorded, m_all;
    QPixmap m_bg;
    QImage m_bgImage;
    QValueList<Child> m_children;
    QValueList<QWidget *> m_stretch;
};

#endif /* NOAH_HOST_RESIZE */
#endif /* NOAHRESIZE_H */
