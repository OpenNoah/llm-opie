/*
 * libkeymode.so.1 (NP1501): keyWidget (keywidget.h). Reconstructed from the vendor
 * binary; the definitions follow the vendor's .text order.
 */
#include "keywidget.h"

#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qdatastream.h>
#include <qcopchannel_qws.h>

static QString s_digit[] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9" };
static QString s_arrow[] = {
    QTextCodec::codecForName( "gbk" )->toUnicode( "▼" ),
    QTextCodec::codecForName( "gbk" )->toUnicode( "▲" )
};

static const char *l_arrow[] = {
    "10 11 2 1",
    "a c #225aa8",
    ". c None",
    "........a.",
    ".......aa.",
    "......aaa.",
    ".....aaaa.",
    "....aaaaa.",
    "...aaaaaa.",
    "....aaaaa.",
    ".....aaaa.",
    "......aaa.",
    ".......aa.",
    "........a."
};

static const char *r_arrow[] = {
    "10 11 2 1",
    "a c #225aa8",
    ". c None",
    ".a........",
    ".aa.......",
    ".aaa......",
    ".aaaa.....",
    ".aaaaa....",
    ".aaaaaa...",
    ".aaaaa....",
    ".aaaa.....",
    ".aaa......",
    ".aa.......",
    ".a........"
};

// A click on candidate `index` of the page: the index, and the page start in
// *pageStart, if the bar is in its selection state; -1 otherwise. Vendor quirk kept:
// the bound is the length of the candidate string, not the number of candidates.
int keyWidget::candidateClicked( int index, int *pageStart )
{
    if ( m_state == 1 ) {
        if ( index < 9 ) {
            if ( (uint)( index + m_pageStart ) < m_candidates.length() ) {
                *pageStart = m_pageStart;
            } else {
                index = -1;
                *pageStart = 0;
            }
        } else {
            index = -1;
            *pageStart = 0;
        }
    } else {
        index = -1;
        *pageStart = 0;
    }
    return index;
}

// The page end for the current page start (at most nine candidates).
void keyWidget::updateCandidateRegion()
{
    if ( m_candCount == 0 ) {
        m_pageStart = 0;
        m_pageEnd = 0;
        return;
    }
    m_pageEnd = m_pageStart;
    int i = m_pageStart;
    while ( i++ < m_candCount ) {
        m_pageEnd++;
        if ( i - m_pageStart >= 9 )
            break;
    }
    m_pageEnd--;
}

void keyWidget::setPromoteString( QString str )
{
    m_promote = str;
}

void keyWidget::setTitle( QString title )
{
    m_title = title;
    if ( m_title == m_lianxiang )
        m_titleIsLianxiang = TRUE;
    else
        m_titleIsLianxiang = FALSE;
}

void keyWidget::drawPromote()
{
    QPainter p( this );
    if ( m_mode == 1 ) {
        p.drawText( 59, 21, m_promote );
        p.drawText( 300, 21, s_arrow[m_state] );
    }
}

// Turns the page: the next page starts after the page end, the previous one ends
// before the page start; a page spans at most ten positions.
void keyWidget::leafCandidate( bool next )
{
    int cur = next ? m_pageEnd : m_pageStart;
    int n, d;
    while ( TRUE ) {
        if ( next ) {
            n = cur + 1;
            if ( n >= (int)m_candList.count() )
                break;
            d = n - m_pageEnd;
        } else {
            n = cur - 1;
            if ( n < 0 )
                break;
            d = m_pageStart - n;
        }
        if ( d >= 10 )
            break;
        cur = n;
    }
    if ( next ) {
        m_pageStart = m_pageEnd + 1;
        m_pageEnd = cur;
    } else {
        m_pageEnd = m_pageStart - 1;
        m_pageStart = cur;
    }
}

void keyWidget::subCandidatePage()
{
    if ( m_pageStart > 0 )
        leafCandidate( FALSE );
}

void keyWidget::addCandidatePage()
{
    if ( m_pageEnd + 1 < (int)m_candList.count() )
        leafCandidate( TRUE );
}

void keyWidget::drawTitle()
{
    QPainter p( this );
    if ( m_mode == 1 )
        p.drawText( 9, 21, m_title );
}

void keyWidget::slotReceiveMsg( const QCString &msg, const QByteArray & )
{
    if ( "" == msg ) {
    } else if ( "hideKeyInput()" == msg ) {
        if ( isVisible() ) {
            hide();
            QWSServer::setCurrentInputMethod( 0 );
        }
    }
}

// Escape/F2 hide the bar; Left/Right page; Down/Up enter/leave the selection
// state (not for a whole-string candidate). Other keys pass.
bool keyWidget::filter( int, int keycode, int, bool isPress, bool )
{
    if ( !isVisible() || isPress )
        return FALSE;
    switch ( keycode ) {
    case Key_Escape:
    case Key_F2:
        hide();
        return TRUE;
    case Key_Left:
        subCandidatePage();
        repaint();
        return TRUE;
    case Key_Right:
        addCandidatePage();
        repaint();
        return TRUE;
    case Key_Up:
        if ( m_whole )
            break;
        m_state = 0;
        repaint();
        return TRUE;
    case Key_Down:
        if ( m_whole )
            break;
        m_state = 1;
        repaint();
        return TRUE;
    }
    return FALSE;
}

// The candidates of the page from (x, y), 30 pixels apart; in the selection state
// their numbers above them; the page arrows. `count` is not used.
void keyWidget::drawCandidatesChars( int x, int y, int )
{
    QPainter p( this );
    uint i;
    int cx = x;
    i = m_pageStart;
    while ( i < m_candList.count() ) {
        p.drawText( cx, y, m_candList[i] );
        cx += 30;
        i++;
        if ( (int)( i - m_pageStart ) >= 9 )
            break;
    }
    if ( m_state == 1 ) {
        cx = x - 8;
        int k = 0;
        i = m_pageStart;
        while ( i++ < m_candList.count() ) {
            p.drawText( cx, y - 2, s_digit[k] );
            cx += 30;
            k = i - m_pageStart;
            if ( k >= 9 )
                break;
        }
    }
    if ( m_pageStart > 0 )
        p.drawPixmap( QPoint( 10, y - 13 ), QPixmap( l_arrow ) );
    if ( m_pageStart + 9 < m_candList.count() )
        p.drawPixmap( QPoint( 300, y - 13 ), QPixmap( r_arrow ) );
}

void keyWidget::drawCandidates()
{
    QPainter p( this );
    int h = height();
    int x = 0, y = 0;
    switch ( m_mode ) {
    case 0:
        x = 33;
        y = 22;
        break;
    case 1:
        x = 33;
        y = h / 2 + 20;
        break;
    }
    drawCandidatesChars( x, y, 9 );
}

void keyWidget::drawFunction()
{
    QPen pen( QColor( 50, 150, 244 ), 1, SolidLine );
    QPainter p;
    p.begin( this );
    p.setPen( pen );
    int h = height();
    if ( m_mode == 1 ) {
        p.drawRect( 1, 1, 50, h / 2 - 1 );
        p.drawRect( 51, 1, 268, h / 2 - 1 );
        p.drawRect( 1, h / 2, 318, h / 2 - 1 );
    } else {
        p.drawRect( 1, 1, 318, h - 2 );
    }
    p.end();
    drawTitle();
    drawPromote();
    drawCandidates();
}

void keyWidget::paintEvent( QPaintEvent * )
{
    drawFunction();
}

void keyWidget::hide()
{
    QCopChannel::send( "QPE/IMEStatus", "imeHide()" );
    QWidget::hide();
}

void keyWidget::show()
{
    {
        QByteArray data;
        QDataStream stream( data, IO_WriteOnly );
        stream << height();
        QCopChannel::send( "QPE/IMEStatus", "imeShow(int)", data );
    }
    QWidget::show();
}

keyWidget::~keyWidget()
{
}

// The candidate list: one entry per character, or the whole string.
int keyWidget::splitCandidates()
{
    int n;
    m_candList.clear();
    if ( m_whole ) {
        m_candList.append( m_candidates );
        n = 1;
    } else {
        n = m_candidates.length();
        for ( int i = 0; i < n; i++ )
            m_candList.append( QString( m_candidates.at( i ) ) );
    }
    return n;
}

void keyWidget::setCandidates( QString cands, bool whole )
{
    m_whole = whole;
    m_candidates = cands;
    m_candCount = splitCandidates();
    m_state = m_titleIsLianxiang;
    m_pageStart = 0;
    m_pageEnd = 0;
    updateCandidateRegion();
}

keyWidget::keyWidget( QWidget *parent, const char *name, WFlags f, int mode )
    : QWidget( parent, name, f ), m_state( 0 ), m_mode( mode )
{
    setFocusPolicy( NoFocus );
    hide();
    if ( m_mode != 0 )
        setGeometry( QRect( 0, 190, 320, 50 ) );
    else
        setGeometry( QRect( 0, 218, 320, 24 ) );
    setTitle( QTextCodec::codecForName( "gbk" )->toUnicode( "标题" ) );
    setPromoteString( QTextCodec::codecForName( "gbk" )->toUnicode( "提示栏 ▼▲" ) );
    setCandidates( QTextCodec::codecForName( "gbk" )->toUnicode( "将在此处显示候选字" ), FALSE );
    m_titleIsLianxiang = FALSE;
    m_lianxiang = QTextCodec::codecForName( "gbk" )->toUnicode( "联想" );
    QCopChannel *channel = new QCopChannel( "QPE/KeyInput", this );
    connect( channel, SIGNAL(received(const QCString&,const QByteArray&)),
             this, SLOT(slotReceiveMsg(const QCString&,const QByteArray&)) );
}
