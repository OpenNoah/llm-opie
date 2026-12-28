#ifndef NK2RECODERDIALOG_H
#define NK2RECODERDIALOG_H

#include "nmqdialog.h"

class QLabel;
class QPushButton;
class QTimer;
class NK2RecordThread;

/* Records until the user stops it or the disk is nearly full */
class NK2RecoderDialog : public NMQDialog
{
    Q_OBJECT
public:
    NK2RecoderDialog(int &sampleRate, QWidget *parent = 0, const char *name = 0, bool modal = FALSE,
                     WFlags f = 0, bool hasTaskBar = FALSE);
    ~NK2RecoderDialog();

    int getState() const { return state; }
    QString getFileName() { return fileName; }

public slots:
    void timeout();
    void clickedStopBtn();

protected:
    void keyPressEvent(QKeyEvent *);

private:
    void initUI();
    QString getRecordFileName();

    QLabel *movieLabel;
    QLabel *textLabel;
    QLabel *timeLabel;
    QPushButton *stopBtn;
    QTimer *timer;
    QString fileName;
    NK2RecordThread *thread;
    int seconds;
    int maxSeconds;
    int state;                  // 0 records, 1 no recorder, 2 disk full
};

#endif
