// Settings: sound when a message arrives
#ifndef RTXSOUNDWND_H
#define RTXSOUNDWND_H

#include <qbuttongroup.h>
#include <qpushbutton.h>

#include "nk2dialog.h"

class RTXSoundWnd : public NK2Dialog
{
    Q_OBJECT
public:
    RTXSoundWnd(QWidget *parent = 0, const char *name = 0);
    ~RTXSoundWnd();

private slots:
    void procOkClicked();
    void procTestSoundClicked();

private:
    void initUI();
    void loadData();
    int saveData();

    QPushButton *m_ok;
    QPushButton *m_cancel;
    QPushButton *m_test;        // not used
    QButtonGroup *m_group;
    QButton *m_radio;           // not used
};

#endif
