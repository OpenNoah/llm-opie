// HBThreadDialog: a "Waiting please." dialog showing "Searching..." with animated dots,
// updated by a worker thread. Unused in the vendor binary (no constructor is called).
//
// Reconstructed from the HandBookcase binary. Function names are the vendor's (dynamic
// symbols); member and parameter names and the names of the unreferenced functions ours.

#ifndef HBTHREADDIALOG_H
#define HBTHREADDIALOG_H

#include "nk2dialog.h"

class QLabel;
class QPushButton;
class QHBoxLayout;
class QVBoxLayout;
class QFrame;
class QTimer;

class HBThreadDialog : public NK2Dialog
{
    Q_OBJECT
public:
    HBThreadDialog(QWidget *parent = 0, const char *name = 0);
    ~HBThreadDialog();

    // Unreferenced in the vendor binary: starts the worker thread (run()).
    void startThread();
    // The worker thread's body: builds the text until stop().
    void run();

public slots:
    void updateInfo();
    void stop();

protected:
    virtual void customEvent(QCustomEvent *e);

private:
    QLabel *m_waitLabel;
    QLabel *m_infoLabel;
    QPushButton *m_cancel;
    QHBoxLayout *m_waitLayout;
    QHBoxLayout *m_infoLayout;
    QHBoxLayout *m_buttonLayout;
    QVBoxLayout *m_layout;
    QFrame *m_frame;
    QTimer *m_timer;
    QString m_info;
    int m_dots;
};

#endif
