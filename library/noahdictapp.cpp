/* noahdictapp.cpp - host-native builds (noah-qws): linked into each
 * dictionary app (native/Makefile), whose sources then need no changes for
 *  - Return: the device's OK key (libqpe's noahReturnIsEnter);
 *  - windows of any size (-DNOAH_HOST_RESIZE).
 *
 * The apps' pages are windows of the whole screen below the title, 320x214,
 * with their views at fixed places, which the apps also set again later
 * (another entry, another font size).  NoahAutoPage keeps both geometries of
 * each child: the vendor's, as the app last set it, and its place in the
 * window's real size.  An edge of the vendor's geometry
 *  - near the right or bottom of the page keeps its distance from there;
 *  - near the middle of the width stays there;
 *  - else keeps its distance from the left or top.
 * A geometry the app sets while the page is larger is taken as a vendor one
 * and placed too.  At the vendor's size nothing is touched.
 *
 * Pages with a background picture, group boxes or a layout of their own are
 * left to libqte's fallback; windows with a NoahPage (noahpage.h) lay
 * themselves out. */
#include <qapplication.h>
#include <qlayout.h>
#include <qobjectlist.h>
#include <qpixmap.h>
#include <qpe/noahpage.h>

extern bool noahReturnIsEnter;          /* libqpe */
extern void (*noahAppInit)();

#ifdef NOAH_HOST_RESIZE
class NoahAutoPage : public NoahPageSize
{
public:
    NoahAutoPage( QWidget *w )
	: NoahPageSize( w ), m_base( w->size() ), m_placing( FALSE ),
	  m_new( FALSE )
    {
    }

    /* (QLayout::isEmpty() is FALSE for one with nothing in it) */
    static bool hasItems( QLayout *l )
    {
	QLayoutIterator it = l->iterator();
	return it.current() != 0;
    }

    static bool isPage( QWidget *w )
    {
	if ( !w->isTopLevel() || w->width() < 318 || w->width() > 324
	     || w->height() < 205 || w->height() > 245
	     || !( w->inherits( "NMQWidget" ) || w->inherits( "NMQDialog" ) )
	     || ( w->backgroundPixmap() && !w->backgroundPixmap()->isNull() )
	     || !w->children() )
	    return FALSE;
	bool any = FALSE;
	QObjectListIt it( *w->children() );
	for ( QObject *o; ( o = it.current() ); ++it ) {
	    /* (child() would find those of windows opened from this one) */
	    if ( !qstrcmp( o->name(), "noah-qws-own-layout" )
		 || o->inherits( "QGroupBox" )
		 || ( o->inherits( "QLayout" ) && hasItems( (QLayout *)o ) ) )
		return FALSE;
	    any |= o->isWidgetType() && !( (QWidget *)o )->isTopLevel();
	}
	return any;
    }

    /* The window is about to be shown, all its children made: one opened
       from a larger page gets its size. */
    void shown()
    {
	collect();
	QWidget *p = m_w->parentWidget();
	const QWidget *from = p ? noahPageOf( p ) : qApp->activeWindow() ? noahPageOf( 0 ) : 0;
	openFrom( from );
    }

    /* The same for one that gets its size while it is shown, in its
       constructor. */
    void shownLater()
    {
	m_new = TRUE;
	startTimer( 0 );
    }

protected:
    void timerEvent( QTimerEvent *e )
    {
	NoahPageSize::timerEvent( e );
	if ( m_new ) {
	    m_new = FALSE;
	    shown();
	}
    }

    bool eventFilter( QObject *o, QEvent *e )
    {
	if ( m_placing || ( e->type() != QEvent::Resize && e->type() != QEvent::Move ) )
	    return FALSE;
	if ( o == m_w ) {
	    if ( e->type() == QEvent::Resize ) {
		collect();
		/* some pages set 320x240 after they are shown */
		if ( !resized() )
		    m_base = m_w->size();
		QValueList<Child>::Iterator it;
		for ( it = m_children.begin(); it != m_children.end(); ++it )
		    place( *it );
	    }
	    return FALSE;
	}
	QValueList<Child>::Iterator it;
	for ( it = m_children.begin(); it != m_children.end(); ++it )
	    if ( (QWidget *)(*it).w == o ) {
		const QRect r = (*it).w->geometry();
		if ( r.size() != (*it).placed.size() )
		    (*it).vendor.setSize( r.size() );
		if ( r.topLeft() != (*it).placed.topLeft() )
		    (*it).vendor.moveTopLeft( r.topLeft() );
		if ( r != (*it).placed )
		    place( *it );
		break;
	    }
	return FALSE;
    }

private:
    struct Child {
	QGuardedPtr<QWidget> w;
	QRect vendor, placed;
    };

    void collect()
    {
	QObjectListIt it( *m_w->children() );
	for ( QObject *o; ( o = it.current() ); ++it ) {
	    if ( !o->isWidgetType() || ( (QWidget *)o )->isTopLevel() )
		continue;
	    QValueList<Child>::Iterator c;
	    for ( c = m_children.begin(); c != m_children.end(); ++c )
		if ( (QWidget *)(*c).w == o )
		    break;
	    if ( c != m_children.end() )
		continue;
	    Child n;
	    n.w = (QWidget *)o;
	    n.vendor = n.placed = n.w->geometry();
	    m_children.append( n );
	    o->installEventFilter( this );
	}
    }

    int x( int v ) const
    {
	const int w = m_w->width();
	return v >= 230 ? w - 320 + v : v >= 135 && v <= 175 ? w / 2 - 160 + v : v;
    }
    int y( int v ) const { return v >= 186 ? m_w->height() - 214 + v : v; }

    void place( Child &c )
    {
	if ( !c.w )
	    return;
	QRect r = c.vendor;
	const QSize s = m_w->size();
	if ( s != m_base && s != QSize( 320, 214 ) ) {
	    const int l = x( r.left() ), t = y( r.top() );
	    r = QRect( l, t, QMAX( x( r.right() + 1 ) - l, 0 ), QMAX( y( r.bottom() + 1 ) - t, 0 ) );
	}
	c.placed = r;
	if ( c.w->geometry() == r )
	    return;
	m_placing = TRUE;
	c.w->setMinimumSize( 0, 0 );    // the vendor's setFixedSize
	c.w->setMaximumSize( QWIDGETSIZE_MAX, QWIDGETSIZE_MAX );
	c.w->setGeometry( r );
	m_placing = FALSE;
    }

    QSize m_base;                       // the vendor's size
    bool m_placing;
    bool m_new;
    QValueList<Child> m_children;
};

/* On the application: a page is ready when it is first shown, or gets its
 * size then. */
class NoahPageMaker : public QObject
{
public:
    NoahPageMaker() : QObject( qApp ) { qApp->installEventFilter( this ); }

protected:
    bool eventFilter( QObject *o, QEvent *e )
    {
	if ( ( e->type() != QEvent::Show && e->type() != QEvent::Resize )
	     || !o->isWidgetType() || !( (QWidget *)o )->isTopLevel() )
	    return FALSE;
	QWidget *w = (QWidget *)o;
	const bool show = e->type() == QEvent::Show;
	NoahAutoPage *p = 0;
	if ( ( show || w->isVisible() ) && NoahAutoPage::isPage( w ) ) {
	    m_pages.append( Page( w, p = new NoahAutoPage( w ) ) );
	    if ( !show )
		p->shownLater();
	} else if ( show ) {
	    for ( QValueList<Page>::Iterator it = m_pages.begin(); it != m_pages.end(); ++it )
		if ( (QWidget *)(*it).w == w )
		    p = (*it).p;
	}
	if ( p && show )
	    p->shown();
	return FALSE;
    }

private:
    struct Page {
	Page() : p( 0 ) {}
	Page( QWidget *a, NoahAutoPage *b ) : w( a ), p( b ) {}
	QGuardedPtr<QWidget> w;
	NoahAutoPage *p;                // w's child
    };
    QValueList<Page> m_pages;
};
#endif

static void init()
{
    noahReturnIsEnter = TRUE;
#ifdef NOAH_HOST_RESIZE
    new NoahPageMaker;
#endif
}

static bool set = ( noahAppInit = init, TRUE );
