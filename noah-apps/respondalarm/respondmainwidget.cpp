#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qdatastream.h>
#include <qdir.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qtimer.h>
#include <qpe/alarmserver.h>
#include <qpe/config.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <unistd.h>
#include "respondalarmdlg.h"
#include "respondmainwidget.h"

extern QString g_Path;
QString g_AlarmDefaultMusic = g_Path + "/data/alarmmusic/";
static const QString alarmPath = "/Settings/alarm/";
static const QString alarmFile = "alarm.ini";
static const char alarmChannel[] = "QPE/Application/respondalarm";
static const char alarmMessage[] = "alarm(QDateTime,int)";

RespondMainWidget::RespondMainWidget( QWidget *parent, const char *name, WFlags f, bool hasTaskBar )
    : NMQWidget( parent, name, f, hasTaskBar )
{
    puts( "start deconstruct, new version" );
    QCopEnvelope e( "QPE/System", "setBacklight(int)" );
    e << -3;
    setGeometry( 0, 0, 320, 194 );
    m_nextId = -1;
    m_dlg = 0;
    m_state = 0;
    QWidget::setBackgroundMode( PaletteBase );
    QWidget::hide();
    m_timer = new QTimer( this );
    m_timer->start( 2000, TRUE );
    connect( m_timer, SIGNAL(timeout()), this, SLOT(processWrong()) );
    connect( qApp, SIGNAL(appMessage(const QCString&,const QByteArray&)), this, SLOT(appMessage(const QCString&,const QByteArray&)) );
}

void RespondMainWidget::appMessage( const QCString &msg, const QByteArray &data )
{
    m_timer->stop();
    if ( m_state == 0 )
        m_state = 1;
    else if ( m_state == 2 )
        return;
    puts( "access appMessage" );
    if ( msg == alarmMessage ) {
        bool powerOff = judgePowerOff();
        QDataStream stream( data, IO_ReadOnly );
        QDateTime when;
        int id;
        stream >> when >> id;
        printf( "respondalarmid %d\n", id );
        printf( "respondalarm time is %s\n", when.toString().latin1() );
        loadNewAlarm();
        QDateTime now = QDateTime::currentDateTime();
        printf( "current time is %s\n", now.toString().latin1() );
        if ( now.date() == when.date() && now.time().hour() == when.time().hour()
             && now.time().minute() == when.time().minute() && !DEVICE_IN_MODULES() ) {
            puts( "have no g_file_storage module" );
            system( " killall nesplayer neplayer nflash flash photo " );
            if ( !m_dlg )
                m_dlg = new RespondAlarmDlg( this, 0, TRUE, 0, TRUE );
            m_dlg->setText( when.time().toString() );
            QString path = m_alarms[id].path;
            MusicType type = (MusicType)m_alarms[id].type;
            QFileInfo info( m_alarms[id].path );
            if ( !info.exists() ) {
                QDir dir( g_AlarmDefaultMusic );
                if ( dir.exists() ) {
                    const QFileInfoList *list = dir.entryInfoList( "*.mp3" );
                    QFileInfoListIterator it( *list );
                    QFileInfo *fi = it.current();
                    if ( fi ) {
                        path = fi->filePath();
                        type = MusicDefault;
                    } else {
                        path = "";
                    }
                }
            }
            m_dlg->setMusic( path, type );
            if ( !m_dlg->isVisible() ) {
                m_dlg->show();
                m_dlg->exec( FALSE );
                bool alone = m_dlg->isAlone();
                delete m_dlg;
                m_dlg = 0;
                if ( powerOff && alone ) {
                    // Switched on by the alarm, and nobody came: off again
                    system( " /bin/sync ; /opt/QtPalmtop/bin/opiealarm" );
                    system( "echo 1 > /proc/sys/pm/poweroff" );
                } else {
                    QCopEnvelope e( "QPE/System", "setScreenSaverInterval(int)" );
                    e << -1;
                }
                close();
            }
        } else {
            close();
        }
    }
}

void RespondMainWidget::processWrong()
{
    if ( m_state == 0 ) {
        m_state = 2;
        loadNewAlarm();
        close();
    }
}

void RespondMainWidget::loadNewAlarm()
{
    for ( int i = 0; i < AlarmCount; i++ )
        AlarmServer::deleteAlarm( QDateTime(), alarmChannel, alarmMessage, i );
    initAlarmRecord();
    readNextAlarm();
    bool visible = FALSE;
    if ( m_nextId >= 0 && m_nextId < AlarmCount ) {
        AlarmServer::addAlarm( m_next, alarmChannel, alarmMessage, m_nextId );
        visible = TRUE;
    }
    Config cfg( "qpe" );
    cfg.setGroup( "AlarmClock" );
    cfg.writeEntry( "Visible", visible );
    cfg.write();
    sync();
    QCopEnvelope( "QPE/AlarmClockApplet", "checkAlarmClock()" );
}

void RespondMainWidget::readNextAlarm()
{
    m_nextId = AlarmCount;
    QDateTime now = QDateTime::currentDateTime();
    for ( int i = 0; i < AlarmCount; i++ ) {
        uchar days = m_alarms[i].days;
        if ( ( days >> 7 ) == 0 )
            continue;
        QDateTime when( now.date(), m_alarms[i].time );
        for ( int j = 0; j < 8; j++ ) {
            if ( ( (uchar)( 1 << ( when.date().dayOfWeek() - 1 ) ) & days ) && when > now ) {
                if ( m_nextId == AlarmCount || m_next > when ) {
                    m_nextId = i;
                    m_next = when;
                }
                break;
            }
            when = when.addDays( 1 );
        }
    }
    printf( "new alarmid %d\n", m_nextId );
    printf( "new alarmtime : %s\n", m_next.toString().latin1() );
}

void RespondMainWidget::initAlarmRecord()
{
    QFile file( alarmPath + alarmFile );
    if ( !file.exists() ) {
        puts( "file is not exist" );
        for ( int i = 0; i < AlarmCount; i++ ) {
            m_alarms[i].id = i;
            m_alarms[i].time = QTime( 0, 0, 0 );
            m_alarms[i].type = 0;
            m_alarms[i].path = "";
            m_alarms[i].days = 0x7f;
        }
    } else if ( file.open( IO_ReadOnly ) ) {
        QDataStream stream( &file );
        for ( int i = 0; i < AlarmCount; i++ ) {
            stream >> m_alarms[i].id;
            stream >> m_alarms[i].time;
            stream >> m_alarms[i].type;
            stream >> m_alarms[i].path;
            stream >> m_alarms[i].days;
        }
        file.close();
    } else {
        puts( "open file fail" );
        for ( int i = 0; i < AlarmCount; i++ ) {
            m_alarms[i].id = i;
            m_alarms[i].time = QTime( 0, 0, 0 );
            m_alarms[i].type = 0;
            m_alarms[i].path = "";
            m_alarms[i].days = 0x7f;
        }
    }
}

RespondMainWidget::~RespondMainWidget()
{
    delete m_timer;
    delete m_dlg;
    m_dlg = 0;
}

bool RespondMainWidget::judgePowerOff()
{
    struct sysinfo info;
    sysinfo( &info );
    long seconds = info.uptime;
    printf( "run time is %d\n", seconds );
    return seconds < 40;
}

bool RespondMainWidget::DEVICE_IN_MODULES()
{
    char line[150];
    memset( line, 0, sizeof( line ) );
    FILE *f = fopen( "/proc/modules", "r" );
    if ( f ) {
        while ( fgets( line, sizeof( line ), f ) ) {
            if ( strstr( line, "g_file_storage" ) ) {
                fclose( f );
                return TRUE;
            }
        }
        fclose( f );
    }
    return FALSE;
}
