#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <qbrush.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/config.h>
#include "../../noah-libs/libCaptureWord/captureword.h"
#include "NSSDriver.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"
#include "NSSZhihongCtrl.h"
#include "NSSZhihongTextWindow.h"
#include "mycdqscrollbar.h"

NSSZhihongTextWindow::NSSZhihongTextWindow( NSSDriver *driver, QWidget *parent, const char * )
    : NSSQDialog( parent, "zhihongfudao" ), m_state( 0 ), m_index( -1 ), m_reserved( false ), m_pDriver( driver ), m_ready( true )
{
    m_texts.setAutoDelete( true );
    m_direction = 0;
    initUI();
    installEventFilter( this );
    grabKeyboard();
}

NSSZhihongTextWindow::~NSSZhihongTextWindow()
{
    if ( m_pDriver ) {
        QString file = QString( NSS_SETTINGS ) + "/notes/";
        CREATEDIR( QString( NSS_SETTINGS ) + "/notes/" );
        file += QString::number( m_pDriver->bookId() ) + "_" + m_key + "_" + QString::number( m_index ) + ".png";
        QPixmap pm( m_pCtrl->getPencilPixmap() );
        pm.save( file, "PNG" );
    }
    m_pDriver->cdDirIndexAbsPath( m_catalog );
    DELETEDIR( QString( "/tmp/nss" ) + "/zhihongtmp/" );
    releaseKeyboard();
}

void NSSZhihongTextWindow::initUI()
{
    QPixmap back( NSS_PIC( "zhihonhback.bmp" ) );
    setBackgroundPixmap( back );
    m_pLeft = new NSSPushButton( QPixmap( NSS_PIC( "zhihong_left.png" ) ), QPixmap( NSS_PIC( "zhihong_left_hit.png" ) ), this );
    connect( m_pLeft, SIGNAL( clicked() ), this, SLOT( clickedLeft() ) );
    m_pLeft->setBackgroundPixmap( back );
    m_pLeft->setBackgroundOrigin( WindowOrigin );
    m_pLeft->move( 5, ( 35 - m_pLeft->height() ) / 2 );
    m_pTitle = new QLabel( this );
    QPixmap mid( NSS_PIC( "zhihong_mid.png" ) );
    m_pTitle->setBackgroundPixmap( mid );
    m_pTitle->setFixedSize( mid.width(), mid.height() );
    m_pTitle->setAlignment( AlignCenter );
    m_pTitle->move( m_pLeft->width() + 5, ( 35 - m_pTitle->height() ) / 2 );
    m_pRight = new NSSPushButton( QPixmap( NSS_PIC( "zhihong_right.png" ) ), QPixmap( NSS_PIC( "zhihong_right_hit.png" ) ), this );
    connect( m_pRight, SIGNAL( clicked() ), this, SLOT( clickedRight() ) );
    m_pRight->setBackgroundPixmap( back );
    m_pRight->setBackgroundOrigin( WindowOrigin );
    m_pRight->move( m_pTitle->x() + m_pTitle->width(), ( 35 - m_pRight->height() ) / 2 );
    NSSPushButton *help = new NSSPushButton( QPixmap( NSS_PIC( "zhihong_help.png" ) ), QPixmap( NSS_PIC( "zhihong_help_hit.png" ) ), this );
    connect( help, SIGNAL( clicked() ), this, SLOT( help() ) );
    help->setBackgroundPixmap( back );
    help->setBackgroundOrigin( WindowOrigin );
    help->move( 226, 0 );
    NSSPushButton *close = new NSSPushButton( QPixmap( NSS_PIC( "zhihong_close.png" ) ), QPixmap( NSS_PIC( "zhihong_close_hit.png" ) ), this );
    connect( close, SIGNAL( clicked() ), this, SLOT( close() ) );
    close->setBackgroundPixmap( back );
    close->setBackgroundOrigin( WindowOrigin );
    close->move( help->x() + help->width(), 0 );
    m_pCtrl = new NSSZhihongCtrl( this );
    m_pCtrl->setFixedWidth( 268 );
    m_pCtrl->setGeometry( 22, 50, 268, 138 );
    m_pCtrl->setFrameStyle( QFrame::NoFrame );
    m_pCtrl->setPaper( QBrush( white ) );
    m_pCtrl->setHScrollBarMode( QScrollView::AlwaysOff );
    m_pCtrl->setVScrollBarMode( QScrollView::AlwaysOff );
    connect( m_pCtrl, SIGNAL( Scroll(int,int) ), this, SLOT( OnScroll(int,int) ) );
    connect( m_pCtrl, SIGNAL( textSelected(const QString&, const QRect&, const QPoint&,MyNMQTextView::TextSelectionMethod) ),
             this, SLOT( capture( const QString& , const QRect& , const QPoint& ) ) );
    connect( m_pCtrl, SIGNAL( contentsizechange(int,int) ), this, SLOT( contentsizechange(int,int) ) );
    m_pBar = new MyCDQScrollBar( NSS_PIC( "zhihongbar" ), QScrollBar::Vertical, this );
    m_pBar->setGeometry( 290, 50, 16, 138 );
    m_pBar->setMaxValue( 1 );
    m_pBar->setMinValue( 0 );
    m_pBar->setValue( 0 );
    m_pBar->hide();
    connect( m_pBar, SIGNAL( valueChanged(int) ), this, SLOT( vbarValueChange(int) ) );
    m_pBar->setLineStep( 20 );
    m_pTools = new QWidget( this );
    m_pTools->setBackgroundPixmap( back );
    m_pTools->setBackgroundOrigin( WindowOrigin );
    m_pTools->setGeometry( 26, 194, 268, 46 );
    m_pStandard = new NSSPushButton( QPixmap( NSS_PIC( "standard.png" ) ), QPixmap( NSS_PIC( "standard_hit.png" ) ), m_pTools );
    m_pStandard->setId( 0 );
    m_pStandard->setToggleButton( true );
    m_pStandard->setOn( true );
    connect( m_pStandard, SIGNAL( play(int) ), this, SLOT( clickedID(int) ) );
    m_pStandard->setBackgroundPixmap( back );
    m_pStandard->setBackgroundOrigin( WindowOrigin );
    m_pSearch = new NSSPushButton( QPixmap( NSS_PIC( "searchstudy.png" ) ), QPixmap( NSS_PIC( "searchstudy_hit.png" ) ), m_pTools );
    m_pSearch->setId( 1 );
    m_pSearch->setToggleButton( true );
    connect( m_pSearch, SIGNAL( play(int) ), this, SLOT( clickedID(int) ) );
    m_pSearch->setBackgroundPixmap( back );
    m_pSearch->setBackgroundOrigin( WindowOrigin );
    m_pNotes = new NSSPushButton( QPixmap( NSS_PIC( "notes.png" ) ), QPixmap( NSS_PIC( "notes_hit.png" ) ), m_pTools );
    m_pNotes->setId( 2 );
    m_pNotes->setToggleButton( true );
    connect( m_pNotes, SIGNAL( play(int) ), this, SLOT( clickedID(int) ) );
    m_pNotes->setBackgroundPixmap( back );
    m_pNotes->setBackgroundOrigin( WindowOrigin );
    m_pPencil = new NSSPushButton( QPixmap( NSS_PIC( "notespencil.png" ) ), QPixmap( NSS_PIC( "notespencil_hit.png" ) ), m_pTools );
    m_pPencil->setId( 3 );
    m_pPencil->setToggleButton( true );
    connect( m_pPencil, SIGNAL( play(int) ), this, SLOT( clickedID(int) ) );
    m_pPencil->setBackgroundPixmap( back );
    m_pPencil->setBackgroundOrigin( WindowOrigin );
    m_pSmear = new NSSPushButton( QPixmap( NSS_PIC( "smear.png" ) ), QPixmap( NSS_PIC( "smear_hit.png" ) ), m_pTools );
    m_pSmear->setId( 4 );
    m_pSmear->setToggleButton( true );
    connect( m_pSmear, SIGNAL( play(int) ), this, SLOT( clickedID(int) ) );
    m_pSmear->setBackgroundPixmap( back );
    m_pSmear->setBackgroundOrigin( WindowOrigin );
    m_buttons.append( m_pStandard );
    m_buttons.append( m_pSearch );
    m_buttons.append( m_pNotes );
    m_buttons.append( m_pPencil );
    m_buttons.append( m_pSmear );
    QHBoxLayout *layout = new QHBoxLayout( m_pTools, 0, 0 );
    layout->addStretch( 1 );
    layout->addWidget( m_pStandard, 0, AlignVCenter | AlignRight );
    layout->addSpacing( 3 );
    layout->addWidget( new NSSPushButton( QPixmap( NSS_PIC( "shuxian.png" ) ), QPixmap( NSS_PIC( "shuxian.png" ) ), m_pTools ), 0, AlignVCenter | AlignRight );
    layout->addSpacing( 3 );
    layout->addWidget( m_pSearch, 0, AlignVCenter | AlignRight );
    layout->addSpacing( 3 );
    layout->addWidget( new NSSPushButton( QPixmap( NSS_PIC( "shuxian.png" ) ), QPixmap( NSS_PIC( "shuxian.png" ) ), m_pTools ), 0, AlignVCenter | AlignRight );
    layout->addSpacing( 3 );
    layout->addWidget( m_pNotes, 0, AlignVCenter | AlignRight );
    layout->addSpacing( 3 );
    layout->addWidget( m_pPencil, 0, AlignVCenter | AlignRight );
    layout->addSpacing( 3 );
    layout->addWidget( m_pSmear, 0, AlignVCenter | AlignRight );
    m_pTimer = new QTimer( this );
    connect( m_pTimer, SIGNAL( timeout() ), this, SLOT( ScrollText() ) );
}

// path: the place in the package, its last digit is the page.
void NSSZhihongTextWindow::setCatalogIndex( const QString &path )
{
    printf( "-----NSSZhihongTextWindow::setCatalogIndex----- %s ---------\n", path.latin1() );
    m_catalog = path;
    m_key = path.left( path.length() - 2 );
    m_index = path.right( 1 ).toInt();
    QList<ZHihongText> texts;
    if ( m_pDriver ) {
        m_pDriver->cdDirIndexAbsPath( m_key );
        NSSDirClass *dir = m_pDriver->m_pDir;
        int n = dir->m_iCount;
        for ( int i = 0; i < n; i++ ) {
            int mark = dir->getDirMark( i );
            std::cout << ";mark = " << mark << std::endl;
            if ( mark == 2 ) {
                m_pDriver->cdDir( i );
                dir = m_pDriver->m_pDir;
                int sign = dir->getDirContentSign( i );
                std::cout << "sign = " << sign << std::endl;
                if ( sign == SIGN_KNOWLEDGE ) {
                    ZHihongText *item = new ZHihongText;
                    item->title = tr( dir->getDirName( i ).latin1() );
                    QString text = m_pDriver->m_pContentDir->getKnowContent( QString( "/tmp/nss" ) + "/zhihongtmp/", true );
                    text = NSSPublic::dealwithImg( m_pDriver, text, QString( "/tmp/nss" ) + "/zhihongtmp/" );
                    text = tr( text.latin1() );
                    text.replace( QRegExp( QChar( '\r' ) ), tr( "<br>" ) );
                    item->text = QTextCodec::codecForName( "GBK" )->fromUnicode( text );
                    texts.append( item );
                }
                else
                    NSSLOG( 497, ( "zhihong know library error  1111 !" ) );
                m_pDriver->backDir();
            }
            else
                NSSLOG( 504, ( "zhihong know library error! 2222 " ) );
        }
    }
    m_key = m_key.replace( QRegExp( "/" ), "#" );
    if ( m_key[0] == '#' )
        m_key = m_key.remove( 0, 1 );
    setText( texts );
}

void NSSZhihongTextWindow::setText( QList<ZHihongText> texts )
{
    m_texts = texts;
    m_titles.clear();
    for ( uint i = 0; i < m_texts.count(); i++ ) {
        QString title = "%1.%2 %3";
        title = title.arg( m_texts.count() ).arg( i + 1 ).arg( m_texts.at( i )->title );
        m_titles.append( title );
    }
    if ( m_texts.count() )
        setZhihongText();
}

void NSSZhihongTextWindow::selectedChapters( int index )
{
    if ( m_index != index && index >= 0 ) {
        m_index = index;
        m_pTimer->stop();
        m_direction = 0;
        setZhihongText();
    }
}

void NSSZhihongTextWindow::clickedLeft()
{
    if ( m_index > 0 ) {
        writeCurrentPancilNotes();
        m_index--;
        setZhihongText();
    }
}

void NSSZhihongTextWindow::clickedRight()
{
    if ( m_index < (int)m_texts.count() - 1 ) {
        writeCurrentPancilNotes();
        m_index++;
        setZhihongText();
    }
}

void NSSZhihongTextWindow::setZhihongText()
{
    if ( m_index >= 0 && m_index < (int)m_texts.count() ) {
        ZHihongText *text = m_texts.at( m_index );
        m_pTitle->setText( NSSPublic::getShortString( m_titles[m_index], m_pTitle->width(), font() ) );
        m_pCtrl->setText( tr( text->text.latin1() ) );
        m_ready = false;
        m_pBar->setValue( 0 );
        m_ready = true;
        if ( m_pDriver ) {
            QString file = QString( NSS_SETTINGS ) + "/notes/";
            file += QString::number( m_pDriver->bookId() ) + "_" + m_key + "_" + QString::number( m_index ) + ".png";
            m_pCtrl->setPencilPixmap( QPixmap( file ) );
        }
    }
    m_pLeft->setEnabled( m_index > 0 );
    m_pRight->setEnabled( m_index >= 0 && m_index < (int)m_texts.count() - 1 );
}

// RE: not called. Reads the marks of all pages.
void NSSZhihongTextWindow::readAllNotes()
{
    if ( m_pDriver ) {
        QString file = QString( NSS_SETTINGS ) + "/notes/";
        Config config( file + QString::number( m_pDriver->bookId() ) + ".not", Config::File );
        config.setGroup( m_key );
        for ( int i = 0; i < 100; i++ ) {
            QValueList<NotesPoints> points;
            QStringList list = config.readListEntry( QString::number( i ), ';' );
            for ( uint j = 0; j < list.count(); j++ ) {
                QStringList values = QStringList::split( QRegExp( "," ), list[j] );
                if ( values.count() == 4 ) {
                    NotesPoints point;
                    point.start.rx() = values[0].toInt();
                    point.start.ry() = values[1].toInt();
                    point.end.rx() = values[2].toInt();
                    point.end.ry() = values[3].toInt();
                    points.append( point );
                }
            }
            if ( points.count() )
                m_notes.insert( i, points );
        }
    }
}

// RE: not called.
QValueList<NotesPoints> NSSZhihongTextWindow::readNotes( int index )
{
    QString file = QString( NSS_SETTINGS ) + "/notes/";
    Config config( file + QString::number( m_pDriver->bookId() ) + ".not", Config::File );
    config.setGroup( m_key );
    QValueList<NotesPoints> points;
    QStringList list = config.readListEntry( QString::number( index ), ';' );
    for ( uint i = 0; i < list.count(); i++ ) {
        QStringList values = QStringList::split( QRegExp( "," ), list[i] );
        if ( values.count() == 4 ) {
            NotesPoints point;
            point.start.rx() = values[0].toInt();
            point.start.ry() = values[1].toInt();
            point.end.rx() = values[2].toInt();
            point.end.ry() = values[3].toInt();
            points.append( point );
        }
    }
    return points;
}

// RE: not called.
void NSSZhihongTextWindow::writeNotes()
{
    if ( !m_pDriver )
        return;
    QString file = QString( NSS_SETTINGS ) + "/notes/";
    CREATEDIR( file );
    Config config( file + QString::number( m_pDriver->bookId() ) + ".not", Config::File );
    config.setGroup( m_key );
    config.clearGroup();
    QMap<int, QValueList<NotesPoints> >::Iterator it;
    for ( it = m_notes.begin(); it != m_notes.end(); ++it ) {
        QValueList<NotesPoints> points = it.data();
        if ( !points.count() )
            continue;
        QString text = "";
        for ( uint i = 0; i < points.count(); i++ ) {
            NotesPoints point = points[i];
            text += QString::number( point.start.x() ) + "," + QString::number( point.start.y() ) + "," + QString::number( point.end.x() ) + "," +
                    QString::number( point.end.y() ) + ";";
        }
        config.writeEntry( QString::number( it.key() ), text );
    }
}

void NSSZhihongTextWindow::writeCurrentPancilNotes()
{
    QPixmap pm( m_pCtrl->getPencilPixmap() );
    if ( !pm.isNull() && m_pDriver ) {
        QString file = QString( NSS_SETTINGS ) + "/notes/";
        CREATEDIR( QString( NSS_SETTINGS ) + "/notes/" );
        file += QString::number( m_pDriver->bookId() ) + "_" + m_key + "_" + QString::number( m_index ) + ".png";
        pm.save( file, "PNG" );
    }
}

void NSSZhihongTextWindow::capture( const QString &text, const QRect &rect, const QPoint &pos )
{
    printf( "-----------------select text:%s -----------------\n", QTextCodec::codecForName( "GBK" )->fromUnicode( text ).data() );
    CaptureWord dlg( text, rect, pos, this, "CaptureWord", true );
    dlg.exec( 0 );
    m_pCtrl->clearSelection();
}

void NSSZhihongTextWindow::clickedID( int id )
{
    if ( m_state == id ) {
        m_buttons.at( id )->setOn( true );
        return;
    }
    for ( uint i = 0; i < m_buttons.count(); i++ )
        m_buttons.at( i )->setOn( false );
    m_buttons.at( id )->setOn( true );
    m_state = id;
    m_pCtrl->setStates( id );
    m_pTimer->stop();
}

bool NSSZhihongTextWindow::eventFilter( QObject *o, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        if ( ( (QKeyEvent *)e )->key() == Key_Up ) {
            m_pBar->setValue( m_pBar->value() - m_pBar->pageStep() );
            return true;
        }
        else if ( ( (QKeyEvent *)e )->key() == Key_Down ) {
            m_pBar->setValue( m_pBar->value() + m_pBar->pageStep() );
            return true;
        }
    }
    if ( o == this ) {
        if ( e->type() == QEvent::WindowDeactivate )
            releaseKeyboard();
        else if ( e->type() == QEvent::WindowActivate )
            grabKeyboard();
    }
    return QObject::eventFilter( o, e );
}

void NSSZhihongTextWindow::ScrollText()
{
    int value = 0;
    if ( m_direction == 1 ) {
        if ( m_pBar->value() == 0 ) {
            m_pTimer->stop();
            return;
        }
        value = m_pBar->value() - 5;
        if ( value < 0 )
            value = 0;
    }
    else if ( m_direction == 2 ) {
        if ( m_pBar->value() == m_pBar->maxValue() ) {
            m_pTimer->stop();
            return;
        }
        value = m_pBar->value() + 5;
        if ( value > m_pBar->maxValue() )
            value = m_pBar->maxValue();
    }
    m_pBar->setValue( value );
}

void NSSZhihongTextWindow::OnclickedType( int type )
{
    switch ( type ) {
    case 1:
    {
        int height = m_pCtrl->visibleHeight();
        int value = m_pCtrl->contentsY() - height;
        if ( value < 0 )
            value = 0;
        m_pBar->setValue( value );
        break;
    }
    case 2:
    {
        int height = m_pCtrl->visibleHeight();
        int value = m_pCtrl->contentsY() + height;
        if ( value > m_pBar->maxValue() )
            value = m_pBar->maxValue();
        m_pBar->setValue( value );
        break;
    }
    }
}

// Vendor bug: sideways only together with up or down.
void NSSZhihongTextWindow::OnScroll( int dx, int dy )
{
    if ( dy != 0 ) {
        if ( dy < 0 ) {
            if ( m_pBar->value() == m_pBar->maxValue() )
                return;
        }
        if ( m_pBar->value() == 0 && dy > 0 )
            return;
        int value = m_pBar->value() - dy;
        if ( value > m_pBar->maxValue() )
            value = m_pBar->maxValue();
        else if ( value < 0 )
            value = 0;
        m_pBar->setValue( value );
        if ( dx != 0 ) {
            if ( dx < 0 && m_pCtrl->horizontalScrollBar()->value() == m_pCtrl->horizontalScrollBar()->maxValue() )
                return;
            if ( m_pCtrl->horizontalScrollBar()->value() == 0 ) {
                if ( dx > 0 )
                    return;
            }
            value = m_pCtrl->horizontalScrollBar()->value() - dx;
            if ( value > m_pCtrl->horizontalScrollBar()->maxValue() )
                value = m_pCtrl->horizontalScrollBar()->maxValue();
            else if ( value < 0 )
                value = 0;
            m_pCtrl->horizontalScrollBar()->setValue( value );
        }
    }
}

void NSSZhihongTextWindow::contentsizechange( int, int h )
{
    if ( h > m_pCtrl->visibleHeight() ) {
        m_pBar->show();
        m_pBar->setMaxValue( h - m_pCtrl->visibleHeight() );
    }
    else
        m_pBar->hide();
}

void NSSZhihongTextWindow::vbarValueChange( int value )
{
    m_pCtrl->setContentsPos( m_pCtrl->horizontalScrollBar()->value(), value );
}

// RE: empty, not called.
void NSSZhihongTextWindow::clear()
{
}

void NSSZhihongTextWindow::OnclickedDouble()
{
}
