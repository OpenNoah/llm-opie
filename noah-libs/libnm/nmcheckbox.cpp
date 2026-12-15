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
    QPixmap pix[4];     // +0x30: [0] focus, [1] label/on, [2] checked, [3] unchecked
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
    m_data->pix[2] = Resource::loadPixmap( "public/control/checkbox_select" );
    m_data->pix[3] = Resource::loadPixmap( "public/control/checkbox_unselect" );

    QPalette pal( palette() );
    QColor white_( white );
    pal.setColor( QColorGroup::Foreground, white_ );
    pal.setColor( QColorGroup::Text, white_ );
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
        m_data->pix[2] = checked;
    if ( unchecked.isNull() )
        return;
    m_data->pix[3] = unchecked;
}

void NMCheckBox::setImage( const QPixmap &p )
{
    if ( p.isNull() )
        return;
    m_data->pix[1] = p;
}

void NMCheckBox::setImage( const QPixmap &a, const QPixmap &b )
{
    if ( !a.isNull() )
        m_data->pix[1] = a;
    if ( b.isNull() )
        return;
    m_data->pix[0] = b;
}

void NMCheckBox::setImage( const QPixmap &a, const QPixmap &b,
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

QRect NMCheckBox::buttonRect()
{
    NMCheckBoxData *d = m_data;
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

void NMCheckBox::slotThemeChanged()
{
}

void NMCheckBox::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Return || e->key() == Key_Enter ) {
        toggle();
        emit clicked();
        return;
    }
    QCheckBox::keyPressEvent( e );
}

void NMCheckBox::resizeEvent( QResizeEvent *e )
{
    QCheckBox::resizeEvent( e );
}

void NMCheckBox::drawButton( QPainter *p )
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

void NMCheckBox::drawButtonLabel( QPainter *p )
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
    if ( isEnabled() ) {
        p->setPen( colorGroup().text() );
    } else {
        QColor gray_( gray );
        p->setPen( gray_ );
    }
    QRect lr = labelRect();
    p->drawText( lr.x(), lr.y(), lr.width(), lr.height(), m_data->align, text() );
    p->restore();
}

#include "nmcheckbox.moc"
