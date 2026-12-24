#include <stdlib.h>
#include <sys/sysinfo.h>
#include <sys/time.h>
#include <unistd.h>
#include <sqlite3.h>
#include <qdatastream.h>
#include <qdatetime.h>
#include <qlayout.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/global.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/qpeapplication.h>
#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include "rcglalarm.h"
#include "textedit.h"
#include "travelwindow.h"

extern "C" {
int InitMp3( void );
int StopMp3( void );
int playmp3( const char *path );
}

static const char DBNAME[] = "/mnt/UsrDisk/工具/日程管理/日程管理.db";
static const char TABLE[] = "Travel";
static const char DATA[] = "/data/";

RCGLAlarm::RCGLAlarm( QWidget *parent, const char *name )
    : NMQDialog( parent, name, TRUE, WStyle_Customize | WStyle_DialogBorder, TRUE )
{
    QCopEnvelope( "QPE/System", "allNotBusy()" );
    QCopEnvelope e( "QPE/System", "setBacklight(int)" );
    e << -3;
    clearWFlags( WStyle_ContextHelp );
    setFixedSize( 250, 150 );
    m_message = 0;
    m_text = new TextEdit( this );
    m_text->setReadOnly( TRUE );
    m_layout = new QVBoxLayout( this );
    m_layout->addWidget( m_text );
    m_timer = new QTimer( this );
    m_timer->start( 2000 );
    connect( m_timer, SIGNAL(timeout()), this, SLOT(doMessage()) );
    connect( qApp, SIGNAL(appMessage(const QCString&,const QByteArray&)),
             this, SLOT(appMessage(const QCString&,const QByteArray&)) );
}

RCGLAlarm::~RCGLAlarm()
{
    delete m_text;
    delete m_layout;
}

// The device was started for the alarm.
bool RCGLAlarm::judgePowerOff()
{
    struct sysinfo s;
    sysinfo( &s );
    return s.uptime < 40;
}

// Started without a message: sets the next alarm and ends.
void RCGLAlarm::doMessage()
{
    if ( !m_message ) {
        QDateTime now = QDateTime::currentDateTime();
        TravelWindow::nextAlarm( now, 0, 0 );
        QCopEnvelope( "QPE/System", "allNotBusy()" );
        close();
    }
}

void RCGLAlarm::light()
{
    Global::OpenLEDLight_One( -1 );
}

#ifdef NOAH_HOST_PORT
/* One window for all reminders that are due, also those missed while the
 * desktop was not running.  It rings once and stays until it is closed; the
 * players go on and the computer stays on. */
void RCGLAlarm::appMessage( const QCString &, const QByteArray &data )
{
    m_message = 1;
    QDataStream stream( data, IO_ReadOnly );
    QDateTime when;
    stream >> when;
    QDateTime now = QDateTime::currentDateTime();
    const QString due = when.isValid() ? TravelWindow::dueEntries( when.addSecs( -1 ), now ) : QString::null;
    TravelWindow::nextAlarm( now, 0, 0 );
    if ( due.isEmpty() ) {
        if ( !isVisible() )
            qApp->quit();
        return;
    }
    InitMp3();
    playmp3( NOAH_PATH_C( ( QPEApplication::qpeDir() + DATA + "reminder.mp3" ).latin1() ) );
    if ( isVisible() ) {
        m_text->setText( m_text->text() + "\n\n" + due );
        return;
    }
    m_text->setText( due );
    setCaption( QTextCodec::codecForName( "GB2312" )->toUnicode( "提醒" ) );
    exec( FALSE );
    StopMp3();
    qApp->quit();
}
#else
void RCGLAlarm::appMessage( const QCString &, const QByteArray &data )
{
    bool off = judgePowerOff();
    m_message = 1;
    QDataStream stream( data, IO_ReadOnly );
    QDateTime when;
    int id;
    stream >> when >> id;
    QDateTime now = QDateTime::currentDateTime();
    bool show = FALSE;
    if ( now.date() == when.date() && now.time().hour() == when.time().hour()
         && now.time().minute() == when.time().minute() )
        show = TRUE;
    sqlite3 *db = 0;
    if ( sqlite3_open( DBNAME, &db ) == 0 ) {
        int rows, columns;
        char **result;
        char *sql = sqlite3_mprintf( "select rowid, * from %q where rowid=%d;", TABLE, id );
        if ( sqlite3_get_table( db, sql, &result, &rows, &columns, 0 ) == 0 ) {
            // RE: vendor bug: the entry may be deleted, there is no row then
            m_text->setText( QString::fromUtf8( result[columns + 6] ) );
            QString s = QTextCodec::codecForName( "GB2312" )->toUnicode( "提醒 ［" );
            result[columns + 3][5] = 0;
            result[columns + 4][5] = 0;
            s += result[columns + 3];
            s += QTextCodec::codecForName( "GB2312" )->toUnicode( "－" );
            s += result[columns + 4];
            s += QTextCodec::codecForName( "GB2312" )->toUnicode( "］" );
            setCaption( s );
        }
        sqlite3_free( sql );
        sqlite3_free_table( result );
    }
    TravelWindow::nextAlarm( when, db, id );
    if ( db )
        sqlite3_close( db );
    // RE: vendor bug: the program then goes on without a window
    if ( !show || TravelWindow::DEVICE_IN_MODULES() )
        return;
    system( " killall nesplayer neplayer nflash flash photo" );
    this->show();
    qApp->processEvents();
    InitMp3();
    playmp3( ( QPEApplication::qpeDir() + DATA + "reminder.mp3" ).latin1() );
    struct timeval start, end;
    gettimeofday( &start, 0 );
    m_light = new QTimer( this );
    m_light->start( 500 );
    connect( m_light, SIGNAL(timeout()), this, SLOT(light()) );
    QTimer::singleShot( 55000, this, SLOT(accept()) );
    exec( FALSE );
    StopMp3();
    gettimeofday( &end, 0 );
    int sec = (int)( ( ( end.tv_sec - start.tv_sec ) * 1000000 + end.tv_usec - start.tv_usec ) / 1000000.0f );
    usleep( 200000 );
    qApp->processEvents();
    usleep( 200000 );
    // Nobody closed the window: the device goes off again.
    if ( off && sec >= 55 ) {
        system( " /bin/sync ; /opt/QtPalmtop/bin/opiealarm" );
        system( "echo 1 > /proc/sys/pm/poweroff" );
    } else {
        QCopEnvelope e( "QPE/System", "setScreenSaverInterval(int)" );
        e << -1;
    }
}
#endif
