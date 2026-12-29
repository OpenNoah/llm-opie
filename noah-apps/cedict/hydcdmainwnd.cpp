/*
 * hydcdmainwnd.cpp: HYDCDMainWnd (see hydcdmainwnd.h): the input line on
 * top and the picture menu (new words, history, settings, about) below.
 * Typing a word opens the word list (HYDCDListWnd).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <qpixmap.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "hydcdmainwnd.h"
#include "hydcdlistwnd.h"
#include "hydcddictinfo.h"
#include "dictengine.h"
#include "dictsetup.h"
#include "dictquery.h"

unsigned short g_HYDCD_inputmethod;

HYDCDMainWnd::HYDCDMainWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    m_pListWnd = 0;
    setCaption(tr("CE Dictionary"));
    setFixedSize(320, 214);

    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(tr("Enter"));
    m_pInput->setMaxLength(30);
    m_pInput->setDefInputMethods(14360, 8);
    m_pInput->clear();
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(inputChanged(const QString &)));
    setFocusProxy(m_pInput);

    m_pMainfun = new NMMainfunWidget(this, 0, 0);
    m_pMainfun->setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_HYDCD_BG.png")));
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
    /* The vendor shows the window from its own constructor; main() then
       moves and shows it again. */
    move(-1, -1);
    show();
}

HYDCDMainWnd::~HYDCDMainWnd()
{
}

void HYDCDMainWnd::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Enter:
        m_pListWnd = new HYDCDListWnd(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
        g_HYDCD_inputmethod = m_pInput->getCurrentInputMethod();
        m_pListWnd->initWordList();
        m_pListWnd->initTextView();
        m_pListWnd->show();
        m_pListWnd->setFocus();
        break;
    case Key_Escape:
        Lmce_DictFinal();
        close(FALSE);
        break;
    }
}

void HYDCDMainWnd::closeEvent(QCloseEvent *e)
{
    Lmce_DictFinal();
    QWidget::closeEvent(e);
}

/* The first character typed opens the word list with it. */
void HYDCDMainWnd::inputChanged(const QString &text)
{
    QString s(text);
    /* Vendor bug, kept: the debug dump copies every character of the input
       into these 10 QChars without a bound. The input allows 30 characters
       (setMaxLength), so input of 11 or more overruns the stack array. */
    QChar buf[10] = { 0 };
    printf("input====");
#ifdef __mips__
    for (int i = 0; s.at(i) != '\0'; i++) {
#else
    for (int i = 0; i < 10 && s.at(i) != '\0'; i++) {
#endif
        buf[i] = s.at(i);
        printf("  %02x", buf[i].unicode());
    }
    printf("\n");
    if ("" != text) {
        g_HYDCD_inputmethod = m_pInput->getCurrentInputMethod();
        m_pListWnd = new HYDCDListWnd(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
        m_pListWnd->setText(text);
        m_pInput->clear();
        m_pListWnd->show();
    }
}

void HYDCDMainWnd::procMainEntryClicked(E_MainfunFlag flag)
{
    switch (flag) {
    case MAINFUN_NEWWORD:
        Global::execute("newword");
        break;
    case MAINFUN_HISTORY:
        DictQueryClient::Query(QString(""), DICT_HISTORY);
        break;
    case MAINFUN_SETTING:
        /* never deleted (vendor) */
        (new SetupDialog(this, "Settings", TRUE))->exec(FALSE);
        break;
    case MAINFUN_ABOUT:
        (new HYDCDDictInfo(0, 0, 0, FALSE))->show();
        break;
    }
}
