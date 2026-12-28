#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qapplication.h>
#include <qbuttongroup.h>
#include <qcombobox.h>
#include <qlabel.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include "formatsetting.h"
#include "nmpushbutton.h"
#include "nmradiobutton.h"
#ifdef NOAH_HOST_PORT           // the clock is the computer's: no code that sets it
#include <qcopchannel_qws.h>
#include <qdatetime.h>
#include <qpe/noahfileops.h>
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#else
#include "settime.h"
#endif

#define CITY_COUNT 115
#define BEIJING 16

City cities[CITY_COUNT] = {
    { "(GMT+04:00) 阿布扎比", 14400 },
    { "(GMT+09:30) 阿德莱德", 34200 },
    { "(GMT+01:00) 阿尔及尔", 3600 },
    { "(GMT+01:00) 阿姆斯特丹", 3600 },
    { "(GMT-07:00) 埃德蒙顿", -25200 },
    { "(GMT+02:00) 安卡拉", 7200 },
    { "(GMT-09:00) 安克雷奇", -32400 },
    { "(GMT+02:00) 安曼", 7200 },
    { "(GMT+12:00) 奥克兰", 43200 },
    { "(GMT+01:00) 奥斯陆", 3600 },
    { "(GMT+03:00) 巴格达", 10800 },
    { "(GMT+01:00) 巴黎", 3600 },
    { "(GMT+03:00) 巴林", 10800 },
    { "(GMT-05:00) 巴拿马", -18000 },
    { "(GMT+01:00) 巴塞罗纳", 3600 },
    { "(GMT+01:00) 柏林", 3600 },
    { "(GMT+08:00) 北京", 28800 },
    { "(GMT+01:00) 贝尔格莱德", 3600 },
    { "(GMT+02:00) 贝鲁特", 7200 },
    { "(GMT+01:00) 波恩", 3600 },
    { "(GMT-05:00) 波哥大", -18000 },
    { "(GMT-05:00) 波士顿", -18000 },
    { "(GMT+01:00) 布达佩斯", 3600 },
    { "(GMT+02:00) 布加勒斯特", 7200 },
    { "(GMT+01:00) 布拉格", 3600 },
    { "(GMT+01:00) 布鲁塞尔", 3600 },
    { "(GMT-03:00) 布宜诺斯艾利斯", -10800 },
    { "(GMT+09:30) 达尔文", 34200 },
    { "(GMT+06:00) 达卡", 21600 },
    { "(GMT-06:00) 达拉斯", -21600 },
    { "(GMT+02:00) 大马士革", 7200 },
    { "(GMT-07:00) 丹佛", -25200 },
    { "(GMT+03:30) 德黑兰", 10800 },
    { "(GMT+04:00) 迪拜", 14400 },
    { "(GMT+09:00) 东京", 32400 },
    { "(GMT-05:00) 多伦多", -18000 },
    { "(GMT+01:00) 法兰克福", 3600 },
    { "(GMT+01:00) 哥本哈根", 3600 },
    { "(GMT+10:00) 关岛", 36000 },
    { "(GMT-05:00) 哈瓦那", -18000 },
    { "(GMT+01:00) 汉堡", 3600 },
    { "(GMT+07:00) 河内", 25200 },
    { "(GMT+02:00) 赫尔辛基", 7200 },
    { "(GMT+01:00) 华沙", 3600 },
    { "(GMT-05:00) 华盛顿", -18000 },
    { "(GMT+12:00) 惠灵顿", 43200 },
    { "(GMT-10:00) 火奴鲁鲁", -36000 },
    { "(GMT+03:30) 吉达", 10800 },
    { "(GMT+08:00) 吉隆坡", 28800 },
    { "(GMT+05:30) 加德满都", 19800 },
    { "(GMT+05:30) 加尔各答", 19800 },
    { "(GMT-04:30) 加拉加斯", -14400 },
    { "(GMT-08:00) 旧金山", -28800 },
    { "(GMT+04:30) 喀布尔", 16200 },
    { "(GMT+05:00) 卡拉奇", 18000 },
    { "(GMT) 卡萨布兰卡", 0 },
    { "(GMT+02:00) 开罗", 7200 },
    { "(GMT+02:00) 开普敦", 7200 },
    { "(GMT+05:30) 科伦坡", 19800 },
    { "(GMT+03:00) 科威特", 10800 },
    { "(GMT-04:00) 拉巴斯", -14400 },
    { "(GMT) 里斯本", 0 },
    { "(GMT-03:00) 里约热内卢", -10800 },
    { "(GMT-05:00) 利马", -18000 },
    { "(GMT+03:00) 利雅得", 10800 },
    { "(GMT+01:00) 卢森堡", 3600 },
    { "(GMT) 伦敦", 0 },
    { "(GMT+01:00) 罗马", 3600 },
    { "(GMT-08:00) 洛杉矶", -28800 },
    { "(GMT+01:00) 马德里", 3600 },
    { "(GMT+08:00) 马尼拉", 28800 },
    { "(GMT+04:00) 马斯喀特", 14400 },
    { "(GMT-05:00) 迈阿密", -18000 },
    { "(GMT+07:00) 曼谷", 25200 },
    { "(GMT-03:00) 蒙得维的亚", -10800 },
    { "(GMT-05:00) 蒙特利尔", -18000 },
    { "(GMT+05:30) 孟买", 19800 },
    { "(GMT+01:00) 米兰", 3600 },
    { "(GMT+03:00) 莫斯科", 10800 },
    { "(GMT+10:00) 墨尔本", 36000 },
    { "(GMT-06:00) 墨西哥城", -21600 },
    { "(GMT+03:00) 内罗毕", 10800 },
    { "(GMT-05:00) 纽约", -18000 },
    { "(GMT+11:00) 努美阿", 39600 },
    { "(GMT+01:00) 日内瓦城", 3600 },
    { "(GMT+08:00) 上海", 28800 },
    { "(GMT-03:00) 圣保罗", -10800 },
    { "(GMT-04:00) 圣地亚哥", -14400 },
    { "(GMT+01:00) 斯德哥尔摩", 3600 },
    { "(GMT+09:00) 首尔", 32400 },
    { "(GMT+01:00) 苏黎世", 3600 },
    { "(GMT+02:00) 索非亚", 7200 },
    { "(GMT-06:00) 危地马拉城", -21600 },
    { "(GMT+01:00) 维也纳", 3600 },
    { "(GMT-08:00) 西雅图", -28800 },
    { "(GMT+10:00) 悉尼", 36000 },
    { "(GMT+08:00) 新加坡", 28800 },
    { "(GMT-06:00) 休斯顿", -21600 },
    { "(GMT+02:00) 雅典", 7200 },
    { "(GMT+07:00) 雅加达", 25200 },
    { "(GMT-01:00) 亚述尔群岛", -3600 },
    { "(GMT-05:00) 亚特兰大", -18000 },
    { "(GMT+01:00) 阿姆斯特丹", 3600 },
    { "(GMT+06:30) 仰光", 23400 },
    { "(GMT+02:00) 伊斯坦布尔", 7200 },
    { "(GMT+02:00) 约翰内斯堡", 7200 },
    { "(GMT-06:00) 芝加哥", -21600 },
    { "(GMT+08:00) 中国台北", 28800 },
    { "(GMT+08:00) 中国香港特别行政区", 28800 },
    { "(GMT-11:00) 中途岛", -39600 },
    { "(GMT-05:00) 渥太华", -18000 },
    { "(GMT+05:00) 伊斯兰堡", 18000 },
    { "(GMT+09:00) 大阪", 32400 },
    { "(GMT+10:00) 布里斯班", 36000 },
    { "(GMT+11:00) 维拉港", 39600 },
};

static int cityIndex = BEIJING;     // the city chosen

static QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

void FormatSetting::setCurrentZone()
{
    Config cfg( "TimeSetting" );
    cfg.setGroup( "myZoneSetting" );
    cfg.writeEntry( "timeZone", QString( cities[cityIndex].name ) );
    cfg.writeEntry( "timeDiff", cities[cityIndex].diff );
    cfg.writeEntry( "index", cityIndex );
}

// RE: name made up, never called
void FormatSetting::getCurrentZone( QString &zone )
{
    Config cfg( "TimeSetting" );
    cfg.setGroup( "myZoneSetting" );
    zone = cfg.readEntry( "timeZone", "error" );
}

void FormatSetting::UpdateDateText()
{
    char buf[20] = { 0 };
    if ( m_dateFormat == 1 )
        sprintf( buf, "%02d %02d %d", m_date->day(), m_date->month(), m_date->year() );
    else if ( m_dateFormat == 2 )
        sprintf( buf, "%02d %02d %d", m_date->month(), m_date->day(), m_date->year() );
    else
        sprintf( buf, "%d %02d %02d", m_date->year(), m_date->month(), m_date->day() );
    m_dateText->setText( QString( buf ).ascii() );
}

void FormatSetting::UpdateTimeText()
{
    char buf[20] = { 0 };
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

FormatSetting::FormatSetting( QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar )
    : NMQDialog( parent, name, modal, f, hasTaskBar )
{
    NOAH_VIEW_SCALED( this )
    setCaption( toUnicode( "格式和时区" ) );
    QString path = QPEApplication::qpeDir() + QString( "pics/np1000/timesetting/" );
    QPixmap bg;
    bg.load( path + QString( "formatsetting_bg.png" ) );
    setBackgroundPixmap( bg );
    m_zoneLabel = new QLabel( this );
    m_zoneLabel->setGeometry( 31, 16, 40, 15 );
    m_zoneLabel->setAlignment( AlignLeft | AlignTop );
    m_zoneLabel->setText( toUnicode( "时区" ) );
    m_zoneLabel->setBackgroundPixmap( bg );
    m_zoneLabel->setBackgroundOrigin( ParentOrigin );
    m_zoneText = new QLabel( this );
    m_zoneText->setGeometry( 75, 17, 210, 15 );
    m_zoneText->setAlignment( AlignRight | AlignTop );
    QPalette pal;
    pal = m_zoneText->palette();
    pal.setColor( QColorGroup::Foreground, QColor( 0, 0, 255 ) );
    m_zoneText->setPalette( pal );
    m_zoneText->setBackgroundPixmap( bg );
    m_zoneText->setBackgroundOrigin( ParentOrigin );
    m_cities = new QComboBox( this );
    m_cities->setGeometry( 27, 40, 267, 21 );
    m_cities->setBackgroundPixmap( bg );
    m_cities->setBackgroundOrigin( ParentOrigin );
    m_cities->setSizeLimit( 6 );
    for ( int i = 0; i < CITY_COUNT; i++ )
        m_cities->insertItem( toUnicode( cities[i].name ) );
    connect( m_cities, SIGNAL(activated(int)), this, SLOT(slotProcCityActivated(int)) );
    m_dateLabel = new QLabel( this );
    m_dateLabel->setGeometry( 31, 70, 100, 15 );
    m_dateLabel->setAlignment( AlignLeft | AlignTop );
    m_dateLabel->setText( toUnicode( "日期格式" ) );
    m_dateLabel->setBackgroundPixmap( bg );
    m_dateLabel->setBackgroundOrigin( ParentOrigin );
    m_dateText = new QLabel( this );
    m_dateText->setGeometry( 212, 73, 73, 12 );
    m_dateText->setAlignment( AlignRight | AlignTop );
    m_dateText->setPalette( pal );
    m_dateText->setBackgroundPixmap( bg );
    m_dateText->setBackgroundOrigin( ParentOrigin );
    m_timeLabel = new QLabel( this );
    m_timeLabel->setGeometry( 31, 123, 100, 15 );
    m_timeLabel->setAlignment( AlignLeft | AlignTop );
    m_timeLabel->setText( toUnicode( "时间格式" ) );
    m_timeLabel->setBackgroundPixmap( bg );
    m_timeLabel->setBackgroundOrigin( ParentOrigin );
    m_timeText = new QLabel( this );
    m_timeText->setGeometry( 212, 126, 73, 12 );
    m_timeText->setAlignment( AlignRight | AlignTop );
    m_timeText->setPalette( pal );
    m_timeText->setBackgroundPixmap( bg );
    m_timeText->setBackgroundOrigin( ParentOrigin );
    m_ymd = new NMRadioButton( toUnicode( "年/月/日" ), this, 0 );
    m_ymd->setFocusPolicy( NoFocus );
    m_ymd->setGeometry( 28, 97, 84, 20 );
    m_ymd->setBackgroundPixmap( bg );
    m_ymd->setBackgroundOrigin( ParentOrigin );
    QPalette black_pal( m_ymd->palette() );
    black_pal.setColor( QColorGroup::Foreground, black );
    m_ymd->setPalette( black_pal );
    m_dmy = new NMRadioButton( toUnicode( "日/月/年" ), this, 0 );
    m_dmy->setFocusPolicy( NoFocus );
    m_dmy->setGeometry( 122, 97, 84, 20 );
    m_dmy->setBackgroundPixmap( bg );
    m_dmy->setBackgroundOrigin( ParentOrigin );
    m_dmy->setPalette( black_pal );
    m_mdy = new NMRadioButton( toUnicode( "月/日/年" ), this, 0 );
    m_mdy->setFocusPolicy( NoFocus );
    m_mdy->setGeometry( 217, 97, 84, 20 );
    m_mdy->setBackgroundPixmap( bg );
    m_mdy->setBackgroundOrigin( ParentOrigin );
    m_mdy->setPalette( black_pal );
    m_12h = new NMRadioButton( toUnicode( "12小时制" ), this, 0 );
    m_12h->setFocusPolicy( NoFocus );
    m_12h->setGeometry( 28, 150, 90, 20 );
    m_12h->setBackgroundPixmap( bg );
    m_12h->setBackgroundOrigin( ParentOrigin );
    m_12h->setPalette( black_pal );
    m_24h = new NMRadioButton( toUnicode( "24小时制" ), this, 0 );
    m_24h->setFocusPolicy( NoFocus );
    m_24h->setGeometry( 200, 150, 90, 20 );
    m_24h->setBackgroundPixmap( bg );
    m_24h->setBackgroundOrigin( ParentOrigin );
    m_24h->setPalette( black_pal );
    m_dateGroup = new QButtonGroup( this );
    m_dateGroup->setFocusPolicy( NoFocus );
    m_dateGroup->hide();
    m_dateGroup->insert( m_ymd, 0 );
    m_dateGroup->insert( m_dmy, 1 );
    m_dateGroup->insert( m_mdy, 2 );
    connect( m_dateGroup, SIGNAL(clicked (int)), this, SLOT(SlotProcDateButtonGroup(int)) );
    m_timeGroup = new QButtonGroup( this );
    m_timeGroup->setFocusPolicy( NoFocus );
    m_timeGroup->hide();
    m_timeGroup->insert( m_12h, 0 );
    m_timeGroup->insert( m_24h, 1 );
    connect( m_timeGroup, SIGNAL(clicked (int)), this, SLOT(SlotProcTimeButtonGroup(int)) );
    m_ok = new NMPushButton( toUnicode( "确定" ), this, 0, 0 );
    m_ok->setBackgroundPixmap( bg );
    m_ok->setBackgroundOrigin( ParentOrigin );
    m_ok->setFocusPolicy( NoFocus );
    m_ok->setGeometry( 176, 175, 53, 22 );
    connect( m_ok, SIGNAL(clicked()), this, SLOT(SlotProcConfirmClicked()) );
    m_cancel = new NMPushButton( toUnicode( "取消" ), this, 0, 0 );
    m_cancel->setBackgroundPixmap( bg );
    m_cancel->setBackgroundOrigin( ParentOrigin );
    m_cancel->setFocusPolicy( NoFocus );
    m_cancel->setGeometry( 236, 175, 53, 22 );
    connect( m_cancel, SIGNAL(clicked()), this, SLOT(SlotProcCancelClicked()) );
    m_date = new QDate;
    *m_date = QDate::currentDate();
    m_time = new QTime;
    *m_time = QTime::currentTime();
    m_timer = new QTimer( this );
    connect( m_timer, SIGNAL(timeout()), this, SLOT(slotRefreshTime()) );
    m_timer->start( 1000 );
    SettingAllControl();
    qApp->installEventFilter( this );
    showMaximized();
}

void FormatSetting::setCurrentTimeFormat( int format )
{
    Config cfg( "myTimeSetting" );
    cfg.setGroup( "timesetting" );
    cfg.writeEntry( "timeFormat", format );
}

void FormatSetting::SlotProcTimeButtonGroup( int id )
{
    m_timeFormat = id;
    UpdateTimeText();
}

int FormatSetting::getCurrentTimeDiff()
{
    Config cfg( "TimeSetting" );
    cfg.setGroup( "myZoneSetting" );
    return cfg.readNumEntry( "timeDiff", cities[BEIJING].diff );
}

int FormatSetting::getCurrentDateFormat()
{
    Config cfg( "myTimeSetting" );
    cfg.setGroup( "formatsetting" );
    int format = cfg.readNumEntry( "dateFormat", -1 );
    return format >= 0 && format <= 2 ? format : 0;
}

FormatSetting::~FormatSetting()
{
    if ( m_timer->isActive() ) {
        m_timer->stop();
        delete m_timer;
    }
}

void FormatSetting::setCurrentDateFormat( int format )
{
    Config cfg( "myTimeSetting" );
    cfg.setGroup( "formatsetting" );
    cfg.writeEntry( "dateFormat", format );
}

bool FormatSetting::eventFilter( QObject *, QEvent *e )
{
#ifdef NOAH_HOST_PORT           // the keys of a message above are its own
    if ( e->type() == QEvent::KeyPress && qApp->activeModalWidget() != this )
        return FALSE;
#endif
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            close();
            return TRUE;
        } else if ( key == Key_Enter ) {
            SlotProcConfirmClicked();
            return TRUE;
        }
    }
    return FALSE;
}

void FormatSetting::SlotProcCancelClicked()
{
    close();
}

void FormatSetting::SlotProcConfirmClicked()
{
    setCurrentDateFormat( m_dateFormat );
    setCurrentTimeFormat( m_timeFormat );
#ifndef NOAH_HOST_PORT
    system( "sync" );
    *m_date = QDate::currentDate();
    *m_time = QTime::currentTime();
    int select = getSelectTimeDiff();
    int current = getCurrentTimeDiff();
    QDateTime dt( *m_date, *m_time );
    dt = dt.addSecs( select - current );
    setCurrentZone();
    setSystemTime( dt );
#endif
    QCopChannel::send( "QPE/UpdateClock", "updateClock()" );
    emit FormatChanged( m_dateFormat, m_timeFormat );
    close();
}

void FormatSetting::SettingAllControl()
{
    m_dateFormat = getCurrentDateFormat();
    m_timeFormat = getCurrentTimeFormat();
    m_dateGroup->setButton( m_dateFormat );
    m_timeGroup->setButton( m_timeFormat );
    UpdateDateText();
    UpdateTimeText();
    cityIndex = getCurrentCity();
    m_cities->setCurrentItem( cityIndex );
    m_zoneText->setText( toUnicode( cities[cityIndex].name ) );
}

int FormatSetting::getCurrentTimeFormat()
{
    Config cfg( "myTimeSetting" );
    cfg.setGroup( "timesetting" );
    int format = cfg.readNumEntry( "timeFormat", -1 );
    if ( format < 0 || format > 1 )
        format = 0;
    return format;
}

int FormatSetting::getCurrentCity()
{
    Config cfg( "TimeSetting" );
    cfg.setGroup( "myZoneSetting" );
#ifdef NOAH_HOST_PORT           // a damaged file: outside the table
    int index = cfg.readNumEntry( "index", BEIJING );
    return index >= 0 && index < CITY_COUNT ? index : BEIJING;
#else
    return cfg.readNumEntry( "index", BEIJING );
#endif
}

void FormatSetting::SlotProcDateButtonGroup( int id )
{
    m_dateFormat = id;
    UpdateDateText();
}

void FormatSetting::slotProcCityActivated( int index )
{
#ifdef NOAH_HOST_PORT
    if ( index == cityIndex )
        return;
    m_cities->setCurrentItem( cityIndex );
    noahLeftOut( this, toUnicode( "选择所在城市，并按时差改变原机的时钟。" ),
                 toUnicode( "这里会改变整台电脑的时钟。请在电脑的系统设置中修改时区。" ) );
    return;
#endif
    cityIndex = index;
    m_zoneText->setText( toUnicode( cities[index].name ) );
}

void FormatSetting::slotRefreshTime()
{
    *m_time = m_time->addSecs( 1 );
    *m_date = QDate::currentDate();
    UpdateTimeText();
    UpdateDateText();
}

int FormatSetting::getSelectTimeDiff()
{
    return cities[cityIndex].diff;
}
