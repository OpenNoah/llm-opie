#ifndef DMSSTATSETTINGDLG_H
#define DMSSTATSETTINGDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"

class DMSNumberLineEdit;
class QCheckBox;
class QComboBox;
class QLineEdit;
class QListBox;
class QPushButton;
class QWidget;

class DMSStatSettingDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSStatSettingDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatSettingDlg();
    void initUI();
    void initData();
    void initVariaInfo(int);
    void setStatCB();

private slots:
    void clickedOK();
    void VarListboxSelected(int);
    void StatEnable(bool);
    void ClearVarData();
    void StatOption(int);

public:
    QListBox *              m_212;
    DMSNumberLineEdit *     m_216;
    int                     m_220;    // not seen in use
    QCheckBox *             m_224;
    QPushButton *           m_228;
    QLineEdit *             m_232;
    QComboBox *             m_236;
    int                     m_240;
    int                     m_244;
    int                     m_248;
    int                     m_252;
    int                     m_256;
    int                     m_260;
    char                    m_264;
};

#endif
