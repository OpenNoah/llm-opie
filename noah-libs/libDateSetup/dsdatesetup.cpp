#include "dsdatesetup.h"
#include "dsdatejudge.h"
#include "dsyearview.h"
#include "dsmonthview.h"
#include "dsdayview.h"
#include <qaccel.h>
#include <qhbox.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include <qpe/resource.h>

static QColor WEEK_COLOR( "#D0D7DE" );
const char *WEEK_LABEL[7] = { "SU", "MO", "TU", "WE", "TH", "FR", "SA" };
static const char WEEKEND_COLOR[] = "#FF0000";

void DSDateSetup::initVar()
{
    setResult( 0 );
    m_focus = 0;
}

void DSDateSetup::deleteWidgets()
{
    for ( INT32 i = 0; i < 7; i++ ) {
        if ( m_week[i] ) {
            delete m_week[i];
            m_week[i] = 0;
        }
    }
    if ( m_year ) {
        delete m_year;
        m_year = 0;
    }
    if ( m_month ) {
        delete m_month;
        m_month = 0;
    }
    if ( m_day ) {
        delete m_day;
        m_day = 0;
    }
    if ( m_today ) {
        delete m_today;
        m_today = 0;
    }
    if ( m_ok ) {
        delete m_ok;
        m_ok = 0;
    }
    if ( m_monthLayout ) {
        delete m_monthLayout;
        m_monthLayout = 0;
    }
    if ( m_buttonLayout ) {
        delete m_buttonLayout;
        m_buttonLayout = 0;
    }
    if ( m_layout ) {
        delete m_layout;
        m_layout = 0;
    }
    if ( m_accel ) {
        delete m_accel;
        m_accel = 0;
    }
}

QDate DSDateSetup::getDate() const
{
    return m_date;
}

void DSDateSetup::changeFocus()
{
    if ( m_focus == 3 ) {
        m_focus = 1;
        m_year->setFocus();
    } else if ( m_focus == 1 ) {
        m_focus = 2;
        m_month->setFocus();
    } else {
        m_focus = 3;
        m_day->setFocus();
    }
}

void DSDateSetup::setYearFocus()
{
    if ( m_focus != 1 ) {
        m_focus = 1;
        m_year->setFocus();
    }
}

void DSDateSetup::setMonthFocus()
{
    if ( m_focus != 2 ) {
        m_focus = 2;
        m_month->setFocus();
    }
}

void DSDateSetup::setDayFocus()
{
    if ( m_focus != 3 ) {
        m_focus = 3;
        m_day->setFocus();
    }
}

void DSDateSetup::returnDate()
{
    accept();
}

void DSDateSetup::procKeyPressed( INT32 key )
{
    switch ( key ) {
    case Key_Enter:
        returnDate();
        break;
    case Key_Escape:
        close();
        break;
    }
}

void DSDateSetup::setDate( const QDate &date )
{
    if ( date == m_date )
        return;
    if ( !DSDateJudge::isValid( date ) )
        return;
    m_date = date;
    emit dateChanged( m_date );
}

void DSDateSetup::returnToday()
{
    setDate( QDate::currentDate() );
    accept();
}

DSDateSetup::~DSDateSetup()
{
    deleteWidgets();
}

void DSDateSetup::initWidgets()
{
    setName( "NK2DateSetup" );
    setCaption( tr( "Please Select Date" ) );
    setFixedSize( 320, 214 );
    SetCustomButtons( 0 );
    clearWFlags( 0x200 );

    QImage image = Resource::loadImage( "np1000/libDateSetup/bg" );
    QPixmap pixmap;
    pixmap.convertFromImage( image.smoothScale( width(), height() ) );
    setBackgroundPixmap( pixmap );

    m_year = new DSYearView( m_date, this );
    m_month = new DSMonthView( m_date, this );
    m_day = new DSDayView( m_date, this );
    m_today = new QPushButton( tr( "Today" ), this );
    m_ok = new QPushButton( tr( "OK" ), this );
    m_today->setBackgroundPixmap( *m_today->parentWidget()->backgroundPixmap() );
    m_today->setBackgroundOrigin( ParentOrigin );
    m_ok->setBackgroundPixmap( *m_ok->parentWidget()->backgroundPixmap() );
    m_ok->setBackgroundOrigin( ParentOrigin );
    m_ok->setDefault( TRUE );
    m_today->setFlat( TRUE );
    m_ok->setFlat( TRUE );
    m_year->setFixedHeight( 24 );
    m_today->setFixedHeight( 24 );
    m_ok->setFixedHeight( 24 );
    m_today->setFixedWidth( 55 );
    m_ok->setFixedWidth( 55 );
    changeFocus();

    m_weekBox = new QHBox( this );
    m_weekBox->setBackgroundColor( WEEK_COLOR );
    m_weekBox->setMargin( 1 );
    m_weekBox->setFixedHeight( 24 );
    for ( INT32 i = 0; i < 7; i++ ) {
        m_week[i] = new QLabel( tr( WEEK_LABEL[i] ), m_weekBox );
        m_week[i]->setAlignment( AlignHCenter );
        m_week[i]->setBackgroundColor( WEEK_COLOR );
        m_week[i]->setTextFormat( RichText );
        if ( i == 0 || i == 6 )
            m_week[i]->setText( QString( "<font color=" ).append( WEEKEND_COLOR ).append( ">" ).append( m_week[i]->text() ).append( "</font>" ) );
    }

    m_monthLayout = new QVBoxLayout( 0 );
    m_monthLayout->addWidget( m_month );
    m_buttonLayout = new QHBoxLayout( 0 );
    m_buttonLayout->addWidget( m_today, 1, AlignRight );
    m_buttonLayout->addWidget( m_ok, 1, AlignRight );
    m_layout = new QGridLayout( this, 3, 2, 11, 9 );
    m_weekBox->setFixedWidth( 160 );
    m_day->setFixedWidth( 160 );
    m_day->setFixedHeight( 135 );
    m_month->setFixedHeight( 135 );
    m_layout->addWidget( m_weekBox, 0, 0 );
    m_layout->addWidget( m_day, 1, 0 );
    m_layout->addWidget( m_year, 0, 1 );
    m_layout->addLayout( m_monthLayout, 1, 1 );
    m_layout->addLayout( m_buttonLayout, 2, 1 );

    connect( m_today, SIGNAL(clicked()), this, SLOT(returnToday()) );
    connect( m_ok, SIGNAL(clicked()), this, SLOT(returnDate()) );
    connect( m_month, SIGNAL(someKeyPressed(INT32)), this, SLOT(procKeyPressed(INT32)) );
    connect( m_day, SIGNAL(someKeyPressed(INT32)), this, SLOT(procKeyPressed(INT32)) );
    connect( this, SIGNAL(dateChanged(const QDate &)), m_year, SLOT(setDate(const QDate &)) );
    connect( this, SIGNAL(dateChanged(const QDate &)), m_month, SLOT(setDate(const QDate &)) );
    connect( this, SIGNAL(dateChanged(const QDate &)), m_day, SLOT(setDate(const QDate &)) );
    connect( m_year, SIGNAL(dateChanged(const QDate &)), this, SLOT(setDate(const QDate &)) );
    connect( m_month, SIGNAL(dateChanged(const QDate &)), this, SLOT(setDate(const QDate &)) );
    connect( m_day, SIGNAL(dateChanged(const QDate &)), this, SLOT(setDate(const QDate &)) );
    connect( m_year, SIGNAL(focusIn()), this, SLOT(setYearFocus()) );
    connect( m_month, SIGNAL(focusIn()), this, SLOT(setMonthFocus()) );
    connect( m_day, SIGNAL(focusIn()), this, SLOT(setDayFocus()) );

    m_accel = new QAccel( this );
    m_accel->connectItem( m_accel->insertItem( Key_Prior ), m_month, SLOT(incMonth()) );
    m_accel->connectItem( m_accel->insertItem( Key_Next ), m_month, SLOT(decMonth()) );
}

DSDateSetup::DSDateSetup( const QDate &date, QWidget *parent, const char *name, bool modal, WFlags f, bool b )
    : NMQDialog( parent, name, modal, f, b )
{
    initVar();
    initWidgets();
    if ( DSDateJudge::isValid( date ) )
        setDate( date );
    else
        setDate( QDate::currentDate() );
}

DSDateSetup::DSDateSetup( QWidget *parent, const char *name, bool modal, WFlags f )
    : NMQDialog( parent, name, modal, f )
{
    initVar();
    initWidgets();
    setDate( QDate::currentDate() );
}
