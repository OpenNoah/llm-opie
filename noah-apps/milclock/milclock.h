#ifndef MILCLOCK_H
#define MILCLOCK_H

#include <nmqwidget.h>

class QLabel;
class QLCDNumber;
class QListBox;
class QMovie;
class QPushButton;
class QTimer;

// The window of 秒表计时.
class MilClock : public NMQWidget
{
    Q_OBJECT
public:
    MilClock(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = false);
    ~MilClock();

protected:
    void keyPressEvent(QKeyEvent *e);
    void resizeEvent(QResizeEvent *e);
    bool eventFilter(QObject *o, QEvent *e);

protected slots:
    void startSlot();
    void addRecordSlot();
    void resetSlot();
    void addCount();
    void add1SCount();

private:
    void setTimeText();
    QString readDispStr();

    bool m_continued;           // the second in which the watch was started again after a pause
    int m_recordNum;
    int m_count;                // hundredths of a second
    int m_seconds;
    int m_stateFlag;            // 0: reset, 1: running, 2: paused
    QTimer *m_timer;            // 10 ms
    QTimer *m_secTimer;         // 1 s, sets the hundredths back to 0
    QListBox *m_pRecordList;
    QPushButton *m_pStartBtn;
    QPushButton *m_pRecordBtn;
    QPushButton *m_pResetBtn;
    QLabel *m_pMovieLabel;
    QMovie *m_pMovie;
    QLCDNumber *m_pLcd;
};

#endif
