#include <iostream>
#include <qapplication.h>
#include <qfontmetrics.h>
#include <qpainter.h>
#include <qtimer.h>
#include "nlineedit.h"

NLineEdit::NLineEdit( QWidget *parent, const char *name )
    : QFrame( parent, name )
{
    init( QString::null );
}

NLineEdit::NLineEdit( const QString &text, QWidget *parent, const char *name )
    : QFrame( parent, name )
{
    init( text );
}

NLineEdit::~NLineEdit()
{
}

void NLineEdit::init( const QString &text )
{
    setFrameStyle( Box | Plain );
    setLineWidth( 2 );
    setSizePolicy( QSizePolicy( QSizePolicy::Expanding, QSizePolicy::Expanding ) );
    setFixedHeight( fontMetrics().height() + 2 * ( lineWidth() + margin() ) );
    setFocusPolicy( StrongFocus );
    m_text = text;
    m_timer = new QTimer( this );
    m_readOnly = FALSE;
    m_cursorOn = FALSE;
    m_cursor = 0;
    connect( m_timer, SIGNAL(timeout()), this, SLOT(FlashCursor()) );
}

QString NLineEdit::text()
{
    return m_text;
}

void NLineEdit::setText( const QString &text )
{
    m_text = text;
    if ( !m_readOnly && hasFocus() )
        m_cursorOn = TRUE;
    else
        m_cursorOn = FALSE;
    update();
}

void NLineEdit::setReadOnly( bool on )
{
    m_readOnly = on;
}

void NLineEdit::FlashCursor()
{
    m_cursorOn = !m_cursorOn;
    update();
}

void NLineEdit::drawFrame( QPainter *p )
{
    p->setPen( QColor( 83, 130, 238 ) );
    p->drawRect( frameRect() );
}

void NLineEdit::drawContents( QPainter *p )
{
    QFontMetrics fm( font() );
    QRect r = contentsRect();
    int x = fm.width( m_text, m_cursor ) + r.left();
    p->drawText( r.left(), r.bottom(), m_text );
    if ( m_cursorOn )
        p->drawLine( x, r.top(), x, r.bottom() );
    if ( !m_readOnly && hasFocus() )
        m_timer->start( QApplication::cursorFlashTime() / 2, TRUE );
}

void NLineEdit::keyPressEvent( QKeyEvent *e )
{
    if ( m_readOnly ) {
        QWidget::keyPressEvent( e );
        return;
    }
    switch ( e->key() ) {
    case Key_Escape:
        QWidget::keyPressEvent( e );
        return;
    case Key_Backspace:
        if ( m_cursor > 0 ) {
            m_cursor--;
            m_text.remove( m_cursor, 1 );
        }
        break;
    case Key_Delete:
        m_text.remove( m_cursor, 1 );
        break;
    case Key_Left:
        if ( m_cursor > 0 )
            m_cursor--;
        break;
    case Key_Right:
        if ( m_cursor < m_text.length() )
            m_cursor++;
        break;
    default:
        if ( !e->text().isEmpty() ) {
            m_text.insert( m_cursor, e->text() );
            m_cursor++;
        }
        break;
    }
    update();
}

void NLineEdit::mouseReleaseEvent( QMouseEvent * )
{
    emit clicked();
}

void NLineEdit::focusInEvent( QFocusEvent * )
{
    if ( !m_readOnly ) {
        m_cursorOn = TRUE;
        update();
    }
}

void NLineEdit::focusOutEvent( QFocusEvent * )
{
    if ( !m_readOnly ) {
        m_cursorOn = FALSE;
        m_timer->stop();
        update();
    }
}

MyLineEdit::MyLineEdit( QWidget *parent, const char *name )
    : QLineEdit( parent, name )
{
}

MyLineEdit::MyLineEdit( const QString &text, QWidget *parent, const char *name )
    : QLineEdit( text, parent, name )
{
}

MyLineEdit::~MyLineEdit()
{
}

void MyLineEdit::mousePressEvent( QMouseEvent * )
{
    emit clicked();
}

void MyLineEdit::mouseDoubleClickEvent( QMouseEvent * )
{
    emit doubleClicked();
}
