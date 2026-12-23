#ifndef DMSMOVECONTROLDLG_H
#define DMSMOVECONTROLDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qlist.h>
#include <qstring.h>

class DMSBaseAttribute;
class QLineEdit;
class QListBox;
class QPushButton;
class QWidget;

class DMSMoveControlDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSMoveControlDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSMoveControlDlg();
    void initUI();
    void displayDLG();

public slots:
    void clickedrelateokBt();
    void clickedmoveokBt();
    void clickedrelateBt();
    void clickedmoveBt();
    void clickedtraceBt();
    void clickedtraceokBt();

private slots:
    void clickedOKBt();

public:
    QListBox *              m_212;
    QListBox *              m_216;
    QString                 m_220;
    QString                 m_224;
    QList<DMSBaseAttribute> m_228;
    int                     m_260;
    QPushButton *           m_264;
    QPushButton *           m_268;
    QLineEdit *             m_272;
    QLineEdit *             m_276;
    QLineEdit *             m_280;
};

#endif
