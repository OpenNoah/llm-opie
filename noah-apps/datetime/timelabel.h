// The time. RE: its label is a child, the label itself stays empty.
#ifndef TIMELABEL_H
#define TIMELABEL_H

#include <qdatetime.h>
#include <qlabel.h>

class QHBoxLayout;

class TimeLabel : public QLabel
{
    Q_OBJECT
public:
    TimeLabel( const QTime &time, QWidget *parent = 0, const char *name = 0 );
    ~TimeLabel();

signals:
    void sigNewDate();

protected:
    void timerEvent( QTimerEvent *e );
    bool eventFilter( QObject *o, QEvent *e );

private:
    void setTimeLab();

    QTime m_time;
    QDate m_date;
    QLabel *m_text;
    QLabel *m_half;             // AM, PM
    QHBoxLayout *m_layout;
};

#endif
