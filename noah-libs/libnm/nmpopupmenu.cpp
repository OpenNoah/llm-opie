/*
 * NMPopupMenu -- see nmpopupmenu.h.
 *
 * The state block (+0xf4, 0x1c bytes, operator new; only the first 10 bytes are set):
 *   +0x00 int   display count (-1 = all, otherwise 0..9)
 *   +0x04 int   item count (counted by adjustMenuString)
 *   +0x08 bool  constructor flag (the bool argument; set = no numbering, no qApp->type())
 *   +0x09 bool  numbering switch (set by adjustMenuString)
 *   +0x0c, +0x14: never written, but contentsRect() reads them (vendor bug, reproduced)
 *
 * Item texts are changed with QMenuItem::setText(), an inline plain store of text_data (no
 * changeItem() side effects), as in the vendor.
 */
#define INCLUDE_MENUITEM_DEF
#include <qmenudata.h>
#include "nmpopupmenu.h"
#include "nmstyle.h"

#include <qpainter.h>
#include <qpalette.h>
#include <qbrush.h>
#include <qcolor.h>
#include <qstyle.h>
#include <qapplication.h>
#include <qevent.h>
#include <qregexp.h>

struct NMPopupMenuData
{
    int displayCount;   // +0x00
    int itemCount;      // +0x04
    bool flag;          // +0x08
    bool numbering;     // +0x09
    NMPopupMenuData() : displayCount( -1 ), itemCount( 0 ), numbering( FALSE ) {}
    int top;            // +0x0c: never written; contentsRect() uses it as the y
    int unused10;       // +0x10
    int left;           // +0x14: never written; contentsRect() uses it as the x
    int unused18;       // +0x18
};

NMPopupMenu::NMPopupMenu( QWidget *parent, const char *name, bool flag )
    : QPopupMenu( parent, name )
{
    m_data = new NMPopupMenuData;
    m_data->flag = flag;
#ifndef __mips__
    m_data->left = m_data->top = 0;
#endif

    setImage( "", "" );
    connect( this, SIGNAL( aboutToShow() ), this, SLOT( procAboutToShow() ) );
    connect( this, SIGNAL( aboutToHide() ), this, SLOT( procAboutToHide() ) );
}

NMPopupMenu::~NMPopupMenu()
{
}

void NMPopupMenu::procAboutToShow()
{
}

void NMPopupMenu::procAboutToHide()
{
}

void NMPopupMenu::setBackgroundShape( QColor *, QPixmap * )
{
}

void NMPopupMenu::setDisplayCount( int count )
{
    if ( count > 9 )
        count = 9;
    else if ( count < 0 )
        count = -1;
    m_data->displayCount = count;
}

void NMPopupMenu::setImage( const QString &, const QString & )
{
    QPalette pal( palette() );
    pal.setBrush( QColorGroup::HighlightedText, QBrush( black, SolidPattern ) );
    setPalette( pal );
    setBackgroundMode( PaletteBase );
}

void NMPopupMenu::resetStyle()
{
    setImage( QString::null, QString::null );
}

void NMPopupMenu::popup( const QPoint &pos, int index )
{
    QPoint p = pos;
    if ( !m_data->flag )
        qApp->type();
    QPopupMenu::popup( p, index );
}

void NMPopupMenu::polish()
{
    QPopupMenu::polish();
}

void NMPopupMenu::exec( const QPoint &pos, int index )
{
    QPoint p = pos;
    if ( !m_data->flag )
        qApp->type();
    QPopupMenu::exec( p, index );
}

// Vendor bug, reproduced: the position comes from two private-block words that nothing ever
// writes (uninitialised heap memory); only the size is QFrame::contentsRect()'s.
QRect NMPopupMenu::contentsRect() const
{
    QRect r = QFrame::contentsRect();
    r.setRect( m_data->left, m_data->top, r.width(), r.height() );
    return r;
}

void NMPopupMenu::clearAllItems()
{
    clear();
    m_data->itemCount = 0;
}

// Vendor 0x39c50 (24 B): returns the constant QSize(168, 28) (2026-12-18 review).
QSize NMPopupMenu::sizeHint()
{
    return QSize( 168, 28 );
}

// Vendor 0x20f50 (240 B, decoded 2026-12-18): the menu's mask is the NMStyle popup-panel
// region (NMStyle's own virtual, vtable +0x118, through style()).
void NMPopupMenu::procPolish()
{
    int w = width();
    int h = height();
    QRegion r;
    ( (NMStyle &) style() ).drawPopupPanelMask( r, 0, 0, w, h, TRUE );
    setMask( r );
}

// The display count minus the separators, times the height of item 0, plus twice the line
// width; plus two
// "item -10" heights when the menu has more items than the display count (scroll room).
// Vendor 0x21040.
int NMPopupMenu::dispHeight()
{
    int n = m_data->displayCount;
    QMenuItemListIt it( *mitems );
    QMenuItem *mi;
    while ( ( mi = it.current() ) ) {
        ++it;
        if ( mi->isSeparator() )
            n--;
    }
    int h;
    if ( n < 0 )
        h = 0;
    else
        h = n * itemHeight( 0 ) + lineWidth() * 2;
    if ( m_data->displayCount > 0 && m_data->displayCount < (int)count() )
        h += itemHeight( -10 ) * 2;
    return h;
}

// Prefixes "0 " to every item text that does not already start with a digit or a space and a
// space (the placeholder drawContents() overwrites with the running number), counts the items
// and switches numbering on. Items are left alone when the flag is set or for separators.
// Vendor 0x21610.
void NMPopupMenu::adjustMenuString()
{
    QMenuItemListIt it( *mitems );
    QString str;
    QMenuItem *mi;
    while ( ( mi = it.current() ) ) {
        ++it;
        if ( !m_data->flag && !mi->isSeparator() ) {
            if ( !mi->text().contains( QRegExp( "^[0-9 ] " ) ) ) {
                str = mi->text().insert( 0, "0 " );
                mi->setText( str );
            }
        }
        m_data->itemCount++;
    }
    m_data->numbering = TRUE;
}

void NMPopupMenu::keyReleaseEvent( QKeyEvent *e )
{
    int k = e->key();
    if ( k == 0x1000 || k == 0x1030 || k == 0x1037 || k == 0x1003 || k == 0x1055 )
        return;
    QPopupMenu::keyReleaseEvent( e );
}

// Escape, F1, F8, Backspace and key 0x1055 close the menu. With numbering on (and the flag
// off), digits 1..9 activate the n-th non-separator item, if n is within the display count
// (any n when the count is -1). Vendor 0x20c44.
void NMPopupMenu::keyPressEvent( QKeyEvent *e )
{
    int k = e->key();
    if ( k == 0x1000 || k == 0x1030 || k == 0x1037 || k == 0x1003 || k == 0x1055 ) {
        close( FALSE );
        return;
    }
    if ( m_data->flag || !m_data->numbering || k < '1' || k > '9' ) {
        QPopupMenu::keyPressEvent( e );
        return;
    }
    int n = k - '1';
    if ( n < m_data->displayCount || m_data->displayCount < 0 ) {
        for ( int i = 0; i < (int)count(); i++ ) {
            QMenuItem *mi = mitems->at( i );
            if ( mi && !mi->isSeparator() )
                n--;
            if ( n < 0 ) {
                setActiveItem( i );
                return;
            }
        }
    }
}

void NMPopupMenu::drawFrame( QPainter *p )
{
    if ( frameShape() == PopupPanel ) {
        QRect fr = frameRect();
        style().drawPopupPanel( p, fr.left(), fr.top(), fr.width(), fr.height(),
                                colorGroup(), lineWidth(), 0 );
        return;
    }
    QPopupMenu::drawFrame( p );
}

// Vendor 0x2135c (692 B, decoded 2026-12-18): with the numbering switch on (and the flag
// off), the first character of each non-separator item text is replaced by its running
// number 1, 2, ... for the first displayCount items (all items when displayCount is -1);
// then the normal QPopupMenu drawing. The vendor's `i < 0` skip test can never fire (i starts
// at 0); it is kept literally.
void NMPopupMenu::drawContents( QPainter *p )
{
    if ( !m_data->flag && m_data->numbering ) {
        QMenuItemListIt it( *mitems );
        QString num;
        int i = 0;
        int n = 0;
        QMenuItem *mi;
        while ( ( mi = it.current() ) ) {
            ++it;
            if ( i < 0 ) {
                i++;
                continue;
            }
            if ( mi->isSeparator() )
                continue;
            num.sprintf( "%d", ++n );
            num = mi->text().replace( 0, 1, num );
            mi->setText( num );
            i++;
            if ( m_data->displayCount != -1 && i >= m_data->displayCount )
                break;
        }
    }
    QPopupMenu::drawContents( p );
}
