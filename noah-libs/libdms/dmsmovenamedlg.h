#ifndef DMSMOVENAMEDLG_H
#define DMSMOVENAMEDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"

class QComboBox;
class QLabel;
class QPushButton;
class QWidget;

class DMSMoveNameDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSMoveNameDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSMoveNameDlg();
    void initUI();
    void GetXcoord();
    void GetYcoord();

public slots:
    void enterBtnClicked();

public:
    QLabel *                m_212;
    QLabel *                m_216;
    QComboBox *             m_220;
    QComboBox *             m_224;
    QPushButton *           m_228;
    QPushButton *           m_232;
};

#endif
