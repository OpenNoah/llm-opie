/* A message without a button: closes by itself after two seconds, or by a key or the pen. */
#ifndef REGMSGWINDOW_H
#define REGMSGWINDOW_H

#include <qdialog.h>

class CRegMsgWindow : public QDialog
{
    Q_OBJECT

public:
    CRegMsgWindow(QString text, QWidget *parent = 0, const char *name = 0);

protected:
    bool eventFilter(QObject *o, QEvent *e);
    void showEvent(QShowEvent *e);
    void timerEvent(QTimerEvent *e);
};

#endif
