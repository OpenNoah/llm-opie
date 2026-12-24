#include <sqlite3.h>
#include <qcombobox.h>
#include <qdir.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include "datesetup.h"
#include "embedimage.h"
#include "findresult.h"
#include "mainwindow.h"
#include "recordlist.h"
#include "travelwindow.h"

static const char PICS[] = "/pics/np1000/travel/";
static const char modeNames[][12] = { "every day", "every week", "every month", "every year", "once", "today", "all" };
static const char DBNAME[] = "/mnt/UsrDisk/工具/日程管理/日程管理.db";
static const char COL_TYPE[] = "type";
static const char EDIT[] = "edit";
static const char VIEW[] = "view";
static const char NEW[] = "new";

// Height of a row in the list
#define ROW 22

MainWindow::MainWindow( QWidget *parent, const char *name, bool modal )
    : NMQDialog( parent, name, modal, 0, TRUE )
{
    setCaption( tr( "travel" ) );
    setName( "NK2rcglmainwindow" );
    m_busy = FALSE;
    createChildWidget();
    layoutChildWidget();
    listRecord( 6 );
    m_list->setCurrentItem( m_list->firstChild() );
    m_deleting = new QLabel( tr( "delete..." ), this );
    m_deleting->setFixedSize( 80, 30 );
    m_deleting->setFrameStyle( QFrame::WinPanel | QFrame::Raised );
    m_deleting->move( 100, 60 );
    m_deleting->hide();
    connect( m_mode, SIGNAL(activated( int )), this, SLOT(listRecord( int )) );
    connect( m_list, SIGNAL(doubleClicked(QListViewItem *)), this, SLOT(toPreviewRecord()) );
}

MainWindow::~MainWindow()
{
    delete m_list;
    delete m_top;
    delete m_layout;
}

void MainWindow::createChildWidget()
{
    m_modeLabel = new QLabel( tr( "mode" ), this );
    m_modeLabel->setAlignment( AlignCenter );
    m_mode = new QComboBox( this );
    for ( int i = 0; i < 7; i++ )
        m_mode->insertItem( tr( *( modeNames + i ) ) );
    m_mode->setCurrentItem( 6 );
    m_mode->setEnabled( FALSE );
    m_today = new QLabel( tr( "today is " ) + MyDate( QDate::currentDate() ).toString( "yyyy/MM/dd" ), this );
    m_list = new RecordList( this );
    QDir dir;
    QString path = tr( "/mnt/UsrDisk/工具/日程管理/" );
    QString sub;
    uint i = 0;
    uint n = path.length();
    do {
        i = path.find( '/', i ) + 1;
        sub = path.left( i );
        dir.setPath( QTextCodec::codecForName( "gb2312" )->toUnicode( sub.latin1() ) );
        if ( !dir.exists() )
            dir.mkdir( QTextCodec::codecForName( "gb2312" )->toUnicode( sub.latin1() ) );
    } while ( i < n );
    m_list->setDBName( DBNAME );
    m_list->setAllColumnsShowFocus( TRUE );
    m_list->addColumn( "" );
    m_list->setColumnWidth( 0, 20 );
    m_list->addColumn( "  " + tr( "type" ) );
    m_list->setColumnWidth( 1, 70 );
    m_list->addColumn( " " + tr( "time" ) );
    m_list->setColumnWidth( 2, 60 );
    m_list->addColumn( "       " + tr( "content" ) );
    m_list->setColumnWidth( 3, 150 );
    m_list->setColumnWidthMode( 3, QListView::Maximum );
    m_list->setShowSortIndicator( TRUE );
    SetCustomButtons( 4 );
}

void MainWindow::layoutChildWidget()
{
    m_top = new QHBoxLayout();
    m_top->setAlignment( AlignLeft );
    m_top->addWidget( m_modeLabel );
    m_top->addWidget( m_mode );
    m_top->addStretch( 10 );
    m_top->addWidget( m_today );
    m_layout = new QVBoxLayout( this, 0, 4 );
    m_layout->setAlignment( AlignBottom );
    m_layout->addWidget( m_list );
    m_layout->setResizeMode( QLayout::FreeResize );
}

void MainWindow::listRecord( int mode )
{
    if ( mode == 6 )
        m_list->listRecord( 0, 0 );
    else if ( mode == 5 )
        m_list->listSomeDayRecord( MyDate( QDate::currentDate() ) );
    else
        m_list->listRecord( COL_TYPE, mode );
}

void MainWindow::setCurrentItem( long index )
{
    listRecord( m_mode->currentItem() );
    int row = index;
    if ( index == m_list->childCount() )
        row = index - 1;
    if ( row >= 0 ) {
        QListViewItemIterator it( m_list );
        it += row;
        m_list->setCurrentItem( it.current() );
        m_list->setFocus();
        m_list->setSelected( it.current(), TRUE );
    }
}

int MainWindow::createChildWindow( unsigned int id, bool edit, QString caption )
{
    TravelWindow *w = new TravelWindow( id, edit, caption, this );
    w->showMaximized();
    w->exec( FALSE );
    int changed = w->getChanged();
    delete w;
    return changed;
}

void MainWindow::toEditRecord()
{
    editRecord( TRUE );
}

void MainWindow::toPreviewRecord()
{
    editRecord( FALSE );
}

void MainWindow::editRecord( bool edit )
{
    QListViewItem *item = m_list->currentItem();
    if ( item ) {
        int pos = m_list->itemPos( item );
        QString caption;
        if ( edit )
            caption = tr( EDIT );
        else
            caption = tr( VIEW );
        if ( createChildWindow( item->text( 4 ).toInt(), edit, caption ) >= 3 )
            setCurrentItem( pos / ROW );
    }
}

void MainWindow::addRecord()
{
    if ( createChildWindow( 0, TRUE, tr( NEW ) ) >= 3 ) {
        listRecord( 6 );
        setCurrentItem( 0 );
    }
}

void MainWindow::deleteOneRecord()
{
    if ( m_list->currentItem() ) {
        if ( QMessageBox::warning( this, tr( "delete travel record" ), tr( "delete Record ?" ),
                                   tr( "&Yes" ), tr( "&No" ) ) == 0 ) {
            m_deleting->show();
            QTimer::singleShot( 1000, this, SLOT(deleteRecordRcgl()) );
        }
    }
}

void MainWindow::deleteRecordRcgl()
{
    QListViewItem *item = m_list->currentItem();
    int pos = m_list->itemPos( item );
    m_list->deleteOneRecord( item );
    m_deleting->hide();
    setCurrentItem( pos / ROW );
    sqlite3 *db = 0;
    if ( sqlite3_open( NOAH_PATH_C( DBNAME ), &db ) == 0 ) {
        QDateTime now = QDateTime::currentDateTime();
        int id = TravelWindow::AlarmId( db );
        TravelWindow::nextAlarm( now, db, id );
    }
    sqlite3_close( db );
}

void MainWindow::findRecord()
{
    if ( m_busy )
        return;
    m_busy = TRUE;
    QListViewItem *item = m_list->currentItem();
    int pos = m_list->itemPos( item );
    QString s = DateSetup::exec( MyDate( QDate::currentDate() ).toString( "yy-mm-dd" ), this );
    if ( s.isEmpty() ) {
        m_busy = FALSE;
        return;
    }
    MyDate date( MyDate::StringToDate( s ) );
    FindResult *w = new FindResult( this );
    w->setCaption( tr( "find" ) );
    w->setDBName( DBNAME );
    w->showMaximized();
    w->listSomeDayRecord( date );
    w->exec( FALSE );
    delete w;
    // RE: vendor bug: the position in pixels, not the row
#ifdef NOAH_HOST_PORT
    setCurrentItem( pos / ROW );
#else
    setCurrentItem( pos );
#endif
    m_busy = FALSE;
}

void MainWindow::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Enter )
        toPreviewRecord();
    else
        QDialog::keyPressEvent( e );
}

QImage MainWindow::GetButtonImage( WindowDecorationInterface::Button b, int state ) const
{
    QString path = QPEApplication::qpeDir() + PICS;
    switch ( b ) {
    case WindowDecorationInterface::ExtraD:
        path += "add";
        break;
    case WindowDecorationInterface::ExtraC:
        path += "edit";
        break;
    case WindowDecorationInterface::ExtraB:
        path += "delete";
        break;
    case WindowDecorationInterface::ExtraA:
        path += "search";
        break;
    }
    if ( state == 3 )
        path += "_clk.png";
    else
        path += ".png";
    return QImage( qembed_findData( path.latin1() ) );
}

QString MainWindow::GetButtonTip( WindowDecorationInterface::Button b )
{
    QString tip = "";
    switch ( b ) {
    case WindowDecorationInterface::ExtraA:
        tip = tr( "find a item" );
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr( "delete the select item" );
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr( "edit the select item" );
        break;
    case WindowDecorationInterface::ExtraD:
        tip = tr( "add a item" );
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip( b );
        break;
    }
    return tip;
}

void MainWindow::ButtonClicked( WindowDecorationInterface::Button b )
{
    switch ( b ) {
    case WindowDecorationInterface::ExtraD:
        addRecord();
        break;
    case WindowDecorationInterface::ExtraC:
        toEditRecord();
        break;
    case WindowDecorationInterface::ExtraB:
        deleteOneRecord();
        break;
    case WindowDecorationInterface::ExtraA:
        findRecord();
        break;
    }
}
