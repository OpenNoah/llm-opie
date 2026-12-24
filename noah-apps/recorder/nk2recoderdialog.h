#ifndef NK2RECODERDIALOG_H
#define NK2RECODERDIALOG_H

#include <qmovie.h>
#include "nmqdialog.h"

class QLabel;
class QLCDNumber;
class QPushButton;
class QTimer;
class NK2RecordThread;

/* Records until the user stops it */
class NK2RecoderDialog : public NMQDialog
{
    Q_OBJECT
public:
    NK2RecoderDialog(int &sampleRate, QWidget *parent = 0, const char *name = 0);
    ~NK2RecoderDialog();

    int getState() { return state; }
    QString getFileName() { return fileName; }

public slots:
    void timeout();
    void clickedPauseBtn();
    void clickedStopBtn();
    void spaceLeftStop();

protected:
    void keyPressEvent(QKeyEvent *);

private:
    void initUI();
    QString getRecordFileName();
    void pauseContinue();

    QMovie movie;
    QLabel *movieLabel;
    QLabel *textLabel;
    QLCDNumber *timeLCD;
    QPushButton *stopBtn;
    QPushButton *pauseBtn;
    QString fileName;
    NK2RecordThread *thread;
    int seconds;
    int maxSeconds;
    QTimer *timer;
    bool pausePressed;
    int state;                  // 1 recording, 0 disk full, -1 and -2 no recording
};

#endif
