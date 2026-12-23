/*
 * NMPushButton -- see nmpushbutton.h.
 */
#include "nmpushbutton.h"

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
struct NMPushButtonData
{
    QPixmap *pixOn;     // +0x00: focus/on pixmap (setFocusPixmap, focusInEvent)
    QPixmap *pixOff;    // +0x04: off pixmap
    int align;          // +0x08: text alignment (AlignCenter)
    bool pressed;       // +0x0c: pressed state (mouse press on a non-flat button)
    bool mask;          // +0x0d: mask in use (setMask / setFocusPixmap set, clearMask clears)
    int shape;          // +0x10: shape (setShape)
};

NMPushButton::NMPushButton( QWidget *parent, const char *name, int type )
    : QPushButton( parent, name )
{
    m_type = type;
    init();
}

NMPushButton::NMPushButton( const QString &text, QWidget *parent, const char *name, int type )
    : QPushButton( parent, name )
{
    m_type = type;
    init();
    setText( text );
}

NMPushButton::~NMPushButton()
{
}

void NMPushButton::init()
{
    m_data = new NMPushButtonData;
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

void NMPushButton::setAlignment( int align )
{
    m_data->align = align;
}

int NMPushButton::shape()
{
    return m_data->shape;
}

void NMPushButton::setMask( const QRegion &region )
{
    m_data->mask = 1;
    QWidget::setMask( region );
}

void NMPushButton::setMask( const QBitmap &bitmap )
{
    m_data->mask = 1;
    QWidget::setMask( bitmap );
}

void NMPushButton::clearMask()
{
    m_data->mask = 0;
    QWidget::clearMask();
}

void NMPushButton::keyPressEvent( QKeyEvent *e )
{
    QButton::keyPressEvent( e );
}

void NMPushButton::drawButtonLabel( QPainter *p )
{
    style().drawPushButtonLabel( this, p );
}

void NMPushButton::focusInEvent( QFocusEvent *e )
{
    if ( m_data->pixOn && !m_data->pixOn->isNull() )
        setBackgroundPixmap( *m_data->pixOn );
    // Audit 2026-12-15 (libnm 1): the vendor calls QPushButton::focusInEvent
    // (0x2848c), not QButton:: -- QButton:: skips QPushButton's autoDefault /
    // dialog-default handling.
    QPushButton::focusInEvent( e );
    emit focusIn();
}

void NMPushButton::focusOutEvent( QFocusEvent *e )
{
    if ( m_data->pixOff && !m_data->pixOff->isNull() && !isOn() )
        setBackgroundPixmap( *m_data->pixOff );
    // Audit 2026-12-15 (libnm 1): the vendor calls QPushButton::focusOutEvent
    // (0x28630), not QButton::.
    QPushButton::focusOutEvent( e );
    emit focusOut();
}

void NMPushButton::setSelected( bool on )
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

void NMPushButton::setFocusPixmap( const QPixmap &on, const QPixmap &off )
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

    // Vendor 0x287d8: the "on" test first, then the "off" test (hasFocus() is called again).
    if ( ( isOn() || hasFocus() ) && !m_data->pixOn->isNull() )
        setBackgroundPixmap( *m_data->pixOn );
    else if ( !isOn() && !hasFocus() && !m_data->pixOff->isNull() )
        setBackgroundPixmap( *m_data->pixOff );
}

void NMPushButton::setFocusImage( QPixmap &on, QPixmap &off )
{
    setFocusPixmap( on, off );
}

void NMPushButton::setShape( int shape )
{
    m_data->shape = shape;
    if ( shape == 0 )
        return;
    resize( width(), 31 );
}

void NMPushButton::mousePressEvent( QMouseEvent *e )
{
    if ( e->button() != LeftButton )
        return;
    if ( !isFlat() && !m_data->pressed )
        move( x() + 1, y() + 1 );
    m_data->pressed = TRUE;
    QButton::mousePressEvent( e );
}

void NMPushButton::setBackgroundPixmap( const QPixmap &pm )
{
    if ( pm.isNull() )
        return;
    QPalette pal( palette() );
    pal.setBrush( QColorGroup::Button, QBrush( gray, pm ) );
    setPalette( pal );
    if ( pm.mask() )
        setMask( *pm.mask() );
}

void NMPushButton::mouseReleaseEvent( QMouseEvent *e )
{
    if ( e->button() != LeftButton )
        return;
    if ( !isFlat() && m_data->pressed )
        move( x() - 1, y() - 1 );
    m_data->pressed = FALSE;
    QButton::mouseReleaseEvent( e );
}

void NMPushButton::setEnabled( bool enable )
{
    if ( isEnabled() != enable ) {
        QWidget::setEnabled( enable );
        if ( !isEnabled() ) {
            // Vendor 0x28d68: reads the active group (QPalData +20), not normal().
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

void NMPushButton::drawButton( QPainter *p )
{
    QImage image;
    if ( m_type == 1 ) {
        if ( isEnabled() ) {
            if ( !isDown() )
                image = Resource::loadImage( "public/control/setting_bt0.png" );
            else
                image = Resource::loadImage( "public/control/setting_bt1.png" );
        } else {
            image = Resource::loadImage( "public/control/setting_bt2.png" );
        }
    } else {
        if ( isEnabled() ) {
            if ( !isDown() )
                image = Resource::loadImage( "public/control/ok_bt0.png" );
            else
                image = Resource::loadImage( "public/control/ok_bt1.png" );
        } else {
            image = Resource::loadImage( "public/control/ok_bt2.png" );
        }
    }

    if ( image.width() != width() || image.height() != height() )
        image = image.smoothScale( width(), height() );

    p->drawImage( 0, 0, image );
    QColor white( 0xff, 0xff, 0xff );
    p->setPen( white );
    p->drawText( 0, 0, width(), height(), AlignCenter, text() );
}

#include "nmpushbutton.moc"
