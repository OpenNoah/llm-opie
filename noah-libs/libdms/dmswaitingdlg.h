#ifndef DMSWAITINGDLG_H
#define DMSWAITINGDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qlabel.h>
#include <qstring.h>

class QPaintEvent;
class QTimer;
class QWidget;

class DMSWaitingDlg : public QLabel
{
    Q_OBJECT
public:
    DMSWaitingDlg(const QString &, QWidget *parent = 0, const char *name = 0);
    virtual ~DMSWaitingDlg();
    virtual void paintEvent(QPaintEvent *);
    void start();

public slots:
    void stop();

protected slots:
    void procOneStep();

public:
    QString                 m_228;
    int                     m_232;
    QTimer *                m_236;
    QTimer *                m_240;
};

#endif
