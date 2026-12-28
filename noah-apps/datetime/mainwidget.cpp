#include "mainwidget.h"
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include "datetable.h"
#include "festivalalldisplay.h"
#include "jieqidialog.h"
#include "mylist.h"
#include "shengxiaodialog.h"
#include "specificdisplay.h"
#include "timelabel.h"
#include <qapplication.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpe/global.h>
#include <findresult.h>
#include <stdlib.h>

extern QString g_pPath;
int SPECW = 75;
int SPECH = 50;

static const QString picPath = "/pics/np1000/datetime/mainwidgetpic/";
static const QString settingName = "timesettings";

MainWidget::~MainWidget()
{
    if ( m_barLayout ) {
        delete m_barLayout;
        m_barLayout = 0;
    }
    if ( m_layout ) {
        delete m_layout;
        m_layout = 0;
    }
    if ( m_specList ) {
        delete m_specList;
        m_specList = 0;
    }
    if ( m_funcList ) {
        delete m_funcList;
        m_funcList = 0;
    }
    if ( m_timeLabel ) {
        delete m_timeLabel;
        m_timeLabel = 0;
    }
    if ( m_chineseLabel ) {
        delete m_chineseLabel;
        m_chineseLabel = 0;
    }
    if ( m_calendar ) {
        delete m_calendar;
        m_calendar = 0;
    }
    if ( m_table ) {
        delete m_table;
        m_table = 0;
    }
}

void MainWidget::resizeEvent( QResizeEvent *e )
{
    if ( !e )
        return;
    m_funcList->move( 230, 0 );
}

int MainWidget::GetButtonWidth( WindowDecorationInterface::Button b )
{
    if ( b == WindowDecorationInterface::ExtraA || b == WindowDecorationInterface::ExtraB )
        return 40;
    return NMTitleButtonsInterface::GetButtonWidth( b );
}

void MainWidget::setWidgetDate()
{
    m_table->reloadTable( judgeDate( QDate::currentDate() ) );
}

int MainWidget::GetButtonIntervalWidth( WindowDecorationInterface::Button b )
{
    if ( b == WindowDecorationInterface::ExtraA || b == WindowDecorationInterface::ExtraB )
        return 2;
    return NMTitleButtonsInterface::GetButtonIntervalWidth( b );
}

QImage MainWidget::GetButtonImage( WindowDecorationInterface::Button b, int state ) const
{
    QString path = g_pPath + picPath;
    switch ( b ) {
    case WindowDecorationInterface::ExtraA:
        path += ( state & 1 ) && ( state & 2 ) ? "today_clk.png" : "today.png";
        break;
    case WindowDecorationInterface::ExtraB:
        path += ( state & 1 ) && ( state & 2 ) ? "function_clk.png" : "function.png";
        break;
    default:
        qDebug( "error button b %d", b );
    }
    return QImage( path );
}

void MainWidget::proTodayEvent()
{
    m_funcList->hide();
    m_specList->hide();
    m_table->reloadTable( judgeDate( QDate::currentDate() ) );
}

void MainWidget::keyPressEvent( QKeyEvent *e )
{
    if ( !e )
        return;
    if ( e->key() == Key_Escape ) {
        if ( m_funcList->isVisible() ) {
            m_funcList->hide();
            m_table->setFocus();
        } else if ( m_specList->isVisible() ) {
            m_specList->hide();
            m_table->setFocus();
        } else {
            qDebug( "access mainwidget escape" );
            qApp->quit();
        }
    } else if ( e->key() == Key_Prior ) {
        focusNextPrevChild( FALSE );
    } else if ( e->key() == Key_Next ) {
        focusNextPrevChild( TRUE );
    } else {
        QWidget::keyPressEvent( e );
    }
}

void MainWidget::showSpec( int x, int y )
{
    m_specList->move( x + m_table->x(), y + m_table->y() );
    m_specList->show();
}

void MainWidget::showFuncDialog( QListBoxItem *item )
{
    m_funcList->clearFocus();
    if ( !item )
        return;
    if ( item->text() == tr( "全年节气" ) ) {
        JieQiDialog dlg( m_date, this, 0, TRUE, 0, TRUE );
        dlg.exec( FALSE );
        m_table->setFocus();
    } else if ( item->text() == tr( "十二生肖" ) ) {
        ShengXiaoDialog dlg( TRUE, this, 0, TRUE, 0, TRUE );
        dlg.exec( FALSE );
        m_table->setFocus();
    } else if ( item->text() == tr( "十二星座" ) ) {
        ShengXiaoDialog dlg( FALSE, this, 0, TRUE, 0, TRUE );
        dlg.exec( FALSE );
        m_table->setFocus();
    } else if ( item->text() == tr( "全年节日" ) ) {
        FestivalAllDisplay dlg( this, 0, TRUE, 0, TRUE );
        dlg.exec( FALSE );
        m_table->setFocus();
    } else if ( item->text() == tr( "设置时间" ) ) {
        Global::execute( settingName );
        m_table->setFocus();
    }
}

QDate MainWidget::judgeDate( const QDate &d )
{
    QDate date = d;
    if ( date.year() > 2100 )
        date.setYMD( 2001, 1, 1 );
    else if ( date.year() < 1901 )
        date.setYMD( 1901, 1, 1 );
    return date;
}

void MainWidget::setAppDate( const QDate &date )
{
    m_date = date;
    emit sigChineseCalendar( m_date );
}

void MainWidget::showSpecificDialog( QListBoxItem *item )
{
    m_specList->clearFocus();
    if ( !item )
        return;
    if ( item->text() == tr( "详细信息" ) ) {
        SpecificDisplay *dlg = new SpecificDisplay( m_date, this, 0, TRUE, 0, TRUE );
        dlg->exec( FALSE );
        m_table->setFocus();
        if ( dlg )
            delete dlg;
    } else if ( item->text() == tr( "行程安排" ) ) {
        FindResult::showOneDayTravel( this, m_date );
        m_table->setFocus();
    }
}

void MainWidget::freshChineseLab()
{
    int month = m_calendar->getChineseMonth();
    int date = m_calendar->getChineseDate();
    if ( month < 0 )
        m_chineseLabel->setText( tr( ( "农历：闰" + chineseMonthName[abs( month ) - 1] + "月" + chineseDayName[date - 1] ).latin1() ) );
    else
        m_chineseLabel->setText( tr( ( "农历：" + chineseMonthName[month - 1] + "月" + chineseDayName[date - 1] ).latin1() ) );
}

MainWidget::MainWidget( QWidget *parent, const char *name, WFlags f, bool hasTaskBar )
    : NMQWidget( parent, name, f, hasTaskBar )
{
    NOAH_VIEW_SCALED( this )
    setCaption( tr( "时间查询" ) );
    setName( "mwhelp" );
    clearWFlags( WStyle_Minimize );
    setWFlags( WStyle_ContextHelp );
    SetCustomButtons( 2 );
    m_unused = 0;
    m_date = judgeDate( QDate::currentDate() );
    m_table = new DateTable( m_date, this, "dateView" );
    m_table->installEventFilter( this );
    m_table->setFixedSize( 295, 180 );
    m_calendar = new ChineseCalendar( m_date, this );
    m_bar = new QLabel( this );
    m_bar->setFixedSize( 287, 25 );
    m_bar->setFrameStyle( QFrame::Panel | QFrame::Plain );
    m_bar->installEventFilter( this );
    QPalette pal( m_bar->palette() );
    pal.setColor( QColorGroup::Foreground, QColor( 167, 172, 176 ) );
    m_bar->setPalette( pal );
    m_chineseLabel = new QLabel( "", m_bar );
    m_chineseLabel->setBackgroundMode( PaletteBase );
    m_chineseLabel->installEventFilter( this );
    m_chineseLabel->setAlignment( AlignCenter );
    pal.setColor( QColorGroup::Foreground, QColor( black ) );
    m_chineseLabel->setPalette( pal );
    m_timeLabel = new TimeLabel( QTime::currentTime(), m_bar );
    m_timeLabel->setBackgroundMode( PaletteBase );
    m_timeLabel->setAlignment( AlignCenter );
    m_timeLabel->installEventFilter( this );
    m_timeLabel->setMaximumSize( 115, 40 );
    m_timeLabel->setPalette( pal );
    freshChineseLab();
    m_funcList = new MyList( this );
    m_funcList->resize( 75, 110 );
    m_funcList->insertItem( tr( "全年节气" ) );
    m_funcList->insertItem( tr( "十二生肖" ) );
    m_funcList->insertItem( tr( "十二星座" ) );
    m_funcList->insertItem( tr( "全年节日" ) );
    m_funcList->insertItem( tr( "设置时间" ) );
    m_funcList->hide();
    m_specList = new MyList( this );
    m_specList->resize( SPECW, SPECH );
    m_specList->insertItem( tr( "详细信息" ) );
    m_specList->insertItem( tr( "行程安排" ) );
    m_specList->hide();
    m_barLayout = new QHBoxLayout( m_bar, 2, 1 );
    m_barLayout->addWidget( m_chineseLabel );
    m_barLayout->addWidget( m_timeLabel );
    m_layout = new QVBoxLayout( this, 0, 1 );
    m_layout->addWidget( m_bar );
    m_layout->addWidget( m_table );
    m_layout->setResizeMode( QLayout::FreeResize );
    connect( m_table, SIGNAL(sigDateChange(const QDate &)), this, SLOT(setAppDate(const QDate &)) );
    connect( m_timeLabel, SIGNAL(sigNewDate()), this, SLOT(setWidgetDate()) );
    connect( this, SIGNAL(sigChineseCalendar(const QDate &)), m_calendar, SLOT(setGregorianQdate(const QDate &)) );
    connect( m_calendar, SIGNAL(sigFreshSet()), this, SLOT(freshChineseDisp()) );
    connect( m_table, SIGNAL(sigSpecific(int, int)), this, SLOT(showSpec(int, int)) );
    connect( m_funcList, SIGNAL(clicked(QListBoxItem *)), this, SLOT(showFuncDialog(QListBoxItem *)) );
    connect( m_funcList, SIGNAL(returnPressed(QListBoxItem *)), this, SLOT(showFuncDialog(QListBoxItem *)) );
    connect( m_specList, SIGNAL(clicked(QListBoxItem *)), this, SLOT(showSpecificDialog(QListBoxItem *)) );
    connect( m_specList, SIGNAL(returnPressed(QListBoxItem *)), this, SLOT(showSpecificDialog(QListBoxItem *)) );
    showMaximized();
    setFixedSize( 320, 214 );
}

void MainWidget::mousePressEvent( QMouseEvent * )
{
    m_funcList->hide();
    m_specList->hide();
}

bool MainWidget::eventFilter( QObject *o, QEvent *e )
{
    if ( e->type() == QEvent::MouseButtonPress ) {
        if ( o == m_timeLabel ) {
            Global::execute( settingName );
            m_table->setFocus();
        }
        QApplication::sendEvent( this, e );
        return TRUE;
    }
    return QObject::eventFilter( o, e );
}

void MainWidget::ButtonClicked( WindowDecorationInterface::Button b )
{
    switch ( b ) {
    case WindowDecorationInterface::ExtraA:
        proTodayEvent();
        break;
    case WindowDecorationInterface::ExtraB:
        m_funcList->show();
        break;
    default:
        qDebug( "error button b %d", b );
    }
}

void MainWidget::freshChineseDisp()
{
    freshChineseLab();
}
