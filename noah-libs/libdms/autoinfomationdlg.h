#ifndef AUTOINFOMATIONDLG_H
#define AUTOINFOMATIONDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qdialog.h>
#include <qstring.h>

class QLabel;
class QMouseEvent;
class QTimer;
class QWidget;

class AutoInfomationDlg : public QDialog
{
    Q_OBJECT
public:
    AutoInfomationDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~AutoInfomationDlg();
    virtual void mousePressEvent(QMouseEvent *);
    void initUI();
    void setInfomation(const QString &);
    void setWaitingTime(int);

private slots:
    void timeout();

public:
    QTimer *                m_168;
    QLabel *                m_172;
};

#endif
