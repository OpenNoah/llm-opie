#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qapplication.h>
#include <qlabel.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include "dsdefs.h"
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#else
#include "datesetting.h"
#endif
#include "formatsetting.h"
#include "nmpushbutton.h"
#ifndef NOAH_HOST_PORT
#include "timesetting.h"
#endif
#include "timesettings.h"

static inline QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

TimeSettings::TimeSettings( QWidget *parent, const char *name, WFlags f )
    : NMQWidget( parent, name, f )
{
    NOAH_VIEW_SCALED( this )
    setCaption( toUnicode( "时间设置" ) );
    QString path = QPEApplication::qpeDir() + QString( "pics/np1000/timesetting/" );
    QPixmap bg;
    bg.load( path + QString( "bg.png" ) );
    setBackgroundPixmap( bg );
    QFont font;
    m_dateLabel = new QLabel( toUnicode( "日 期" ), this );
    m_dateLabel->setGeometry( 49, 33, 70, 15 );
    m_dateLabel->setBackgroundPixmap( bg );
    m_dateLabel->setBackgroundOrigin( ParentOrigin );
    m_dateLabel->setAlignment( AlignLeft | AlignTop );
    m_dateText = new QLabel( this );
    m_dateText->setGeometry( 130, 34, 81, 15 );
    m_dateText->setBackgroundPixmap( bg );
    m_dateText->setBackgroundOrigin( ParentOrigin );
    m_dateText->setAlignment( AlignRight | AlignTop );
    QPalette pal;
    pal = m_dateText->palette();
    pal.setColor( QColorGroup::Foreground, QColor( 0, 0, 255 ) );
    m_dateText->setPalette( pal );
    m_setDate = new NMPushButton( toUnicode( "设置" ), this, 0, 1 );
    m_setDate->setBackgroundPixmap( bg );
    m_setDate->setBackgroundOrigin( ParentOrigin );
    m_setDate->setFocusPolicy( NoFocus );
    m_setDate->setGeometry( 225, 26, 51, 28 );
    connect( m_setDate, SIGNAL(clicked()), this, SLOT(ProcDateSetting()) );
    m_timeLabel = new QLabel( toUnicode( "时 间" ), this );
    m_timeLabel->setGeometry( 49, 93, 70, 15 );
    m_timeLabel->setBackgroundPixmap( bg );
    m_timeLabel->setBackgroundOrigin( ParentOrigin );
    m_timeLabel->setAlignment( AlignLeft | AlignTop );
    m_timeText = new QLabel( this );
    m_timeText->setGeometry( 130, 94, 81, 15 );
    m_timeText->setBackgroundPixmap( bg );
    m_timeText->setBackgroundOrigin( ParentOrigin );
    m_timeText->setAlignment( AlignRight | AlignTop );
    m_timeText->setPalette( pal );
    m_setTime = new NMPushButton( toUnicode( "设置" ), this, 0, 1 );
    m_setTime->setBackgroundPixmap( bg );
    m_setTime->setBackgroundOrigin( ParentOrigin );
    m_setTime->setFocusPolicy( NoFocus );
    m_setTime->setGeometry( 225, 86, 51, 28 );
    connect( m_setTime, SIGNAL(clicked()), this, SLOT(ProcTimeSetting()) );
    m_formatLabel = new QLabel( toUnicode( "格式和时区" ), this );
    m_formatLabel->setGeometry( 49, 153, 150, 15 );
    m_formatLabel->setBackgroundPixmap( bg );
    m_formatLabel->setBackgroundOrigin( ParentOrigin );
    m_formatLabel->setAlignment( AlignLeft | AlignTop );
    m_setFormat = new NMPushButton( toUnicode( "设置" ), this, 0, 1 );
    m_setFormat->setBackgroundPixmap( bg );
    m_setFormat->setBackgroundOrigin( ParentOrigin );
    m_setFormat->setFocusPolicy( NoFocus );
    m_setFormat->setGeometry( 225, 146, 51, 28 );
    connect( m_setFormat, SIGNAL(clicked()), this, SLOT(ProcFormatAndZoneSetting()) );
    qApp->installEventFilter( this );
    m_date = new QDate;
    *m_date = QDate::currentDate();
    m_time = new QTime;
    *m_time = QTime::currentTime();
    m_dateFormat = FormatSetting::getCurrentDateFormat();
    m_timeFormat = FormatSetting::getCurrentTimeFormat();
    m_timer = new QTimer( this );
    connect( m_timer, SIGNAL(timeout()), this, SLOT(slotRefreshTime()) );
    m_timer->start( 1000 );
}

void TimeSettings::paintEvent( QPaintEvent * )
{
    char buf[20] = { 0 };
    if ( m_dateFormat == 1 )
        sprintf( buf, "%02d %02d %d", m_date->day(), m_date->month(), m_date->year() );
    else if ( m_dateFormat == 2 )
        sprintf( buf, "%02d %02d %d", m_date->month(), m_date->day(), m_date->year() );
    else
        sprintf( buf, "%d %02d %02d", m_date->year(), m_date->month(), m_date->day() );
    m_dateText->setText( QString( buf ).ascii() );
    if ( m_timeFormat == 0 ) {
        if ( m_time->hour() < 12 )
            sprintf( buf, "%d:%02d:%02d AM", m_time->hour(), m_time->minute(), m_time->second() );
        else if ( m_time->hour() == 12 )
            sprintf( buf, "%d:%02d:%02d PM", m_time->hour(), m_time->minute(), m_time->second() );
        else
            sprintf( buf, "%d:%02d:%02d PM", m_time->hour() % 12, m_time->minute(), m_time->second() );
    } else {
        sprintf( buf, "%d:%02d:%02d", m_time->hour(), m_time->minute(), m_time->second() );
    }
    m_timeText->setText( QString( buf ).ascii() );
}

TimeSettings::~TimeSettings()
{
    qApp->removeEventFilter( this );
    if ( m_timer->isActive() ) {
        m_timer->stop();
        delete m_timer;
    }
}

void TimeSettings::ProcDateSetting()
{
#ifdef NOAH_HOST_PORT           // the page is not compiled in
    noahLeftOut( this, toUnicode( "设置原机的日期。" ),
                 toUnicode( "这里会改变整台电脑的时钟。请在电脑的系统设置中修改日期。" ) );
#else
    DateSetting dlg( this, 0, TRUE );
    dlg.exec( FALSE );
#endif
}

void TimeSettings::ProcTimeSetting()
{
#ifdef NOAH_HOST_PORT           // the page is not compiled in
    noahLeftOut( this, toUnicode( "设置原机的时间。" ),
                 toUnicode( "这里会改变整台电脑的时钟。请在电脑的系统设置中修改时间。" ) );
#else
    TimeSetting dlg( this, 0, TRUE );
    dlg.exec( FALSE );
#endif
}

bool TimeSettings::eventFilter( QObject *, QEvent *e )
{
#ifdef NOAH_HOST_PORT           // the keys of a message above are its own
    if ( e->type() == QEvent::KeyPress && qApp->activeModalWidget() )
        return FALSE;
#endif
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            close();
            return TRUE;
        } else if ( key == Key_Enter ) {
            close();
            return TRUE;
        }
    } else if ( e->type() == QEvent::WindowActivate ) {
        // The clock counts itself while the window is in front
        *m_date = QDate::currentDate();
        *m_time = QTime::currentTime();
        if ( !m_timer->isActive() )
            m_timer->start( 1000 );
    } else if ( e->type() == QEvent::WindowDeactivate ) {
        if ( m_timer->isActive() )
            m_timer->stop();
    }
    return FALSE;
}

void TimeSettings::slotRefreshTime()
{
    *m_time = m_time->addSecs( 1 );
    *m_date = QDate::currentDate();
    update();
}

void TimeSettings::ProcFormatAndZoneSetting()
{
    FormatSetting dlg( this, 0, TRUE );
    connect( &dlg, SIGNAL(FormatChanged(int, int)), this, SLOT(slotProcFormatChanged(int, int)) );
    dlg.exec( FALSE );
}

void TimeSettings::slotProcFormatChanged( int date, int time )
{
    m_dateFormat = date;
    m_timeFormat = time;
}
