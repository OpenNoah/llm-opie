/*
 * NMLabel -- see nmlabel.h.
 */
#include "nmlabel.h"

#include <qpainter.h>
#include <qpalette.h>
#include <qcolor.h>
#include <qevent.h>

NMLabel::NMLabel( const QString &text, QWidget *parent, const char *name, uint f )
    : QLabel( text, parent, name, f )
{
    init();
}

NMLabel::NMLabel( QWidget *parent, const char *name, uint f )
    : QLabel( parent, name, f )
{
    init();
}

NMLabel::~NMLabel()
{
}

void NMLabel::init()
{
    m_pressed = FALSE;
    setFocusPolicy( NoFocus );
    setBackgroundMode( PaletteBase );

    QPalette pal( palette() );
    QColor white_( white );
    pal.setColor( QColorGroup::Foreground, white_ );
    setPalette( pal );
}

void NMLabel::mousePressEvent( QMouseEvent * )
{
    m_pressed = TRUE;
}

void NMLabel::mouseReleaseEvent( QMouseEvent * )
{
    if ( !m_pressed )
        return;
    m_pressed = FALSE;
    emit clicked();
}

void NMLabel::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Return )
        m_keyPressed = TRUE;
}

void NMLabel::keyReleaseEvent( QKeyEvent *e )
{
    if ( !m_keyPressed || e->key() != Key_Return )
        return;
    m_keyPressed = FALSE;
    emit clicked();
}

void NMLabel::paintEvent( QPaintEvent *e )
{
    if ( hasFocus() ) {
        QPainter p;
        p.begin( this );
        p.drawWinFocusRect( 1, 1, rect().right() - rect().left() - 1,
                            rect().bottom() - rect().top() - 1 );
        p.end();
    }
    QLabel::paintEvent( e );
}

#include "nmlabel.moc"
