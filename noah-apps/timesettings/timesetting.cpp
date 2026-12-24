#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qapplication.h>
#include <qlabel.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpainter.h>
#include <qpushbutton.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include <math.h>
#include <stdio.h>
#include "formatsetting.h"
#include "nmpushbutton.h"
#include "settime.h"
#include "timesetting.h"

void TimeSetting::paintEvent( QPaintEvent * )
{
    UpdateTime();
}

static QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

void TimeSetting::slotProcHourUpArrowPress()
{
    m_hourUp->setPixmap( *m_upPressed );
}

void TimeSetting::slotProcHourDnArrowRelease()
{
    m_hourDn->setPixmap( *m_downReleased );
    if ( m_timer->isActive() )
        m_timer->stop();
    m_focus = 0;
    SetCurFocus();
    *m_time = m_time->addSecs( -3600 );
    UpdateTime();
}

void TimeSetting::slotProcSecUpArrowRelease()
{
    m_secUp->setPixmap( *m_upReleased );
    if ( m_timer->isActive() )
        m_timer->stop();
    m_focus = 2;
    SetCurFocus();
    int hour = m_time->hour();
    int minute = m_time->minute();
    *m_time = m_time->addSecs( 1 );
    if ( minute != m_time->minute() )
        *m_time = m_time->addSecs( -60 );
    if ( hour != m_time->hour() )
        *m_time = m_time->addSecs( -3600 );
    UpdateTime();
}

void TimeSetting::slotProcHourDnArrowPress()
{
    m_hourDn->setPixmap( *m_downPressed );
}

void TimeSetting::slotProcMinUpArrowPress()
{
    m_minUp->setPixmap( *m_upPressed );
}

void TimeSetting::slotProcConfirmClicked()
{
    QDate *date = new QDate;        // RE: never deleted
    *date = QDate::currentDate();
    int select = FormatSetting::getSelectTimeDiff();
    int current = FormatSetting::getCurrentTimeDiff();
    QDateTime dt( *date, *m_time );
    dt = dt.addSecs( select - current );
    setSystemTime( dt );
    QCopChannel::send( "QPE/UpdateClock", "updateClock()" );
    close();
}

TimeSetting::~TimeSetting()
{
}

void TimeSetting::slotProcMinUpArrowRelease()
{
    m_minUp->setPixmap( *m_upReleased );
    if ( m_timer->isActive() )
        m_timer->stop();
    m_focus = 1;
    SetCurFocus();
    int hour = m_time->hour();
    *m_time = m_time->addSecs( 60 );
    if ( hour != m_time->hour() )
        *m_time = m_time->addSecs( -3600 );
    UpdateTime();
}

void TimeSetting::slotProcMinDnArrowPress()
{
    m_minDn->setPixmap( *m_downPressed );
}

void TimeSetting::slotProcHourUpArrowRelease()
{
    m_hourUp->setPixmap( *m_upReleased );
    if ( m_timer->isActive() )
        m_timer->stop();
    m_focus = 0;
    SetCurFocus();
    *m_time = m_time->addSecs( 3600 );
    UpdateTime();
}

myClock::~myClock()
{
}

myClock::myClock( QPoint &center, QWidget *parent, const char *name )
    : QFrame( parent, name ), m_center( center ), m_hourTip( center ), m_minuteTip( center ), m_secondTip( center )
{
    m_hourLength = 18;
    m_minuteLength = 22;
    m_secondLength = 28;
    m_background = new QPixmap;
    m_background->load( QPEApplication::qpeDir() + QString( "pics/np1000/timesetting/clock_bg.png" ) );
    setBackgroundPixmap( *m_background );
}

void TimeSetting::slotProcSecUpArrowPress()
{
    m_secUp->setPixmap( *m_upPressed );
}

void TimeSetting::UpdateTime()
{
    char buf[10] = { 0 };
    sprintf( buf, "%02d", m_time->hour() );
    m_hour->setText( QString( buf ).ascii() );
    sprintf( buf, "%02d", m_time->minute() );
    m_minute->setText( QString( buf ).ascii() );
    sprintf( buf, "%02d", m_time->second() );
    m_second->setText( QString( buf ).ascii() );
    emit signalRefreshClock( m_time->hour(), m_time->minute(), m_time->second() );
}

void TimeSetting::slotProcMinDnArrowRelease()
{
    m_minDn->setPixmap( *m_downReleased );
    if ( m_timer->isActive() )
        m_timer->stop();
    m_focus = 1;
    SetCurFocus();
    int hour = m_time->hour();
    *m_time = m_time->addSecs( -60 );
    if ( hour != m_time->hour() )
        *m_time = m_time->addSecs( 3600 );
    UpdateTime();
}

void TimeSetting::slotProcSecDnArrowPress()
{
    m_secDn->setPixmap( *m_downPressed );
}

TimeSetting::TimeSetting( QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar )
    : NMQDialog( parent, name, modal, f, hasTaskBar )
{
    setCaption( toUnicode( "时间" ) );
    QString path = QPEApplication::qpeDir() + QString( "pics/np1000/timesetting/" );
    QPixmap bg;
    bg.load( path + QString( "timesetting_bg.png" ) );
    setBackgroundPixmap( bg );
    m_upPressed = new QPixmap( path + QString( "uparrow_p.png" ) );
    m_upReleased = new QPixmap( path + QString( "uparrow_r.png" ) );
    m_downPressed = new QPixmap( path + QString( "downarrow_p.png" ) );
    m_downReleased = new QPixmap( path + QString( "downarrow_r.png" ) );
    m_textBg = new QPixmap( path + QString( "timesetting_text_bg.png" ) );
    m_hourUp = new QPushButton( this );
    m_hourUp->setFocusPolicy( ClickFocus );
    m_hourUp->setGeometry( 164, 48, 25, 26 );
    m_hourUp->setAutoDefault( FALSE );
    m_hourUp->setPixmap( *m_upReleased );
    connect( m_hourUp, SIGNAL(pressed()), this, SLOT(slotProcHourUpArrowPress()) );
    connect( m_hourUp, SIGNAL(released()), this, SLOT(slotProcHourUpArrowRelease()) );
    m_hourDn = new QPushButton( this );
    m_hourDn->setFocusPolicy( ClickFocus );
    m_hourDn->setGeometry( 164, 114, 25, 26 );
    m_hourDn->setAutoDefault( FALSE );
    m_hourDn->setPixmap( *m_downReleased );
    connect( m_hourDn, SIGNAL(pressed()), this, SLOT(slotProcHourDnArrowPress()) );
    connect( m_hourDn, SIGNAL(released()), this, SLOT(slotProcHourDnArrowRelease()) );
    QFont font;
    m_hour = new QLabel( this );
    m_hour->setGeometry( 158, 76, 34, 34 );
    m_hour->setBackgroundPixmap( *m_textBg );
    m_hour->setFont( QFont( font.family(), 16 ) );
    m_hour->setAlignment( AlignCenter );
    m_focus = 0;
    QPalette pal;
    pal = m_hour->palette();
    pal.setColor( QColorGroup::Foreground, QColor( 0, 0, 255 ) );
    m_hour->setPalette( pal );
    m_colon1 = new QLabel( this );
    m_colon1->setGeometry( 192, 76, 14, 34 );
    m_colon1->setBackgroundPixmap( bg );
    m_colon1->setBackgroundOrigin( ParentOrigin );
    m_colon1->setFont( QFont( font.family(), 16 ) );
    m_colon1->setAlignment( AlignCenter );
    m_colon1->setText( ":" );
    m_minUp = new QPushButton( this );
    m_minUp->setFocusPolicy( ClickFocus );
    m_minUp->setGeometry( 212, 48, 25, 26 );
    m_minUp->setAutoDefault( FALSE );
    m_minUp->setPixmap( *m_upReleased );
    connect( m_minUp, SIGNAL(pressed()), this, SLOT(slotProcMinUpArrowPress()) );
    connect( m_minUp, SIGNAL(released()), this, SLOT(slotProcMinUpArrowRelease()) );
    m_minDn = new QPushButton( this );
    m_minDn->setFocusPolicy( ClickFocus );
    m_minDn->setGeometry( 212, 114, 25, 26 );
    m_minDn->setAutoDefault( FALSE );
    m_minDn->setPixmap( *m_downReleased );
    connect( m_minDn, SIGNAL(pressed()), this, SLOT(slotProcMinDnArrowPress()) );
    connect( m_minDn, SIGNAL(released()), this, SLOT(slotProcMinDnArrowRelease()) );
    m_minute = new QLabel( this );
    m_minute->setGeometry( 206, 76, 34, 34 );
    m_minute->setBackgroundPixmap( *m_textBg );
    m_minute->setFont( QFont( font.family(), 16 ) );
    m_minute->setAlignment( AlignCenter );
    m_colon2 = new QLabel( this );
    m_colon2->setGeometry( 240, 76, 14, 34 );
    m_colon2->setBackgroundPixmap( bg );
    m_colon2->setBackgroundOrigin( ParentOrigin );
    m_colon2->setFont( QFont( font.family(), 16 ) );
    m_colon2->setAlignment( AlignCenter );
    m_colon2->setText( ":" );
    m_secUp = new QPushButton( this );
    m_secUp->setFocusPolicy( ClickFocus );
    m_secUp->setGeometry( 261, 48, 25, 26 );
    m_secUp->setAutoDefault( FALSE );
    m_secUp->setPixmap( *m_upReleased );
    connect( m_secUp, SIGNAL(pressed()), this, SLOT(slotProcSecUpArrowPress()) );
    connect( m_secUp, SIGNAL(released()), this, SLOT(slotProcSecUpArrowRelease()) );
    m_secDn = new QPushButton( this );
    m_secDn->setFocusPolicy( ClickFocus );
    m_secDn->setGeometry( 261, 114, 25, 26 );
    m_secDn->setAutoDefault( FALSE );
    m_secDn->setPixmap( *m_downReleased );
    connect( m_secDn, SIGNAL(pressed()), this, SLOT(slotProcSecDnArrowPress()) );
    connect( m_secDn, SIGNAL(released()), this, SLOT(slotProcSecDnArrowRelease()) );
    m_second = new QLabel( this );
    m_second->setGeometry( 255, 76, 34, 34 );
    m_second->setBackgroundPixmap( *m_textBg );
    m_second->setFont( QFont( font.family(), 16 ) );
    m_second->setAlignment( AlignCenter );
    m_ok = new NMPushButton( toUnicode( "确定" ), this, 0, 0 );
    m_ok->setBackgroundPixmap( bg );
    m_ok->setBackgroundOrigin( ParentOrigin );
    m_ok->setFocusPolicy( NoFocus );
    m_ok->setGeometry( 176, 175, 53, 22 );
    connect( m_ok, SIGNAL(clicked()), this, SLOT(slotProcConfirmClicked()) );
    m_cancel = new NMPushButton( toUnicode( "取消" ), this, 0, 0 );
    m_cancel->setBackgroundPixmap( bg );
    m_cancel->setBackgroundOrigin( ParentOrigin );
    m_cancel->setFocusPolicy( NoFocus );
    m_cancel->setGeometry( 236, 175, 53, 22 );
    connect( m_cancel, SIGNAL(clicked()), this, SLOT(slotProcCancelClicked()) );
    QPoint center( 55, 55 );
    m_clock = new myClock( center, this );
    m_clock->setGeometry( 27, 37, 110, 110 );
    connect( this, SIGNAL(signalRefreshClock(int, int, int)), m_clock, SLOT(slotRefreshClock(int, int ,int)) );
    m_time = new QTime;
    *m_time = QTime::currentTime();
    m_timer = new QTimer( this );
    connect( m_timer, SIGNAL(timeout()), this, SLOT(slotRefreshTime()) );
    m_timer->start( 1000 );
    qApp->installEventFilter( this );
}

void TimeSetting::slotRefreshTime()
{
    *m_time = m_time->addSecs( 1 );
    UpdateTime();
}

void TimeSetting::slotProcCancelClicked()
{
    close();
}

void myClock::slotRefreshClock( int hour, int minute, int second )
{
    QPoint hourTip, minuteTip, secondTip;
    calCoorOfArmTip( m_hourLength, calAngleOfArm( hour + minute / 60.0f, 0 ), hourTip );
    calCoorOfArmTip( m_minuteLength, calAngleOfArm( minute, 1 ), minuteTip );
    calCoorOfArmTip( m_secondLength, calAngleOfArm( second, 2 ), secondTip );
    QColor color( backgroundColor() );
    QPainter p( this );
    p.drawPixmap( 0, 0, *m_background );
    color = black;
    drawClockArm( hourTip, color );
    drawClockArm( minuteTip, color );
    drawClockArm( secondTip, color );
    m_hourTip = hourTip;
    m_minuteTip = minuteTip;
    m_secondTip = secondTip;
}

void TimeSetting::SetCurFocus()
{
    QPalette pal;
    if ( m_focus == 0 ) {
        pal = m_hour->palette();
        pal.setColor( QColorGroup::Foreground, QColor( 0, 0, 255 ) );
        m_hour->setPalette( pal );
        pal.setColor( QColorGroup::Foreground, black );
        m_minute->setPalette( pal );
        m_second->setPalette( pal );
    } else if ( m_focus == 1 ) {
        pal = m_minute->palette();
        pal.setColor( QColorGroup::Foreground, QColor( 0, 0, 255 ) );
        m_minute->setPalette( pal );
        pal.setColor( QColorGroup::Foreground, black );
        m_hour->setPalette( pal );
        m_second->setPalette( pal );
    } else {
        pal = m_second->palette();
        pal.setColor( QColorGroup::Foreground, QColor( 0, 0, 255 ) );
        m_second->setPalette( pal );
        pal.setColor( QColorGroup::Foreground, black );
        m_hour->setPalette( pal );
        m_minute->setPalette( pal );
    }
}

// From the length of the hand and its angle in degrees, 0 at 12 o'clock.
void myClock::calCoorOfArmTip( int length, int angle, QPoint &tip )
{
    double a = angle / 180.0f * 3.14159;
    int y = (int)( -length * cos( a ) );
    tip.setX( (int)( length * sin( a ) ) );
    tip.setY( y );
    tip += m_center;
}

int myClock::calAngleOfArm( float value, int arm )
{
    float full = 0;
    switch ( arm ) {
    case 0:
        full = 12;
        break;
    case 1:
    case 2:
        full = 60;
        break;
    }
    return (int)( value / full * 360 );
}

void myClock::drawClockArm( const QPoint &tip, QColor &color )
{
    QPainter p( this );
    QPen pen( color, 1 );
    p.setPen( pen );
    p.drawLine( m_center.x(), m_center.y(), tip.x(), tip.y() );
}

void TimeSetting::slotProcSecDnArrowRelease()
{
    m_secDn->setPixmap( *m_downReleased );
    if ( m_timer->isActive() )
        m_timer->stop();
    m_focus = 2;
    SetCurFocus();
    int hour = m_time->hour();
    int minute = m_time->minute();
    *m_time = m_time->addSecs( -1 );
    if ( minute != m_time->minute() )
        *m_time = m_time->addSecs( 60 );
    if ( hour != m_time->hour() )
        *m_time = m_time->addSecs( 3600 );
    UpdateTime();
}

bool TimeSetting::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Left ) {
            if ( m_focus == 0 )
                m_focus = 2;
            else
                m_focus--;
            SetCurFocus();
        } else if ( key == Key_Right ) {
            if ( m_focus == 2 )
                m_focus = 0;
            else
                m_focus++;
            SetCurFocus();
        } else if ( key == Key_Up ) {
            if ( m_timer->isActive() )
                m_timer->stop();
            if ( m_focus == 0 ) {
                *m_time = m_time->addSecs( 3600 );
            } else if ( m_focus == 1 ) {
                int hour = m_time->hour();
                *m_time = m_time->addSecs( 60 );
                if ( hour != m_time->hour() )
                    *m_time = m_time->addSecs( -3600 );
            } else {
                int hour = m_time->hour();
                int minute = m_time->minute();
                *m_time = m_time->addSecs( 1 );
                if ( minute != m_time->minute() )
                    *m_time = m_time->addSecs( -60 );
                if ( hour != m_time->hour() )
                    *m_time = m_time->addSecs( -3600 );
            }
            UpdateTime();
        } else if ( key == Key_Down ) {
            if ( m_timer->isActive() )
                m_timer->stop();
            if ( m_focus == 0 ) {
                *m_time = m_time->addSecs( -3600 );
            } else if ( m_focus == 1 ) {
                int hour = m_time->hour();
                *m_time = m_time->addSecs( -60 );
                if ( hour != m_time->hour() )
                    *m_time = m_time->addSecs( 3600 );
            } else {
                int hour = m_time->hour();
                int minute = m_time->minute();
                *m_time = m_time->addSecs( -1 );
                if ( minute != m_time->minute() )
                    *m_time = m_time->addSecs( 60 );
                if ( hour != m_time->hour() )
                    *m_time = m_time->addSecs( 3600 );
            }
            UpdateTime();
        } else if ( key == Key_Enter ) {
            slotProcConfirmClicked();
            return TRUE;
        } else if ( key == Key_Escape ) {
            close();
            return TRUE;
        }
    }
    return FALSE;
}
