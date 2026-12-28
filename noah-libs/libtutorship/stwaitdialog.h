// The picture that turns while something is done (libtutorship.so).
#ifndef QVWAITDIALOG_H
#define QVWAITDIALOG_H

#include <qlabel.h>
#include <qtimer.h>

class STWaitDialog : public QLabel
{
    Q_OBJECT
public:
    STWaitDialog(const QString &t, QWidget *parent = 0, const char *name = 0);
    ~STWaitDialog();

    void start();

public slots:
    void stop();

protected slots:
    void procOneStep();

protected:
    void paintEvent(QPaintEvent *e);

private:
    QString text;               // 228
    int step;                   // 232
    QTimer *stepTimer;          // 236
    QTimer *stopTimer;          // 240
};

#endif
