// NK2WaitDialog: a modal "please wait" pop-up label. start() shows it (with a 3-minute
// timeout), stop() hides it.
//
// Reconstructed from the HandBookcase binary (the VLE app has an older revision).

#ifndef NK2WAITDIALOG_H
#define NK2WAITDIALOG_H

#include <qlabel.h>
#include <qstring.h>

class QTimer;

class NK2WaitDialog : public QLabel
{
    Q_OBJECT
public:
    NK2WaitDialog(const QString &text, QWidget *parent = 0, const char *name = 0);
    ~NK2WaitDialog();

    void start();

public slots:
    void stop();

protected slots:
    void procOneStep();

protected:
    void paintEvent(QPaintEvent *e);

private:
    QString m_text;
    int m_step;                 // set by procOneStep(), unused
    QTimer *m_stepTimer;        // 50 ms, single shot: procOneStep()
    QTimer *m_timeoutTimer;     // 3 minutes, single shot: stop()
};

#endif // NK2WAITDIALOG_H
