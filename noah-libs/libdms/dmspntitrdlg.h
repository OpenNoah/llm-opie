#ifndef DMSPNTITRDLG_H
#define DMSPNTITRDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"

class DMSPoint;
class QCheckBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QWidget;

class DMSPntItrDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSPntItrDlg(QWidget *, const char *, bool, WFlags f = 0);
    virtual ~DMSPntItrDlg();

protected slots:
    virtual void languageChange();

public:
    void setPoint(DMSPoint *);

protected slots:
    void OnOK();

public:
    QLabel *                m_212;
    QLabel *                m_216;
    QLabel *                m_220;
    QSpinBox *              m_224;
    QLineEdit *             m_228;
    QLineEdit *             m_232;
    QPushButton *           m_236;
    QCheckBox *             m_240;
};

#endif
