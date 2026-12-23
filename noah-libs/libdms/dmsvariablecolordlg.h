#ifndef DMSVARIABLECOLORDLG_H
#define DMSVARIABLECOLORDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qlist.h>

class DMSBaseAttribute;
class DMSVariables;
class QListView;
class QWidget;

class DMSVariableColorDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSVariableColorDlg(DMSBaseAttribute *, QWidget *parent = 0, const char *name = 0);
    virtual ~DMSVariableColorDlg();
    void initData();
    void initUI();
    void getvarList();
    bool ifchech(DMSVariables *);

private slots:
    void clickedOK();

public:
    QListView *             m_212;
    DMSBaseAttribute *      m_216;
    QList<DMSVariables>     m_220;
};

#endif
