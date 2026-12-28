#ifndef MSSETGRADE_H
#define MSSETGRADE_H

#include "nmqdialog.h"
#include <iostream>

class MSButton;
class QScrollView;

class MSSetGrade : public NMQDialog
{
    Q_OBJECT
public:
    MSSetGrade(QWidget *parent = 0, const char *name = 0);
    ~MSSetGrade();

private slots:
    virtual void languageChange();

private slots:
    void connectSlots();
    void grade7upBtnClicked();
    void grade7downBtnClicked();
    void grade8upBtnClicked();
    void grade8downBtnClicked();
    void grade9upBtnClicked();
    void grade9downBtnClicked();

public:
    QScrollView *m_pView;
    MSButton *m_pGrade7upBtn;
    MSButton *m_pGrade7downBtn;
    MSButton *m_pGrade8upBtn;
    MSButton *m_pGrade8downBtn;
    MSButton *m_pGrade9upBtn;
    MSButton *m_pGrade9downBtn;
    int m_iBtnHeight;
};

#endif
