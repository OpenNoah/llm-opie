// Messages that go away after some time or a click (libtutorship.so).
#ifndef CSTMSGWINDOW_H
#define CSTMSGWINDOW_H

#include <qdialog.h>

class QLabel;

// A message with a picture
class CSTIconMsgWindow : public QDialog
{
    Q_OBJECT
public:
    CSTIconMsgWindow(QWidget *parent = 0, const char *name = 0);

    void setMsg(QString text);
    void setIcon(QString file);

protected:
    bool eventFilter(QObject *o, QEvent *e);
    void timerEvent(QTimerEvent *e);
    void showEvent(QShowEvent *e);

private:
    QLabel *icon;               // 168
    QLabel *label;              // 172
};

// A message with a moving picture
class CSTGifMsgWindow : public QDialog
{
    Q_OBJECT
public:
    CSTGifMsgWindow(QString movie, QString text, QWidget *parent = 0, const char *name = 0);

protected:
    bool eventFilter(QObject *o, QEvent *e);
    void timerEvent(QTimerEvent *e);
    void showEvent(QShowEvent *e);
};

class CSTMsgWindow : public QDialog
{
    Q_OBJECT
public:
    CSTMsgWindow(QString text, int ms, QWidget *parent = 0);

    void setInterval(int ms);

protected:
    bool eventFilter(QObject *o, QEvent *e);
    void timerEvent(QTimerEvent *e);
    void showEvent(QShowEvent *e);

private:
    int interval;               // 168
    int timer;                  // 172
};

#endif
