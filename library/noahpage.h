/* noahpage.h - the dictionary apps' full-screen pages laid out for any
 * size, for host-native builds (noah-qws; -DNOAH_HOST_RESIZE).
 *
 * A page is a vendor window of the whole screen below the title bar
 * (320x214) with a few text views and lists at fixed places.  A NoahPage
 * made at the end of the window's constructor places them at each resize,
 * by edges measured from the window's:
 *
 *   NoahPage *p = new NoahPage( this );
 *   p->add( m_input, 0, 0, NoahPage::End, 30 );
 *   p->add( m_view, 0, 30, NoahPage::End, NoahPage::End - 20 );
 *
 * A page opened from a larger one opens at its size.  What else follows
 * the size (rows of a list) goes to the window's own resize event, which
 * comes after.
 *
 * Without NOAH_HOST_RESIZE (the device build) nothing here is compiled. */
#ifndef NOAHPAGE_H
#define NOAHPAGE_H

#ifdef NOAH_HOST_RESIZE
#include <qtextcodec.h>
#include <qwidget.h>
#include <qapplication.h>
#include <qlistbox.h>
#include <qvaluelist.h>
#include <qguardedptr.h>

/* The page that w is in or was opened from (popups are narrower). */
inline QWidget *noahPageOf( const QWidget *w )
{
    if ( !w )
	w = qApp->activeWindow() ? qApp->activeWindow() : qApp->mainWidget();
    if ( !w )
	return 0;
    QWidget *t = w->topLevelWidget();
    while ( t->width() < 300 && t->parentWidget() )
	t = t->parentWidget()->topLevelWidget();
    return t;
}

/* Where the page t's contents are, the vendor's (0, 26) with any frame
 * while the page is at its place on the device. */
inline QPoint noahPageOrigin( const QWidget *t )
{
    const QPoint o = t->mapToGlobal( QPoint( 0, 0 ) );
    if ( QABS( o.x() ) <= 2 && QABS( o.y() - 26 ) <= 2 )
	return QPoint( 0, 26 );
    return o;
}

/* Where a popup goes that the vendor opens at (x, y) of the screen, over a
 * page of any place and size: the page's extra room is shared to both
 * sides. */
inline QPoint noahPopupPos( const QWidget *w, int x, int y )
{
    const QWidget *t = noahPageOf( w );
    if ( !t )
	return QPoint( x, y );
    return noahPageOrigin( t ) + QPoint( x + ( t->width() - 320 ) / 2,
					 y - 26 + ( t->height() - 214 ) / 2 );
}

inline QRect noahPopupRect( const QWidget *w, const QRect &r )
{
    return QRect( noahPopupPos( w, r.x(), r.y() ), r.size() );
}

/* The place of a word popup of size (pw, room with its title) for a click
 * at pos: below it if there is room, else 121 above, as the vendor's; at
 * x on a page of the device's width, else near the click. */
inline QPoint noahWordPopupPos( const QWidget *w, const QPoint &pos, int x, int pw, int room )
{
    const QWidget *t = noahPageOf( w );
    if ( !t )
	return QPoint( x, pos.y() + 12 );
    const QPoint o = noahPageOrigin( t );
    int px = QMIN( pos.x() - o.x() - pw / 2, t->width() - x - pw );
    int y = pos.y() + 12;
    if ( o.y() + t->height() - y < room )
	y = QMAX( pos.y() - 121, o.y() - 26 );
    return QPoint( o.x() + QMAX( px, x ), y );
}

/* The rows that fit into a page's word list, the vendor's 8 at the
 * device's size (the engines' buffers have room for NOAH_ROWS_MAX). */
#define NOAH_ROWS_MAX 64
inline int noahListRows( const QListBox *list )
{
    const QWidget *t = list->topLevelWidget();
    if ( t->width() <= 324 && t->height() >= 205 && t->height() <= 245 )
	return 8;
    const int h = list->count() ? list->itemHeight( 0 ) : 0;
    return QMIN( QMAX( ( list->height() - 15 ) / ( h > 0 ? h : 21 ), 1 ), NOAH_ROWS_MAX );
}

/* In the resize event: whether the list needs refilling (fewer than 8 are
 * all there are). */
inline bool noahRowsChanged( const QListBox *list )
{
    const int n = noahListRows( list ), have = list->count();
    return have && have != n && !( have < 8 && n > have );
}

/* showMaximized() for a page: one opened from a larger page keeps the size
 * NoahPage gave it. */
inline void noahShowPage( QWidget *w )
{
    if ( w->width() > 320 || w->height() > 214 )
	w->show();
    else
	w->showMaximized();
}

extern bool noah_qws_host_resizing;     /* libqte */

/* Keeps a page as large as the host, or the page it was opened from, made
 * it: the apps set the device's size again (setFixedSize, showMaximized).
 *
 * The object's name is the mark for libqte's fallback layout to leave the
 * window alone (NOAH_QWS_OWN_LAYOUT). */
class NoahPageSize : public QObject
{
public:
    /* min: how small the host may make it */
    NoahPageSize( QWidget *w, const QSize &min = QSize( 320, 160 ) )
	: QObject( w, "noah-qws-own-layout" ), m_w( w ), m_min( min )
    {
	w->installEventFilter( this );
    }

    /* Opened from page from: at its size, if that is not the device's. */
    void openFrom( const QWidget *from )
    {
	if ( !from || from == m_w || ( from->width() <= 324 && from->height() <= 245 ) )
	    return;
	m_large = QSize( QMAX( from->width(), 320 ), QMAX( from->height(), 160 ) );
	enlarge();
    }

protected:
    /* At a resize event: FALSE if the app made it. */
    bool resized()
    {
	if ( noah_qws_host_resizing ) {
	    m_w->setMinimumSize( m_min );
	    m_large = m_w->width() > 324 || m_w->height() > 245 ? m_w->size() : QSize();
	    return TRUE;
	}
	if ( m_large.isValid() && m_w->size() != m_large )
	    startTimer( 0 );
	return m_large.isValid();
    }

    void timerEvent( QTimerEvent * )
    {
	killTimers();
	if ( m_large.isValid() )
	    enlarge();
    }

    QWidget *m_w;

private:
    void enlarge()
    {
	m_w->setMinimumSize( 0, 0 );
	m_w->setMaximumSize( QWIDGETSIZE_MAX, QWIDGETSIZE_MAX );
	m_w->resize( m_large );
    }

    QSize m_min;
    QSize m_large;                      // unset: the device's size
};

class NoahPage : public NoahPageSize
{
public:
    /* an edge: n from the left or top; End - n from the right or bottom;
       Mid + n from the middle */
    enum { End = 100000, Mid = 200000 };

    NoahPage( QWidget *w, const QSize &min = QSize( 320, 160 ) )
	: NoahPageSize( w, min )
    {
	if ( w->parentWidget() )
	    openFrom( noahPageOf( w->parentWidget() ) );
    }

    void add( QWidget *c, int l, int t, int r, int b )
    {
	Child n;
	n.w = c;
	n.l = l; n.t = t; n.r = r; n.b = b;
	m_children.append( n );
	if ( m_w->isVisible() )		// shown by its constructor
	    place( n );
    }

protected:
    bool eventFilter( QObject *o, QEvent *e )
    {
	if ( o == m_w && e->type() == QEvent::Resize )
	    layout();
	return FALSE;
    }

private:
    struct Child {
	QGuardedPtr<QWidget> w;
	int l, t, r, b;
    };

    static int at( int edge, int size )
    {
	if ( edge > ( End + Mid ) / 2 )
	    return size / 2 + edge - Mid;
	return edge > End / 2 ? size + edge - End : edge;
    }

    void place( const Child &n )
    {
	QWidget *c = n.w;
	const int l = at( n.l, m_w->width() ), t = at( n.t, m_w->height() );
	c->setMinimumSize( 0, 0 );      // the vendor's setFixedSize
	c->setMaximumSize( QWIDGETSIZE_MAX, QWIDGETSIZE_MAX );
	c->setGeometry( l, t, at( n.r, m_w->width() ) - l, at( n.b, m_w->height() ) - t );
    }

    void layout()
    {
	resized();
	QValueList<Child>::Iterator it;
	for ( it = m_children.begin(); it != m_children.end(); ++it )
	    if ( (*it).w )
		place( *it );
    }

    QValueList<Child> m_children;
};

#endif /* NOAH_HOST_RESIZE */
/* Some vendor strings hold GBK bytes, one per QChar: the text itself. */
inline QString noahFromGbk( const QString &s )
{
    bool bytes = false;
    for ( uint i = 0; i < s.length(); i++ ) {
	if ( s[(int)i].unicode() > 0xff )
	    return s;
	if ( s[(int)i].unicode() > 0x7f )
	    bytes = true;
    }
    QTextCodec *gbk = bytes ? QTextCodec::codecForName( "GBK" ) : 0;
    return gbk ? gbk->toUnicode( s.latin1() ) : s;
}

#endif /* NOAHPAGE_H */
