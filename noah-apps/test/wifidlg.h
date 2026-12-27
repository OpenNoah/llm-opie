#ifndef WIFIDLG_H
#define WIFIDLG_H
#include "nmqdialog.h"
#include <qstring.h>

class QPushButton;
class QTextBrowser;
class QButtonGroup;
class QGridLayout;
class QHBoxLayout;
class QVBoxLayout;

class WiFiDlg : public NMQDialog
{
    Q_OBJECT
public:
    WiFiDlg(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = false);
    ~WiFiDlg();

protected:
    void timerEvent(QTimerEvent *);
    void unused();
    int readInfo(int *found, int mode);
    int read_Ip_Info();
    int read_ping_Info();
    int read_Adhoc_Info();
    int read_Adhoc_throughput(int *found);

protected slots:
    void respondButton(int id);

private:
    char m_ip[16];
    int m_endpoint;                     // 0: not started, 1: runs, 2: stopped
    bool m_isReference;
    bool m_isSleeping;
    bool m_hasPower;
    bool m_isPowerSave;
    long m_scans;
    QString m_text;
    QPushButton *m_powerOn;
    QPushButton *m_load;
    QPushButton *m_scan;
    QPushButton *m_sleep;
    QPushButton *m_powerSave;
    QPushButton *m_throughput1;
    QPushButton *m_throughput2;
    QPushButton *m_throughput3;
    QPushButton *m_throughput4;
    QPushButton *m_adhoc;
    QPushButton *m_powerOff;
    QPushButton *m_reference;
    QPushButton *m_scan1;
    QPushButton *m_scan2;
    QTextBrowser *m_browser;
    QButtonGroup *m_group;
    QGridLayout *m_grid;
    QHBoxLayout *m_row1;
    QHBoxLayout *m_row2;
    QHBoxLayout *m_unused;              // RE: never set
    QVBoxLayout *m_layout;
};

#endif
