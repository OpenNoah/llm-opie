/*
 * mainwindow.cpp: NTMainWindow, the start window (see mainwindow.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpixmap.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "mainwindow.h"
#include "wordlist.h"
#include "dictinfo.h"
#include "dictsetup.h"
#include "dictquery.h"

NTMainWindow::~NTMainWindow()
{
}

void NTMainWindow::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);
}

bool NTMainWindow::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Enter:
            g_NT_ptGlobalVar->enter = "";
            g_NT_ptGlobalVar->wInputMethod = m_pInput->getCurrentInputMethod();
            m_pWordList = new NTWordList(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
            m_pWordList->show();
            break;
        }
    } else if (e->type() == QEvent::WindowActivate) {
        if (isVisible()) {
        m_pInput->setFocus();
        Global::showInputMethod();
        }
    }
    return NMQWidget::event(e);
}

/* The first character typed opens the word list with the input (without
   surrounding blanks): English->Chinese for an ASCII first character,
   else Chinese->English. */
void NTMainWindow::procTextChanged(const QString &text)
{
    if (!text.isNull() && !text.isEmpty()) {
        g_NT_ptGlobalVar->wInputMethod = m_pInput->getCurrentInputMethod();
        g_NT_ptGlobalVar->enter = text.stripWhiteSpace();
        if (g_NT_ptGlobalVar->enter.unicode()->unicode() < 0x80)
            g_NT_ptGlobalVar->direction = 0;
        else
            g_NT_ptGlobalVar->direction = 1;
        m_pWordList = new NTWordList(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
        m_pInput->clear();
        m_pWordList->show();
        m_pWordList->setText(g_NT_ptGlobalVar->enter);
    }
}

void NTMainWindow::procMainEntryClicked(E_MainfunFlag flag)
{
    switch (flag) {
    case MAINFUN_NEWWORD:
        qDebug("Rainleaf*******************F1 was clicked!\n");
        Global::execute("newword");
        break;
    case MAINFUN_HISTORY:
        qDebug("Rainleaf*******************F2 was clicked!\n");
        DictQueryClient::Query(QString(""), DICT_HISTORY);
        break;
    case MAINFUN_SETTING: {
        qDebug("Rainleaf*******************F3 was clicked!\n");
        /* never deleted (vendor) */
        SetupDialog *setup = new SetupDialog(this, "Settings", TRUE);
        setup->exec(FALSE);
        break;
    }
    case MAINFUN_ABOUT:
        m_pDictInfo = new NTDictInfo(this, "About", WType_TopLevel | WStyle_Dialog, FALSE);
        m_pDictInfo->showMaximized();
        break;
    }
}

NTMainWindow::NTMainWindow(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setCaption(QObject::tr("newtech"));
    setFixedSize(320, 216);

    m_pInput = 0;
    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setBackgroundPixmap(QPixmap(NT_Loadbmp("/pics/np1000/dict/", "DICT_INPUT_BG.png")));
    m_pInput->setLabelText(QObject::tr("Enter"));
    m_pInput->setDefInputMethods(0x381f, 1);
    m_pInput->setGeometry(0, 0, 320, 30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(procTextChanged( const QString & )));
    m_pInput->clear();

    m_pMainfun = new NMMainfunWidget(this, 0, 0);
    m_pMainfun->setBackgroundPixmap(QPixmap(NT_Loadbmp("/pics/np1000/dict/", "NP_NONECOPYRIGHT_BG.png")));
    m_pMainfun->setFunction(MAINFUN_NEWWORD, 0, QObject::tr("生 词 库"),
                            "/pics/np1000/dict/deco_wordbook.png", "/pics/np1000/dict/deco_wordbook_on.png");
    m_pMainfun->setFunction(MAINFUN_HISTORY, 1, QObject::tr("History"),
                            "/pics/np1000/dict/deco_history.png", "/pics/np1000/dict/deco_history_on.png");
    m_pMainfun->setFunction(MAINFUN_SETTING, 2, QObject::tr("Setting"),
                            "/pics/np1000/dict/deco_settings.png", "/pics/np1000/dict/deco_settings_on.png");
    m_pMainfun->setFunction(MAINFUN_ABOUT, 3, QObject::tr("About"),
                            "/pics/np1000/dict/deco_about.png", "/pics/np1000/dict/deco_about_on.png");
    m_pMainfun->setGeometry(0, 30, 320, 184);
    connect(m_pMainfun, SIGNAL(clicked(int)), this, SLOT(procMainEntryClicked(E_MainfunFlag)));
    m_pInput->setFocus();

    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    move(-1, -1);
    show();
}
