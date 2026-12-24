// The days of a month, 7 rows of labels; the first one has the names of the days.
#ifndef DAYSELECTOR_H
#define DAYSELECTOR_H

#include <qdatetime.h>
#include <qwidget.h>

class MyLabel;
class QGridLayout;

class DaySelector : public QWidget
{
    Q_OBJECT
public:
    DaySelector( const QDate &date, QWidget *parent = 0, const char *name = 0 );
    ~DaySelector();
    void setDayTable( const QDate &date );

public slots:
    void yearChanged( int year );
    void monthChanged( int month );

signals:
    void sigDayChange( const QDate & );
    void sigDaySpecific( int, int );        // where to put the menu of the day

protected:
    bool eventFilter( QObject *o, QEvent *e );
    void keyPressEvent( QKeyEvent *e );
    void focusInEvent( QFocusEvent *e );
    void focusOutEvent( QFocusEvent *e );

private:
    void initDayTable( const QDate &date );
    void drawSpecialLab();
    void drawUsualLab();
    void showSpecific( int index );

    QDate m_date;
    int m_offset;               // column of the first day
    int m_days;
    MyLabel *m_labels[49];
    QGridLayout *m_grid;
};

#endif
