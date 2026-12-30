#include <iostream>
#include <stdlib.h>
#include <qfontmetrics.h>
#include <qpainter.h>
#include <qpe/qpeapplication.h>
#include "NSSLabel.h"
#include "NSSPublic.h"

// Vendor bug: the test lets one through behind each alphabet.
QString getIntToQString( int c )
{
    QString upper[26] = { "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M",
                          "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z" };
    QString lower[26] = { "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m",
                          "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z" };
    QString text = "";
#ifdef __mips__
    if ( c >= 'A' && c <= 'Z' + 1 )
        text = upper[c - 'A'];
    else if ( c >= 'a' && c <= 'z' + 1 )
        text = lower[c - 'a'];
#else
    if ( c >= 'A' && c <= 'Z' )
        text = upper[c - 'A'];
    else if ( c >= 'a' && c <= 'z' )
        text = lower[c - 'a'];
#endif
    return text;
}

QPixmap getLocalPixmap( QString name )
{
    return QPixmap( ( QPEApplication::qpeDir() += "pics/np1000.bak/nss/" ) + name + ".png" );
}

// RE: not used.
ScoreLabel::ScoreLabel( int type, QWidget *parent, const char *name )
    : QLabel( parent, name )
{
    m_type = type;
    m_score = -1;
    m_fullScore = -1;
    m_reserved = -1;
    for ( int i = 0; i < 10; i++ )
        m_figures[i] = getLocalPixmap( "num_" + QString::number( i ) );
    m_line = getLocalPixmap( "scoreline" );
    setFixedHeight( m_figures[0].height() + m_line.height() );
}

ScoreLabel::ScoreLabel( QWidget *parent, const char *name )
    : QLabel( parent, name )
{
    m_score = -1;
    m_fullScore = -1;
    m_reserved = -1;
    m_type = FULLSCORE;
    for ( int i = 0; i < 10; i++ )
        m_figures[i] = getLocalPixmap( "num_" + QString::number( i ) );
    setFixedHeight( m_figures[0].height() );
    m_line = getLocalPixmap( "scoreline" );
}

void ScoreLabel::setScore( int score )
{
    m_score = score;
    update();
}

void ScoreLabel::setFullScore( int score, int reserved )
{
    m_fullScore = score;
    m_reserved = reserved;
    update();
}

// The figures of a number.
QList<int> ScoreLabel::getIntToPixmapSup( int number )
{
    QList<int> list;
    QString text = QString::number( number );
    while ( (int)text.length() > 0 ) {
        int figure = text.left( 1 ).toInt();
        list.append( new int( figure ) );
        text.remove( 0, 1 );
    }
    return list;
}

void ScoreLabel::drawContents( QPainter *p )
{
    if ( p ) {
        if ( m_type == FULLSCORE && m_fullScore == -1 && m_reserved == -1 )
            return;
        if ( m_type == SCORE && m_score == -1 )
            return;
        QSize s = size();
        if ( parentWidget() ) {
            QPixmap back( s );
            back.fill( parentWidget(), x(), y() );
            p->drawPixmap( QPoint( 0, 0 ), back );
        }
        p->setPen( QPen( white, 6, SolidLine ) );
        if ( m_type == FULLSCORE ) {
            if ( m_fullScore == -1 )
                return;
            QList<int> list;
            list.setAutoDelete( true );
            list = getIntToPixmapSup( m_fullScore );
            int x = 20;
            int n = list.count();
            for ( int i = 0; i < n; i++ ) {
                p->drawPixmap( x, 0, m_figures[*list.at( i )] );
                x += m_figures[*list.at( i )].width();
            }
            int y = m_figures[*list.at( 0 )].height();
            list.clear();
            QFontMetrics fm( font() );
            y = y / 4;
            if ( y < 0 )
                y = 0;
            QString text = tr( "分" );
            int w = fm.width( text );
            int h = fm.height();
            p->drawText( x, y, w, h, AlignVCenter, text );
        } else {
            if ( m_score == -1 )
                return;
            QList<int> list;
            list.setAutoDelete( true );
            list = getIntToPixmapSup( m_score );
            int n = list.count();
            std::cout << "count = " << n << std::endl;
            p->setPen( QColor( 171, 220, 112 ) );
            QFontMetrics fm( font() );
            p->drawText( 20, 5, fm.width( tr( "得分：" ) ), fm.height(), AlignVCenter, tr( "得分：" ) );
            int left = fm.width( tr( "得分：" ) );
            int x = left;
            for ( int i = 0; i < n; i++ ) {
                p->drawPixmap( x, 0, m_figures[*list.at( i )] );
                x += m_figures[*list.at( i )].width();
            }
            int y = m_figures[*list.at( 0 )].height();
            list.clear();
            p->drawPixmap( left + 15, y - 5, m_line );
            int w = m_line.width() + 15;
            if ( w < n * 40 )
                setFixedWidth( left + n * 40 );
            else
                setFixedWidth( left + w );
        }
    }
}

// RE: not called.
MyShowLabel::MyShowLabel( const QString &text, QWidget *parent, const char *name )
    : QLabel( parent, name )
{
    QLabel::setText( text );
    m_pixmap = QPixmap( NSS_PIC( "score_bg.png" ) );
}

MyShowLabel::MyShowLabel( QWidget *parent, const char *name )
    : QLabel( parent, name )
{
    m_pixmap = QPixmap( NSS_PIC( "score_bg.png" ) );
}

void MyShowLabel::setBackgroundPixmap( QPixmap pm )
{
    m_pixmap = pm;
}

void MyShowLabel::drawContents( QPainter *p )
{
    if ( !p )
        return;
    QSize s = size();
    if ( parentWidget() ) {
        QPixmap back( s );
        back.fill( parentWidget(), x(), y() );
        p->drawPixmap( QPoint( 0, 0 ), back );
    }
    if ( !m_pixmap.isNull() ) {
        setFixedSize( m_pixmap.size() );
        p->drawPixmap( 0, 0, m_pixmap );
    }
    p->setPen( QPen( black, 2, SolidLine ) );
    p->drawText( 0, 0, width(), height(), AlignCenter, text() );
}

NSSAnswerLabel::NSSAnswerLabel( QWidget *parent, const char *name )
    : QLabel( parent, name )
{
    m_state = 0;
    m_color = blue;
    setFrameStyle( Box );
}

NSSAnswerLabel::~NSSAnswerLabel()
{
}

void NSSAnswerLabel::setLabelState( int state )
{
    m_state = state;
    switch ( state ) {
    case 0:
        m_color = QColor( 171, 220, 112 );
        break;
    case 1:
        m_color = yellow;
        break;
    case 2:
        m_color = red;
        break;
    case 3:
        m_color = blue;
        break;
    }
}

void NSSAnswerLabel::drawContents( QPainter *p )
{
    if ( !p )
        return;
    QSize s = size();
    if ( parentWidget() ) {
        QPixmap back( s );
        back.fill( parentWidget(), x(), y() );
        p->drawPixmap( QPoint( 0, 0 ), back );
    }
    p->setRasterOp( OrROP );
    p->setPen( m_color );
    p->drawRect( 0, 0, width(), height() );
    p->drawText( 2, 0, width(), height(), AlignVCenter, text() );
    // vendor: not drawn
    if ( m_state != 3 ) {
        QPixmap back( s );
        back.fill( gray );
    }
}

// RE: not used.
MyLabel::MyLabel( int type, const QString &text, QWidget *parent, const char *name )
    : QLabel( text, parent, name )
{
    setAlignment( AlignCenter );
    m_type = type;
    if ( type == 0 )
        m_color = black;
    else if ( type == 1 )
        m_color = blue;
    QLabel::setText( text );
}

MyLabel::MyLabel( int type, QWidget *parent, const char *name )
    : QLabel( parent, name )
{
    setAlignment( AlignCenter );
    m_type = type;
    if ( type == 0 )
        m_color = black;
    else if ( type == 1 )
        m_color = blue;
}

void MyLabel::setEnabled( bool on )
{
    QWidget::setEnabled( on );
    if ( on ) {
        if ( m_type == 0 )
            m_color = black;
        else if ( m_type == 1 )
            m_color = blue;
    } else
        m_color = gray;
    update();
}

void MyLabel::mousePressEvent( QMouseEvent *e )
{
    QWidget::mouseReleaseEvent( e );
}

void MyLabel::mouseReleaseEvent( QMouseEvent *e )
{
    QWidget::mouseReleaseEvent( e );
    emit clicked();
}

void MyLabel::drawContents( QPainter *p )
{
    if ( !p )
        return;
    QSize s = size();
    if ( parentWidget() ) {
        QPixmap back( s );
        back.fill( parentWidget(), x(), y() );
        p->drawPixmap( QPoint( 0, 0 ), back );
    }
    p->setRasterOp( OrROP );
    if ( text().isNull() )
        QLabel::drawContents( p );
    else {
        p->setPen( QPen( m_color, 2, SolidLine ) );
        p->drawText( 2, 0, width(), height(), AlignVCenter, text() );
        if ( m_type == 1 )
            p->drawLine( 0, height() - 1, width(), height() - 1 );
    }
}
