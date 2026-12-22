/*
 * mainwindow.cpp: IdiomMainWindow, the start window (see mainwindow.h).
 * Also defines the input method the windows share (idiomglobal.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <qpixmap.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "mainwindow.h"
#include "wordlist.h"
#include "copyright.h"
#include "dictsetup.h"
#include "dictquery.h"

unsigned short currentMethod;

IdiomMainWindow::IdiomMainWindow(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pSetup(0), m_pAbout(0), m_pWordList(0),
      m_pMainfun(0), m_pInput(0)
{
    m_opieDir = getenv("OPIEDIR");
    m_pMainfun = new NMMainfunWidget(this, 0, 0);
    m_pMainfun->setGeometry(0, 30, 320, 211);
    m_pMainfun->setBackgroundPixmap(
        QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_IDIOMCOPYRIGHT_BG.png")));
    m_pMainfun->setFunction(MAINFUN_NEWWORD, 0, tr("newword"),
                            "/pics/np1000/dict/deco_wordbook.png", "/pics/np1000/dict/deco_wordbook_on.png");
    m_pMainfun->setFunction(MAINFUN_HISTORY, 1, tr("HistoryRecord"),
                            "/pics/np1000/dict/deco_history.png", "/pics/np1000/dict/deco_history_on.png");
    m_pMainfun->setFunction(MAINFUN_SETTING, 2, tr("SetupDialog"),
                            "/pics/np1000/dict/deco_settings.png", "/pics/np1000/dict/deco_settings_on.png");
    m_pMainfun->setFunction(MAINFUN_ABOUT, 3, tr("CopyRightIntroduction"),
                            "/pics/np1000/dict/deco_about.png", "/pics/np1000/dict/deco_about_on.png");
    connect(m_pMainfun, SIGNAL(clicked(int)), this, SLOT(procMainEntryClicked(E_MainfunFlag)));

    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setGeometry(0, 0, 274, 30);
    m_pInput->setDefInputMethods(0x3818, 8);
    m_pInput->setLabelText(tr("Input"));
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(procTextChanged( const QString & )));
    setFixedSize(320, 215);
    move(-1, -1);
    setCaption(tr("成语大辞典"));
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
}

IdiomMainWindow::~IdiomMainWindow()
{
    if (m_pMainfun) {
        delete m_pMainfun;
        m_pMainfun = 0;
    }
    if (m_pInput) {
        delete m_pInput;
        m_pInput = 0;
    }
    if (m_pSetup) {
        delete m_pSetup;
        m_pSetup = 0;
    }
    if (m_pAbout) {
        delete m_pAbout;
        m_pAbout = 0;
    }
    if (m_pWordList) {
        delete m_pWordList;
        m_pWordList = 0;
    }
}

void IdiomMainWindow::procMainEntryClicked(E_MainfunFlag flag)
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
        m_pSetup->show();
        break;
    case MAINFUN_ABOUT:
        puts("===executing F4=====");
        if (!m_pAbout)
            m_pAbout = new CopyrightIntroduction(this, "About", WType_TopLevel | WStyle_Dialog);
        m_pAbout->displayWidget();
        break;
    }
}

/* The first character typed opens the word list (made once) with it. */
void IdiomMainWindow::procTextChanged(const QString &text)
{
    if (text.isNull() || text.isEmpty())
        return;
    m_text = text;
    currentMethod = m_pInput->getCurrentInputMethod();
    if (!m_pWordList)
        m_pWordList = new IdiomWordList(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
    m_pWordList->show(m_text);
    m_pInput->clear();
}

bool IdiomMainWindow::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Escape)
            return close();
        if (ke->key() == Key_Enter) {
            procReturnPressed();
            return FALSE;
        }
    }
    return NMQWidget::event(e);
}

/* Enter: the word list (made once) with the input. */
void IdiomMainWindow::procReturnPressed()
{
    QString s("");
    s = m_pInput->text();
    m_text = s;
    m_pInput->clear();
    if (!m_pWordList)
        m_pWordList = new IdiomWordList(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
    currentMethod = m_pInput->getCurrentInputMethod();
    m_pWordList->setInputMethods(currentMethod);
    m_pWordList->show(m_text);
    m_pInput->clear();
}

void IdiomMainWindow::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);
}
