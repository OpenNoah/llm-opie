#include <stdlib.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpainter.h>
#include "NSSBookTags.h"
#include "NSSPublic.h"

NSSBookTags::NSSBookTags( QWidget *parent )
    : QWidget( parent )
{
    m_id = -1;
    m_selected.load( NSS_PIC( "selected.png" ) );
    m_bDown = false;
    setFocusPolicy( StrongFocus );
    initUI();
}

NSSBookTags::~NSSBookTags()
{
}

void NSSBookTags::setDown( bool on )
{
    m_bDown = on;
}

void NSSBookTags::focusOutEvent( QFocusEvent *e )
{
    QWidget::focusOutEvent( e );
}

void NSSBookTags::focusInEvent( QFocusEvent *e )
{
    QWidget::focusInEvent( e );
    setDown( true );
    emit current( m_id );
}

void NSSBookTags::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Enter )
        emit enter( m_id );
}

void NSSBookTags::mouseReleaseEvent( QMouseEvent *e )
{
    if ( e->button() == LeftButton && m_id != -1 && rect().contains( e->pos() ) )
        emit clicked( m_id );
}

void NSSBookTags::paintEvent( QPaintEvent * )
{
    QPainter p( this );
    int top = 0;
    if ( !m_picture.isNull() ) {
        p.drawPixmap( ( width() - m_picture.width() ) / 2, 0, m_picture );
        top = m_picture.height();
    }
    if ( ( hasFocus() || m_bDown ) && !m_selected.isNull() )
        p.drawPixmap( 0, m_picture.height(), m_selected );
    if ( !m_text.isEmpty() ) {
        if ( hasFocus() || m_bDown )
            p.setPen( white );
        else
            p.setPen( black );
        p.drawText( 0, top + 5, width(), m_selected.height() - 5, AlignCenter, m_text );
    }
}

void NSSBookTags::initUI()
{
    setBackgroundColor( red );
    if ( parentWidget() && parentWidget()->backgroundPixmap() ) {
        setBackgroundPixmap( *parentWidget()->backgroundPixmap() );
        setBackgroundOrigin( ParentOrigin );
    }
    QFont f = font();
    f.setPointSize( 12 );
    setFont( f );
}

// Breaks the text into two lines, the rest becomes "...".
void NSSBookTags::adjustText()
{
    QString s = m_text;
    m_text = "";
    QFontMetrics fm( fontMetrics() );
    int w = fm.width( s );
    int max = width();
    if ( max >= w )
        m_text = s;
    else {
        int i = 0;
        int lines = 0;
        while ( true ) {
            if ( max < fm.width( s, i + 1 ) ) {
                m_text += s.left( i );
                s.remove( 0, i );
                if ( s.isEmpty() )
                    break;
                lines++;
                if ( lines <= 1 ) {
                    m_text += "\n";
                    i = 0;
                }
                else {
                    m_text = m_text.left( m_text.length() - 3 );
                    m_text += "...";
                    break;
                }
            }
            else
                i++;
        }
    }
}

void NSSBookTags::setTagsPixmap( const QPixmap &pm, const QString &text )
{
    m_picture = pm;
    m_text = text;
    setFixedSize( QMAX( pm.width(), m_selected.width() ), pm.height() + m_selected.height() );
    adjustText();
    update();
}
