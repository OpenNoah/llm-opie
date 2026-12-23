/*
 * lmecmainwnd.cpp: LmecMainWnd (see lmecmainwnd.h): the input line on top
 * and the picture menu (new words, history, settings, about) below. Typing
 * a word (or Enter) opens the word list (LmecListWnd).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpixmap.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "lmecmainwnd.h"
#include "lmeclistwnd.h"
#include "lmecdictinfo.h"
#include "lmecengine.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "speakword.h"

LmecMainWnd::LmecMainWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_i0c8(-1), m_pListWnd(0)
{
    m_s0cc = 0;
    setCaption(tr("longman"));
    setFixedSize(320, 214);

    m_pInput = 0;
    m_pInput = new NMInputWidget(this, 0, 0);
    QString bg = Dict_qembed_findData("/pics/np1000/dict/DICT_INPUT_BG.png");
    m_pInput->setBackgroundPixmap(QPixmap(bg));
    m_pInput->setLabelText(tr("Enter"));
    m_pInput->setDefInputMethods(23, 1);
    m_pInput->setGeometry(0, 0, 320, 30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(inputChanged( const QString & )));
    m_pInput->clear();

    m_pMainfun = new NMMainfunWidget(this, 0, 0);
    m_pMainfun->setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_LONGMAN_BG.png")));
    m_pMainfun->setFunction(MAINFUN_NEWWORD, 0, tr("New word"),
                            "/pics/np1000/dict/deco_wordbook.png", "/pics/np1000/dict/deco_wordbook_on.png");
    m_pMainfun->setFunction(MAINFUN_HISTORY, 1, tr("History Record"),
                            "/pics/np1000/dict/deco_history.png", "/pics/np1000/dict/deco_history_on.png");
    m_pMainfun->setFunction(MAINFUN_SETTING, 2, tr("Setting"),
                            "/pics/np1000/dict/deco_settings.png", "/pics/np1000/dict/deco_settings_on.png");
    m_pMainfun->setFunction(MAINFUN_ABOUT, 3, tr("About"),
                            "/pics/np1000/dict/deco_about.png", "/pics/np1000/dict/deco_about_on.png");
    m_pMainfun->setGeometry(0, 30, 320, 211);
    connect(m_pMainfun, SIGNAL(clicked(int)), this, SLOT(procMainEntryClicked(E_MainfunFlag)));

    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    /* The vendor shows the window from its own constructor; main() shows
       it again. */
    move(-1, -1);
    show();
}

void LmecMainWnd::procMainEntryClicked(E_MainfunFlag flag)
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
    case MAINFUN_SETTING:
        qDebug("Rainleaf*******************F3 was clicked!\n");
        /* never deleted (vendor) */
        (new SetupDialog(this, "Settings", TRUE))->exec(FALSE);
        break;
    case MAINFUN_ABOUT:
        (new LmecDictInfo(0, 0, 0, FALSE))->show();
        break;
    }
}

/* Enter opens the list for the empty input, Esc closes. */
bool LmecMainWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        if (((QKeyEvent *)e)->key() == Key_Escape) {
            close(FALSE);
        } else if (((QKeyEvent *)e)->key() == Key_Enter) {
            if (m_pListWnd) {
                delete m_pListWnd;
                m_pListWnd = 0;
            }
            m_pListWnd = new LmecListWnd(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
            Lmec_g_inputmethod = m_pInput->getCurrentInputMethod();
            m_pListWnd->initWordList();
            m_pListWnd->initTextView();
            initLineEdit();
            m_pListWnd->show();
        }
    } else if (e->type() == QEvent::WindowActivate) {
        Global::showInputMethod();
    }
    return NMQWidget::event(e);
}

/* The first character typed opens the list with it. */
void LmecMainWnd::inputChanged(const QString &)
{
    qDebug("come input changed");
    QString text = m_pInput->text();
    if ("" != text) {
        Lmec_g_inputmethod = m_pInput->getCurrentInputMethod();
        if (m_pListWnd) {
            delete m_pListWnd;
            m_pListWnd = 0;
        }
        m_pListWnd = new LmecListWnd(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
        m_pListWnd->setText(text);
        initLineEdit();
        m_pListWnd->show();
    }
    qDebug("left input changed");
}

void LmecMainWnd::initLineEdit()
{
    m_pInput->setText(QString((const char *)0));
}

LmecMainWnd::~LmecMainWnd()
{
}

void LmecMainWnd::closeEvent(QCloseEvent *e)
{
    Lmec_DictFinal();
    Speakword_Final();
    QWidget::closeEvent(e);
}
