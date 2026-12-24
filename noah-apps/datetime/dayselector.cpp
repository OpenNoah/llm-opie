#include "dayselector.h"
#include "mylabel.h"
#include <qlayout.h>
#include <qpalette.h>
#include <qpixmap.h>

extern QString g_pPath;
extern int SPECW;
extern int SPECH;

static const QString weekName[7] = { "日", "一", "二", "三", "四", "五", "六" };
static QString picPath = "/pics/np1000/datetime/mainwidgetpic/";

DaySelector::DaySelector( const QDate &date, QWidget *parent, const char *name )
    : QWidget( parent, name )
{
    QPixmap pix( g_pPath + picPath + "background1.png" );
    setBackgroundPixmap( pix );
    setFixedSize( 287, 147 );
    setFocusPolicy( StrongFocus );
    QFont font( "noah", 12, 50 );
    setFont( font );
    QPalette pal( palette() );
    pal.setColor( QColorGroup::Foreground, red );
    for ( int i = 0; i < 49; i++ ) {
        m_labels[i] = new MyLabel( this );
        m_labels[i]->installEventFilter( this );
        if ( i % 7 == 0 || i % 7 == 6 )
            m_labels[i]->setPalette( pal );
        m_labels[i]->setBackgroundOrigin( ParentOrigin );
        m_labels[i]->setBackgroundPixmap( pix );
    }
    m_grid = new QGridLayout( this, 7, 7, 5, 0 );
    for ( int i = 0; i < 49; i++ )
        m_grid->addWidget( m_labels[i], i / 7, i % 7 );
    for ( int i = 0; i < 7; i++ )
        m_labels[i]->setText( tr( weekName[i].latin1() ) );
    initDayTable( date );
}

DaySelector::~DaySelector()
{
    if ( m_grid ) {
        delete m_grid;
        m_grid = 0;
    }
    for ( int i = 0; i < 49; i++ ) {
        if ( m_labels[i] ) {
            delete m_labels[i];
            m_labels[i] = 0;
        }
    }
}

void DaySelector::yearChanged( int year )
{
    if ( m_date.year() == year )
        return;
    QDate date = m_date;
    while ( !QDate::isValid( year, date.month(), date.day() ) )
        date = date.addDays( -1 );
    date.setYMD( year, date.month(), date.day() );
    setDayTable( date );
}

void DaySelector::monthChanged( int month )
{
    if ( m_date.month() == month )
        return;
    QDate date = m_date;
    while ( !QDate::isValid( date.year(), month, date.day() ) )
        date = date.addDays( -1 );
    date.setYMD( date.year(), month, date.day() );
    setDayTable( date );
}

void DaySelector::keyPressEvent( QKeyEvent *e )
{
    if ( !e )
        return;
    switch ( e->key() ) {
    case Key_Return:
        showSpecific( m_date.day() + m_offset + 6 );
        break;
    case Key_Enter:
        showSpecific( m_date.day() + m_offset + 6 );
        break;
    case Key_Up:
        setDayTable( m_date.addDays( -7 ) );
        break;
    case Key_Down:
        setDayTable( m_date.addDays( 7 ) );
        break;
    case Key_Left:
        setDayTable( m_date.addDays( -1 ) );
        break;
    case Key_Right:
        setDayTable( m_date.addDays( 1 ) );
        break;
    default:
        QWidget::keyPressEvent( e );
    }
}

bool DaySelector::eventFilter( QObject *o, QEvent *e )
{
    if ( e->type() == QEvent::MouseButtonRelease ) {
        setFocus();
        for ( int i = 7; i < 49; i++ ) {
            if ( o == m_labels[i] ) {
                int day = i - m_offset - 6;
                if ( day > 0 && day <= m_days ) {
                    if ( day != m_date.day() ) {
                        QDate date( m_date.year(), m_date.month(), day );
                        setDayTable( date );
                    } else {
                        showSpecific( i );
                    }
                }
                break;
            }
        }
        return TRUE;
    }
    return QObject::eventFilter( o, e );
}

void DaySelector::setDayTable( const QDate &date )
{
    if ( m_date == date )
        return;
    if ( date.year() > 2100 || date.year() < 1901 )
        return;
    drawUsualLab();
    if ( date.year() != m_date.year() || date.month() != m_date.month() ) {
        QDate first( date.year(), date.month(), 1 );
        m_days = first.daysInMonth();
        m_offset = first.dayOfWeek() % 7;
        for ( int i = 7; i < 49; i++ )
            m_labels[i]->setText( "" );
        for ( int i = 1; i <= m_days; i++ )
            m_labels[i + m_offset + 6]->setText( QString::number( i ) );
    }
    m_date = date;
    drawSpecialLab();
    emit sigDayChange( m_date );
}

void DaySelector::initDayTable( const QDate &date )
{
    m_date = date;
    QDate first( date.year(), date.month(), 1 );
    m_days = first.daysInMonth();
    m_offset = first.dayOfWeek() % 7;
    for ( int i = 7; i < 49; i++ ) {
        m_labels[i]->setFocusPolicy( NoFocus );
        m_labels[i]->setText( "" );
    }
    for ( int i = 1; i <= m_days; i++ )
        m_labels[i + m_offset + 6]->setText( QString::number( i ) );
    drawSpecialLab();
}

void DaySelector::drawUsualLab()
{
    m_labels[m_date.day() + m_offset + 6]->drawUsual();
}

void DaySelector::focusOutEvent( QFocusEvent *e )
{
    if ( !e )
        return;
    drawSpecialLab();
}

void DaySelector::focusInEvent( QFocusEvent *e )
{
    if ( !e )
        return;
    drawSpecialLab();
}

void DaySelector::drawSpecialLab()
{
    int index = m_date.day() + m_offset + 6;
    if ( hasFocus() )
        m_labels[index]->drawSpecial( TRUE );
    else
        m_labels[index]->drawSpecial( FALSE );
}

void DaySelector::showSpecific( int index )
{
    int row = index / 7;
    int col = index % 7;
    MyLabel *label = m_labels[index];
    int w = label->width();
    int h = label->height();
    int x = label->x();
    int y = label->y();
    if ( row >= 4 ) {
        y = y + h - SPECH;
        if ( col >= 4 )
            x = x + w - SPECW;
    } else {
        if ( col >= 4 )
            x = x + w - SPECW;
    }
    emit sigDaySpecific( x, y );
}
