#ifndef DMSSETMAPDLG_H
#define DMSSETMAPDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"

class DMSGroup;
class QLabel;
class QListBox;
class QPushButton;
class QWidget;

class DMSSetMapDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSSetMapDlg(QWidget *, const char *, bool, WFlags f = 0);
    virtual ~DMSSetMapDlg();
    void FillData(DMSGroup *);

public slots:
    void OnOK();
    void ShowMatch();
    void OnBegin();

public:
    QLabel *                m_212;
    QListBox *              m_216;
    QListBox *              m_220;
    QPushButton *           m_224;
    QPushButton *           m_228;
    DMSGroup *              m_232;
    int                     m_236;    // not seen in use
};

#endif
