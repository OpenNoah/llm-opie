#include <iostream>
#include <stdlib.h>
#include <qpainter.h>
#include "NSSChapterBtn.h"
#include "NSSPublic.h"

QList<NSSSectionBtn> NSSSectionBtn::m_myAllList;
QList<NSSChapterBtn> NSSChapterBtn::m_myAllList;

NSSSectionBtn::NSSSectionBtn( QString text, QWidget *parent, const char *name )
    : QButton( parent, name )
{
    m_text = text;
    m_noFlag = 0;
    if ( parent )
        setFont( parent->font() );
    setFixedSize( NSSPublic::getDesktopSize().width() - 70, 27 );
    m_selectedColor = QColor( 255, 198, 0 );
    m_disabledColor = QColor( 254, 238, 240 );
    m_normalColor = QColor( 219, 219, 219 );
    setBackgroundColor( white );
    initUI();
}

NSSSectionBtn::~NSSSectionBtn()
{
    m_myAllList.remove( this );
}

void NSSSectionBtn::initUI()
{
    m_reserved1 = 0;
    m_reserved = false;
    m_bFocus = false;
    m_state = NORMAL;
    m_showFlag = 0;
    m_gray = QPixmap( NSS_PIC( "section_gry.png" ) );
    m_medal = QPixmap( NSS_PIC( "medal_nor.png" ) );
    m_read = QPixmap( NSS_PIC( "read_nor.png" ) );
    setText( m_text );
    m_myAllList.append( this );
}

void NSSSectionBtn::setText( const QString &text )
{
    m_text = text;
}

void NSSSectionBtn::setButtonSatus( int state )
{
    m_state = state;
    update();
}

void NSSSectionBtn::setShowFlag( int flag )
{
    if ( m_showFlag != flag ) {
        m_showFlag = flag;
        update();
    }
}

void NSSSectionBtn::setEnabled( bool on )
{
    if ( !on )
        setButtonSatus( DISABLED );
    else
        setButtonSatus( NORMAL );
}

// RE: not called.
bool NSSSectionBtn::isActive() const
{
    return m_state != DISABLED;
}

void NSSSectionBtn::setDown( bool on )
{
    if ( on )
        m_state = SELECTED;
    update();
}

void NSSSectionBtn::drawButton( QPainter *p )
{
    if ( !p )
        return;
    int w = width();
    int h = height();
    if ( m_state == SELECTED )
        p->fillRect( 0, 2, w, h - 2, QBrush( m_selectedColor ) );
    else if ( m_state == DISABLED )
        p->fillRect( 0, 2, w, h - 2, QBrush( m_disabledColor ) );
    else
        p->fillRect( 0, 2, w, h, QBrush( m_normalColor ) );
    int tw = w - 50;
    if ( m_noFlag )
        tw = w - 30;
    if ( "" != m_text ) {
        if ( m_state == DISABLED )
            p->setPen( QPen( gray, 2, SolidLine ) );
        else
            p->setPen( QPen( black, 2, SolidLine ) );
        p->drawText( 15, 2, tw, 32, AlignVCenter, NSSPublic::getShortString( m_text, tw, font() ) );
        if ( m_noFlag == 0 ) {
            if ( m_text != "" ) {
                switch ( m_showFlag ) {
                case 0: {
                    if ( !m_gray.isNull() )
                        p->drawPixmap( w - m_gray.width() - 5, ( height() - m_gray.height() ) / 2 + 2, m_gray );
                    break;
                }
                case 1: {
                    if ( !m_medal.isNull() )
                        p->drawPixmap( w - m_medal.width() - 5, ( height() - m_medal.height() ) / 2 + 2, m_medal );
                    break;
                }
                case 2: {
                    if ( !m_read.isNull() )
                        p->drawPixmap( w - m_read.width() - 5, ( height() - m_read.height() ) / 2 + 2, m_read );
                    break;
                }
                case 3: {
                    if ( !m_read.isNull() && !m_medal.isNull() ) {
                        int y = ( height() - m_read.height() ) / 2 + 2;
                        p->drawPixmap( w - m_read.width() - 5, y, m_read );
                        p->drawPixmap( w - m_medal.width() - m_read.width() - 15, y, m_medal );
                    }
                    break;
                }
                }
            }
        }
    }
}

void NSSSectionBtn::mousePressEvent( QMouseEvent * )
{
    if ( "" != m_text && m_state != DISABLED ) {
        for ( int i = 0; i < (int)m_myAllList.count(); i++ ) {
            NSSSectionBtn *button = m_myAllList.at( i );
            if ( button->m_state == SELECTED )
                button->setButtonSatus( NORMAL );
        }
        m_state = SELECTED;
        update();
    }
}

void NSSSectionBtn::mouseReleaseEvent( QMouseEvent * )
{
    if ( "" != m_text && m_state != DISABLED ) {
        m_state = NORMAL;
        if ( m_bFocus )
            setFocus();
        update();
        emit clicked();
    }
}

void NSSSectionBtn::focusInEvent( QFocusEvent * )
{
    if ( "" != m_text && m_state != DISABLED ) {
        m_state = SELECTED;
        update();
    }
}

void NSSSectionBtn::focusOutEvent( QFocusEvent * )
{
    if ( "" != m_text && m_state != DISABLED ) {
        m_state = NORMAL;
        update();
    }
}

NSSChapterBtn::NSSChapterBtn( QString text, QWidget *parent, const char *name )
    : QButton( parent, name )
{
    m_text = text;
    m_noFlag = 0;
    if ( parent )
        setFont( parent->font() );
    m_back = QPixmap( NSS_PIC( "chapter_bg.png" ) );
    setFixedSize( m_back.size() );
    initUI();
}

NSSChapterBtn::~NSSChapterBtn()
{
    m_myAllList.remove( this );
}

void NSSChapterBtn::initUI()
{
    m_showFlag = 1;
    m_front = QPixmap( NSS_PIC( "front_icon.png" ) );
    m_open = QPixmap( NSS_PIC( "outline_open.png" ) );
    m_close = QPixmap( NSS_PIC( "outline_close.png" ) );
    m_gray = QPixmap( NSS_PIC( "section_gry.png" ) );
    m_medal = QPixmap( NSS_PIC( "medal_nor.png" ) );
    m_read = QPixmap( NSS_PIC( "read_nor.png" ) );
    setText( m_text );
    m_myAllList.append( this );
}

void NSSChapterBtn::setText( const QString &text )
{
    m_text = NSSPublic::getShortString( text, width() - 66, font() );
}

void NSSChapterBtn::setShowFlag( int flag )
{
    if ( m_showFlag != flag ) {
        m_showFlag = flag;
        update();
    }
}

// RE: not called.
void NSSChapterBtn::setId( int id )
{
    m_id = id;
    update();
}

void NSSChapterBtn::drawButton( QPainter *p )
{
    if ( !p )
        return;
    QRect r = rect();
    if ( !m_back.isNull() )
        p->drawPixmap( 0, 0, m_back );
    if ( !m_front.isNull() )
        p->drawPixmap( 10, ( r.height() - m_front.height() ) / 2, m_front );
    int tw;
    if ( m_noFlag == 0 )
        tw = r.width() - 70;
    else
        tw = r.width() - 50;
    if ( "" != m_text ) {
        p->drawText( m_front.width() + 20, 2, tw, 27, AlignVCenter, m_text );
        if ( m_noFlag == 0 ) {
            if ( m_text != "" && m_showFlag == 1 ) {
                if ( !m_close.isNull() )
                    p->drawPixmap( width() - m_close.width() - 5, ( height() - m_close.height() ) / 2, m_close );
            }
            else if ( m_text != "" && m_showFlag == 2 ) {
                if ( !m_open.isNull() )
                    p->drawPixmap( width() - m_open.width() - 5, ( height() - m_open.height() ) / 2, m_open );
            }
            else if ( m_text != "" && m_showFlag == 0 ) {
                if ( !m_gray.isNull() )
                    p->drawPixmap( width() - m_gray.width() - 5, ( height() - m_gray.height() ) / 2, m_gray );
            }
            else if ( m_text != "" && m_showFlag == 3 ) {
                if ( !m_medal.isNull() )
                    p->drawPixmap( width() - m_medal.width() - 5, ( height() - m_medal.height() ) / 2, m_medal );
            }
            else if ( m_text != "" && m_showFlag == 4 ) {
                if ( !m_read.isNull() )
                    p->drawPixmap( width() - m_read.width() - 5, ( height() - m_read.height() ) / 2, m_read );
            }
        }
    }
}

void NSSChapterBtn::mousePressEvent( QMouseEvent * )
{
    if ( m_showFlag == 1 ) {
        m_showFlag = 2;
        update();
    }
    else if ( m_showFlag == 2 ) {
        m_showFlag = 1;
        update();
    }
    else
        update();
}

void NSSChapterBtn::mouseReleaseEvent( QMouseEvent * )
{
    emit clicked();
}
