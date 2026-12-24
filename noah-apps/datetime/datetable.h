// Year, month and the days of the month.
#ifndef DATETABLE_H
#define DATETABLE_H

#include <qdatetime.h>
#include <qframe.h>

class DaySelector;
class MySpinBox;
class QHBoxLayout;
class QLabel;
class QVBoxLayout;

class DateTable : public QFrame
{
    Q_OBJECT
public:
    DateTable( const QDate &date, QWidget *parent = 0, const char *name = 0 );
    DateTable( QWidget *parent = 0, const char *name = 0 );      // RE: never called
    ~DateTable();

public slots:
    void setFocus();
    void reloadTable( const QDate &date );

protected slots:
    void freshDateTable( const QDate &date );
    void slotSpecific( int x, int y );

signals:
    void sigDateChange( const QDate & );
    void sigSpecific( int, int );

protected:
    bool eventFilter( QObject *o, QEvent *e );

private:
    void initWidget();

    QLabel *m_yearLabel;
    QLabel *m_monthLabel;
    MySpinBox *m_year;
    MySpinBox *m_month;
    DaySelector *m_selector;
    QDate m_date;
    QHBoxLayout *m_topLayout;
    QVBoxLayout *m_layout;
};

#endif
