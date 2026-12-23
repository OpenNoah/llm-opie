#ifndef DMSSETROOTNDLG_H
#define DMSSETROOTNDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"

class QLabel;
class QLineEdit;
class QPushButton;
class QWidget;

class DMSSetRootNDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSSetRootNDlg(QWidget *, const char *, bool, WFlags f = 0);
    virtual ~DMSSetRootNDlg();
    void iniUI();

public slots:
    void setRootN();
    void enterFuhao0Clicked();
    void enterFuhao1Clicked();
    void enterFuhao2Clicked();
    void enterFuhao3Clicked();
    void enterFuhao4Clicked();
    void enterFuhao5Clicked();
    void enterFuhao6Clicked();
    void enterFuhao7Clicked();
    void enterFuhao8Clicked();
    void enterFuhao9Clicked();
    void enterFuhaodelClicked();

public:
    QPushButton *           m_212;
    QPushButton *           m_216;
    QLabel *                m_220;
    QLineEdit *             m_224;
    QPushButton *           m_228;
    QPushButton *           m_232;
    QPushButton *           m_236;
    QPushButton *           m_240;
    QPushButton *           m_244;
    QPushButton *           m_248;
    QPushButton *           m_252;
    QPushButton *           m_256;
    QPushButton *           m_260;
    QPushButton *           m_264;
    QPushButton *           m_268;
    int                     m_272;
};

#endif
