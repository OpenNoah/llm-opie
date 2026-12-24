#ifndef INVERSECOUNTDAY_H
#define INVERSECOUNTDAY_H

#include <qdatetime.h>
#include <nmqwidget.h>

class QLabel;
class QLCDNumber;
class MyLineEdit;
class MySpinBox;

// The window of 倒数计日: the name of an event, its date and the days between it and today.
class InverseCountDay : public NMQWidget
{
    Q_OBJECT
public:
    InverseCountDay(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = true);
    ~InverseCountDay();

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void timerEvent(QTimerEvent *e);
    void closeEvent(QCloseEvent *e);

protected slots:
    void yearChanged(int year);
    void monthChanged(int month);
    void dayChanged(int day);

private:
    void initProperty();
    void saveProperty();
    void updateDisplay();
    int getDispState();
    QString getDispStr2();

    QString m_name;
    QDate m_date;
    QDate m_today;
    MyLineEdit *m_nameEdit;
    MySpinBox *m_yearSpin;
    MySpinBox *m_monthSpin;
    MySpinBox *m_daySpin;
    QLCDNumber *m_daysLcd;
    QLabel *m_todayLabel;       // 今, on the day itself
    QLabel *m_stateLabel;       // 已过, 还有, 就是
    QLabel *m_unitLabel;
    QLabel *m_nameLabel;
    QLabel *m_yearLabel;
    QLabel *m_monthLabel;
    QLabel *m_dayLabel;
};

#endif
