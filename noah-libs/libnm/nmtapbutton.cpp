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
    m_data->mask = 0;
    m_data->pressed = 0;
    m_data->pixOn = 0;
    m_data->pixOff = 0;
    m_data->shape = 0;
    setWFlags( WRepaintNoErase );
    setFocusPolicy( StrongFocus );
    setAutoMask( TRUE );
}

void NMTapButton::setAlignment( int align )
{
    m_data->align = align;
}

int NMTapButton::shape()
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

void NMTapButton::drawButtonLabel( QPainter *p )
{
    style().drawPushButtonLabel( this, p );
}

void NMTapButton::focusInEvent( QFocusEvent *e )
{
    if ( m_data->pixOn && !m_data->pixOn->isNull() )
        setBackgroundPixmap( *m_data->pixOn );
    // Audit 2026-12-15 (libnm 1): the vendor calls QPushButton::focusInEvent,
    // not QButton:: (same as NMPushButton).
    QPushButton::focusInEvent( e );
    emit focusIn();
}

void NMTapButton::focusOutEvent( QFocusEvent *e )
{
    if ( m_data->pixOff && !m_data->pixOff->isNull() && !isOn() )
        setBackgroundPixmap( *m_data->pixOff );
    // Audit 2026-12-15 (libnm 1): the vendor calls QPushButton::focusOutEvent,
    // not QButton:: (same as NMPushButton).
    QPushButton::focusOutEvent( e );
    emit focusOut();
}

void NMTapButton::setSelected( bool on )
{
    if ( toggleType() == SingleShot )
        setToggleType( Toggle );
    setOn( on );

    if ( on ) {
        if ( m_data->pixOn && !m_data->pixOn->isNull() )
            setBackgroundPixmap( *m_data->pixOn );
    } else {
        if ( m_data->pixOff && !m_data->pixOff->isNull() )
            setBackgroundPixmap( *m_data->pixOff );
    }
}

void NMTapButton::setFocusPixmap( const QPixmap &on, const QPixmap &off )
{
    if ( on.isNull() )
        return;
    if ( off.isNull() ) {
        setBackgroundPixmap( on );
        return;
    }
    m_data->mask = 1;
    if ( m_data->pixOn )
        delete m_data->pixOn;
    if ( m_data->pixOff )
        delete m_data->pixOff;
    m_data->pixOn = new QPixmap( on );
    m_data->pixOff = new QPixmap( off );

    // As NMPushButton: the "on" test first, then the "off" test (hasFocus() is called again).
    if ( ( isOn() || hasFocus() ) && !m_data->pixOn->isNull() )
        setBackgroundPixmap( *m_data->pixOn );
    else if ( !isOn() && !hasFocus() && !m_data->pixOff->isNull() )
        setBackgroundPixmap( *m_data->pixOff );
}

void NMTapButton::setFocusImage( QPixmap &on, QPixmap &off )
{
    setFocusPixmap( on, off );
}

void NMTapButton::setShape( int shape )
{
    m_data->shape = shape;
    if ( shape == 0 )
        return;
    resize( width(), 31 );
}

void NMTapButton::mousePressEvent( QMouseEvent *e )
{
    if ( e->button() != LeftButton )
        return;
    if ( !isFlat() && !m_data->pressed )
        move( x() + 1, y() + 1 );
    m_data->pressed = TRUE;
    QButton::mousePressEvent( e );
}

void NMTapButton::setBackgroundPixmap( const QPixmap &pm )
{
    if ( pm.isNull() )
        return;
    QPalette pal( palette() );
    pal.setBrush( QColorGroup::Button, QBrush( gray, pm ) );
    setPalette( pal );
    if ( pm.mask() )
        setMask( *pm.mask() );
}

void NMTapButton::mouseReleaseEvent( QMouseEvent *e )
{
    if ( e->button() != LeftButton )
        return;
    if ( !isFlat() && m_data->pressed )
        move( x() - 1, y() - 1 );
    m_data->pressed = FALSE;
    QButton::mouseReleaseEvent( e );
}

void NMTapButton::setEnabled( bool enable )
{
    if ( isEnabled() != enable ) {
        QWidget::setEnabled( enable );
        if ( !isEnabled() ) {
            // As NMPushButton: reads the active group (QPalData +20), not normal().
            QPalette pal( palette() );
            QPixmap *pix = pal.active().brush( QColorGroup::Button ).pixmap();
            if ( pix ) {
                if ( pal.active().brush( QColorGroup::Button ) ==
                     pal.disabled().brush( QColorGroup::Button ) ) {
                    QPixmap *dis = new QPixmap( *pix );
                    QImage img = dis->convertToImage();
                    dis->convertFromImage( img, QPixmap::Auto );   // vendor: the ColorMode overload
                    pal.setBrush( QPalette::Disabled, QColorGroup::Button, QBrush( white, *dis ) );
                    setPalette( pal );
                    delete dis;
                }
            }
        } else {
            if ( ( isOn() || hasFocus() ) && m_data->pixOn && !m_data->pixOn->isNull() )
                setBackgroundPixmap( *m_data->pixOn );
            else if ( !isOn() && !hasFocus() && m_data->pixOff && !m_data->pixOff->isNull() )
                setBackgroundPixmap( *m_data->pixOff );
        }
    }
}

void NMTapButton::drawButton( QPainter *p )
{
    QImage image;
    if ( isOn() )
        image = Resource::loadImage( "public/control/lefttap_bt1.png" );
    else
        image = Resource::loadImage( "public/control/lefttap_bt0.png" );

    if ( image.width() != width() || image.height() != height() )
        image = image.smoothScale( width(), height() );

    p->drawImage( 0, 0, image );
    if ( isOn() ) {
        p->drawText( 0, 0, width(), height(), AlignCenter, text() );
    } else {
        // RE: the label is shifted right by 26/92 of the width in the off state.
        QRect r = rect();
        r.setLeft( r.width() * 26 / 92 );
        p->drawText( r, AlignCenter, text() );
    }
}

#include "nmtapbutton.moc"
