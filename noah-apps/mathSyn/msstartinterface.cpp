#include "msstartinterface.h"
#include "msglobal.h"
#include "mslearningguidance.h"
#include "msuserlogin.h"
#include "nk2pushbutton.h"
#include <iostream>

void MSStartInterface::exitBtnClicked()
{
    reject();
}

void MSStartInterface::initUI()
{
    setBackgroundMode(FixedPixmap);
    setBackgroundPixmap(getLocalImg("loginBackGround"));
    QPixmap normal = getLocalImg("startInterfaceStart");
    QPixmap click = getLocalImg("startInterfaceStart_clk");
    m_pStartBtn = new NK2PushButton(normal, click, normal, this, "btnLeft");
    normal = getLocalImg("startInterfaceGuide");
    click = getLocalImg("startInterfaceGuide_clk");
    m_pGuideBtn = new NK2PushButton(normal, click, normal, this, "btnLeft");
    normal = getLocalImg("startInterfaceExit");
    click = getLocalImg("startInterfaceExit_clk");
    m_pExitBtn = new NK2PushButton(normal, click, normal, this, "btnLeft");
    m_pExitBtn->setGeometry(245, 10, 68, 30);
    m_pStartBtn->setGeometry(82, 140, 159, 39);
    m_pGuideBtn->setGeometry(82, 190, 159, 39);
    connect(m_pStartBtn, SIGNAL(clicked()), this, SLOT(startBtnClicked()));
    connect(m_pExitBtn, SIGNAL(clicked()), this, SLOT(exitBtnClicked()));
    connect(m_pGuideBtn, SIGNAL(clicked()), this, SLOT(studyGuidanceBtnClicked()));
}

void MSStartInterface::studyGuidanceBtnClicked()
{
    stopSound();
    MSLearningGuidance *dlg = new MSLearningGuidance(this, "", true);
    dlg->exec(true);
    delete dlg;
    playSound("child_folder.mp3");
}

MSStartInterface::~MSStartInterface()
{
}

void MSStartInterface::startBtnClicked()
{
    if (!hasUser()) {
        MSUserLogin *login = new MSUserLogin(this);
        if (login->exec(true) != 1) {
            delete login;
            return;
        }
        delete login;
    }
    accept();
}

MSStartInterface::MSStartInterface(QWidget *parent, const char *name, WFlags)
    : NMQDialog(parent, name, true, WType_TopLevel | WStyle_Customize)
{
    if (parent)
        setFont(parent->font());
    clearWFlags(WStyle_Title);
    initUI();
}
