/*
 * NMTagButton -- see nmtagbutton.h.
 */
#include "nmtagbutton.h"

#include <qpainter.h>
#include <qevent.h>
#ifdef NOAH_HOST_RESIZE
#include <qimage.h>

// Host resize (noahresize.h): a button resized with its window shows its
// pictures scaled to it (at the pictures' size, as the vendor).
static QPixmap noahFit( const QPixmap &pm, const QSize &s )
{
    if ( pm.isNull() || pm.size() == s || s.isEmpty() )
        return pm;
    QPixmap r;
    r.convertFromImage( pm.convertToImage().smoothScale( s.width(), s.height() ) );
    return r;
}
#endif

NMTagButton::NMTagButton( const QIconSet &icon, const QPixmap &pixmap, const QPixmap &clkPixmap,
                          const QString &text, QWidget *parent, const char *name )
    : QPushButton( icon, text, parent, name )
{
    setFocusPolicy( NoFocus );
    this->pixmap = pixmap;
    this->clkPixmap = clkPixmap;
    tag = 0;
}

NMTagButton::NMTagButton( const QIconSet &icon, const QString &text, QWidget *parent,
                          const char *name )
    : QPushButton( icon, text, parent, name )
{
    setFocusPolicy( NoFocus );
    tag = 0;
}

NMTagButton::NMTagButton( const QString &text, QWidget *parent, const char *name )
    : QPushButton( text, parent, name )
{
    setFocusPolicy( NoFocus );
    tag = 0;
}

NMTagButton::NMTagButton( QWidget *parent, const char *name )
    : QPushButton( parent, name )
{
    setFocusPolicy( NoFocus );
    tag = 0;
}

NMTagButton::~NMTagButton()
{
}

int NMTagButton::getTag() const
{
    return tag;
}

void NMTagButton::setTag( int t )
{
    tag = t;
}

void NMTagButton::setPixmapData( const QPixmap &p )
{
    pixmap = p;
}

void NMTagButton::setPixmapPath( const QString &path )
{
    pixmap.load( path, 0, QPixmap::Auto );   // vendor: the ColorMode overload
}

void NMTagButton::setClkPixmapData( const QPixmap &p )
{
    clkPixmap = p;
}

void NMTagButton::setClkPixmapPath( const QString &path )
{
    clkPixmap.load( path, 0, QPixmap::Auto );   // vendor: the ColorMode overload
}

void NMTagButton::drawButtonPixmap()
{
    QPainter p;
    p.begin( this );
#ifdef NOAH_HOST_RESIZE
    // vendor-sized buttons are their normal picture's size
    if ( !pixmap.isNull() && size() != pixmap.size() ) {
        if ( tag == 0 )
            p.drawPixmap( 0, 0, noahFit( pixmap, size() ) );
        else if ( tag == 1 )
            p.drawPixmap( 1, 1, noahFit( clkPixmap.isNull() ? pixmap : clkPixmap, size() ) );
        p.end();
        return;
    }
#endif
    if ( !pixmap.isNull() ) {
        if ( tag == 0 ) {
            p.drawPixmap( 0, 0, pixmap, 0, 0, -1, -1 );
        } else if ( tag == 1 ) {
            // The clicked picture at (1,1); the normal picture stands in when it is empty.
            if ( clkPixmap.isNull() )
                p.drawPixmap( 1, 1, pixmap, 0, 0, -1, -1 );
            else
                p.drawPixmap( 1, 1, clkPixmap, 0, 0, -1, -1 );
        }
    }
    p.end();
}

void NMTagButton::mousePressEvent( QMouseEvent *e )
{
    qDebug( "mousePressEvent" );
    // RE: the vendor tests the button word of the event (offset 0x1c), not the state.
    if ( !( e->button() & Qt::LeftButton ) )
        return;
    tag = 1;
    drawButtonPixmap();
    QButton::mousePressEvent( e );
}

void NMTagButton::mouseReleaseEvent( QMouseEvent *e )
{
    qDebug( "mouseReleaseEvent" );
    if ( !( e->button() & Qt::LeftButton ) )
        return;
    tag = 0;
    drawButtonPixmap();
    QButton::mouseReleaseEvent( e );
}

void NMTagButton::paintEvent( QPaintEvent * )
{
    drawButtonPixmap();
}
