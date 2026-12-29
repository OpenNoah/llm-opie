// Settings: the state after the start
#ifndef RTXLOGINSET_H
#define RTXLOGINSET_H

#include <qbuttongroup.h>
#include <qpushbutton.h>

#include "nk2dialog.h"

class RTXLoginSet : public NK2Dialog
{
    Q_OBJECT
public:
    RTXLoginSet(QWidget *parent = 0, const char *name = 0);
    ~RTXLoginSet();

private slots:
    void procOkClicked();

private:
    void initUI();
    void loadData();
    int saveData();

    QPushButton *m_ok;
    QPushButton *m_cancel;
    QButtonGroup *m_group;
};

#endif
