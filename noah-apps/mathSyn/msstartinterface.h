#ifndef MSSTARTINTERFACE_H
#define MSSTARTINTERFACE_H

#include "nmqdialog.h"

class NK2PushButton;
class QWidget;

class MSStartInterface : public NMQDialog
{
    Q_OBJECT
public:
    MSStartInterface(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSStartInterface();
    void initUI();

public slots:
    void startBtnClicked();
    void exitBtnClicked();
    void studyGuidanceBtnClicked();

public:
    NK2PushButton *m_pStartBtn;
    NK2PushButton *m_pExitBtn;
    NK2PushButton *m_pGuideBtn;
};

#endif
