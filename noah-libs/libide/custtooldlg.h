#ifndef CUSTTOOLDLG_H
#define CUSTTOOLDLG_H

#include <nmqdialog.h>
#include <qlistview.h>
#include "custtoolmgr.h"

class CustToolDlg : public NMQDialog
{
    Q_OBJECT
public:
    CustToolDlg( QWidget *parent, CustToolMgr *tools );
    int exec();

public slots:
    void onAddBttn();
    void onRemBttn();
public:
    CustToolMgr *m_tools;
    QListView *m_list;
};

#endif
