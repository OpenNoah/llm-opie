// TimeEditor: hour and minute in two spin boxes; TimeEdit: a time in one field.
#ifndef TIMEEDIT_H
#define TIMEEDIT_H

#include <qwidget.h>
#include "mydate.h"
#include "nspinbox.h"

class NSpinBox;
class QHBoxLayout;
class QLabel;

class TimeEdit : public SpinBoxEdit
{
    Q_OBJECT
public:
    TimeEdit( QWidget *parent = 0, char *name = 0 );
    ~TimeEdit();
    MyTime time();
    void setTime( MyTime time );

protected:
    bool eventFilter( QObject *o, QEvent *e );

private slots:
    void TimeInc( bool up );

private:
    void init();
    void UpdateCursor( int pos );
    void UpdateDisplay();

    MyTime m_time;
};

class TimeEditor : public QWidget
{
    Q_OBJECT
public:
    TimeEditor( QWidget *parent = 0, const char *name = 0 );
    ~TimeEditor();
    MyTime time();
    void setTime( const MyTime &time );

public slots:
    void changeHTime( const QString &text );
    void changeMTime( const QString &text );

private:
    QLabel *m_hourLabel;
    NSpinBox *m_hour;
    QLabel *m_minuteLabel;
    NSpinBox *m_minute;
    QHBoxLayout *m_layout;
};

#endif
