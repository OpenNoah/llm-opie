// The lunar calendar. From ChineseCalendarGB.java of Herong Yang, as a QObject.
#ifndef CHINESECALENDAR_H
#define CHINESECALENDAR_H

#include <qdatetime.h>
#include <qobject.h>
#include <qstring.h>

#ifndef CHINESECALENDAR_NO_TABLES     // eboker has none of them
// RE: vendor quirk: one copy in every file that includes this
static const QString tianGan[10] = {
    "甲", "乙", "丙", "丁", "戊", "己", "庚", "辛", "壬", "癸"
};

static const QString chineseMonthName[12] = {
    "正", "二", "三", "四", "五", "六",
    "七", "八", "九", "十", "冬", "腊"
};

static const QString diZhi[12] = {
    "子", "丑", "寅", "卯", "辰", "巳",
    "午", "未", "申", "酉", "戌", "亥"
};

static const QString shengXiao[12] = {
    "鼠", "牛", "虎", "兔", "龙", "蛇",
    "马", "羊", "猴", "鸡", "狗", "猪"
};

static const QString chineseDayName[30] = {
    "初一", "初二", "初三", "初四", "初五", "初六", "初七", "初八", "初九", "初十",
    "十一", "十二", "十三", "十四", "十五", "十六", "十七", "十八", "十九", "二十",
    "廿一", "廿二", "廿三", "廿四", "廿五", "廿六", "廿七", "廿八", "廿九", "三十"
};

static const QString principleTermName[12] = {
    "大寒", "雨水", "春分", "谷雨", "夏满", "夏至",
    "大暑", "处暑", "秋分", "霜降", "小雪", "冬至"
};

static const QString sectionalTermName[12] = {
    "小寒", "立春", "惊蛰", "清明", "立夏", "芒种",
    "小暑", "立秋", "白露", "寒露", "立冬", "大雪"
};
#endif

class ChineseCalendar : public QObject
{
    Q_OBJECT
public:
    ChineseCalendar( QObject *parent = 0 );
    ChineseCalendar( const QDate &date, QObject *parent = 0 );
    int getChineseYear() const;         // from 2637 BC
    int getChineseMonth() const;        // negative: a leap month
    int getChineseDate() const;
    int getSectionalTerm() const;       // day of the month
    int getPrincipleTerm() const;

public slots:
    void setGregorianQdate( const QDate &date );

signals:
    void sigFreshSet();

private:
    void initChineseQdate();
    bool isGregorianLeapYear( int year );
    int daysInGregorianMonth( int year, int month );
    int daysInChineseMonth( int year, int month );
    int nextChineseMonth( int year, int month );
    void computeChineseFields();
    int sectionalTerm( int year, int month );
    int principleTerm( int year, int month );
    void computeSolarTerms();

    int m_gregorianYear;
    int m_gregorianMonth;
    int m_gregorianDate;
    int m_chineseYear;
    int m_chineseMonth;
    int m_chineseDate;
    int m_sectionalTerm;
    int m_principleTerm;
};

#endif
