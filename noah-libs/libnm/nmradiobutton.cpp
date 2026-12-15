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
    QPixmap pix[4];     // +0x30: [0] focus, [1] label/on, [2] checked, [3] unchecked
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
    m_data->pix[2] = Resource::loadPixmap( "public/control/radiobutton_select" );
    m_data->pix[3] = Resource::loadPixmap( "public/control/radiobutton_unselect" );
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
        m_data->pix[2] = checked;
    if ( unchecked.isNull() )
        return;
    m_data->pix[3] = unchecked;
}

void NMRadioButton::setImage( const QPixmap &p )
{
    if ( p.isNull() )
        return;
    m_data->pix[1] = p;
}

void NMRadioButton::setImage( const QPixmap &a, const QPixmap &b )
{
    if ( !a.isNull() )
        m_data->pix[1] = a;
    if ( b.isNull() )
        return;
    m_data->pix[0] = b;
}

void NMRadioButton::setImage( const QPixmap &a, const QPixmap &b,
                           const QPixmap &c, const QPixmap &d )
{
    if ( !a.isNull() )
        m_data->pix[1] = a;
    if ( !b.isNull() )
        m_data->pix[0] = b;
    if ( !c.isNull() )
        m_data->pix[2] = c;
    if ( d.isNull() )
        return;
    m_data->pix[3] = d;
}

QRect NMRadioButton::labelRect()
{
    NMRadioButtonData *d = m_data;
    if ( d->labelRect.isNull() ) {
        int x;
        if ( !d->reversal )
            x = d->margin + d->pix[2].width() + d->gap;
        else
            x = d->margin;

        int w = ( ( width() - d->pix[2].width() ) - d->gap ) - d->margin * 2;
        if ( !d->pix[0].isNull() && d->pix[0].width() < w )
            w = d->pix[0].width();

        d->labelRect.setCoords( x, 0, x + w - 1, rect().bottom() - rect().top() );
    }
    return d->labelRect;
}

QRect NMRadioButton::buttonRect()
{
    NMRadioButtonData *d = m_data;
    if ( d->buttonRect.isNull() ) {
        QFontMetrics fm( font() );
        QSize ts = fm.size( 0x200, text() );
        int pw = d->pix[2].width();
        int ph = d->pix[2].height();

        int x;
        if ( !d->reversal ) {
            x = d->margin;
        } else if ( d->pix[0].isNull() ) {
            x = ( width() - pw ) - d->margin;
        } else {
            x = d->margin + d->pix[0].width() + d->gap;
            if ( ( width() - pw - d->margin ) <= x )
                x = width() - pw - d->margin;
        }

        int y = ( ( height() - ts.height() + fm.height() - ph ) ) / 2;
        d->buttonRect.setCoords( x, y, x + pw - 1, y + ph - 1 );
    }
    return d->buttonRect;
}

void NMRadioButton::slotThemeChanged()
{
}

void NMRadioButton::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() != Key_Return && e->key() != Key_Enter ) {
        QRadioButton::keyPressEvent( e );
        return;
    }
    if ( state() == Off ) {
        toggle();
        emit clicked();
        return;
    }
    emit clicked();
}

void NMRadioButton::drawButton( QPainter *p )
{
    if ( state() == Off )
        p->drawPixmap( buttonRect().x(), buttonRect().y(), m_data->pix[3] );
    else
        p->drawPixmap( buttonRect().x(), buttonRect().y(), m_data->pix[2] );

    drawButtonLabel( p );

    if ( hasFocus() && m_data->pix[0].isNull() ) {
        QRect r;
        r.setCoords( 0, 0, rect().right() - rect().left(), rect().bottom() - rect().top() );
        style().drawFocusRect( p, r, colorGroup(), &colorGroup().background(), FALSE );
    }
}

void NMRadioButton::drawButtonLabel( QPainter *p )
{
    if ( !hasFocus() ) {
        if ( !m_data->pix[1].isNull() )
            p->drawPixmap( labelRect().x(), labelRect().y(), m_data->pix[1],
                           0, 0, labelRect().width(), -1 );
    } else {
        if ( !m_data->pix[0].isNull() )
            p->drawPixmap( labelRect().x(), labelRect().y(), m_data->pix[0],
                           0, 0, labelRect().width(), -1 );
    }

    p->save();
    if ( m_data->align == 0 )
        m_data->align = AlignCenter;
    QRect lr = labelRect();
    p->drawText( lr.x(), lr.y(), lr.width(), lr.height(), m_data->align, text() );
    p->restore();
}

void NMRadioButton::setChecked( bool on )
{
    setState( (ToggleState)( (uint)on << 1 ) );
}

#include "nmradiobutton.moc"
