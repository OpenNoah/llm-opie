#include "datetable.h"
#include "dayselector.h"
#include "myspinbox.h"
#include <qlabel.h>
#include <qlayout.h>

DateTable::DateTable( QWidget *parent, const char *name )
    : QFrame( parent, name )
{
    m_date = QDate::currentDate();
    initWidget();
}

DateTable::DateTable( const QDate &date, QWidget *parent, const char *name )
    : QFrame( parent, name )
{
    m_date = date;
    initWidget();
}

void DateTable::initWidget()
{
    m_yearLabel = new QLabel( tr( "年" ), this );
    m_monthLabel = new QLabel( tr( "月" ), this );
    m_yearLabel->setBackgroundMode( PaletteBase );
    m_monthLabel->setBackgroundMode( PaletteBase );
    m_yearLabel->installEventFilter( this );
    m_yearLabel->setMinimumSize( 20, 16 );
    m_monthLabel->installEventFilter( this );
    m_monthLabel->setMinimumSize( 20, 16 );
    m_year = new MySpinBox( 1901, 2100, 1, this );
    m_month = new MySpinBox( 1, 12, 1, this );
    m_year->setWrapping( TRUE );
    m_month->setWrapping( TRUE );
    m_year->setFixedWidth( 100 );
    m_month->setFixedWidth( 80 );
    m_year->setValue( m_date.year() );
    m_month->setValue( m_date.month() );
    m_selector = new DaySelector( m_date, this );
    m_topLayout = new QHBoxLayout( 2 );
    m_topLayout->addWidget( m_year );
    m_topLayout->addWidget( m_yearLabel );
    m_topLayout->addWidget( m_month );
    m_topLayout->addWidget( m_monthLabel );
    m_topLayout->setAlignment( AlignHCenter );
    m_layout = new QVBoxLayout( this, 4, 2 );
    m_layout->addLayout( m_topLayout );
    m_layout->addWidget( m_selector );
    connect( m_year, SIGNAL(valueChanged(int)), m_selector, SLOT(yearChanged(int)) );
    connect( m_month, SIGNAL(valueChanged(int)), m_selector, SLOT(monthChanged(int)) );
    connect( m_selector, SIGNAL(sigDayChange(const QDate &)), this, SLOT(freshDateTable(const QDate &)) );
    connect( m_selector, SIGNAL(sigDaySpecific(int, int)), this, SLOT(slotSpecific(int, int)) );
}

void DateTable::freshDateTable( const QDate &date )
{
    if ( date.year() != m_date.year() )
        m_year->setValue( date.year() );
    if ( date.month() != m_date.month() )
        m_month->setValue( date.month() );
    m_date = date;
    emit sigDateChange( m_date );
}

DateTable::~DateTable()
{
    if ( m_topLayout ) {
        delete m_topLayout;
        m_topLayout = 0;
    }
    if ( m_layout ) {
        delete m_layout;
        m_layout = 0;
    }
    if ( m_selector ) {
        delete m_selector;
        m_selector = 0;
    }
    if ( m_month ) {
        delete m_month;
        m_month = 0;
    }
    if ( m_year ) {
        delete m_year;
        m_year = 0;
    }
    if ( m_monthLabel ) {
        delete m_monthLabel;
        m_monthLabel = 0;
    }
    if ( m_yearLabel ) {
        delete m_yearLabel;
        m_yearLabel = 0;
    }
}

void DateTable::reloadTable( const QDate &date )
{
    m_selector->setDayTable( date );
}

void DateTable::slotSpecific( int x, int y )
{
    emit sigSpecific( x + m_selector->x(), y + m_selector->y() );
}

bool DateTable::eventFilter( QObject *o, QEvent *e )
{
    if ( e->type() == QEvent::MouseButtonRelease ) {
        if ( o == m_yearLabel ) {
            m_year->setFocus();
        }
        if ( o == m_monthLabel ) {
            m_month->setFocus();
        }
        return TRUE;
    }
    return QObject::eventFilter( o, e );
}

void DateTable::setFocus()
{
    m_selector->setFocus();
}
