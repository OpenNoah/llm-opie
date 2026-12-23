#ifndef DMSSTATCALCULATORDLG_H
#define DMSSTATCALCULATORDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"

class QCloseEvent;
class QGridLayout;
class QHBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QWidget;

class DMSStatCalculatordlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSStatCalculatordlg(QWidget *, const char *, bool, WFlags f = 0);
    virtual ~DMSStatCalculatordlg();
    virtual void closeEvent(QCloseEvent *);
    void initUI();

private slots:
    void clickedOK();
    void clickedEN();

public:
    QGridLayout *           m_212;
    QLabel *                m_216;
    QLineEdit *             m_220;
    QLabel *                m_224;
    QLineEdit *             m_228;
    QPushButton *           m_232;
    QPushButton *           m_236;
    QHBox *                 m_240;
};

#endif
