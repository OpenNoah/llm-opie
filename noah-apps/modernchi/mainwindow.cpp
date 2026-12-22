/*
 * mainwindow.cpp: XHSYMainWindow, the start window (see mainwindow.h).
 * Also defines the input method the windows share (xhsyglobal.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <qpixmap.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "mainwindow.h"
#include "wordfollowwindow.h"
#include "dictintrowindow.h"
#include "dictsetup.h"
#include "dictquery.h"

unsigned short currentMethod;

/* The first character typed opens the word list (made once) with the
   input; the list window takes the text over (setCommonText). */
void XHSYMainWindow::procTextChanged(const QString &text)
{
    if (text.isNull() || text.isEmpty())
        return;
    if (!m_pWordList)
        m_pWordList = new XHSYWordFollowWindow(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
    currentMethod = m_pInput->getCurrentInputMethod();
    m_pInput->setCommonText();
    m_pWordList->setDefInputMethods(0x3818, currentMethod);
    m_pWordList->show();
    m_pInput->clear();
}

XHSYMainWindow::~XHSYMainWindow()
{
    if (m_pWordList) {
        delete m_pWordList;
        m_pWordList = 0;
    }
    if (m_pMainfun) {
        delete m_pMainfun;
        m_pMainfun = 0;
    }
    if (m_pInput) {
        delete m_pInput;
        m_pInput = 0;
    }
    if (m_pDictInfo) {
        delete m_pDictInfo;
        m_pDictInfo = 0;
    }
    if (m_pSetup) {
        delete m_pSetup;
        m_pSetup = 0;
    }
}

bool XHSYMainWindow::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Enter) {
            if (!m_pWordList)
                m_pWordList = new XHSYWordFollowWindow(this, "FollowList",
                                                       WType_TopLevel | WStyle_Dialog, TRUE);
            currentMethod = m_pInput->getCurrentInputMethod();
            m_pWordList->setDefInputMethods(0x3818, currentMethod);
            m_pWordList->show();
            m_pInput->clear();
            return FALSE;
        }
        if (ke->key() == Key_Escape) {
            close();
            return FALSE;
        }
    }
    return NMQWidget::event(e);
}

void XHSYMainWindow::procMainEntryClicked(E_MainfunFlag flag)
{
    switch (flag) {
    case MAINFUN_NEWWORD:
        puts("===executing F1=====");
        Global::execute(QString("newword"));
        break;
    case MAINFUN_HISTORY:
        puts("===executing F2=====");
        DictQueryClient::Query(QString(""), DICT_HISTORY);
        break;
    case MAINFUN_SETTING:
        puts("===executing F3=====");
        if (!m_pSetup)
            m_pSetup = new SetupDialog(this, "Settings", TRUE);
        m_pSetup->exec(FALSE);
        break;
    case MAINFUN_ABOUT:
        puts("===executing F4=====");
        if (!m_pDictInfo)
            m_pDictInfo = new XHSYDictIntroWindow(this, "About", WType_TopLevel | WStyle_Dialog, FALSE);
        m_pDictInfo->displayWidget();
        break;
    }
}

XHSYMainWindow::XHSYMainWindow(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pSetup(0), m_pWordList(0), m_pMainfun(0),
      m_pInput(0), m_pDictInfo(0)
{
    m_pMainfun = new NMMainfunWidget(this, 0, 0);
    m_pMainfun->setGeometry(0, 30, 320, 185);
    m_pMainfun->setBackgroundPixmap(
        QPixmap(Dict_qembed_findData((QString("/pics/np1000/dict/") + "NP_XHSY_BG.png").ascii())));
    m_pMainfun->setFunction(MAINFUN_NEWWORD, 0, tr("new word library"),
                            "/pics/np1000/dict/deco_wordbook.png", "/pics/np1000/dict/deco_wordbook_on.png");
    m_pMainfun->setFunction(MAINFUN_HISTORY, 1, tr("review"),
                            "/pics/np1000/dict/deco_history.png", "/pics/np1000/dict/deco_history_on.png");
    m_pMainfun->setFunction(MAINFUN_SETTING, 2, tr("dictionary setup"),
                            "/pics/np1000/dict/deco_settings.png", "/pics/np1000/dict/deco_settings_on.png");
    m_pMainfun->setFunction(MAINFUN_ABOUT, 3, tr("dictionary introduction"),
                            "/pics/np1000/dict/deco_about.png", "/pics/np1000/dict/deco_about_on.png");
    connect(m_pMainfun, SIGNAL(clicked(int)), this, SLOT(procMainEntryClicked(E_MainfunFlag)));

    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(tr("input:"));
    currentMethod = 8;
    m_pInput->setDefInputMethods(0x3818, currentMethod);
    m_pInput->clear();
    connect(m_pInput, SIGNAL(textChanged ( const QString & )), this, SLOT(procTextChanged ( const QString & )));
    move(-1, -1);
    setFixedSize(320, 240);
    setCaption(tr("现代汉语"));
    m_pInput->setFocus();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
}
