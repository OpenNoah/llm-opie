#include "timelabel.h"
#include <qapplication.h>
#include <qlayout.h>
#include <qpe/config.h>

TimeLabel::TimeLabel( const QTime &time, QWidget *parent, const char *name )
    : QLabel( parent, name )
{
    m_time = time;
    m_date = QDate::currentDate();
    startTimer( 1000 );
    m_text = new QLabel( this );
    m_text->setBackgroundMode( PaletteBase );
    m_half = new QLabel( this );
    m_half->setBackgroundMode( PaletteBase );
    m_half->setFixedWidth( 50 );
    m_text->installEventFilter( this );
    m_half->installEventFilter( this );
    setTimeLab();
    m_layout = new QHBoxLayout( this, 0, 0 );
    m_layout->addWidget( m_text );
    m_layout->addWidget( m_half );
}

void TimeLabel::timerEvent( QTimerEvent *e )
{
    if ( !e )
        return;
    m_time = QTime::currentTime();
    setTimeLab();
    if ( m_date != QDate::currentDate() ) {
        m_date = QDate::currentDate();
        emit sigNewDate();
    }
}

void TimeLabel::setTimeLab()
{
    Config cfg( "myTimeSetting" );
    cfg.setGroup( "timesetting" );
    int format = cfg.readNumEntry( "timeFormat", 0 );
    if ( format == 0 ) {
        QString half;
        if ( m_time >= QTime( 12, 0 ) ) {
            half = "PM";
            m_time = m_time.addSecs( -12 * 3600 );
        } else {
            half = "AM";
        }
        if ( m_time.hour() == 0 )
            m_time = m_time.addSecs( 12 * 3600 );
        m_text->setText( " " + m_time.toString() );
        m_half->setText( half );
    } else {
        m_text->setText( " " + m_time.toString() );
        m_half->setText( "" );
    }
}

TimeLabel::~TimeLabel()
{
    delete m_layout;
    m_layout = 0;
    delete m_half;
    m_half = 0;
    delete m_text;
    m_text = 0;
}

bool TimeLabel::eventFilter( QObject *o, QEvent *e )
{
    if ( o == m_text || o == m_half ) {
        if ( e->type() == QEvent::MouseButtonPress ) {
            QApplication::sendEvent( this, e );
            return TRUE;
        }
    }
    return QObject::eventFilter( o, e );
}
