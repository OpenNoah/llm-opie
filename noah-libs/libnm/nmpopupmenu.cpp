/*
 * NMPopupMenu -- see nmpopupmenu.h.
 *
 * RE: the state block (+0xf4, 0x1c bytes) as the vendor fills it in the constructor:
 *   [0] int   display count (-1 = all, otherwise 0..9)
 *   [1] int   item count
 *   [2] bool  constructor flag (the bool argument)  (+0x8)
 *   [9] bool  numbering switch                       (+0x9)
 */
// drawContents writes QMenuItem::text_data directly, as the vendor does (a plain string store,
// no changeItem() side effects). text_data is private, so qmenudata.h is opened up here only;
// the access change does not alter the class layout. Its dependencies are included first so
// that only qmenudata.h is affected.
#include <qglobal.h>
#include <qwidget.h>
#include <qiconset.h>
#include <qsignal.h>
#define INCLUDE_MENUITEM_DEF
#define private public
#include <qmenudata.h>
#undef private
#include "nmpopupmenu.h"
#include "nmstyle.h"

#include <qpainter.h>
#include <qpalette.h>
#include <qbrush.h>
#include <qcolor.h>
#include <qstyle.h>
#include <qapplication.h>
#include <qevent.h>

struct NMPopupMenuData
{
    int displayCount;   // +0x00
    int itemCount;      // +0x04
    bool flag;          // +0x08
    bool numbering;     // +0x09
    int reserved[2];    // +0x0c..+0x13 (not reconstructed)
    int pad;            // +0x14..+0x17
    int pad2;           // +0x18..+0x1b
};

NMPopupMenu::NMPopupMenu( QWidget *parent, const char *name, bool flag )
    : QPopupMenu( parent, name )
{
    m_data = new NMPopupMenuData;
    m_data->flag = flag;
    m_data->displayCount = -1;
    m_data->itemCount = 0;
    m_data->numbering = FALSE;

    setImage( QString(), QString() );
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
        m_data->displayCount = 9;
    else if ( count < 0 )
        m_data->displayCount = -1;
    else
        m_data->displayCount = count;
}

void NMPopupMenu::setImage( const QString &, const QString & )
{
    QPalette pal( palette() );
    QBrush brush( black, SolidPattern );
    pal.setBrush( QColorGroup::HighlightedText, brush );
    setPalette( pal );
    setBackgroundMode( PaletteBase );
}

void NMPopupMenu::resetStyle()
{
    setImage( QString::null, QString::null );
}

void NMPopupMenu::popup( const QPoint &pos, int index )
{
    if ( !m_data->flag )
        qApp->type();
    QPopupMenu::popup( pos, index );
}

void NMPopupMenu::polish()
{
    QPopupMenu::polish();
}

void NMPopupMenu::exec( const QPoint &pos, int index )
{
    if ( !m_data->flag )
        qApp->type();
    QPopupMenu::exec( pos, index );
}

QRect NMPopupMenu::contentsRect() const
{
    QRect r = QPopupMenu::contentsRect();
    r.setRect( r.left(), r.top(), r.width(), r.height() );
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

int NMPopupMenu::dispHeight()
{
    // RE: the visible height from the display count; approximate.
    int h = height();
    if ( m_data->displayCount >= 0 && m_data->displayCount < m_data->itemCount )
        h = h * m_data->displayCount / m_data->itemCount;
    return h;
}

void NMPopupMenu::adjustMenuString()
{
    // RE: approximate; numbers the items when the numbering switch is on.
    if ( m_data->numbering )
        update();
}

void NMPopupMenu::keyReleaseEvent( QKeyEvent *e )
{
    int k = e->key();
    if ( k == 0x1000 || k == 0x1030 || k == 0x1037 || k == 0x1003 || k == 0x1055 )
        return;
    QPopupMenu::keyReleaseEvent( e );
}

void NMPopupMenu::keyPressEvent( QKeyEvent *e )
{
    int k = e->key();
    if ( k == 0x1000 || k == 0x1030 || k == 0x1037 || k == 0x1003 || k == 0x1055 ) {
        close( FALSE );
        return;
    }
    // RE open item: the digit keys 0x31..0x39 select the numbered items; approximate.
    if ( !m_data->numbering || k < 0x31 || k > 0x39 ) {
        QPopupMenu::keyPressEvent( e );
        return;
    }
    QPopupMenu::keyPressEvent( e );
}

void NMPopupMenu::drawFrame( QPainter *p )
{
    if ( ( *(uint *)( (char *)this + 0xac ) & 0xf ) == 7 ) {
        QRect fr = frameRect();
        style().drawPopupPanel( p, fr.left(), fr.top(), fr.width(), fr.height(),
                                colorGroup(), *(short *)( (char *)this + 0xb0 ), 0 );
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
            mi->text_data = num;
            i++;
            if ( m_data->displayCount != -1 && i >= m_data->displayCount )
                break;
        }
    }
    QPopupMenu::drawContents( p );
}

#include "nmpopupmenu.moc"
