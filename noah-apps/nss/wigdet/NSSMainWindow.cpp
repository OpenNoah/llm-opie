#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <qapplication.h>
#include <qfile.h>
#include <qpe/config.h>
#include "NSSCollectionWindget.h"
#include "NSSErrorBookWindget.h"
#include "NSSLabelButton.h"
#include "NSSLibDlg.h"
#include "NSSMainWindow.h"
#include "NSSPublic.h"
#include "NSSSelectBook.h"
#include "NSSTester.h"

#define NSS_VERSION  "V1.3.16.20100903"

static const char *version = NSS_VERSION;

static QString bookNames[9] = {
    "yuwen", "yingyu", "shuxue", "wuli", "huaxue", "dili", "shengwu", "lishi", "zhengzhi"
};

// Where the back of each book takes the pen
static QRect bookRects[9] = {
    QRect( 0, 11, 34, 112 ), QRect( 0, 11, 35, 112 ), QRect( 0, 11, 35, 112 ), QRect( 0, 11, 35, 112 ), QRect( 0, 11, 37, 112 ),
    QRect( 7, 11, 35, 112 ), QRect( 11, 11, 35, 112 ), QRect( 20, 11, 36, 112 ), QRect( 16, 11, 32, 112 )
};

static const int bookX[10] = { 3, 37, 72, 107, 142, 179, 214, 249, 285, 317 };

NSSMainWindow::NSSMainWindow( QWidget *parent, const char * )
    : NSSQDialog( parent, "mainwindow" )
{
    initUI();
    printf( "[NSS] version:%s\n", version );
    printf( "[NSS] font name :%s  font size: %d\n", font().family().latin1(), font().pointSize() );
    installEventFilter( this );
    DELETEDIR( "/tmp/nss" );
    CREATEDIR( "/tmp/nss" );
    CREATEDIR( "/mnt/UsrDisk/九科同步" );
}

NSSMainWindow::~NSSMainWindow()
{
    printf( "NSSMainWindow exit !!!!!!!!!!!!!!!!!!!!!\n" );
    removeEventFilter( this );
    DELETEDIR( "/tmp/nss" );
}

void NSSMainWindow::closewindow()
{
    close();
}

// vendor: empty
// RE: empty, not called.
void NSSMainWindow::refresh()
{
}

void NSSMainWindow::customEvent( QCustomEvent * )
{
}

void NSSMainWindow::RefreshCount()
{
    QApplication::postEvent( qApp->mainWidget(), new QCustomEvent( 1100 ) );
}

QWidget *NSSMainWindow::getPre( QWidget *widget )
{
    NSSOverlapButton *book = m_order.last();
    while ( book ) {
        if ( book == widget ) {
            book = m_order.prev();
            if ( !book )
                book = m_order.last();
            return book;
        }
        book = m_order.prev();
    }
    return 0;
}

QWidget *NSSMainWindow::getNext( QWidget *widget )
{
    NSSOverlapButton *book = m_order.first();
    while ( book ) {
        if ( book == widget ) {
            book = m_order.next();
            if ( !book )
                book = m_order.first();
            return book;
        }
        book = m_order.next();
    }
    return 0;
}

bool NSSMainWindow::eventFilter( QObject *o, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        QKeyEvent *key = (QKeyEvent *)e;
        if ( key->key() == Key_Right || key->key() == Key_Down ) {
            QWidget *next = getNext( focusWidget() );
            if ( next )
                next->setFocus();
            else if ( m_order.first() )
                m_order.first()->setFocus();
            return true;
        }
        if ( key->key() == Key_Left || key->key() == Key_Up ) {
            QWidget *pre = getPre( focusWidget() );
            if ( pre )
                pre->setFocus();
            else if ( m_order.last() )
                m_order.last()->setFocus();
            return true;
        }
    }
    return QObject::eventFilter( o, e );
}

// A package on the command line is opened at once.
void NSSMainWindow::setPassFile( const char *file )
{
    QString name( file );
    if ( QFile::exists( tr( name.latin1() ) ) ) {
        NSSLibDlg *dlg = new NSSLibDlg( name, this );
        dlg->exec();
        delete dlg;
        RefreshCount();
    }
}

void NSSMainWindow::clickedId( int id )
{
    printf( "id %d\n", id );
    switch ( id ) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    {
        Config config( "nssconfig" );
        config.setGroup( "SELETEDBOOK" );
        QString file = config.readEntry( QString::number( id ), "" );
        printf( "---------- book name :%s-----------------\n", file.latin1() );
        if ( !QFile::exists( tr( file.latin1() ) ) ) {
            file = "";
            NSSSelectBook *dlg = new NSSSelectBook( id, this, "nss_selectbook" );
            if ( dlg->exec() == QDialog::Accepted )
                file = dlg->getSelectedBook();
            delete dlg;
        }
        if ( QFile::exists( tr( file.latin1() ) ) ) {
            NSSLibDlg *dlg = new NSSLibDlg( file, this, "", id );
            dlg->exec();
            delete dlg;
        }
        break;
    }
    case 9:
    {
        NSSErrorBookWindget *dlg = new NSSErrorBookWindget( this );
        dlg->initData();
        if ( dlg->exec() == QDialog::Accepted ) {
            QList<ErrorSubject> list = dlg->getConquerList();
            delete dlg;
            if ( list.count() ) {
                NSSPublic::PubIntoType = INTO_ERRORBOOK;
                NSSTester *tester = new NSSTester( 0, 0, this );
                tester->setTestList( list );
                tester->exec();
                delete tester;
                NSSPublic::PubIntoType = INTO_LEARN;
            }
        }
        else
            delete dlg;
        break;
    }
    case 10:
    {
        NSSCollectionWindget *dlg = new NSSCollectionWindget( this );
        if ( dlg->exec() == QDialog::Accepted ) {
            QList<ErrorSubject> list = dlg->getConquerList();
            delete dlg;
            if ( list.count() ) {
                NSSPublic::PubIntoType = INTO_EXAM;
                NSSTester *tester = new NSSTester( 0, 0, this );
                tester->setTestList( list );
                tester->exec();
                delete tester;
                NSSPublic::PubIntoType = INTO_LEARN;
            }
        }
        else
            delete dlg;
        break;
    }
    }
}

NSSOverlapButton *NSSMainWindow::CreateBt( int id, const QRect &rect, const QPixmap &back, int right )
{
    NSSOverlapButton *book = new NSSOverlapButton( QPixmap( NSS_PIC( ( bookNames[id] + ".png" ) ) ), this );
    book->setId( id );
    book->setRegion( QRegion( rect ) );
    book->setRaise( 25 );
    int x;
    if ( right )
        x = bookX[id + 1] - book->width();
    else
        x = bookX[id];
    book->move( x, 219 - book->height() );
    connect( book, SIGNAL( clicked(int) ), this, SLOT( clickedId(int) ) );
    connect( book, SIGNAL( enter(int) ), this, SLOT( clickedId(int) ) );
    book->installEventFilter( this );
    book->setBackgroundPixmap( back );
    book->setBackgroundOrigin( ParentOrigin );
    return book;
}

void NSSMainWindow::initUI()
{
    QPixmap back( NSS_PIC( "mainwindowback.png" ) );
    setBackgroundPixmap( back );
    m_pBooks[0] = CreateBt( 0, bookRects[0], back, 0 );
    m_pBooks[1] = CreateBt( 1, bookRects[1], back, 0 );
    m_pBooks[2] = CreateBt( 2, bookRects[2], back, 0 );
    m_pBooks[3] = CreateBt( 3, bookRects[3], back, 0 );
    m_pBooks[8] = CreateBt( 8, bookRects[8], back, 1 );
    m_pBooks[7] = CreateBt( 7, bookRects[7], back, 1 );
    m_pBooks[6] = CreateBt( 6, bookRects[6], back, 1 );
    m_pBooks[5] = CreateBt( 5, bookRects[5], back, 1 );
    m_pBooks[4] = CreateBt( 4, bookRects[4], back, 1 );
    m_order.append( m_pBooks[0] );
    m_order.append( m_pBooks[1] );
    m_order.append( m_pBooks[2] );
    m_order.append( m_pBooks[3] );
    m_order.append( m_pBooks[4] );
    m_order.append( m_pBooks[5] );
    m_order.append( m_pBooks[6] );
    m_order.append( m_pBooks[7] );
    m_order.append( m_pBooks[8] );
    NSSPushButton *errors = new NSSPushButton( QPixmap( NSS_PIC( "errorbook.png" ) ), QPixmap( NSS_PIC( "errorbook.png" ) ), this );
    errors->setId( 9 );
    errors->setBackgroundPixmap( back );
    errors->setBackgroundOrigin( ParentOrigin );
    connect( errors, SIGNAL( play(int) ), this, SLOT( clickedId(int) ) );
    errors->move( 8, 11 );
    NSSPushButton *favorites = new NSSPushButton( QPixmap( NSS_PIC( "shoucang.png" ) ), QPixmap( NSS_PIC( "shoucang.png" ) ), this );
    favorites->setId( 10 );
    favorites->setBackgroundPixmap( back );
    favorites->setBackgroundOrigin( ParentOrigin );
    connect( favorites, SIGNAL( play(int) ), this, SLOT( clickedId(int) ) );
    favorites->move( errors->x() + errors->width() + 3, 11 );
    NSSLabelButton *helpButton = new NSSLabelButton( QPixmap( NSS_PIC( "redhelp.png" ) ), QPixmap( NSS_PIC( "redhelp_hit.png" ) ), this );
    helpButton->move( 247, 13 );
    connect( helpButton, SIGNAL( clicked() ), this, SLOT( help() ) );
    NSSLabelButton *exitButton = new NSSLabelButton( QPixmap( NSS_PIC( "redexit.png" ) ), QPixmap( NSS_PIC( "redexit_hit.png" ) ), this );
    exitButton->move( helpButton->x() + helpButton->width() + 3, 13 );
    connect( exitButton, SIGNAL( clicked() ), this, SLOT( closewindow() ) );
}
