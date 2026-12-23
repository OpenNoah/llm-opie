#ifndef DMSMOVEBTNDLG_H
#define DMSMOVEBTNDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qlist.h>

class DMSBaseAttribute;
class QComboBox;
class QListBox;
class QWidget;

class DMSMoveBtnDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSMoveBtnDlg(QWidget *, const char *, bool, WFlags f = 0);
    virtual ~DMSMoveBtnDlg();
    void initUI();
    void addSelect(int);
    unsigned int getMoveSpeed();
    void setMoveSpeed(int);

public slots:
    void clickEnterBtn();
    void MoveRight();
    void MoveLeft();

public:
    QListBox *              m_212;
    QListBox *              m_216;
    QComboBox *             m_220;
    QList<DMSBaseAttribute> m_224;
    QList<DMSBaseAttribute> m_256;
};

#endif
