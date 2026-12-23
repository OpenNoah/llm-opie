/*
 * NMRadioButton -- see nmradiobutton.h.
 */
#include "nmradiobutton.h"

#include <qpainter.h>
#include <qpixmap.h>
#include <qpalette.h>
#include <qcolor.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qevent.h>
#include <qstyle.h>
#include <qtopia/resource.h>

// State block at +0xac (0x70 bytes), same layout as NMCheckBox. RE: from the vendor
// stores. The two QRect members are default-constructed (0,0,-1,-1), the vendor's initial
// value; a "null" rect means "not computed yet" (see labelRect/buttonRect).
struct NMRadioButtonData
{
    int align;          // +0x00: text alignment (AlignCenter)
    int gap;            // +0x04: gap between indicator and label (CheckBoxGap)
    int margin;         // +0x08: margin (3)
    bool reversal;      // +0x0c: label on the left of the indicator
    QRect buttonRect;   // +0x10: cached indicator rect
    QRect labelRect;    // +0x20: cached label rect
    // Four separate members, not an array: the vendor constructs and destroys them with
    // direct (non-virtual) QPixmap calls, unrolled (2026-12-18).
    QPixmap pix0;       // +0x30: label/on (setImage(p); the roles of +0x30/+0x40 are the
    QPixmap pix1;       // +0x40: focus      reverse of NMCheckBox's, vendor offsets 2026-12-18)
    QPixmap pix2;       // +0x50: checked
    QPixmap pix3;       // +0x60: unchecked
};

NMRadioButton::NMRadioButton( const QString &text, QWidget *parent, const char *name )
    : QRadioButton( text, parent, name )
{
    init();
}

NMRadioButton::NMRadioButton( QWidget *parent, const char *name )
    : QRadioButton( parent, name )
{
    init();
}

NMRadioButton::~NMRadioButton()
{
    // RE: the vendor destructor does not free the state block (empty out-of-line body).
}

void NMRadioButton::init()
{
    m_data = new NMRadioButtonData;
    m_data->align = AlignCenter;
    m_data->gap = style().pixelMetric( QStyle::CheckBoxGap );
    m_data->margin = 3;
    m_data->reversal = FALSE;
    setToggleType( Toggle );
    setSizePolicy( QSizePolicy( QSizePolicy::Minimum, QSizePolicy::Fixed ) );
    setFocusPolicy( StrongFocus );
    setBackgroundMode( PaletteBase );
    m_data->pix2 = Resource::loadPixmap( "public/control/radiobutton_select" );
    m_data->pix3 = Resource::loadPixmap( "public/control/radiobutton_unselect" );
    // RE: the parent (a QButtonGroup, by name) gets the same background mode.
    if ( parent() && parent()->inherits( "QButtonGroup" ) )
        ( (QWidget *)parent() )->setBackgroundMode( PaletteBase );

    QPalette pal( palette() );
    QColor white_( white );
    // Audit 2026-12-15 (libnm 11): the vendor sets only QColorGroup::Foreground
    // (role 0, 0x32054) here, not Text (role 6) as well. (NMCheckBox does set
    // both roles -- 0x30b70 and 0x30ba0 -- so its source is correct.)
    pal.setColor( QColorGroup::Foreground, white_ );
    setPalette( pal );
}

void NMRadioButton::setAlignment( int align )
{
    m_data->align = align;
}

void NMRadioButton::setGap( int gap )
{
    m_data->gap = gap;
}

void NMRadioButton::setMargin( int margin )
{
    m_data->margin = margin;
}

void NMRadioButton::setReversal( bool reversal )
{
    m_data->reversal = reversal;
}

void NMRadioButton::setCheckImage( const QPixmap &checked, const QPixmap &unchecked )
{
    if ( !checked.isNull() )
        m_data->pix2 = checked;
    if ( unchecked.isNull() )
        return;
    m_data->pix3 = unchecked;
}

void NMRadioButton::setImage( const QPixmap &p )
{
    if ( p.isNull() )
        return;
    m_data->pix0 = p;
}

void NMRadioButton::setImage( const QPixmap &a, const QPixmap &b )
{
    if ( !a.isNull() )
        m_data->pix0 = a;
    if ( b.isNull() )
        return;
    m_data->pix1 = b;
}

void NMRadioButton::setImage( const QPixmap &a, const QPixmap &b,
                           const QPixmap &c, const QPixmap &d )
{
    if ( !a.isNull() )
        m_data->pix0 = a;
    if ( !b.isNull() )
        m_data->pix1 = b;
    if ( !c.isNull() )
        m_data->pix2 = c;
    if ( d.isNull() )
        return;
    m_data->pix3 = d;
}

QRect NMRadioButton::labelRect()
{
    NMRadioButtonData *d = m_data;
    if ( d->labelRect.isNull() ) {
        int x;
        if ( !d->reversal )
            x = d->margin + d->pix2.width() + d->gap;
        else
            x = d->margin;

        int w = ( ( width() - d->pix2.width() ) - d->gap ) - d->margin * 2;
        if ( !d->pix1.isNull() && d->pix1.width() < w )
            w = d->pix1.width();

        d->labelRect = QRect( x, 0, w, height() );
    }
    return d->labelRect;
}

QRect NMRadioButton::buttonRect()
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
        } else if ( m_data->pix1.isNull() ) {
            x = ( width() - pw ) - m_data->margin;
        } else {
            x = QMIN( m_data->margin + m_data->pix1.width() + m_data->gap,
                      width() - pw - m_data->margin );
        }

        int y = ( ( height() - ts.height() + fm.height() - ph ) ) / 2;
        m_data->buttonRect = QRect( x, y, pw, ph );
    }
    return m_data->buttonRect;
}

void NMRadioButton::slotThemeChanged()
{
}

void NMRadioButton::keyPressEvent( QKeyEvent *e )
{
    switch ( e->key() ) {
    case Key_Return:
    case Key_Enter:
        if ( !isOn() )
            toggle();
        emit clicked();
        break;
    default:
        QButton::keyPressEvent( e );
        break;
    }
}

void NMRadioButton::drawButton( QPainter *p )
{
    if ( isOn() )
        p->drawPixmap( buttonRect().x(), buttonRect().y(), m_data->pix2 );
    else
        p->drawPixmap( buttonRect().x(), buttonRect().y(), m_data->pix3 );

    drawButtonLabel( p );

    if ( hasFocus() && m_data->pix1.isNull() ) {
        QRect r( 0, 0, width(), height() );
        // Vendor: the focus colour is br[11] (shadow), not background (fixed 2026-12-18).
        style().drawFocusRect( p, r, colorGroup(), &colorGroup().shadow(), FALSE );
    }
}

void NMRadioButton::drawButtonLabel( QPainter *p )
{
    if ( hasFocus() ) {
        if ( !m_data->pix1.isNull() )
            p->drawPixmap( labelRect().x(), labelRect().y(), m_data->pix1,
                           0, 0, labelRect().width(), -1 );
    } else {
        if ( !m_data->pix0.isNull() )
            p->drawPixmap( labelRect().x(), labelRect().y(), m_data->pix0,
                           0, 0, labelRect().width(), -1 );
    }

    p->save();
    if ( m_data->align == 0 )
        m_data->align = AlignCenter;
    p->drawText( labelRect(), m_data->align, text() );
    p->restore();
}

void NMRadioButton::setChecked( bool on )
{
    setState( on ? On : Off );
}

#include "nmradiobutton.moc"
