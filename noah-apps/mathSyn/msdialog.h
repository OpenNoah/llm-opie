#ifndef MSDIALOG_H
#define MSDIALOG_H

#include "nmdialog.h"
#include <iostream>

class MSButton;
class QKeyEvent;
class QWidget;

// The vendor's header names the base class through a macro: moc took the macro's name into
// the meta object ("DIALOG_UNKNOWN").
#define DIALOG_UNKNOWN NMDialog

class MSDialog : public DIALOG_UNKNOWN
{
    Q_OBJECT
public:
    MSDialog(QWidget *parent = 0, const char *name = 0);
    ~MSDialog();
    virtual void keyPressEvent(QKeyEvent *);

public slots:
    int doModel();
    void accepted();

public:
    MSButton *m_pOKBtn;
};

#endif
