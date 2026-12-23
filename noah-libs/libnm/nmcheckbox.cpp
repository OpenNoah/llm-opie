/*
 * NMCheckBox -- see nmcheckbox.h.
 */
#include "nmcheckbox.h"

#include <qpainter.h>
#include <qpixmap.h>
#include <qpalette.h>
#include <qcolor.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qevent.h>
#include <qstyle.h>
#include <qtopia/resource.h>

// State block at +0xac (0x70 bytes). RE: layout from the vendor's stores. The two QRect
// members are default-constructed (0,0,-1,-1), which is the vendor's initial value; a
// "null" rect means "not computed yet" (see labelRect/buttonRect).
struct NMCheckBoxData
{
    int align;          // +0x00: text alignment (AlignCenter)
    int gap;            // +0x04: gap between indicator and label (CheckBoxGap)
    int margin;         // +0x08: margin (3)
    bool reversal;      // +0x0c: label on the left of the indicator
    QRect buttonRect;   // +0x10: cached indicator rect
    QRect labelRect;    // +0x20: cached label rect
    // Four separate members, not an array: the vendor constructs and destroys them with
    // direct (non-virtual) QPixmap calls, unrolled (2026-12-18).
    QPixmap pix0;       // +0x30: focus
    QPixmap pix1;       // +0x40: label/on
    QPixmap pix2;       // +0x50: checked
    QPixmap pix3;       // +0x60: unchecked
};

NMCheckBox::NMCheckBox( const QString &text, QWidget *parent, const char *name )
    : QCheckBox( text, parent, name )
{
    init();
}

NMCheckBox::NMCheckBox( QWidget *parent, const char *name )
    : QCheckBox( parent, name )
{
    init();
}

NMCheckBox::~NMCheckBox()
{
    delete m_data;
}

void NMCheckBox::init()
{
    m_data = new NMCheckBoxData;
    m_data->align = AlignCenter;
    m_data->gap = style().pixelMetric( QStyle::CheckBoxGap );
    m_data->margin = 3;
    m_data->reversal = FALSE;
    setToggleType( Toggle );
    setSizePolicy( QSizePolicy( QSizePolicy::Minimum, QSizePolicy::Fixed ) );
    setFocusPolicy( StrongFocus );
    setBackgroundMode( PaletteBase );
    m_data->pix2 = Resource::loadPixmap( "public/control/checkbox_select" );
    m_data->pix3 = Resource::loadPixmap( "public/control/checkbox_unselect" );

    QPalette pal( palette() );
    pal.setColor( QColorGroup::Foreground, QColor( white ) );
    pal.setColor( QColorGroup::Text, QColor( white ) );
    setPalette( pal );
}

void NMCheckBox::setAlignment( int align )
{
    m_data->align = align;
}

void NMCheckBox::setGap( int gap )
{
    m_data->gap = gap;
}

void NMCheckBox::setMargin( int margin )
{
    m_data->margin = margin;
}

void NMCheckBox::setReversal( bool reversal )
{
    m_data->reversal = reversal;
}

void NMCheckBox::setCheckImage( const QPixmap &checked, const QPixmap &unchecked )
{
    if ( !checked.isNull() )
        m_data->pix2 = checked;
    if ( unchecked.isNull() )
        return;
    m_data->pix3 = unchecked;
}

void NMCheckBox::setImage( const QPixmap &p )
{
    if ( p.isNull() )
        return;
    m_data->pix1 = p;
}

void NMCheckBox::setImage( const QPixmap &a, const QPixmap &b )
{
    if ( !a.isNull() )
        m_data->pix1 = a;
    if ( b.isNull() )
        return;
    m_data->pix0 = b;
}

void NMCheckBox::setImage( const QPixmap &a, const QPixmap &b,
                           const QPixmap &c, const QPixmap &d )
{
    if ( !a.isNull() )
        m_data->pix1 = a;
    if ( !b.isNull() )
        m_data->pix0 = b;
    if ( !c.isNull() )
        m_data->pix2 = c;
    if ( d.isNull() )
        return;
    m_data->pix3 = d;
}

QSize NMCheckBox::sizeHint() const
{
    QSize s = QCheckBox::sizeHint();
    s.setWidth( s.width() + 8 );
    return s;
}

QRect NMCheckBox::labelRect()
{
    NMCheckBoxData *d = m_data;
    if ( d->labelRect.isNull() ) {
        int x;
        if ( !d->reversal )
            x = d->margin + d->pix2.width() + d->gap;
        else
            x = d->margin;

        int w = ( ( width() - d->pix2.width() ) - d->gap ) - d->margin * 2;
        if ( !d->pix0.isNull() && d->pix0.width() < w )
            w = d->pix0.width();

        d->labelRect = QRect( x, 0, w, height() );
    }
    return d->labelRect;
}

QRect NMCheckBox::buttonRect()
{
    // Vendor: m_data is re-read after each call (no cached pointer).
    if ( m_data->buttonRect.isNull() ) {
        QFontMetrics fm = fontMetrics();
        QSize ts = fm.size( 0x200, text() );
        int pw = m_data->pix2.width();
        int ph = m_data->pix2.height();

        int x;
        if ( !m_data->reversal ) {
            x = m_data->margin;
        } else if ( m_data->pix0.isNull() ) {
            x = ( width() - pw ) - m_data->margin;
        } else {
            x = QMIN( m_data->margin + m_data->pix0.width() + m_data->gap,
                      width() - pw - m_data->margin );
        }

        int y = ( ( height() - ts.height() + fm.height() - ph ) ) / 2;
        m_data->buttonRect = QRect( x, y, pw, ph );
    }
    return m_data->buttonRect;
}

void NMCheckBox::slotThemeChanged()
{
}

void NMCheckBox::keyPressEvent( QKeyEvent *e )
{
    switch ( e->key() ) {
    case Key_Return:
    case Key_Enter:
        toggle();
        emit clicked();
        break;
    default:
        QButton::keyPressEvent( e );
        break;
    }
}

void NMCheckBox::resizeEvent( QResizeEvent *e )
{
    QCheckBox::resizeEvent( e );
}

void NMCheckBox::drawButton( QPainter *p )
{
    if ( isOn() )
        p->drawPixmap( buttonRect().x(), buttonRect().y(), m_data->pix2 );
    else
        p->drawPixmap( buttonRect().x(), buttonRect().y(), m_data->pix3 );

    drawButtonLabel( p );

    if ( hasFocus() && m_data->pix0.isNull() ) {
        QRect r( 0, 0, width(), height() );
        // Vendor: the focus colour is br[11] (shadow), not background (fixed 2026-12-18).
        style().drawFocusRect( p, r, colorGroup(), &colorGroup().shadow(), FALSE );
    }
}

void NMCheckBox::drawButtonLabel( QPainter *p )
{
    if ( hasFocus() ) {
        if ( !m_data->pix0.isNull() )
            p->drawPixmap( labelRect().x(), labelRect().y(), m_data->pix0,
                           0, 0, labelRect().width(), -1 );
    } else {
        if ( !m_data->pix1.isNull() )
            p->drawPixmap( labelRect().x(), labelRect().y(), m_data->pix1,
                           0, 0, labelRect().width(), -1 );
    }

    p->save();
    if ( m_data->align == 0 )
        m_data->align = AlignCenter;
    if ( isEnabled() ) {
        p->setPen( colorGroup().text() );
    } else {
        QColor gray_( gray );
        p->setPen( gray_ );
    }
    p->drawText( labelRect(), m_data->align, text() );
    p->restore();
}

#include "nmcheckbox.moc"
