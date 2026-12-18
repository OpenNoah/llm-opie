/*
 * NMTagButton -- see nmtagbutton.h.
 */
#include "nmtagbutton.h"

#include <qpainter.h>
#include <qevent.h>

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
    if ( !pixmap.isNull() ) {
        if ( tag == 0 ) {
            p.drawPixmap( 0, 0, pixmap, 0, 0, -1, -1 );
        } else if ( tag == 1 ) {
            // RE: the clicked picture is drawn at (1,1); the normal picture stands in when
            // the clicked picture is empty.  VERIFIED identical 2026-12-15 (fix pass round
            // 2d): the vendor (0x488dc, 364 B vs our 348 B) keeps a separate drawPixmap
            // setup block per sub-path (3 blocks: tag==0, tag==1-with-null-clk,
            // tag==1-with-clk) while our compiler merges the two tag==1 blocks through one
            // -1 block; the vendor's `lw data->w` + `bnez` at 0x489b4/0x489b8 feeds only
            // the branch — its delay slot `li v0,-1` (0x489bc) always executes, so BOTH
            // vendor sub-paths draw (1,1,pm,0,0,-1,-1) exactly like ours.  The outer
            // isNull guard is the vendor-patched inline (!data || data->w == 0,
            // qpixmap.h:234) — the same two-level check on both sides; begin() gets
            // this+0x24 (the QPaintDevice subobject) on both sides.
            const QPixmap *pm = &clkPixmap;
            if ( clkPixmap.isNull() )
                pm = &pixmap;
            p.drawPixmap( 1, 1, *pm, 0, 0, -1, -1 );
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
