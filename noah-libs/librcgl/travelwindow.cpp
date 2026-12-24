#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/vfs.h>
#include <unistd.h>
#include <qcombobox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qscrollview.h>
#include <qpe/alarmserver.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include "datesetup.h"
#include "embedimage.h"
#include "nk2pimdo.h"
#include "nlineedit.h"
#include "setreminder.h"
#include "textedit.h"
#include "timeinput.h"
#include "travelwindow.h"

static const char PICS[] = "/pics/np1000/travel/";
static const char TABLE[] = "Travel";
static const char DBNAME[] = "/mnt/UsrDisk/工具/日程管理/日程管理.db";
static const char NEW[] = "new";
static const char EDIT[] = "edit";
static const char typeNames[][12] = { "every day", "every week", "every month", "every year", "once" };
static const char COL_TYPE[] = "type";
static const char COL_TYPE_T[] = "integer";
static const char COL_DATE[] = "frequence";
static const char COL_DATE_T[] = "date";
static const char COL_START[] = "start_time";
static const char COL_START_T[] = "time";
static const char COL_END[] = "end_time";
static const char COL_END_T[] = "time";
static const char COL_REMINDER[] = "reminder";
static const char COL_REMINDER_T[] = "time";
static const char COL_CONTENT[] = "content";
static const char COL_CONTENT_T[] = "text";
static const char CHANNEL[] = "QPE/Application/rcglalarm";

TravelWindow::TravelWindow( long id, bool edit, QString &caption, QWidget *parent, const char *name )
    : NMQDialog( parent, name, TRUE, 0, TRUE )
{
    qt_vendor_reserved = TRUE;
    setCaption( caption );
    setName( "NK2rcgltravel" );
    setFixedSize( 320, 214 );
    m_edit = edit;
    m_id = id;
    m_changed = 0;
    m_busy = FALSE;
    initialProperty();
    createChildWidget();
    initChildContent();
    layoutChild();
    initialRecord();
    if ( m_edit ) {
        initialConnect();
        if ( id == 0 ) {
            m_changed = 2;
            setName( "NK2rcgladd" );
        } else {
            m_changed = 0;
            setName( "NK2rcgledit" );
        }
    }
}

TravelWindow::~TravelWindow()
{
    sqlite3_close( m_db );
    Global::hideInputMethod();
    removeAllChild();
}

void TravelWindow::removeAllChild()
{
    delete m_typeLabel;
    delete m_typeText;
    delete m_type;
    delete m_nameLabel;
    delete m_nameText;
    delete m_name;
    delete m_timeLabel;
    delete m_timeText;
    delete m_reminderLabel;
    delete m_reminderText;
    delete m_contentLabel;
    delete m_content;
    delete m_typeBox;
    delete m_timeBox;
    // RE: vendor bug: m_reminderBox is left out
    delete m_labelBox;
    delete m_contentBox;
    delete m_frameLayout;
}

void TravelWindow::initialProperty()
{
    m_date = MyDate( QDate::currentDate() );
    m_start = MyTime( QTime::currentTime() );
    m_end = m_start;
    m_reminder = MyTime( 0, 0, 0 );
}

void TravelWindow::typeNameReceiver( int type )
{
    QDate date = QDate::currentDate();
    if ( type == 1 )
        m_date.setYMD( date.year(), date.month(), date.dayOfWeek() );
    else
        m_date.setYMD( date.year(), date.month(), date.day() );
    setTravelChanged();
    updateTypeName( type );
}

void TravelWindow::initChildContent()
{
    m_typeText->setReadOnly( TRUE );
    m_nameText->setReadOnly( TRUE );
    m_timeText->setReadOnly( TRUE );
    m_reminderText->setReadOnly( TRUE );
    m_content->setReadOnly( !m_edit );
    m_type->clear();
    for ( int i = 0; i < 5; i++ )
        m_type->insertItem( tr( *( typeNames + i ) ) );
    updateTimeTxt();
    updateReminder();
}

void TravelWindow::layoutChild()
{
    m_typeBox->addWidget( m_typeLabel );
    m_typeBox->addWidget( m_type );
    m_typeBox->addWidget( m_typeText );
    m_typeBox->addWidget( m_nameLabel );
    m_typeBox->addWidget( m_name );
    m_typeBox->addWidget( m_nameText );
    m_typeBox->addSpacing( 2 );
    m_timeBox->addWidget( m_timeLabel );
    m_timeBox->addWidget( m_timeText );
    m_timeBox->addSpacing( 2 );
    m_reminderBox->addWidget( m_reminderLabel );
    m_reminderBox->addWidget( m_reminderText );
    m_reminderBox->addSpacing( 2 );
    m_labelBox->addWidget( m_contentLabel );
    m_contentBox->addLayout( m_labelBox );
    m_contentBox->addWidget( m_content );
    m_contentBox->addSpacing( 2 );
    m_frameLayout->addSpacing( 2 );
    m_frameLayout->addLayout( m_typeBox );
    m_frameLayout->addLayout( m_timeBox );
    m_frameLayout->addLayout( m_reminderBox );
    m_frameLayout->addLayout( m_contentBox );
    m_frameLayout->setResizeMode( QLayout::FreeResize );
}

void TravelWindow::initialConnect()
{
    connect( m_timeText, SIGNAL(clicked()), this, SLOT(editTime()) );
    connect( m_nameText, SIGNAL(clicked()), this, SLOT(editTypeNameTxt()) );
    connect( m_name, SIGNAL(activated( int )), this, SLOT(editTypeNameCmbox( int )) );
    connect( m_reminderText, SIGNAL(clicked()), this, SLOT(editReminder()) );
    connect( m_type, SIGNAL(activated( int )), this, SLOT(typeNameReceiver( int )) );
    connect( m_content, SIGNAL(textChanged()), this, SLOT(setTravelChanged()) );
}

void TravelWindow::initialRecord()
{
    if ( sqlite3_open( NOAH_PATH_C( DBNAME ), &m_db ) != 0 || createDataBase() != 0 )
        m_changed = 0;
    if ( m_id > 0 ) {
        char **result;
        int rows, columns;
        char *sql = sqlite3_mprintf( "select rowid, * from Travel where rowid=%u;", m_id );
        if ( sqlite3_get_table( m_db, sql, &result, &rows, &columns, 0 ) == 0 ) {
            m_type->setCurrentItem( QString::fromUtf8( result[columns + 1] ).toInt() );
            m_typeText->setText( m_type->currentText() );
            m_date = MyDate( MyDate::StringToDate( QString::fromUtf8( result[columns + 2] ) ) );
            updateTypeName( QString::fromUtf8( result[columns + 1] ).toInt() );
            m_start = MyTime( MyTime::StringToTime( QString::fromUtf8( result[columns + 3] ) ) );
            m_end = MyTime( MyTime::StringToTime( QString::fromUtf8( result[columns + 4] ) ) );
            updateTimeTxt();
            m_reminder = MyTime( MyTime::StringToTime( QString::fromUtf8( result[columns + 5] ) ) );
            updateReminder();
            m_content->setText( QString::fromUtf8( result[columns + 6] ) );
        }
        sqlite3_free( sql );
        sqlite3_free_table( result );
    } else {
        m_changed = 1;
        updateTypeName( m_type->currentItem() );
    }
}

int TravelWindow::createDataBase()
{
    char *sql = sqlite3_mprintf( "create table if not exists Travel(%q %q,%q %q,%q %q,%q %q,%q %q,%q %q)",
                                 COL_TYPE, COL_TYPE_T, COL_DATE, COL_DATE_T, COL_START, COL_START_T,
                                 COL_END, COL_END_T, COL_REMINDER, COL_REMINDER_T, COL_CONTENT, COL_CONTENT_T );
    int ret = sqlite3_exec( m_db, sql, 0, 0, 0 );
    sqlite3_free( sql );
    return ret;
}

void TravelWindow::hideSomeWidget()
{
    int type = m_type->currentItem();
    m_typeText->hide();
    m_type->hide();
    m_nameLabel->hide();
    m_nameText->hide();
    m_name->hide();
    if ( m_edit )
        m_type->show();
    else
        m_typeText->show();
    if ( type != 0 ) {
        m_nameLabel->show();
        if ( m_edit ) {
            if ( type < 3 )
                m_name->show();
            else
                m_nameText->show();
        } else
            m_nameText->show();
    }
}

void TravelWindow::updateTypeName( long type )
{
    if ( type == 4 )
        m_nameLabel->setText( tr( "date" ) );
    else
        m_nameLabel->setText( m_type->currentText() );
    m_name->clear();
    switch ( type ) {
    case 1:
        for ( int i = 0; i < 7; i++ )
            m_name->insertItem( tr( QDate::currentDate().dayName( i + 1 ).latin1() ) );
        m_name->setCurrentItem( m_date.day() - 1 );
        m_nameText->setText( m_name->currentText() );
        break;
    case 2: {
        QString day = tr( "day" );
        for ( int i = 0; i < 31; i++ )
            m_name->insertItem( QString::number( i + 1 ) + day );
        m_name->setCurrentItem( m_date.day() - 1 );
        m_nameText->setText( m_name->currentText() );
        break;
    }
    case 3:
        m_nameText->setText( m_date.toString( "mm-dd" ) );
        break;
    case 4:
        m_nameText->setText( m_date.toString( "yyyy-mm-dd" ) );
        break;
    }
    hideSomeWidget();
}

void TravelWindow::updateTimeTxt()
{
    QString s = m_start.toString( "HH:MM" ) + tr( "-" ) + m_end.toString( "HH:MM" );
    m_timeText->setText( s );
}

void TravelWindow::updateReminder()
{
    if ( m_reminder.second() <= 0 )
        m_reminderText->setText( tr( "no reminder" ) );
    else
        m_reminderText->setText( tr( "system ring:" ) + "  " + m_reminder.toString( "HH:MM" ) + tr( "remind" ) );
}

int TravelWindow::getChanged()
{
    return m_changed;
}

void TravelWindow::setTravelChanged()
{
    if ( m_changed == 0 )
        m_changed = 1;
}

void TravelWindow::createChildWidget()
{
    m_frame = new QFrame( this );
    m_frame->setMaximumSize( 300, 214 );
    m_view = new QScrollView( this );
    m_typeLabel = new QLabel( tr( "Type:" ), m_frame );
    m_type = new QComboBox( m_frame );
    m_typeText = new NLineEdit( m_frame );
    m_nameLabel = new QLabel( tr( "typeName" ), m_frame );
    m_name = new QComboBox( m_frame );
    m_nameText = new NLineEdit( m_frame );
    m_timeLabel = new QLabel( tr( "time:" ), m_frame );
    m_timeText = new NLineEdit( m_frame );
    m_reminderLabel = new QLabel( tr( "remind:" ), m_frame );
    m_reminderText = new NLineEdit( m_frame );
    m_contentLabel = new QLabel( tr( "content" ), m_frame );
    m_content = new TextEdit( m_frame );
    if ( m_edit )
        SetCustomButtons( 1 );
    else
        SetCustomButtons( 3 );
    m_typeBox = new QHBoxLayout();
    m_timeBox = new QHBoxLayout();
    m_reminderBox = new QHBoxLayout();
    m_labelBox = new QVBoxLayout();
    m_contentBox = new QHBoxLayout();
    m_frameLayout = new QVBoxLayout( m_frame, 0, 4 );
    m_typeLabel->setAlignment( AlignCenter );
    m_typeLabel->setFixedWidth( 50 );
    m_nameLabel->setAlignment( AlignCenter );
    m_nameLabel->setFixedWidth( 50 );
    m_timeLabel->setAlignment( AlignCenter );
    m_timeLabel->setFixedWidth( 50 );
    m_reminderLabel->setAlignment( AlignCenter );
    m_reminderLabel->setFixedWidth( 50 );
    m_contentLabel->setAlignment( AlignCenter );
    m_contentLabel->setFixedWidth( 50 );
    m_reminderBox->setAlignment( AlignLeft );
    m_labelBox->setAlignment( AlignTop );
    QString path = QPEApplication::qpeDir() + PICS;
    m_view->setResizePolicy( QScrollView::AutoOne );
    m_view->setHScrollBarMode( QScrollView::AlwaysOff );
    m_view->setVScrollBarMode( QScrollView::AlwaysOn );
    m_view->addChild( m_frame );
    m_layout = new QVBoxLayout( this );
    m_layout->addWidget( m_view );
}

void TravelWindow::editTypeNameCmbox( int index )
{
    m_date.setYMD( m_date.year(), m_date.month(), index + 1 );
    setTravelChanged();
}

void TravelWindow::editTypeNameTxt()
{
    if ( m_busy )
        return;
    m_busy = TRUE;
    QString s = DateSetup::exec( m_date.toString( "yy-mm-dd" ), this );
    if ( s.isEmpty() ) {
        m_busy = FALSE;
        return;
    }
    m_date = MyDate( MyDate::StringToDate( s ) );
    updateTypeName( m_type->currentItem() );
    setTravelChanged();
    m_busy = FALSE;
}

void TravelWindow::editTime()
{
    TimeInput *input = new TimeInput( m_start, m_end, this );
    input->setCaption( tr( "input time" ) );
    input->exec( FALSE );
    if ( input->result() == QDialog::Accepted ) {
        m_start = input->startTime();
        m_end = input->endTime();
        updateTimeTxt();
        setTravelChanged();
    }
    delete input;
}

void TravelWindow::editReminder()
{
    SetReminder *input = new SetReminder( this );
    input->setCaption( tr( "edit remind" ) );
#ifdef NOAH_HOST_PORT       // a new one starts with the entry's time, not 00:00
    if ( m_reminder.second() <= 0 )
        input->setTime( MyTime( m_start.hour(), m_start.minute(), 1 ) );
    else
#endif
    input->setTime( m_reminder );
    input->exec( FALSE );
    if ( input->result() == QDialog::Accepted ) {
        m_reminder.setHMS( input->time().hour(), input->time().minute(), input->time().second() );
        updateReminder();
        setTravelChanged();
    }
    delete input;
}

void TravelWindow::editRecord()
{
    setName( "NK2rcgledit" );
    setCaption( tr( EDIT ) );
    QString path = QPEApplication::qpeDir() + PICS;
    m_edit = TRUE;
    SetCustomButtons( 1 );
    m_content->setReadOnly( FALSE );
    hideSomeWidget();
    initialConnect();
}

void TravelWindow::newRecord()
{
    m_edit = TRUE;
    m_changed = 2;
    m_id = 0;
    initialProperty();
    initChildContent();
    editRecord();
    m_content->clear();
    setCaption( tr( NEW ) );
    setName( "NK2rcgladd" );
}

void TravelWindow::delRecord()
{
    if ( QMessageBox::warning( this, tr( "delete travel record" ), tr( "delete Record ?" ),
                               tr( "&Yes" ), tr( "&No" ) ) != 0 )
        return;
    char *sql = sqlite3_mprintf( "delete from %q where rowid=%u;", TABLE, m_id );
    if ( sqlite3_exec( m_db, sql, 0, 0, 0 ) == 0 ) {
        // RE: vendor bug: the text of the first command is not freed
        sql = sqlite3_mprintf( "VACUUM %q;", TABLE );
        sqlite3_exec( m_db, sql, 0, 0, 0 );
        sqlite3_free( sql );
        close();
        sqlite3_close( m_db );
    } else {
        QMessageBox::warning( this, tr( "delete travel record" ), tr( "delete Record error!" ), tr( "OK" ) );
        sqlite3_free( sql );
        close();
        sqlite3_close( m_db );
        NK2PimDelRecInRam( DBNAME, TABLE, m_id );
    }
    m_changed = 3;
    if ( sqlite3_open( NOAH_PATH_C( DBNAME ), &m_db ) == 0 ) {
        int id = AlarmId( m_db );
        QDateTime now = QDateTime::currentDateTime();
        nextAlarm( now, m_db, id );
    }
}

void TravelWindow::saveRecord()
{
    if ( GetDiskFreeSize( "/mnt/UsrDisk" ) <= 1024 * 1024 ) {
        QMessageBox::warning( this, QPEApplication::tr( "warning" ), QPEApplication::tr( "The Hard disk is full!" ),
                              QPEApplication::tr( "OK" ) );
        return;
    }
    char *sql;
    int type = m_type->currentItem();
    if ( m_id > 0 )
        sql = sqlite3_mprintf( "update %q set %q=%u,%q='%q',%q='%q',%q='%q',%q='%q',%q='%q' where rowid=%u", TABLE,
                               COL_TYPE, type,
                               COL_DATE, m_date.toString( "yyyy-mm-dd" ).utf8().data(),
                               COL_START, m_start.toString( "HH:MM:SS" ).utf8().data(),
                               COL_END, m_end.toString( "HH:MM:SS" ).utf8().data(),
                               COL_REMINDER, m_reminder.toString( "HH:MM:SS" ).utf8().data(),
                               COL_CONTENT, m_content->text().utf8().data(), m_id );
    else
        sql = sqlite3_mprintf( "insert into %q values(%u,'%q','%q','%q','%q','%q');", TABLE, type,
                               m_date.toString( "yyyy-mm-dd" ).utf8().data(),
                               m_start.toString( "HH:MM:SS" ).utf8().data(),
                               m_end.toString( "HH:MM:SS" ).utf8().data(),
                               m_reminder.toString( "HH:MM:SS" ).utf8().data(),
                               m_content->text().utf8().data() );
    if ( sqlite3_exec( m_db, sql, 0, 0, 0 ) != 0 )
#ifdef NOAH_HOST_PORT       // the window and its text stay
    {
        QMessageBox::warning( this, tr( "save" ), tr( "save error!" ), tr( "OK" ) );
        sqlite3_free( sql );
        return;
    }
    {
        QDateTime now = QDateTime::currentDateTime();       // also for one switched off
        nextAlarm( now, m_db, m_id );
    }
#else
        QMessageBox::warning( this, tr( "save" ), tr( "save error!" ), tr( "OK" ) );
    else {
        system( "cat /proc/jz/ssfdc" );
        if ( m_reminder.second() > 0 ) {
            QDateTime now = QDateTime::currentDateTime();
            nextAlarm( now, m_db, m_id );
        }
    }
#endif
    sqlite3_free( sql );
    m_changed += 3;
    close();
}

#ifdef NOAH_HOST_PORT
/* The first time of the entry's reminder later than after; FALSE: none.
 * The vendor's lost the monthly and yearly ones that were over for this
 * month or year. */
static bool reminderAfter( char **row, const QDateTime &after, QDateTime *when )
{
    const int type = atoi( row[1] );
    const QDate date = MyDate::StringToDate( QString::fromUtf8( row[2] ) );
    const QTime time = MyTime::StringToTime( QString::fromUtf8( row[5] ) );
    if ( !time.isValid() || time.second() <= 0 || !date.isValid() )
        return FALSE;
    if ( type == 4 ) {
        *when = QDateTime( date, time );
        return *when > after;
    }
    QDate d = after.date();
    for ( int i = 0; i < 9 * 366; i++, d = d.addDays( 1 ) ) {      // 29 February
        if ( ( type == 1 && d.dayOfWeek() != date.day() )
             || ( type >= 2 && d.day() != date.day() )
             || ( type == 3 && d.month() != date.month() ) )
            continue;
        *when = QDateTime( d, time );
        if ( *when > after )
            return TRUE;
    }
    return FALSE;
}

int TravelWindow::AlarmId( sqlite3 * )
{
    return -1;          // not used by nextAlarm
}

void TravelWindow::nextAlarm( QDateTime &now, sqlite3 *db, int )
{
    AlarmServer::deleteAlarm( QDateTime(), CHANNEL, "rcglalarm", -1 );
    sqlite3 *handle = db;
    if ( !handle && sqlite3_open( NOAH_PATH_C( DBNAME ), &handle ) != 0 ) {
        sqlite3_close( handle );
        return;
    }
    int rows = 0, columns = 0, nextId = -1;
    char **result = 0;
    QDateTime next, when;
    if ( sqlite3_get_table( handle, "select rowid, * from Travel;", &result, &rows, &columns, 0 ) == 0 )
        for ( int i = 1; i <= rows; i++ )
            if ( reminderAfter( result + i * columns, now, &when ) && ( nextId < 0 || when < next ) ) {
                next = when;
                nextId = atoi( result[i * columns] );
            }
    sqlite3_free_table( result );
    if ( !db )
        sqlite3_close( handle );
    if ( nextId >= 0 )
        AlarmServer::addAlarm( next, CHANNEL, "rcglalarm", nextId );
}

/* The entries whose reminder was due after from, up to now: a line each
 * with the date (if not today) and the times, then the text. */
QString TravelWindow::dueEntries( const QDateTime &from, const QDateTime &now )
{
    QString s;
    sqlite3 *db = 0;
    int rows = 0, columns = 0;
    char **result = 0;
    QDateTime when;
    if ( sqlite3_open( NOAH_PATH_C( DBNAME ), &db ) == 0
         && sqlite3_get_table( db, "select rowid, * from Travel order by reminder;", &result, &rows, &columns, 0 ) == 0 )
        for ( int i = 1; i <= rows; i++ ) {
            char **row = result + i * columns;
            if ( !reminderAfter( row, from, &when ) || when > now )
                continue;
            if ( !s.isEmpty() )
                s += "\n\n";
            if ( when.date() != now.date() )
                s += MyDate( when.date() ).toString( "yyyy-mm-dd" ) + " ";
            s += QString::fromUtf8( row[3] ).left( 5 ) + "-" + QString::fromUtf8( row[4] ).left( 5 );
            s += "\n" + QString::fromUtf8( row[6] );
        }
    sqlite3_free_table( result );
    sqlite3_close( db );
    return s;
}
#else
int TravelWindow::AlarmId( sqlite3 *db )
{
    QDateTime now = QDateTime::currentDateTime();
    sqlite3 *handle = db;
    if ( !handle )
        if ( sqlite3_open( NOAH_PATH_C( DBNAME ), &handle ) != 0 )
            return -5;
    int rows, columns;
    char **result;
    char *sql = sqlite3_mprintf( "select rowid, * from %q;", TABLE );
    if ( sqlite3_get_table( handle, sql, &result, &rows, &columns, 0 ) != 0 )
        return -1;
    QDateTime next;
    int nextId = -1;
    for ( int i = 0; i < rows; i++ ) {
        QDateTime when = QDateTime::currentDateTime();
        int type = atoi( result[( i + 1 ) * columns + 1] );
        QDate date = MyDate::StringToDate( QString::fromUtf8( result[( i + 1 ) * columns + 2] ) );
        QTime time = MyTime::StringToTime( QString::fromUtf8( result[( i + 1 ) * columns + 5] ) );
        if ( time.second() <= 0 )
            continue;
        when.setTime( time );
        switch ( type ) {
        case 0:
            if ( when <= now )
                when.setDate( when.date().addDays( 1 ) );
            break;
        case 1: {
            int days = date.day() - when.date().dayOfWeek();
            if ( days < 0 )
                days += 7;
            if ( days > 0 )
                when.setDate( when.date().addDays( days ) );
            if ( when < now )
                when.setDate( when.date().addDays( 7 ) );
            break;
        }
        case 2:
            when.setDate( QDate( QDate::currentDate().year(), QDate::currentDate().month(), date.day() ) );
            break;
        case 3:
            when.setDate( QDate( QDate::currentDate().year(), date.month(), date.day() ) );
            break;
        case 4:
            when.setDate( date );
            break;
        }
        if ( when > now ) {
            if ( nextId < 0 || when < next ) {
                next = when;
                nextId = atoi( result[( i + 1 ) * columns] );
            }
        }
    }
    sqlite3_free_table( result );
    sqlite3_free( sql );
    if ( !db )
        sqlite3_close( handle );
    return nextId;
}

void TravelWindow::nextAlarm( QDateTime &now, sqlite3 *db, int )
{
    for ( int i = 0; i < 20; i++ )
        AlarmServer::deleteAlarm( QDateTime(), CHANNEL, "rcglalarm", i );
    sqlite3 *handle = db;
    if ( !handle )
        if ( sqlite3_open( NOAH_PATH_C( DBNAME ), &handle ) != 0 )
            return;
    int rows, columns;
    char **result;
    char *sql = sqlite3_mprintf( "select rowid, * from %q;", TABLE );
    if ( sqlite3_get_table( handle, sql, &result, &rows, &columns, 0 ) != 0 )
        return;
    QDateTime next;
    int nextId = -1;
    for ( int i = 0; i < rows; i++ ) {
        QDateTime when = QDateTime::currentDateTime();
        int type = atoi( result[( i + 1 ) * columns + 1] );
        QDate date = MyDate::StringToDate( QString::fromUtf8( result[( i + 1 ) * columns + 2] ) );
        QTime time = MyTime::StringToTime( QString::fromUtf8( result[( i + 1 ) * columns + 5] ) );
        if ( time.second() <= 0 )
            continue;
        when.setTime( time );
        switch ( type ) {
        case 0:
            if ( when <= now )
                when.setDate( when.date().addDays( 1 ) );
            break;
        case 1: {
            int days = date.day() - when.date().dayOfWeek();
            if ( days < 0 )
                days += 7;
            if ( days > 0 )
                when.setDate( when.date().addDays( days ) );
            if ( when < now )
                when.setDate( when.date().addDays( 7 ) );
            break;
        }
        case 2:
            when.setDate( QDate( QDate::currentDate().year(), QDate::currentDate().month(), date.day() ) );
            break;
        case 3:
            when.setDate( QDate( QDate::currentDate().year(), date.month(), date.day() ) );
            break;
        case 4:
            when.setDate( date );
            break;
        }
        if ( when > now ) {
            if ( nextId < 0 || when < next ) {
                next = when;
                nextId = atoi( result[( i + 1 ) * columns] );
            }
        }
    }
    sqlite3_free_table( result );
    sqlite3_free( sql );
    if ( !db )
        sqlite3_close( handle );
    if ( nextId >= 0 )
        AlarmServer::addAlarm( next, CHANNEL, "rcglalarm", nextId );
}

#endif

unsigned long TravelWindow::GetDiskFreeSize( const char *path )
{
    struct statfs s;
#ifdef NOAH_HOST_PORT
    if ( statfs( NOAH_PATH_C( path ), &s ) != 0 )
        return 0;
    return (unsigned long)QMIN( (unsigned long long)s.f_bsize * s.f_bavail, 0x7fffffffULL );
#endif
    sync();
    system( "cat /proc/jz/ssfdc" );
    if ( statfs( path, &s ) != 0 )
        return 0;
    return s.f_bsize * s.f_bfree;
}

bool TravelWindow::DEVICE_IN_MODULES()
{
    char line[150];
    memset( line, 0, sizeof( line ) );
    FILE *f = fopen( "/proc/modules", "r" );
    if ( !f )
        return FALSE;
    while ( fgets( line, sizeof( line ), f ) ) {
        if ( strstr( line, "g_file_storage" ) ) {
            fclose( f );
            return TRUE;
        }
    }
    fclose( f );
    return FALSE;
}

void TravelWindow::closeEvent( QCloseEvent *e )
{
    if ( m_changed == 1 || m_changed == 2 ) {
        if ( QMessageBox::warning( this, tr( "warn" ), tr( "record is changed,\nsave or no ?" ),
                                   tr( "&Yes" ), tr( "&No" ) ) == 0 ) {
            saveRecord();
#ifdef NOAH_HOST_PORT
            if ( m_changed < 3 )        // not saved: stay
                return;
#endif
        }
    }
    QDialog::closeEvent( e );
}

#ifdef NOAH_HOST_RESIZE
// The form fills a larger window.
void TravelWindow::resizeEvent( QResizeEvent *e )
{
    NMQDialog::resizeEvent( e );
    if ( width() > 324 || height() > 245 ) {
        m_view->setResizePolicy( QScrollView::AutoOneFit );
        m_frame->setMaximumSize( QWIDGETSIZE_MAX, QWIDGETSIZE_MAX );
        m_frame->resize( m_view->visibleWidth(), m_view->visibleHeight() );
    }
}
#endif

void TravelWindow::keyPressEvent( QKeyEvent *e )
{
    int k = e->key();
    if ( k == Key_Up || k == Key_Prior )
        focusNextPrevChild( FALSE );
    else if ( k == Key_Down || k == Key_Next )
        focusNextPrevChild( TRUE );
    else if ( k == Key_Return || k == Key_Escape )
        close();
    else
        QDialog::keyPressEvent( e );
}

QImage TravelWindow::GetButtonImage( WindowDecorationInterface::Button b, int state ) const
{
    QString path = QPEApplication::qpeDir() + PICS;
    switch ( b ) {
    case WindowDecorationInterface::ExtraC:
        path += "add";
        break;
    case WindowDecorationInterface::ExtraB:
        path += "edit";
        break;
    case WindowDecorationInterface::ExtraA:
        if ( m_edit )
            path += "save";
        else
            path += "delete";
        break;
    }
    if ( state == 3 )
        path += "_clk.png";
    else
        path += ".png";
    return QImage( qembed_findData( path.latin1() ) );
}

QString TravelWindow::GetButtonTip( WindowDecorationInterface::Button b )
{
    QString tip = "";
    switch ( b ) {
    case WindowDecorationInterface::ExtraA:
        if ( m_edit )
            tip = tr( "save the item" );
        else
            tip = tr( "delete the select item" );
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr( "edit the select item" );
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr( "add a item" );
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip( b );
        break;
    }
    return tip;
}

void TravelWindow::ButtonClicked( WindowDecorationInterface::Button b )
{
    switch ( b ) {
    case WindowDecorationInterface::ExtraC:
        newRecord();
        break;
    case WindowDecorationInterface::ExtraB:
        editRecord();
        break;
    case WindowDecorationInterface::ExtraA:
        if ( m_edit )
            saveRecord();
        else
            delRecord();
        break;
    }
}
