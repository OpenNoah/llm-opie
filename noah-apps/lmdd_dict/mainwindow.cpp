/*
 * mainwindow.cpp: LmddMainWindow, the start window (see mainwindow.h).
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

LmddMainWindow::~LmddMainWindow()
{
}

void LmddMainWindow::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);
}

bool LmddMainWindow::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        if (((QKeyEvent *)e)->key() == Key_Escape) {
            close(FALSE);
        } else if (((QKeyEvent *)e)->key() == Key_Enter) {
            g_LMDD_GlobalVar->enter = "";
            g_LMDD_GlobalVar->wInputMethod = m_pInput->getCurrentInputMethod();
            if (m_pWordList) {
                delete m_pWordList;
                m_pWordList = 0;
            }
            /* no parent here, unlike procTextChanged (vendor) */
            m_pWordList = new LmddWordList(0, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
            m_pWordList->initWordList();
            m_pWordList->initTextView();
            m_pWordList->show();
        }
    } else if (e->type() == QEvent::WindowActivate) {
        Global::showInputMethod();
    }
    return NMQWidget::event(e);
}

LmddMainWindow::LmddMainWindow(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setCaption(tr("Longmandd Dictionary"));
    setFixedSize(320, 214);

    m_pWordList = 0;
    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(tr("Enter"));
    m_pInput->setMaxLength(30);
    m_pInput->setDefInputMethods(0x17, 1);
    m_pInput->clear();
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(procTextChanged(const QString &)));
    setFocusProxy(m_pInput);

    m_pMainfun = new NMMainfunWidget(this, 0, 0);
    m_pMainfun->setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_LMDD_BG.png")));
    m_pMainfun->setFunction(MAINFUN_NEWWORD, 0, tr("New word"),
                            "/pics/np1000/dict/deco_wordbook.png", "/pics/np1000/dict/deco_wordbook_on.png");
    m_pMainfun->setFunction(MAINFUN_HISTORY, 1, tr("History"),
                            "/pics/np1000/dict/deco_history.png", "/pics/np1000/dict/deco_history_on.png");
    m_pMainfun->setFunction(MAINFUN_SETTING, 2, tr("Setting"),
                            "/pics/np1000/dict/deco_settings.png", "/pics/np1000/dict/deco_settings_on.png");
    m_pMainfun->setFunction(MAINFUN_ABOUT, 3, tr("About"),
                            "/pics/np1000/dict/deco_about.png", "/pics/np1000/dict/deco_about_on.png");
    m_pMainfun->setGeometry(0, 30, 320, 184);
    connect(m_pMainfun, SIGNAL(clicked(int)), this, SLOT(procMainEntryClicked(E_MainfunFlag)));

    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    move(-1, -1);
    show();
}

/* The first character typed opens the word list with the input. */
void LmddMainWindow::procTextChanged(const QString &text)
{
    if (text.isNull() || text.isEmpty())
        return;
    g_LMDD_GlobalVar->enter = m_pInput->text();
    g_LMDD_GlobalVar->wInputMethod = m_pInput->getCurrentInputMethod();
    if (m_pWordList) {
        delete m_pWordList;
        m_pWordList = 0;
    }
    m_pWordList = new LmddWordList(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
    m_pWordList->setText(g_LMDD_GlobalVar->enter);
    m_pWordList->show();
    m_pInput->clear();
}

void LmddMainWindow::procMainEntryClicked(E_MainfunFlag flag)
{
    switch (flag) {
    case MAINFUN_NEWWORD:
        Global::execute("newword");
        break;
    case MAINFUN_HISTORY:
        DictQueryClient::Query(QString(""), DICT_HISTORY);
        break;
    case MAINFUN_SETTING: {
        /* never deleted (vendor) */
        SetupDialog *setup = new SetupDialog(this, "Settings", TRUE);
        setup->exec(FALSE);
        break;
    }
    case MAINFUN_ABOUT: {
        /* never deleted (vendor) */
        CHSDictInfo *info = new CHSDictInfo(0, "About", WType_TopLevel | WStyle_Dialog, FALSE);
        info->show();
        break;
    }
    }
}
