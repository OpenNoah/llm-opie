#ifndef DMSSTATFINDDATASETTINGDLG_H
#define DMSSTATFINDDATASETTINGDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"

class QCloseEvent;
class QLineEdit;
class QWidget;

class DMSStatFindDataSettingDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSStatFindDataSettingDlg(QWidget *, const char *, bool, WFlags f = 0);
    virtual ~DMSStatFindDataSettingDlg();
    virtual void closeEvent(QCloseEvent *);
    void initUI();

private slots:
    void clickedOK();
    void clickedNO();

public:
    QLineEdit *             m_212;
};

#endif
