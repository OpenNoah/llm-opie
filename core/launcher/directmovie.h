/**********************************************************************
** DirectMovie — np1000 splash GIF blitter. RECONSTRUCTED from the
** vendor qpe binary (stripped; np1501 RE, 06-opie.md add60). The
** vendor source does not exist in-tree; this is rebuilt from the
** disassembly.
**
** Vendor symbol evidence: EVERY DirectMovie method is WEAK (W) in the
** vendor dynsym (end @0x4576ec, setLooping @0x4576f4, setFramePeriod
** @0x4576fc, D0 @0x45779c, D1 @0x45784c, splashsig @0x4576d0,
** changed @0x457c84, setSize @0x457ca0, frameDone(QPoint,QRect)
** @0x457b48, frameDone() @0x457d08), the vtable is V @0x4cfa48 and
** `killed` is B @0x4d38f4 — i.e. the whole class was defined INLINE
** IN A HEADER in the vendor build (no ctor symbols at all: the ctor
** was inlined into SplashScreen::splash's child path @0x4580dc).
** This file reproduces that: header-only, all-inline definitions.
**
** Used exclusively by SplashScreen::splash()'s forked child process
** as the QImageConsumer for the progress.gif decoder.
**********************************************************************/
#ifndef DIRECTMOVIE_H
#define DIRECTMOVIE_H

#include <qasyncimageio.h>
#include <qimage.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpoint.h>
#include <qrect.h>
#include <qsize.h>

#include <stdlib.h>    // exit()
#include <sys/time.h>  // struct timeval / gettimeofday
#include <unistd.h>    // usleep

class DirectMovie : public QImageConsumer
{
public:
    // Vendor ctor (inlined @0x4580dc-0x458104, no standalone symbol):
    // stores ONLY vptr, m_rect = QRect() (coords 0,0,-1,-1 -- the stores
    // at 0x4580e4/0x4580f4 are x2 = y2 = -1; ours had QRect(0,0,-1,-1),
    // i.e. WIDTH -1, which stored -2; fixed 2026-12-18), m_w, m_h, m_dx=0, m_dy=0,
    // m_looping=0, m_framePeriod=0. VENDOR QUIRK: decoder/pixmap/
    // pixmapFlag/scaleExitFlag/painter/deadline are NOT initialized —
    // splash() assigns painter/pixmap/decoder right after construction
    // and the flags are read before their first write (uninitialized
    // reads; reproduced as-is).
    // One argument, the splash widget: the painter is made here (the vendor
    // tests the widget for 0 when it converts it to a QPaintDevice, which the
    // compiler leaves out for a plain "this" in splash()).
    DirectMovie( QWidget *w )
        : m_rect(),
          m_size( w->width(), w->height() ),
          m_dx( 0 ), m_dy( 0 ),
          m_looping( 0 ), m_framePeriod( 0 )
    { painter = new QPainter( w ); }

    // Vendor D1 @0x45784c / D0 @0x45779c: delete painter (@0x38) and
    // pixmap (@0x18, via its virtual D0). VENDOR QUIRK: decoder (@0x14)
    // is NOT deleted — leaked on every splash exit.
    virtual ~DirectMovie()
    {
        delete painter;
        delete pixmap;
    }

    // --- QImageConsumer interface (vtable slot order per qasyncimageio.h;
    // vendor vtable @0x4cfa48: end, changed, frameDone(), frameDone(QPoint,
    // QRect), setLooping, setFramePeriod, setSize, D1, D0) ---

    void end( ) { }

    // Vendor @0x457c84: tail call QRect::operator|=(this+4, &r) — the
    // changed region accumulates by union.
    void changed( const QRect& r ) { m_rect |= r; }

    // Vendor @0x457d08. Note both setSize() calls below compile to
    // VIRTUAL dispatch (vtable[6]) in the vendor — a plain member call
    // on `this` — reproduced naturally.
    void frameDone( )
    {
        if ( m_dx == -1 )
            setSize( decoder->image().width(), decoder->image().height() );

        if ( scaleExitFlag ) {
            // Vendor: smoothScale into a stack QImage temporary, draw it
            // fullscreen, ~QImage the temporary, then exit(0). drawImage
            // takes const QImage& so the temporary binds directly.
            painter->drawImage( 0, 0, decoder->image().smoothScale( m_size.width(), m_size.height() ),
                                0, 0, -1, -1 );
            exit( 0 );
        }

        // Vendor bounds gate: slt(x2,x1)/slt(y2,y1) skip = !isEmpty()
        // (qrect.h: isEmpty = x1 > x2 || y1 > y2).
        if ( !m_rect.isEmpty( ) ) {
            QPoint pos = m_rect.topLeft( );
            if ( pixmapFlag ) {
                painter->drawPixmap( 0, 0, *pixmap, 0, 0, -1, -1 );
                pixmapFlag = 0;
            }
            // (Qt2 QRect keeps x1/y1 PRIVATE — left()/top() are the inline
            // member reads; the vendor reads the members directly.)
            painter->drawImage( m_dx + pos.x(), m_dy + pos.y(),
                                decoder->image( ),
                                m_rect.left( ), m_rect.top( ),
                                m_rect.width( ), m_rect.height( ) );
        }

        // Frame pacing (vendor @0x457dc0-0x457e3c): compute the remaining
        // time against the OLD deadline, advance the deadline, then sleep.
        // The vendor stores the deadline fields BEFORE the usleep call and
        // the blez branch — the source order below reproduces that.
        struct timeval now;
        gettimeofday( &now, 0 );
        long remain = m_framePeriod * 1000
                    - ( ( now.tv_sec  - deadline.tv_sec ) * 1000000
                      + ( now.tv_usec - deadline.tv_usec ) );
        deadline.tv_sec  += m_framePeriod / 1000;
        deadline.tv_usec += ( m_framePeriod % 1000 ) * 1000;
        if ( remain > 0 )
            usleep( remain );
    }

    // Vendor @0x457b48: same m_dx==-1 sizing, then — UNLIKE frameDone() —
    // draws when !scaleExitFlag (blitting the changed region at the
    // movie offset), then tail-calls frameDone() through vtable[2].
    void frameDone( const QPoint& pos, const QRect& rect )
    {
        if ( m_dx == -1 )
            setSize( decoder->image().width(), decoder->image().height() );

        if ( !scaleExitFlag ) {
            if ( pixmapFlag ) {
                painter->drawPixmap( 0, 0, *pixmap, 0, 0, -1, -1 );
                pixmapFlag = 0;
            }
            painter->drawImage( m_dx + pos.x( ), m_dy + pos.y( ),
                                decoder->image( ),
                                rect.left( ), rect.top( ),
                                rect.width( ), rect.height( ) );
        }

        frameDone( );
    }

    void setLooping( int n ) { m_looping = n; }

    void setFramePeriod( int p ) { m_framePeriod = p; }

    // Vendor @0x457ca0: byte stores (sb) to @0x34/@0x35; m_dy is the
    // CONSTANT 214 (0xd6); m_dx centers horizontally ((width-w)/2, signed
    // div-by-2 via the vendor's sign-correcting shift pair).
    void setSize( int w, int h )
    {
        pixmapFlag    = m_size != QSize( w, h );
        scaleExitFlag = ( w >  m_size.width() || h >  m_size.height() );
        m_dx = ( m_size.width() - w ) / 2;
        m_dy = 214;
    }

    // Vendor @0x4576d0: the SIGTERM handler installed by splash() on the
    // child (signal(15, splashsig)) — argument ignored, sets killed.
    static void splashsig( int ) { killed = 1; }

    static int killed;

    // PUBLIC members — the vendor has no setters for these; splash()
    // assigns painter/pixmap/decoder directly and frameDone reads them.
    // Vendor layout (CONFIRMED against the stack-object init @0x4580dc
    // and every method's offsets; sizeof = 0x44):
    QRect          m_rect;        // @0x04 changed region (union-accumulated)
    QImageDecoder* decoder;       // @0x14 (NOT initialized by the ctor)
    QPixmap*       pixmap;        // @0x18 boot.png (NOT initialized by ctor)
    // QSize, not two ints (2026-12-22): setSize addresses both through one
    // base register (this+0x1c, then +0/+4), as for a QSize member
    QSize          m_size;        // @0x1C/0x20 widget width/height
    int            m_dx;          // @0x24 draw offset x (-1 = size on first frame)
    int            m_dy;          // @0x28 draw offset y (constant 214)
    int            m_looping;     // @0x2C (-1 = stop after first play; 0 = forever)
    int            m_framePeriod; // @0x30 ms per frame
    // bool, not uchar (2026-12-22): the vendor does not reload m_size after
    // these stores, so they are not char-typed (char aliases everything)
    bool           pixmapFlag;    // @0x34 boot-pixmap redraw pending (UNINITIALIZED at ctor)
    bool           scaleExitFlag; // @0x35 smoothScale+exit mode (UNINITIALIZED at ctor)
    QPainter*      painter;       // @0x38 (assigned by splash(); NOT initialized by ctor)
    struct timeval deadline;      // @0x3C/0x40 frame-pacing deadline (UNINITIALIZED at ctor)
};

// Vendor: B @0x4d38f4 (mangled _ZN11DirectMovie6killedE) — tentative/
// COMMON definition, zero-initialized .bss. splashscreen.h is included
// by exactly one TU (main.cpp), so the header definition is safe.
int DirectMovie::killed;

#endif // DIRECTMOVIE_H
