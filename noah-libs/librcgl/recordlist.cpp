#include <stdlib.h>
#include <sqlite3.h>
#include <qdir.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qpe/qpeapplication.h>
#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include "nk2pimdo.h"
#include "recordlist.h"

static const char DBNAME[] = "/mnt/UsrDisk/工具/日程管理/日程管理.db";
static const char TABLE[] = "Travel";
static const char COL_TYPE[] = "type";
static const char COL_DATE[] = "frequence";
static const char typeNames[][12] = { "every day", "every week", "every month", "every year", "once" };
static const char PICS[] = "/pics/np1000/travel/";

RecordList::RecordList( QWidget *parent, char *name )
    : QListView( parent, name ), m_unused( 0 )
{
    QDir dir( QPEApplication::qpeDir() + "data" );
    dir.mkdir( "travel" );
    m_dbName = "";
    connect( this, SIGNAL(clicked(QListViewItem *)), this, SLOT(clickedSlot(QListViewItem *)) );
}

RecordList::~RecordList()
{
}

void RecordList::setDBName( const char *name )
{
    m_dbName = QString( name );
}

QString RecordList::currentDBName()
{
    return m_dbName;
}

void RecordList::listRecord( const char *column, long value )
{
    char *sql;
    if ( !column )
        sql = sqlite3_mprintf( "select rowid, * from %q;", TABLE );
    else
        sql = sqlite3_mprintf( "select rowid, * from %q where %q=%u;", TABLE, column, value );
    SelectFromDB( sql );
}

int RecordList::listSomeDayRecord( MyDate date )
{
    QString s = date.toString( "yyyy-mm-dd" );
    char *sql = sqlite3_mprintf( "select rowid, * from %q where (%q=0) or (%q=1 and %q like '%%-0%u') or (%q=2 and %q like '%%-%q') or (%q=3 and %q like '%%-%q') or (%q=4 and %q='%q');",
                                 TABLE, COL_TYPE, COL_TYPE, COL_DATE, date.dayOfWeek(),
                                 COL_TYPE, COL_DATE, s.mid( 8, 2 ).utf8().data(),
                                 COL_TYPE, COL_DATE, s.mid( 5, 5 ).utf8().data(),
                                 COL_TYPE, COL_DATE, s.utf8().data() );
    return SelectFromDB( sql );
}

// Number of entries, -1: error; frees sql.
int RecordList::SelectFromDB( char *sql )
{
    sqlite3 *db;
    int rows, columns;
    char **result;
    if ( sqlite3_open( NOAH_PATH_C( DBNAME ), &db ) == 0 ) {
        if ( sqlite3_get_table( db, sql, &result, &rows, &columns, 0 ) == 0 ) {
            clear();
            for ( int i = 0; i < rows; i++ )
                setRecordTitle( &result[( i + 1 ) * columns] );
        }
        sqlite3_free_table( result );
        sqlite3_free( sql );
        sqlite3_close( db );
        return rows;
    }
    sqlite3_free( sql );
    return -1;
}

void RecordList::setRecordTitle( char **row )
{
    QDate date;
    QString s;
    QTime time;
    QListViewItem *item = new QListViewItem( this );
    date = MyDate::StringToDate( QString::fromUtf8( row[2] ) );
    item->setText( 1, determineTypeName( atoi( row[1] ), date ) );
    item->setText( 2, QString::fromUtf8( row[3] ).left( 5 ) );
    time = MyTime::StringToTime( QString::fromUtf8( row[5] ) );
    if ( time.second() > 0 ) {
        QString path = QPEApplication::qpeDir() + PICS;
        item->setPixmap( 0, QPixmap( path + "ring.png" ) );
    }
    s = QString::fromUtf8( row[6] );
    s.replace( QRegExp( "\n" ), " " );
    if ( s.length() > 8 ) {
        s.truncate( 8 );
        s.insert( 8, "..." );
    }
    item->setText( 3, s );
    item->setText( 4, QString::fromUtf8( row[0] ) );
}

QString RecordList::determineTypeName( long type, QDate &date )
{
    QString s = tr( typeNames[type] );
    switch ( type ) {
    case 1:
        s = tr( "every" ) + tr( QDate::currentDate().dayName( date.day() ).latin1() );
        break;
    case 2:
        s += QString::number( date.day() ) + tr( "day" );
        break;
    case 3:
        s += MyDate( date.year(), date.month(), date.day() ).toString( "MM.dd" );
        break;
    case 4:
        s = tr( "once" );
        break;
    }
    return s;
}

void RecordList::deleteOneRecord( QListViewItem *item )
{
    sqlite3 *db;
    if ( sqlite3_open( NOAH_PATH_C( DBNAME ), &db ) != 0 )
        return;
    char *sql = sqlite3_mprintf( "delete from %q where rowid=%u;", TABLE, item->text( 4 ).toUInt() );
    if ( sqlite3_exec( db, sql, 0, 0, 0 ) == 0 ) {
        // RE: vendor bug: the text of the first command is not freed
        sql = sqlite3_mprintf( "VACUUM %q;", TABLE );
        sqlite3_exec( db, sql, 0, 0, 0 );
        sqlite3_free( sql );
        sqlite3_close( db );
        takeItem( item );
    } else {
        sqlite3_free( sql );
        sqlite3_close( db );
        if ( NK2PimDelRecInRam( DBNAME, TABLE, item->text( 4 ).toUInt() ) == 0 )
            takeItem( item );
    }
}

void RecordList::clickedSlot( QListViewItem *item )
{
    if ( item )
        emit doubleClicked( item );
}

#ifdef NOAH_HOST_RESIZE
// The last column, the text, takes the room of a larger window.
void RecordList::resizeEvent( QResizeEvent *e )
{
    QListView::resizeEvent( e );
    int x = 0;
    for ( int i = 0; i < columns() - 1; i++ )
        x += columnWidth( i );
    if ( width() > 324 && columns() )
        setColumnWidth( columns() - 1, visibleWidth() - x );
}
#endif

void RecordList::keyPressEvent( QKeyEvent *e )
{
    switch ( e->key() ) {
    case Key_Prior: {
        QListViewItemIterator it( currentItem() );
        it -= 7;
        if ( it.current() )
            setCurrentItem( it.current() );
        else
            setCurrentItem( firstChild() );
        scrollBy( 0, -160 );
        break;
    }
    case Key_Next: {
        QListViewItemIterator it( currentItem() );
        it += 7;
        if ( it.current() )
            setCurrentItem( it.current() );
        else {
            QListViewItemIterator last( this );
            last += childCount() - 1;
            setCurrentItem( last.current() );
        }
        scrollBy( 0, 160 );
        break;
    }
    default:
        QListView::keyPressEvent( e );
    }
}
