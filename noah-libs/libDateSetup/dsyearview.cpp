#include "dsyearview.h"
#include "dsdatejudge.h"

QDate DSYearView::getDate() const
{
    return m_date;
}

// 29 February becomes 28 February in other years.
QDate DSYearView::addYears( const QDate &date, INT32 years )
{
    INT32 year = date.year() + years;
    if ( !QDate::isValid( year, 1, 1 ) )
        return date;
    QDate d = date;
    while ( !QDate::isValid( year, d.month(), d.day() ) )
        d = d.addDays( -1 );
    d.setYMD( year, d.month(), d.day() );
    return d;
}

void DSYearView::focusInEvent( QFocusEvent *e )
{
    if ( e )
        emit focusIn();
}

void DSYearView::setDate( const QDate &date )
{
    if ( date == m_date )
        return;
    if ( !DSDateJudge::isValid( date ) )
        return;
    m_date = date;
    setValue( m_date.year() );
    emit dateChanged( m_date );
}

void DSYearView::valueChange()
{
    QSpinBox::valueChange();
    setDate( addYears( m_date, value() - m_date.year() ) );
}

void DSYearView::incYear()
{
    setDate( addYears( m_date, 1 ) );
}

void DSYearView::decYear()
{
    setDate( addYears( m_date, -1 ) );
}

void DSYearView::initWidgets()
{
    setFocusPolicy( StrongFocus );
    setMinValue( DSDateJudge::getMinYear() );
    setMaxValue( DSDateJudge::getMaxYear() );
}

DSYearView::~DSYearView()
{
}

DSYearView::DSYearView( QWidget *parent, const char *name )
    : QSpinBox( parent, name )
{
    initWidgets();
    setDate( QDate::currentDate() );
}

DSYearView::DSYearView( const QDate &date, QWidget *parent, const char *name )
    : QSpinBox( parent, name )
{
    initWidgets();
    setDate( date );
}
