#ifndef SDCARDDLG_H
#define SDCARDDLG_H
#include "nmqdialog.h"

class QLabel;
class QHBoxLayout;

class SdcardDlg : public NMQDialog
{
    Q_OBJECT
public:
    SdcardDlg(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = false);
    ~SdcardDlg();

protected:
    void timerEvent(QTimerEvent *);
    void readTestItem();

private:
    bool m_connected;
    QLabel *m_name;
    QLabel *m_text;
    QHBoxLayout *m_row;
    QHBoxLayout *m_layout;
};

#endif
