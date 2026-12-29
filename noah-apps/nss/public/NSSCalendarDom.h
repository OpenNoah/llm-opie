#ifndef NSSCALENDARDOM_H
#define NSSCALENDARDOM_H

#include <qdatetime.h>
#include <qdom.h>
#include <qlist.h>
#include <qstring.h>

// What was learned on a day, for one subject.
struct RZCalendarContent
{
    RZCalendarContent()
    {
        date = "";
        time = 0;
        integral = 0;
        reserved = 0;
        subject = 0;
        captureNum = 0;
        path = "";
        showType = "";
        showContent = "";
    }

    QString date;           // year.month.day
    int     time;           // of learning
    int     integral;       // points
    int     reserved;
    int     subject;
    int     captureNum;
    QString path;
    QString showType;       // several with ';' behind each
    QString showContent;
};

// The calendar, a XML file: savedocument/calendar/date/subject/sub
class NSSCalendarDom
{
public:
    NSSCalendarDom( QString file );
    ~NSSCalendarDom();

    int addCalendarItem( RZCalendarContent item );
    int delCalendarItem( RZCalendarContent item );
    bool addTime( int time );
    bool addTimeAddIntegral( int time, int integral, int reserved1, int reserved2 );
    double getIntegral();
    double getIntegral( QDate date );
    int getCalendarTime( QDate date );
    QList<RZCalendarContent> getCalendarData( QDate date );
    void delAll();

private:
    void loadCalendar();
    bool saveCalendar();
    QDomNode loadRootNode();
    QDomNode loadCalendarNode( QDomNode root );
    QDomNode loadDateNode( QDomNode calendar, QString date );
    QDomNode loadSubjectNode( QDomNode date, QString subject );
    QDomElement createRootNode();
    QDomElement createCalendarNode( QDomNode root );
    QDomElement createDateNode( QDomNode calendar, QString date );
    QDomElement createSubjectNode( QDomNode date, QString subject );
    void addSubElement( QDomNode subject, RZCalendarContent item );

    QDomDocument m_doc;
    QString      m_fileName;
    QString      m_date;        // today
};

#endif
