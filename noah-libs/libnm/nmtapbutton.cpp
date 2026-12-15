/*
 * NMTapButton -- see nmtapbutton.h. Same state block and event code as NMPushButton; the
 * drawing uses the left-tab images and shifts the label while the button is off.
 */
#include "nmtapbutton.h"

#include <qpainter.h>
#include <qimage.h>
#include <qpixmap.h>
#include <qbrush.h>
#include <qpalette.h>
#include <qcolor.h>
#include <qevent.h>
#include <qstyle.h>
#include <qtopia/resource.h>

// State block at +0xb0 (20 bytes). RE: field offsets from the vendor's stores.
struct NMTapButtonData
{
    QPixmap *pixOn;     // +0x00: focus/on pixmap (setFocusPixmap, focusInEvent)
    QPixmap *pixOff;    // +0x04: off pixmap
    int align;          // +0x08: text alignment (AlignCenter)
    bool pressed;       // +0x0c: pressed state (mouse press on a non-flat button)
    bool mask;          // +0x0d: mask in use (setMask / setFocusPixmap set, clearMask clears)
    int shape;          // +0x10: shape (setShape)
};

NMTapButton::NMTapButton( QWidget *parent, const char *name, int type )
    : QPushButton( parent, name )
{
    m_type = type;
    init();
}

NMTapButton::NMTapButton( const QString &text, QWidget *parent, const char *name, int type )
    : QPushButton( parent, name )
{
    m_type = type;
    init();
    setText( text );
}

NMTapButton::~NMTapButton()
{
}

void NMTapButton::init()
{
    m_data = new NMTapButtonData;
    m_data->align = AlignCenter;
    m_data->shape = 0;
    m_data->mask = 0;
    m_data->pressed = 0;
    m_data->pixOn = 0;
    m_data->pixOff = 0;
    setWFlags( WRepaintNoErase );
    setFocusPolicy( StrongFocus );
    setToggleButton( TRUE );
}

void NMTapButton::setAlignment( int align )
{
    m_data->align = align;
}

int NMTapButton::shape() const
{
    return m_data->shape;
}

void NMTapButton::setMask( const QRegion &region )
{
    m_data->mask = 1;
    QWidget::setMask( region );
}

void NMTapButton::setMask( const QBitmap &bitmap )
{
    m_data->mask = 1;
    QWidget::setMask( bitmap );
}

void NMTapButton::clearMask()
{
    m_data->mask = 0;
    QWidget::clearMask();
}

void NMTapButton::keyPressEvent( QKeyEvent *e )
{
    QButton::keyPressEvent( e );
}

void NMTapButton::drawButton( QPainter *p )
{
    QImage image;
    if ( state() == Off )
        image = Resource::loadImage( "public/control/lefttap_bt0.png" );
    else
        image = Resource::loadImage( "public/control/lefttap_bt1.png" );

    if ( image.width() != width() || image.height() != height() )
        image = image.smoothScale( width(), height() );

    p->drawImage( 0, 0, image );
    if ( state() == Off ) {
        // RE: the label is shifted right by 26/92 of the width in the off state.
        int x = width() * 0x1a / 0x5c;
        p->drawText( x, 0, width() - x, height(), AlignCenter, text() );
    } else {
        p->drawText( 0, 0, width(), height(), AlignCenter, text() );
    }
}

#include "nmtapbutton.moc"
