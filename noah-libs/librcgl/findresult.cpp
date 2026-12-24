#include <sqlite3.h>
#include <qlayout.h>
#include <qlistview.h>
#include <qregexp.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include "findresult.h"
#include "mainwindow.h"
#include "recordlist.h"
#include "travelwindow.h"

static const char DBNAME[] = "/mnt/UsrDisk/工具/日程管理/日程管理.db";
static const char VIEW[] = "view";
static const char typeNames[][12] = { "every day", "every week", "every month", "every year", "once" };
static const char TABLE[] = "Travel";
static const char COL_TYPE[] = "type";
static const char COL_DATE[] = "frequence";

FindResult::FindResult( QWidget *parent, char *name )
    : NMQDialog( parent, name, TRUE, 0, TRUE )
{
    clearWFlags( WStyle_ContextHelp );
    qt_vendor_reserved = TRUE;
    m_list = new RecordList( this );
    m_list->setAllColumnsShowFocus( TRUE );
    m_list->addColumn( " " + tr( "type" ) );
    m_list->setColumnWidth( 0, 60 );
    m_list->addColumn( " " + tr( "time" ) );
    m_list->setColumnWidth( 1, 60 );
    m_list->addColumn( "         " + tr( "content" ) );
    m_list->setColumnWidth( 2, 180 );
    m_list->setDBName( "" );
    m_layout = new QVBoxLayout( this );
    m_layout->addWidget( m_list );
    connect( m_list, SIGNAL(clicked(QListViewItem *)), this, SLOT(toPreviewRecord( QListViewItem * )) );
}

FindResult::~FindResult()
{
    delete m_list;
    delete m_layout;
}

void FindResult::setDBName( const char *name )
{
    m_list->setDBName( name );
}

int FindResult::listSomeDayRecord( MyDate date )
{
    QString s = date.toString( "yyyy-mm-dd" );
    char *sql = sqlite3_mprintf( "select rowid, * from %q where (%q=0) or (%q=1 and %q like '%%-0%u') or (%q=2 and %q like '%%-%q') or (%q=3 and %q like '%%-%q') or (%q=4 and %q='%q');",
                                 TABLE, COL_TYPE, COL_TYPE, COL_DATE, date.dayOfWeek(),
                                 COL_TYPE, COL_DATE, s.mid( 8, 2 ).utf8().data(),
                                 COL_TYPE, COL_DATE, s.mid( 5, 5 ).utf8().data(),
                                 COL_TYPE, COL_DATE, s.utf8().data() );
    sqlite3 *db;
    int rows, columns;
    char **result;
    if ( sqlite3_open( NOAH_PATH_C( DBNAME ), &db ) == 0 ) {
        if ( sqlite3_get_table( db, sql, &result, &rows, &columns, 0 ) == 0 ) {
            m_list->clear();
            for ( int i = 0; i < rows; i++ )
                setRecordTitle( &result[( i + 1 ) * columns] );
        }
        sqlite3_free_table( result );
        sqlite3_free( sql );
        sqlite3_close( db );
        m_list->setCurrentItem( m_list->firstChild() );
        setCaption( caption() + "-[" + date.toString( "yyyy/mm/dd" ) + "]" );
        return rows;
    }
    sqlite3_free( sql );
    return -1;
}

void FindResult::setRecordTitle( char **row )
{
    QString s;
    QListViewItem *item = new QListViewItem( m_list );
    s = QString::fromUtf8( row[1] );
    item->setText( 0, tr( typeNames[s.toInt()] ) );
    item->setText( 1, QString::fromUtf8( row[3] ) );
    MyTime::StringToTime( QString::fromUtf8( row[5] ) );
    s = QString::fromUtf8( row[6] );
    s.replace( QRegExp( "\n" ), " " );
    if ( s.length() > 10 ) {
        s.truncate( 10 );
        s.insert( 10, "..." );
    }
    item->setText( 2, s );
    item->setText( 3, QString::fromUtf8( row[0] ) );
}

void FindResult::toPreviewRecord( QListViewItem *item )
{
    if ( item ) {
        if ( createChildWindow( item->text( 3 ).toInt(), FALSE, tr( VIEW ) ) )
            accept();
    }
}

bool FindResult::createChildWindow( unsigned int id, bool edit, QString caption )
{
    TravelWindow *w = new TravelWindow( id, edit, caption, this );
    w->showMaximized();
    w->exec( FALSE );
    int changed = w->getChanged();
    delete w;
    return changed >= 3;
}

void FindResult::showOneDayTravel( QWidget *parent, QDate date )
{
    QTranslator translator( 0 );
    translator.load( "rcgl_cn", QPEApplication::qpeDir() + "i18n/zh_CN" );
    qApp->installTranslator( &translator );
    FindResult *w = new FindResult( parent );
    w->setCaption( tr( "find" ) );
    w->setDBName( DBNAME );
    w->showMaximized();
    w->listSomeDayRecord( MyDate( date ) );
    int ret = w->exec( FALSE );
    delete w;
    if ( ret == QDialog::Accepted ) {
        MainWindow *m = new MainWindow( parent, "mwlist", TRUE );
        m->showMaximized();
        m->exec( FALSE );
        delete m;
    }
    qApp->removeTranslator( &translator );
}
