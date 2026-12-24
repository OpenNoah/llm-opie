#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qapplication.h>
#include <qheader.h>
#include <qlabel.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "datesetting.h"
#include "dsdatejudge.h"
#include "dsdayview.h"
#include "formatsetting.h"
#include "nmpushbutton.h"
#include "settime.h"

static QColor TEXT_COLOR = Qt::black;
static QColor SELECT_COLOR( 0, 0, 255 );

const char *month[12] = {
    "一月", "二月", "三月", "四月", "五月", "六月", "七月", "八月", "九月", "十月", "十一月", "十二月"
};

void DSMenology::resizeEvent( QResizeEvent *e )
{
    if ( !e )
        return;
    QSize size = viewportSize( 0, 0 );
    int width = size.width() / 4;
    int height = size.height() / 3;
    for ( int row = 0; row < 3; row++ )
        setRowHeight( row, height );
    for ( int col = 0; col < 4; col++ )
        setColumnWidth( col, width );
}

void DateSettingMonth::slotProcRightArrowPress()
{
    m_right->setPixmap( *m_rightPressed );
}

void DateSettingMonth::slotProcChangeDate( const QDate &date )
{
    *m_date = date;
    UpdateText();
    m_months->setFocus();
    if ( m_date->year() == MIN_YEAR )
        m_left->hide();
    else
        m_left->show();
    if ( m_date->year() == MAX_YEAR )
        m_right->hide();
    else
        m_right->show();
}

static QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

DateSetting::DateSetting( QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar )
    : NMQDialog( parent, name, modal, f, hasTaskBar )
{
    setCaption( toUnicode( "日期" ) );
    QString path = QPEApplication::qpeDir() + QString( "pics/np1000/timesetting/" );
    QPixmap bg;
    bg.load( path + QString( "datesetting_bg1.png" ) );
    setBackgroundPixmap( bg );
    m_leftPressed = new QPixmap( path + QString( "leftarrow_p.png" ) );
    m_leftReleased = new QPixmap( path + QString( "leftarrow_r.png" ) );
    m_rightPressed = new QPixmap( path + QString( "rightarrow_p.png" ) );
    m_rightReleased = new QPixmap( path + QString( "rightarrow_r.png" ) );
    m_textBg = new QPixmap( path + QString( "datesetting_text_bg.png" ) );
    m_left = new QPushButton( this );
    m_left->setFocusPolicy( ClickFocus );
    m_left->setGeometry( 45, 15, 25, 26 );
    m_left->setAutoDefault( FALSE );
    m_left->setPixmap( *m_leftReleased );
    connect( m_left, SIGNAL(pressed()), this, SLOT(slotProcLeftArrowPress()) );
    connect( m_left, SIGNAL(released()), this, SLOT(slotProcLeftArrowRelease()) );
    m_right = new QPushButton( this );
    m_right->setFocusPolicy( ClickFocus );
    m_right->setGeometry( 253, 15, 25, 26 );
    m_right->setAutoDefault( FALSE );
    m_right->setPixmap( *m_rightReleased );
    connect( m_right, SIGNAL(pressed()), this, SLOT(slotProcRightArrowPress()) );
    connect( m_right, SIGNAL(released()), this, SLOT(slotProcRightArrowRelease()) );
    m_text = new NMPushButton( this, 0, 0 );
    m_text->setBackgroundPixmap( bg );
    m_text->setBackgroundOrigin( ParentOrigin );
    m_text->setFocusPolicy( ClickFocus );
    m_text->setGeometry( 84, 14, 153, 26 );
    m_text->setAutoDefault( FALSE );
    connect( m_text, SIGNAL(clicked()), this, SLOT(slotProcTextClicked()) );
    m_days = new DSDayView( this );
    m_days->setGeometry( 20, 65, 280, 104 );
    connect( m_days, SIGNAL(dateChanged(const QDate &)), this, SLOT(slotDateChanged(const QDate &)) );
    m_date = new QDate;
    *m_date = QDate::currentDate();
    UpdateText();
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
    qApp->installEventFilter( this );
    showMaximized();
}

void DateSetting::UpdateText()
{
    QString month;
    month.sprintf( "%02d", m_date->month() );
    m_text->setText( QString( "%1%2" ).arg( m_date->year() ).arg( toUnicode( "年" ) ) + month
                     + QString( "%1" ).arg( toUnicode( "月" ) ) );
}

void DateSettingMonth::slotDateChanged( const int index )
{
    int year = m_date->year();
    int day = m_date->day();
    int month = index + 1;
    // The last day of a shorter month
    while ( !QDate::isValid( year, month, day ) )
        day--;
    m_date->setYMD( year, month, day );
}

void DateSetting::slotProcTextClicked()
{
    DateSettingMonth dlg( *m_date, this, 0, TRUE );
    connect( &dlg, SIGNAL(ChangeDate(const QDate &)), this, SLOT(slotProcChangeDate(const QDate &)) );
    dlg.exec( FALSE );
}

DateSettingMonth::DateSettingMonth( const QDate &date, QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar )
    : NMQDialog( parent, name, modal, f, hasTaskBar )
{
    setCaption( toUnicode( "日期" ) );
    QString path = QPEApplication::qpeDir() + QString( "pics/np1000/timesetting/" );
    QPixmap bg;
    bg.load( path + QString( "datesetting_bg.png" ) );
    setBackgroundPixmap( bg );
    m_leftPressed = new QPixmap( path + QString( "leftarrow_p.png" ) );
    m_leftReleased = new QPixmap( path + QString( "leftarrow_r.png" ) );
    m_rightPressed = new QPixmap( path + QString( "rightarrow_p.png" ) );
    m_rightReleased = new QPixmap( path + QString( "rightarrow_r.png" ) );
    m_textBg = new QPixmap( path + QString( "datesettting_text_bg.png" ) );
    m_left = new QPushButton( this );
    m_left->setFocusPolicy( ClickFocus );
    m_left->setGeometry( 45, 15, 25, 26 );
    m_left->setAutoDefault( FALSE );
    m_left->setPixmap( *m_leftReleased );
    connect( m_left, SIGNAL(pressed()), this, SLOT(slotProcLeftArrowPress()) );
    connect( m_left, SIGNAL(released()), this, SLOT(slotProcLeftArrowRelease()) );
    m_right = new QPushButton( this );
    m_right->setFocusPolicy( ClickFocus );
    m_right->setGeometry( 253, 15, 25, 26 );
    m_right->setAutoDefault( FALSE );
    m_right->setPixmap( *m_rightReleased );
    connect( m_right, SIGNAL(pressed()), this, SLOT(slotProcRightArrowPress()) );
    connect( m_right, SIGNAL(released()), this, SLOT(slotProcRightArrowRelease()) );
    m_text = new NMPushButton( this, 0, 0 );
    m_text->setBackgroundPixmap( bg );
    m_text->setBackgroundOrigin( ParentOrigin );
    m_text->setFocusPolicy( ClickFocus );
    m_text->setGeometry( 84, 14, 153, 26 );
    m_text->setAutoDefault( FALSE );
    m_text->setBackgroundPixmap( *m_textBg );
    connect( m_text, SIGNAL(clicked()), this, SLOT(slotProcTextClicked()) );
    m_date = new QDate;
    *m_date = date;
    m_day = date.day();
    UpdateText();
    m_months = new DSMenology( date, this );
    m_months->setGeometry( 19, 42, 283, 127 );
    connect( m_months, SIGNAL(dateChanged(const int)), this, SLOT(slotDateChanged(const int)) );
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
    qApp->installEventFilter( this );
    showMaximized();
}

bool DateSettingMonth::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            close();
            return TRUE;
        } else if ( key == Key_Enter ) {
            slotProcConfirmClicked();
            return TRUE;
        }
    }
    return FALSE;
}

void DateSettingMonth::slotProcTextClicked()
{
    DateSettingYear dlg( *m_date, this, 0, TRUE );
    connect( &dlg, SIGNAL(ChangeDate(const QDate &)), this, SLOT(slotProcChangeDate(const QDate &)) );
    dlg.exec( FALSE );
}

void DateSettingMonth::slotProcRightArrowRelease()
{
    m_right->setPixmap( *m_rightReleased );
    if ( m_date->year() == MAX_YEAR )
        return;
    int year = m_date->year() + 1;
    int month = m_date->month();
    int day = m_date->day();
    // The last day of a shorter month
    while ( !QDate::isValid( year, month, day ) )
        day--;
    m_date->setYMD( year, month, day );
    if ( m_date->year() == MAX_YEAR )
        m_right->hide();
    if ( m_date->year() == MIN_YEAR + 1 )
        m_left->show();
    UpdateText();
}

void DateSettingMonth::slotProcLeftArrowRelease()
{
    m_left->setPixmap( *m_leftReleased );
    if ( m_date->year() == MIN_YEAR )
        return;
    int year = m_date->year() - 1;
    int month = m_date->month();
    int day = m_date->day();
    // The last day of a shorter month
    while ( !QDate::isValid( year, month, day ) )
        day--;
    m_date->setYMD( year, month, day );
    if ( m_date->year() == MIN_YEAR )
        m_left->hide();
    if ( m_date->year() == MAX_YEAR - 1 )
        m_right->show();
    UpdateText();
}

void DSYear::procMousePressed( int row, int col, int, const QPoint & )
{
    if ( row < 0 || row >= 3 || col < 0 || col >= 4 )
        return;
    m_year = ( m_year - MIN_YEAR ) / 12 * 12 + MIN_YEAR + row * 4 + col;
    emit dateChanged( m_year );
}

void DateSettingMonth::slotProcConfirmClicked()
{
    int year = m_date->year();
    int month = m_date->month();
    int day = m_day;
    // The last day of a shorter month
    while ( !QDate::isValid( year, month, day ) )
        day--;
    m_date->setYMD( year, month, day );
    emit ChangeDate( *m_date );
    close();
}

bool DateSetting::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            close();
            return TRUE;
        } else if ( key == Key_Enter ) {
            slotProcConfirmClicked();
            return TRUE;
        }
    }
    return FALSE;
}

void DateSettingMonth::slotProcLeftArrowPress()
{
    m_left->setPixmap( *m_leftPressed );
}

void DateSetting::slotProcConfirmClicked()
{
    QTime *time = new QTime;        // RE: never deleted
    *time = QTime::currentTime();
    int select = FormatSetting::getSelectTimeDiff();
    int current = FormatSetting::getCurrentTimeDiff();
    QDateTime dt( *m_date, *time );
    dt = dt.addSecs( select - current );
    setSystemTime( dt );
    QCopChannel::send( "QPE/UpdateClock", "updateClock()" );
    close();
}

void DateSettingMonth::UpdateText()
{
    m_text->setText( QString( "%1%2" ).arg( m_date->year() ).arg( toUnicode( "年" ) ) );
}

DSMenology::DSMenology( const QDate &date, QWidget *parent, const char *name )
    : QTable( parent, name )
{
    setPalette( QPalette( Qt::white ) );
    setNumCols( 4 );
    setNumRows( 3 );
    horizontalHeader()->hide();
    verticalHeader()->hide();
    setTopMargin( 0 );
    setLeftMargin( 0 );
    setShowGrid( FALSE );
    setSelectionMode( (QTable::SelectionMode)2 );
    setFocusPolicy( StrongFocus );
    setFrameShape( NoFrame );
    setVScrollBarMode( AlwaysOff );
    setHScrollBarMode( AlwaysOff );
    for ( int row = 0; row < 3; row++ )
        for ( int col = 0; col < 4; col++ )
            setItem( row, col, new QTableItem( this, QTableItem::Never, "" ) );
    setCurrentCell( ( date.month() - 1 ) / 4, ( date.month() - 1 ) % 4 );
    connect( this, SIGNAL(pressed(int, int, int, const QPoint &)), this, SLOT(procMousePressed(int, int, int, const QPoint &)) );
}

void DateSettingYear::slotProcRightArrowRelease()
{
    m_right->setPixmap( *m_rightReleased );
    if ( m_page == 9 )
        return;
    m_page++;
    int year = m_page * 12 + MIN_YEAR;
    int month = m_date->month();
    int day = m_date->day();
    // The last day of a shorter month
    while ( !QDate::isValid( year, month, day ) )
        day--;
    m_date->setYMD( year, month, day );
    if ( m_page == 9 )
        m_right->hide();
    if ( m_page == 1 )
        m_left->show();
    UpdateText();
    m_years->UpdateYearTable( m_page * 12 + MIN_YEAR );
}

void DSMenology::paintCell( QPainter *p, int row, int col, const QRect &cr, bool )
{
    if ( !p )
        return;
    if ( row < 0 || row >= 3 || col < 0 || col >= 4 )
        return;
    QPen old = p->pen();
    QRect rect( QPoint( 0, 0 ), cr.size() );
    if ( row == currentRow() && col == currentColumn() )
        p->setPen( SELECT_COLOR );
    else
        p->setPen( TEXT_COLOR );
    p->drawText( rect, AlignCenter, QTextCodec::codecForName( "gb2312" )->toUnicode( month[row * 4 + col] ) );
    p->setPen( old );
}

void DateSettingMonth::slotProcCancelClicked()
{
    close();
}

void DateSetting::slotProcCancelClicked()
{
    close();
}

void DateSetting::slotProcLeftArrowPress()
{
    m_left->setPixmap( *m_leftPressed );
}

DateSetting::~DateSetting()
{
}

void DateSettingYear::slotProcLeftArrowPress()
{
    m_left->setPixmap( *m_leftPressed );
}

void DateSettingYear::slotProcRightArrowPress()
{
    m_right->setPixmap( *m_rightPressed );
}

DateSettingMonth::~DateSettingMonth()
{
}

void DateSettingYear::slotProcConfirmClicked()
{
    emit ChangeDate( *m_date );
    close();
}

DSYear::DSYear( const int &year, QWidget *parent, const char *name )
    : QTable( parent, name )
{
    setPalette( QPalette( Qt::white ) );
    setNumCols( 4 );
    setNumRows( 3 );
    horizontalHeader()->hide();
    verticalHeader()->hide();
    setTopMargin( 0 );
    setLeftMargin( 0 );
    setShowGrid( FALSE );
    setSelectionMode( (QTable::SelectionMode)2 );
    setFocusPolicy( StrongFocus );
    setFrameShape( NoFrame );
    setVScrollBarMode( AlwaysOff );
    setHScrollBarMode( AlwaysOff );
    for ( int row = 0; row < 3; row++ )
        for ( int col = 0; col < 4; col++ )
            setItem( row, col, new QTableItem( this, QTableItem::Never, "" ) );
    m_year = year;
    setCurrentCell( ( ( m_year - MIN_YEAR ) % 12 ) / 4, ( ( m_year - MIN_YEAR ) % 12 ) % 4 );
    connect( this, SIGNAL(pressed(int, int, int, const QPoint &)), this, SLOT(procMousePressed(int, int, int, const QPoint &)) );
}

void DSMenology::keyPressEvent( QKeyEvent *e )
{
    int index = currentRow() * 4 + currentColumn();
    if ( !e )
        return;
    switch ( e->key() ) {
    case Key_Up:
        if ( index >= 4 ) {
            index -= 4;
            setCurrentCell( index / 4, index % 4 );
        }
        break;
    case Key_Down:
        if ( index < 8 ) {
            index += 4;
            setCurrentCell( index / 4, index % 4 );
        }
        break;
    case Key_Left:
        if ( index != 0 ) {
            index--;
            setCurrentCell( index / 4, index % 4 );
        }
        break;
    case Key_Right:
        if ( index != 11 ) {
            index++;
            setCurrentCell( index / 4, index % 4 );
        }
        break;
    }
    emit dateChanged( index );
}

void DateSetting::slotDateChanged( const QDate &date )
{
    int month = m_date->month();
    int year = m_date->year();
    *m_date = date;
    if ( month != date.month() ) {
        UpdateText();
        m_days->setFocus();
    }
    if ( year != date.year() ) {
        UpdateText();
        m_days->setFocus();
    }
    if ( m_date->year() == MIN_YEAR && m_date->month() == 1 )
        m_left->hide();
    else
        m_left->show();
    if ( m_date->year() == MAX_YEAR && m_date->month() == 12 )
        m_right->hide();
    else
        m_right->show();
}

DSMenology::~DSMenology()
{
}

void DateSetting::slotProcChangeDate( const QDate &date )
{
    *m_date = date;
    m_days->setDate( *m_date );
    UpdateText();
    m_days->setFocus();
    if ( m_date->year() == MIN_YEAR && m_date->month() == 1 )
        m_left->hide();
    else
        m_left->show();
    if ( m_date->year() == MAX_YEAR && m_date->month() == 12 )
        m_right->hide();
    else
        m_right->show();
}

void DateSettingYear::slotProcLeftArrowRelease()
{
    m_left->setPixmap( *m_leftReleased );
    if ( m_page == 0 )
        return;
    m_page--;
    int year = m_page * 12 + MIN_YEAR;
    int month = m_date->month();
    int day = m_date->day();
    // The last day of a shorter month
    while ( !QDate::isValid( year, month, day ) )
        day--;
    m_date->setYMD( year, month, day );
    if ( m_page == 0 )
        m_left->hide();
    if ( m_page == 8 )
        m_right->show();
    UpdateText();
    m_years->UpdateYearTable( m_page * 12 + MIN_YEAR );
}

void DSMenology::procMousePressed( int row, int col, int, const QPoint & )
{
    if ( row < 0 || row >= 3 || col < 0 || col >= 4 )
        return;
    emit dateChanged( row * 4 + col );
}

void DateSettingYear::slotProcCancelClicked()
{
    close();
}

void DateSetting::slotProcRightArrowRelease()
{
    m_right->setPixmap( *m_rightReleased );
    int year = m_date->year();
    int month = m_date->month();
    int day = m_date->day();
    if ( month == 12 ) {
        if ( year == MAX_YEAR )
            return;
        year++;
        month = 1;
    } else {
        month++;
    }
    // The last day of a shorter month
    while ( !QDate::isValid( year, month, day ) )
        day--;
    m_date->setYMD( year, month, day );
    m_days->setDate( *m_date );
    UpdateText();
    if ( year == MAX_YEAR ) {
        if ( month == 12 )
            m_right->hide();
    } else if ( year == MIN_YEAR ) {
        if ( month == 2 )
            m_left->show();
    }
}

void DateSettingYear::UpdateText()
{
    int year = m_page * 12 + MIN_YEAR;
    m_text->setText( QString( "%1%2" ).arg( year ).arg( toUnicode( "年--" ) )
                     + QString( "%1%2" ).arg( year + 11 ).arg( toUnicode( "年" ) ) );
}

void DSMenology::paintFocus( QPainter *, const QRect & )
{
}

void DateSetting::slotProcRightArrowPress()
{
    m_right->setPixmap( *m_rightPressed );
}

DateSettingYear::~DateSettingYear()
{
}

void DSYear::paintCell( QPainter *p, int row, int col, const QRect &cr, bool )
{
    if ( !p )
        return;
    if ( row < 0 || row >= 3 || col < 0 || col >= 4 )
        return;
    QPen old = p->pen();
    QRect rect( QPoint( 0, 0 ), cr.size() );
    p->eraseRect( rect );
    if ( row == currentRow() && col == currentColumn() )
        p->setPen( SELECT_COLOR );
    else
        p->setPen( TEXT_COLOR );
    p->drawText( rect, AlignCenter, QString( "%1%2" ).arg( ( m_year - MIN_YEAR ) / 12 * 12 + MIN_YEAR + row * 4 + col ).arg( toUnicode( "年" ) ) );
    p->setPen( old );
}

DSYear::~DSYear()
{
}

void DateSetting::slotProcLeftArrowRelease()
{
    m_left->setPixmap( *m_leftReleased );
    int year = m_date->year();
    int month = m_date->month();
    int day = m_date->day();
    if ( month == 1 ) {
        if ( year == MIN_YEAR )
            return;
        year--;
        month = 12;
    } else {
        month--;
    }
    // The last day of a shorter month
    while ( !QDate::isValid( year, month, day ) )
        day--;
    m_date->setYMD( year, month, day );
    m_days->setDate( *m_date );
    UpdateText();
    if ( year == MIN_YEAR ) {
        if ( month == 1 )
            m_left->hide();
    } else if ( year == MAX_YEAR ) {
        if ( month == 11 )
            m_right->show();
    }
}

DateSettingYear::DateSettingYear( const QDate &date, QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar )
    : NMQDialog( parent, name, modal, f, hasTaskBar )
{
    setCaption( toUnicode( "日期" ) );
    QString path = QPEApplication::qpeDir() + QString( "pics/np1000/timesetting/" );
    QPixmap bg;
    bg.load( path + QString( "datesetting_bg.png" ) );
    setBackgroundPixmap( bg );
    m_leftPressed = new QPixmap( path + QString( "leftarrow_p.png" ) );
    m_leftReleased = new QPixmap( path + QString( "leftarrow_r.png" ) );
    m_rightPressed = new QPixmap( path + QString( "rightarrow_p.png" ) );
    m_rightReleased = new QPixmap( path + QString( "rightarrow_r.png" ) );
    m_textBg = new QPixmap( path + QString( "datesetting_text_bg.png" ) );
    m_left = new QPushButton( this );
    m_left->setFocusPolicy( ClickFocus );
    m_left->setGeometry( 45, 15, 25, 26 );
    m_left->setAutoDefault( FALSE );
    m_left->setPixmap( *m_leftReleased );
    connect( m_left, SIGNAL(pressed()), this, SLOT(slotProcLeftArrowPress()) );
    connect( m_left, SIGNAL(released()), this, SLOT(slotProcLeftArrowRelease()) );
    m_right = new QPushButton( this );
    m_right->setFocusPolicy( ClickFocus );
    m_right->setGeometry( 253, 15, 25, 26 );
    m_right->setAutoDefault( FALSE );
    m_right->setPixmap( *m_rightReleased );
    connect( m_right, SIGNAL(pressed()), this, SLOT(slotProcRightArrowPress()) );
    connect( m_right, SIGNAL(released()), this, SLOT(slotProcRightArrowRelease()) );
    m_text = new QLabel( this );
    m_text->setGeometry( 84, 14, 153, 26 );
    m_text->setBackgroundPixmap( *m_textBg );
    m_text->setAlignment( AlignCenter );
    m_date = new QDate;
    *m_date = date;
    m_page = ( m_date->year() - MIN_YEAR ) / 12;
    UpdateText();
    m_years = new DSYear( m_date->year(), this );
    m_years->setGeometry( 19, 42, 283, 127 );
    connect( m_years, SIGNAL(dateChanged(const int)), this, SLOT(slotDateChanged(const int)) );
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
    qApp->installEventFilter( this );
    showMaximized();
}

void DateSettingYear::slotDateChanged( const int year )
{
    int month = m_date->month();
    int day = m_date->day();
    // The last day of a shorter month
    while ( !QDate::isValid( year, month, day ) )
        day--;
    m_date->setYMD( year, month, day );
    m_page = ( m_date->year() - MIN_YEAR ) / 12;
    UpdateText();
    if ( m_page == 0 )
        m_left->hide();
    else
        m_left->show();
    if ( m_page == 9 )
        m_right->hide();
    else
        m_right->show();
}

bool DateSettingYear::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            close();
            return TRUE;
        } else if ( key == Key_Enter ) {
            slotProcConfirmClicked();
            return TRUE;
        }
    }
    return FALSE;
}

void DSYear::resizeEvent( QResizeEvent *e )
{
    if ( !e )
        return;
    QSize size = viewportSize( 0, 0 );
    int width = size.width() / 4;
    int height = size.height() / 3;
    for ( int row = 0; row < 3; row++ )
        setRowHeight( row, height );
    for ( int col = 0; col < 4; col++ )
        setColumnWidth( col, width );
}

void DSYear::UpdateYearTable( const int &year )
{
    m_year = year;
    setCurrentCell( ( m_year - MIN_YEAR ) % 12 / 4, ( m_year - MIN_YEAR ) % 12 % 4 );
    UpdateAllCell();
}

void DSYear::paintFocus( QPainter *, const QRect & )
{
}

void DSYear::UpdateAllCell()
{
    for ( int row = 0; row < 3; row++ )
        for ( int col = 0; col < 4; col++ )
            updateCell( row, col );
}

void DSYear::keyPressEvent( QKeyEvent *e )
{
    if ( !e )
        return;
    switch ( e->key() ) {
    case Key_Up:
        if ( m_year >= MIN_YEAR + 4 ) {
            m_year -= 4;
            setCurrentCell( ( m_year - MIN_YEAR ) % 12 / 4, ( m_year - MIN_YEAR ) % 12 % 4 );
            UpdateAllCell();
        }
        break;
    case Key_Down:
        if ( m_year < MAX_YEAR - 3 ) {
            m_year += 4;
            setCurrentCell( ( m_year - MIN_YEAR ) % 12 / 4, ( m_year - MIN_YEAR ) % 12 % 4 );
            UpdateAllCell();
        }
        break;
    case Key_Left:
        if ( m_year > MIN_YEAR ) {
            m_year--;
            setCurrentCell( ( m_year - MIN_YEAR ) % 12 / 4, ( m_year - MIN_YEAR ) % 12 % 4 );
            UpdateAllCell();
        }
        break;
    case Key_Right:
        if ( m_year < MAX_YEAR ) {
            m_year++;
            setCurrentCell( ( m_year - MIN_YEAR ) % 12 / 4, ( m_year - MIN_YEAR ) % 12 % 4 );
            UpdateAllCell();
        }
        break;
    }
    emit dateChanged( m_year );
}
