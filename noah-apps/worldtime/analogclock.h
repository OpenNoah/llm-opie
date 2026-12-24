#ifndef ANALOGCLOCK_H
#define ANALOGCLOCK_H

#include <qdatetime.h>
#include <qwidget.h>

// A clock with hands. Linked into the program but not used.
class AnalogClock : public QWidget
{
public:
    AnalogClock(QWidget *parent = 0, const char *name = 0);

    void setTime(QTime time);

protected:
    void paintEvent(QPaintEvent *e);

private:
    QTime m_time;
};

#endif
