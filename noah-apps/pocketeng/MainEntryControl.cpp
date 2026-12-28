#include "MainEntryControl.h"

#include <stdio.h>

#include "GuideUI.h"
#include "MainEntryUI.h"
#include "PLObject.h"
#include "SelectFunctionControl.h"
#include "WelcomeControl.h"

MainEntryControl::MainEntryControl()
    : m_ui(0), m_guide(0)
{
    m_ui = new MainEntryUI(this);
}

void MainEntryControl::showView()
{
    m_ui->show();
}

void MainEntryControl::enter()
{
    if (m_guide == 0)
        m_guide = new GuideUI(this);
    m_guide->showView();
    if (m_guide) {
        delete m_guide;
        m_guide = 0;
    }
}

void MainEntryControl::guideUIClosed()
{
    m_guide->close();
    Receptionist *receptionist = gGenericFactory->createReceptionist();
    WelcomeWord *word = receptionist->welcome(gCurrentAccount);
    if (word == 0) {
        delete receptionist;
        next();
        return;
    }
    WelcomeControl control(word, this);
    control.showView();
    delete word;
    delete receptionist;
}

void MainEntryControl::welcomeUIClosed()
{
    next();
}

void MainEntryControl::next()
{
    printf("====MainEntryControl::next start============\n");
    SelectFunctionControl control;
    control.showView();
    printf("====SelectFunctionControl end============\n");
    printf("====MainEntryControl::next end============\n");
}
