#include "specificdisplay.h"
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qlabel.h>
#include <qlayout.h>
#include <stdlib.h>

SpecificDisplay::~SpecificDisplay()
{
    delete m_date;
    m_date = 0;
    delete m_calendar;
    m_calendar = 0;
    delete m_label;
    m_label = 0;
}

QString SpecificDisplay::seekFestival()
{
    QString str;
    QDate first( m_date->year(), m_date->month(), 1 );
    QDate today( m_date->year(), m_date->month(), m_date->day() );
    int firstDay = first.dayOfWeek();
    int day = today.dayOfWeek();
    first = first.addDays( day - firstDay );
    if ( first.month() != today.month() )
        first = first.addDays( 7 );
    int week = 0;
    if ( today.month() == today.addDays( 7 ).month() ) {
        week = 1;
        while ( today > first ) {
            week++;
            today = today.addDays( -7 );
        }
    }
    for ( int i = 0; i < FESTIVAL_COUNT; i++ ) {
        unsigned int date = festivalDate[i];
        if ( ( ( date >> 8 ) & 0xf ) == m_date->month() ) {
            if ( ( ( date >> 12 ) & 0xf ) == 0 ) {
                if ( ( date & 0xff ) == m_date->day() )
                    str = str + "\n" + festivalName[i];
            } else {
#ifdef NOAH_HOST_PORT           // the fourth Thursday is often the last one too, and was only that
                const int w = ( date & 0xff ) >> 4;
                if ( day == ( date & 0xf )
                     && ( w ? w == ( m_date->day() - 1 ) / 7 + 1 : week == 0 ) )
#else
                if ( week == ( ( date & 0xff ) >> 4 ) && day == ( date & 0xf ) )
#endif
                    str = str + "\n" + festivalName[i];
            }
        }
    }
    for ( int i = 0; i < CHINESE_FESTIVAL_COUNT; i++ ) {
        unsigned int date = chineseFestivalDate[i];
        if ( ( date >> 8 ) == m_calendar->getChineseMonth() && ( date & 0xff ) == m_calendar->getChineseDate() )
            str = str + "\n" + chineseFestivalName[i];
    }
    if ( !str.isNull() )
        return "========<< 节日 >>========" + str;
    return str;
}

QString SpecificDisplay::seekChinese()
{
    QString str = "阴历：";
    int year = m_calendar->getChineseYear();
    int month = m_calendar->getChineseMonth();
    int date = m_calendar->getChineseDate();
    int sectional = m_calendar->getSectionalTerm();
    int principle = m_calendar->getPrincipleTerm();
    if ( month < 0 ) {
        month = -month;
        str = str + "闰" + chineseMonthName[month - 1] + "月" + chineseDayName[date - 1];
    } else {
        str = str + chineseMonthName[month - 1] + "月" + chineseDayName[date - 1];
    }
    str = str + "  " + diZhi[( year - 1 ) % 12] + shengXiao[( year - 1 ) % 12];
    int m = month + 1;
    str = str + "\n    " + tianGan[( year - 1 ) % 10] + diZhi[( year - 1 ) % 12] + "年"
        + tianGan[( ( year - 1 ) % 5 * 2 + m ) % 10] + diZhi[m % 12] + "月";
    // The day in the cycle of 60
    int gy = m_date->year();
    int gm = m_date->month();
    int gd = m_date->day();
    if ( gm < 3 ) {
        gm += 12;
        gy--;
    }
    int c = gy / 100;
    gy = gy - c * 100;
    int i;
    if ( gm % 2 == 0 )
        i = 6;
    else
        i = 0;
    int gan = 4 * c + c / 4 + 5 * gy + gy / 4 + 3 * ( gm + 1 ) / 5 + gd - 3;
    int zhi = 8 * c + c / 4 + 5 * gy + gy / 4 + 3 * ( gm + 1 ) / 5 + gd + 7 + i;
    str = str + tianGan[( gan - 1 ) % 10] + diZhi[( zhi - 1 ) % 12] + "日";
    gm = m_date->month();
    if ( sectional == gd )
        str = str + "\n    今日" + sectionalTermName[gm - 1];
    if ( principle == gd )
        str = str + "\n    今日" + principleTermName[gm - 1];
    return str;
}

QString SpecificDisplay::seekGregorian()
{
    QString str = "阳历：";
    str = str + QString::number( m_date->year() ) + "年" + QString::number( m_date->month() ) + "月"
        + QString::number( m_date->day() ) + "日" + weekDayName[m_date->dayOfWeek() - 1];
    return "========<< 日期 >>========\n" + str;
}

SpecificDisplay::SpecificDisplay( QDate date, QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar )
    : NMQDialog( parent, name, modal, f, hasTaskBar )
{
    NOAH_VIEW_SCALED( this )
    setBackgroundMode( PaletteBase );
    setCaption( tr( "当日详情" ) );
    qt_vendor_reserved = TRUE;
    clearWFlags( WStyle_Minimize );
    clearWFlags( WStyle_ContextHelp );
    m_label = new QLabel( this );
    m_label->setBackgroundMode( PaletteBase );
    m_label->setAlignment( AlignTop );
    m_layout = new QVBoxLayout( this, 2 );
    m_layout->addWidget( m_label );
    showMaximized();
    m_date = new QDate( date.year(), date.month(), date.day() );
    m_calendar = new ChineseCalendar( date, this );
    m_label->setText( tr( ( seekGregorian() + "\n" + seekChinese() + "\n" + seekFestival() ).latin1() ) );
}
