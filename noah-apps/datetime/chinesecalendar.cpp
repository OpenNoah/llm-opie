#include "chinesecalendar.h"
#include <math.h>

#define BASE_CHINESE_YEAR 4597          // the lunar year of 1901-01-01
#define BASE_YEAR 1900

static const char daysInMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

// Leap months of 30 days, by year from BASE_CHINESE_YEAR
static const int bigLeapMonthYears[20] = {
    6, 14, 19, 25, 33, 36, 38, 41, 44, 52, 55, 79, 117, 136, 147, 150, 155, 158, 185, 193
};

// Two bytes a year: bits 0-11 are set for the months of 29 days, bits 12-15 the leap month
static const unsigned char chineseMonths[404] = {
    0x00, 0x04, 0xad, 0x08, 0x5a, 0x01, 0xd5, 0x54, 0xb4, 0x09, 0x64, 0x05,
    0x59, 0x45, 0x95, 0x0a, 0xa6, 0x04, 0x55, 0x24, 0xad, 0x08, 0x5a, 0x62,
    0xda, 0x04, 0xb4, 0x05, 0xb4, 0x55, 0x52, 0x0d, 0x94, 0x0a, 0x4a, 0x2a,
    0x56, 0x02, 0x6d, 0x71, 0x6d, 0x01, 0xda, 0x02, 0xd2, 0x52, 0xa9, 0x05,
    0x49, 0x0d, 0x2a, 0x45, 0x2b, 0x09, 0x56, 0x01, 0xb5, 0x20, 0x6d, 0x01,
    0x59, 0x69, 0xd4, 0x0a, 0xa8, 0x05, 0xa9, 0x56, 0xa5, 0x04, 0x2b, 0x09,
    0x9e, 0x38, 0xb6, 0x08, 0xec, 0x74, 0x6c, 0x05, 0xd4, 0x0a, 0xe4, 0x6a,
    0x52, 0x05, 0x95, 0x0a, 0x5a, 0x42, 0x5b, 0x04, 0xb6, 0x04, 0xb4, 0x22,
    0x6a, 0x05, 0x52, 0x75, 0xc9, 0x0a, 0x52, 0x05, 0x35, 0x55, 0x4d, 0x0a,
    0x5a, 0x02, 0x5d, 0x31, 0xb5, 0x02, 0x6a, 0x8a, 0x68, 0x05, 0xa9, 0x0a,
    0x8a, 0x6a, 0x2a, 0x05, 0x2d, 0x09, 0xaa, 0x48, 0x5a, 0x01, 0xb5, 0x09,
    0xb0, 0x39, 0x64, 0x05, 0x25, 0x75, 0x95, 0x0a, 0x96, 0x04, 0x4d, 0x54,
    0xad, 0x04, 0xda, 0x04, 0xd4, 0x44, 0xb4, 0x05, 0x54, 0x85, 0x52, 0x0d,
    0x92, 0x0a, 0x56, 0x6a, 0x56, 0x02, 0x6d, 0x02, 0x6a, 0x41, 0xda, 0x02,
    0xb2, 0xa1, 0xa9, 0x05, 0x49, 0x0d, 0x0a, 0x6d, 0x2a, 0x09, 0x56, 0x01,
    0xad, 0x50, 0x6d, 0x01, 0xd9, 0x02, 0xd1, 0x3a, 0xa8, 0x05, 0x29, 0x85,
    0xa5, 0x0c, 0x2a, 0x09, 0x96, 0x54, 0xb6, 0x08, 0x6c, 0x09, 0x64, 0x45,
    0xd4, 0x0a, 0xa4, 0x05, 0x51, 0x25, 0x95, 0x0a, 0x2a, 0x72, 0x5b, 0x04,
    0xb6, 0x04, 0xac, 0x52, 0x6a, 0x05, 0xd2, 0x0a, 0xa2, 0x4a, 0x4a, 0x05,
    0x55, 0x94, 0x2d, 0x0a, 0x5a, 0x02, 0x75, 0x61, 0xb5, 0x02, 0x6a, 0x03,
    0x61, 0x45, 0xa9, 0x0a, 0x4a, 0x05, 0x25, 0x25, 0x2d, 0x09, 0x9a, 0x68,
    0xda, 0x08, 0xb4, 0x09, 0xa8, 0x59, 0x54, 0x03, 0xa5, 0x0a, 0x91, 0x3a,
    0x96, 0x04, 0xad, 0xb0, 0xad, 0x04, 0xda, 0x04, 0xf4, 0x62, 0xb4, 0x05,
    0x54, 0x0b, 0x44, 0x5d, 0x52, 0x0a, 0x95, 0x04, 0x55, 0x22, 0x6d, 0x02,
    0x5a, 0x71, 0xda, 0x02, 0xaa, 0x05, 0xb2, 0x55, 0x49, 0x0b, 0x4a, 0x0a,
    0x2d, 0x39, 0x36, 0x01, 0x6d, 0x80, 0x6d, 0x01, 0xd9, 0x02, 0xe9, 0x6a,
    0xa8, 0x05, 0x29, 0x0b, 0x9a, 0x4c, 0xaa, 0x08, 0xb6, 0x08, 0xb4, 0x38,
    0x6c, 0x09, 0x54, 0x75, 0xd4, 0x0a, 0xa4, 0x05, 0x45, 0x55, 0x95, 0x0a,
    0x9a, 0x04, 0x55, 0x44, 0xb5, 0x04, 0x6a, 0x82, 0x6a, 0x05, 0xd2, 0x0a,
    0x92, 0x6a, 0x4a, 0x05, 0x55, 0x0a, 0x2a, 0x4a, 0x5a, 0x02, 0xb5, 0x02,
    0xb2, 0x31, 0x69, 0x03, 0x31, 0x73, 0xa9, 0x0a, 0x4a, 0x05, 0x2d, 0x55,
    0x2d, 0x09, 0x5a, 0x01, 0xd5, 0x48, 0xb4, 0x09, 0x68, 0x89, 0x54, 0x0b,
    0xa4, 0x0a, 0xa5, 0x6a, 0x95, 0x04, 0xad, 0x08, 0x6a, 0x44, 0xda, 0x04,
    0x74, 0x05, 0xb0, 0x25, 0x54, 0x03, 0x00, 0x00
};

// The day of the first solar term of each month, by year from 1900; the row says from which year on
static const unsigned char sectionalTermMap[12][33] = {
    { 7, 6, 6, 6, 6, 6, 6, 6, 6, 5, 6, 6, 6, 5, 5, 6, 6, 5, 5, 5, 5, 5, 5, 5, 5, 4, 5, 5 },
    { 5, 4, 5, 5, 5, 4, 4, 5, 5, 4, 4, 4, 4, 4, 4, 4, 4, 3, 4, 4, 4, 3, 3, 4, 4, 3, 3, 3 },
    { 6, 6, 6, 7, 6, 6, 6, 6, 5, 6, 6, 6, 5, 5, 6, 6, 5, 5, 5, 6, 5, 5, 5, 5, 4, 5, 5, 5, 5 },
    { 5, 5, 6, 6, 5, 5, 5, 6, 5, 5, 5, 5, 4, 5, 5, 5, 4, 4, 5, 5, 4, 4, 4, 5, 4, 4, 4, 4, 5 },
    { 6, 6, 6, 7, 6, 6, 6, 6, 5, 6, 6, 6, 5, 5, 6, 6, 5, 5, 5, 6, 5, 5, 5, 5, 4, 5, 5, 5, 5 },
    { 6, 6, 7, 7, 6, 6, 6, 7, 6, 6, 6, 6, 5, 6, 6, 6, 5, 5, 6, 6, 5, 5, 5, 6, 5, 5, 5, 5, 4, 5, 5, 5, 5 },
    { 7, 8, 8, 8, 7, 7, 8, 8, 7, 7, 7, 8, 7, 7, 7, 7, 6, 7, 7, 7, 6, 6, 7, 7, 6, 6, 6, 7, 7 },
    { 8, 8, 8, 9, 8, 8, 8, 8, 7, 8, 8, 8, 7, 7, 8, 8, 7, 7, 7, 8, 7, 7, 7, 7, 6, 7, 7, 7, 6, 6, 7, 7, 7 },
    { 8, 8, 8, 9, 8, 8, 8, 8, 7, 8, 8, 8, 7, 7, 8, 8, 7, 7, 7, 8, 7, 7, 7, 7, 6, 7, 7, 7, 7 },
    { 9, 9, 9, 9, 8, 9, 9, 9, 8, 8, 9, 9, 8, 8, 8, 9, 8, 8, 8, 8, 7, 8, 8, 8, 7, 7, 8, 8, 8 },
    { 8, 8, 8, 8, 7, 8, 8, 8, 7, 7, 8, 8, 7, 7, 7, 8, 7, 7, 7, 7, 6, 7, 7, 7, 6, 6, 7, 7, 7 },
    { 7, 8, 8, 8, 7, 7, 8, 8, 7, 7, 7, 8, 7, 7, 7, 7, 6, 7, 7, 7, 6, 6, 7, 7, 6, 6, 6, 7, 7 }
};

static const unsigned char sectionalTermYear[12][9] = {
    { 13, 49, 85, 117, 149, 185, 201, 250, 250 },
    { 13, 45, 81, 117, 149, 185, 201, 250, 250 },
    { 13, 48, 84, 112, 148, 184, 200, 201, 250 },
    { 13, 45, 76, 108, 140, 172, 200, 201, 250 },
    { 13, 44, 72, 104, 132, 168, 200, 201, 250 },
    { 5, 33, 68, 96, 124, 152, 188, 200, 201 },
    { 29, 57, 85, 120, 148, 176, 200, 201, 250 },
    { 13, 48, 76, 104, 132, 168, 196, 200, 201 },
    { 25, 60, 88, 120, 148, 184, 200, 201, 250 },
    { 16, 44, 76, 108, 144, 172, 200, 201, 250 },
    { 28, 60, 92, 124, 160, 192, 200, 201, 250 },
    { 17, 53, 85, 124, 156, 188, 200, 201, 250 }
};

// The same for the second one
static const unsigned char principleTermMap[12][29] = {
    { 21, 21, 21, 21, 21, 20, 21, 21, 21, 20, 20, 21, 21, 20, 20, 20, 20, 20, 20, 20, 20, 19, 20, 20, 20, 19, 19, 20 },
    { 20, 19, 19, 20, 20, 19, 19, 19, 19, 19, 19, 19, 19, 18, 19, 19, 19, 18, 18, 19, 19, 18, 18, 18, 18, 18, 18, 18 },
    { 21, 21, 21, 22, 21, 21, 21, 21, 20, 21, 21, 21, 20, 20, 21, 21, 20, 20, 20, 21, 20, 20, 20, 20, 19, 20, 20, 20, 20 },
    { 20, 21, 21, 21, 20, 20, 21, 21, 20, 20, 20, 21, 20, 20, 20, 20, 19, 20, 20, 20, 19, 19, 20, 20, 19, 19, 19, 20, 20 },
    { 21, 22, 22, 22, 21, 21, 22, 22, 21, 21, 21, 22, 21, 21, 21, 21, 20, 21, 21, 21, 20, 20, 21, 21, 20, 20, 20, 21, 21 },
    { 22, 22, 22, 22, 21, 22, 22, 22, 21, 21, 22, 22, 21, 21, 21, 22, 21, 21, 21, 21, 20, 21, 21, 21, 20, 20, 21, 21, 21 },
    { 23, 23, 24, 24, 23, 23, 23, 24, 23, 23, 23, 23, 22, 23, 23, 23, 22, 22, 23, 23, 22, 22, 22, 23, 22, 22, 22, 22, 23 },
    { 23, 24, 24, 24, 23, 23, 24, 24, 23, 23, 23, 24, 23, 23, 23, 23, 22, 23, 23, 23, 22, 22, 23, 23, 22, 22, 22, 23, 23 },
    { 23, 24, 24, 24, 23, 23, 24, 24, 23, 23, 23, 24, 23, 23, 23, 23, 22, 23, 23, 23, 22, 22, 23, 23, 22, 22, 22, 23, 23 },
    { 24, 24, 24, 24, 23, 24, 24, 24, 23, 23, 24, 24, 23, 23, 23, 24, 23, 23, 23, 23, 22, 23, 23, 23, 22, 22, 23, 23, 23 },
    { 23, 23, 23, 23, 22, 23, 23, 23, 22, 22, 23, 23, 22, 22, 22, 23, 22, 22, 22, 22, 21, 22, 22, 22, 21, 21, 22, 22, 22 },
    { 22, 22, 23, 23, 22, 22, 22, 23, 22, 22, 22, 22, 21, 22, 22, 22, 21, 21, 22, 22, 21, 21, 21, 22, 21, 21, 21, 21, 22 }
};

static const unsigned char principleTermYear[12][8] = {
    { 13, 45, 81, 113, 149, 185, 201 },
    { 21, 57, 93, 125, 161, 193, 201 },
    { 21, 56, 88, 120, 152, 188, 200, 201 },
    { 21, 49, 81, 116, 144, 176, 200, 201 },
    { 17, 49, 77, 112, 140, 168, 200, 201 },
    { 28, 60, 88, 116, 148, 180, 200, 201 },
    { 25, 53, 84, 112, 144, 172, 200, 201 },
    { 29, 57, 89, 120, 148, 180, 200, 201 },
    { 17, 45, 73, 108, 140, 168, 200, 201 },
    { 28, 60, 92, 124, 160, 192, 200, 201 },
    { 16, 44, 80, 112, 148, 180, 200, 201 },
    { 17, 53, 88, 120, 156, 188, 200, 201 }
};

void ChineseCalendar::initChineseQdate()
{
    m_chineseYear = 0;
    m_chineseMonth = 0;
    m_chineseDate = 0;
    m_sectionalTerm = 0;
    m_principleTerm = 0;
}

bool ChineseCalendar::isGregorianLeapYear( int year )
{
    return ( year % 4 == 0 && year % 100 != 0 ) || year % 400 == 0;
}

int ChineseCalendar::daysInGregorianMonth( int year, int month )
{
    int days = daysInMonth[month - 1];
    if ( month == 2 && isGregorianLeapYear( year ) )
        days++;
    return days;
}

ChineseCalendar::ChineseCalendar( QObject *parent )
    : QObject( parent )
{
    initChineseQdate();
    setGregorianQdate( QDate::currentDate() );
}

int ChineseCalendar::daysInChineseMonth( int year, int month )
{
    int index = year - BASE_CHINESE_YEAR;
    int v = 0;
    int l = 0;
    int days = 30;
    if ( 1 <= month && month <= 8 ) {
        v = chineseMonths[2 * index];
        l = month - 1;
        if ( ( ( v >> l ) & 0x01 ) == 1 )
            days = 29;
    } else if ( 9 <= month && month <= 12 ) {
        v = chineseMonths[2 * index + 1];
        l = month - 9;
        if ( ( ( v >> l ) & 0x01 ) == 1 )
            days = 29;
    } else {
        v = chineseMonths[2 * index + 1];
        v = ( v >> 4 ) & 0x0F;
        if ( v != fabs( month ) ) {
            days = 0;
        } else {
            days = 29;
            for ( int i = 0; i < 20; i++ ) {
                if ( bigLeapMonthYears[i] == index ) {
                    days = 30;
                    break;
                }
            }
        }
    }
    return days;
}

int ChineseCalendar::nextChineseMonth( int year, int month )
{
    int next = (int)fabs( month ) + 1;
    if ( month > 0 ) {
        int index = year - BASE_CHINESE_YEAR;
        int v = chineseMonths[2 * index + 1];
        v = ( v >> 4 ) & 0x0F;
        if ( v == month )
            next = -month;
    }
    if ( next == 13 )
        next = 1;
    return next;
}

void ChineseCalendar::computeChineseFields()
{
    int startYear = 1901;
    int startMonth = 1;
    int startDate = 1;
    m_chineseYear = BASE_CHINESE_YEAR;
    m_chineseMonth = 11;
    m_chineseDate = 11;
    // A second base to save time
    if ( m_gregorianYear >= 2000 ) {
        startYear = 2000;
        m_chineseYear = BASE_CHINESE_YEAR + 99;
        m_chineseMonth = 11;
        m_chineseDate = 25;
    }
    int daysDiff = 0;
    for ( int i = startYear; i < m_gregorianYear; i++ ) {
        daysDiff += 365;
        if ( isGregorianLeapYear( i ) )
            daysDiff += 1;
    }
    for ( int i = startMonth; i < m_gregorianMonth; i++ )
        daysDiff += daysInGregorianMonth( m_gregorianYear, i );
    daysDiff += m_gregorianDate - startDate;
    m_chineseDate += daysDiff;
    int lastDate = daysInChineseMonth( m_chineseYear, m_chineseMonth );
    int nextMonth = nextChineseMonth( m_chineseYear, m_chineseMonth );
    if ( m_chineseDate > lastDate ) {
    do {
        if ( fabs( nextMonth ) < fabs( m_chineseMonth ) )
            m_chineseYear++;
        m_chineseMonth = nextMonth;
        m_chineseDate -= lastDate;
        lastDate = daysInChineseMonth( m_chineseYear, m_chineseMonth );
        nextMonth = nextChineseMonth( m_chineseYear, m_chineseMonth );
    } while ( m_chineseDate > lastDate );
    }
}

int ChineseCalendar::sectionalTerm( int year, int month )
{
    int index = 0;
    int ry = year - BASE_YEAR;
    while ( ry >= sectionalTermYear[month - 1][index] )
        index++;
    int term = sectionalTermMap[month - 1][4 * index + ry % 4];
    if ( ry == 121 && month == 4 )
        term = 5;
    if ( ry == 132 && month == 4 )
        term = 5;
    if ( ry == 194 && month == 6 )
        term = 6;
    return term;
}

int ChineseCalendar::principleTerm( int year, int month )
{
    int index = 0;
    int ry = year - BASE_YEAR;
    while ( ry >= principleTermYear[month - 1][index] )
        index++;
    int term = principleTermMap[month - 1][4 * index + ry % 4];
    if ( ry == 171 && month == 3 )
        term = 21;
    if ( ry == 181 && month == 5 )
        term = 21;
    return term;
}

void ChineseCalendar::setGregorianQdate( const QDate &date )
{
    m_gregorianYear = date.year();
    m_gregorianMonth = date.month();
    m_gregorianDate = date.day();
    if ( m_gregorianYear < 1901 || m_gregorianYear > 2100 ) {
        m_chineseYear = 0;
        return;
    }
    computeChineseFields();
    computeSolarTerms();
    emit sigFreshSet();
}

ChineseCalendar::ChineseCalendar( const QDate &date, QObject *parent )
    : QObject( parent )
{
    initChineseQdate();
    setGregorianQdate( date );
}

void ChineseCalendar::computeSolarTerms()
{
    m_sectionalTerm = sectionalTerm( m_gregorianYear, m_gregorianMonth );
    m_principleTerm = principleTerm( m_gregorianYear, m_gregorianMonth );
}

int ChineseCalendar::getChineseYear() const
{
    return m_chineseYear;
}

int ChineseCalendar::getChineseMonth() const
{
    return m_chineseMonth;
}

int ChineseCalendar::getChineseDate() const
{
    return m_chineseDate;
}

int ChineseCalendar::getSectionalTerm() const
{
    return m_sectionalTerm;
}

int ChineseCalendar::getPrincipleTerm() const
{
    return m_principleTerm;
}
