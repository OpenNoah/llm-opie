/*
 * necmainwnd.cpp: NECMainWnd (see necmainwnd.h): the input line on top and
 * the picture menu (new words, history, settings, about) below. Typing a
 * word (or Enter) opens the word list (NECListWnd).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpixmap.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "necmainwnd.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#include "neclistwnd.h"
#include "necdictinfo.h"
#include "dictengine.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "speakword.h"

void NECMainWnd::procMainEntryClicked(E_MainfunFlag flag)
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
        (new NECDictInfo(0, 0, 0, FALSE))->show();
        break;
    }
}

bool NECMainWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        if (((QKeyEvent *)e)->key() == Key_Escape) {
            close(FALSE);
        } else if (((QKeyEvent *)e)->key() == Key_Enter) {
            if (m_pListWnd) {
                delete m_pListWnd;
                m_pListWnd = 0;
            }
            NEC_g_inputmethod = m_pInput->getCurrentInputMethod();
            m_pListWnd = new NECListWnd(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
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

void NECMainWnd::initLineEdit()
{
    m_pInput->setText(QString((const char *)0));
}

/* The first character typed opens the word list with the input (the
   argument is not used: the input is read back from the line). */
void NECMainWnd::inputChanged(const QString &)
{
    qDebug("come input changed");
    QString text = m_pInput->text();
    if ("" != text) {
        if (m_pListWnd) {
            delete m_pListWnd;
            m_pListWnd = 0;
        }
        NEC_g_inputmethod = m_pInput->getCurrentInputMethod();
        m_pListWnd = new NECListWnd(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
        m_pListWnd->setText(text);
        initLineEdit();
        m_pListWnd->show();
    }
    qDebug("left input changed");
}

NECMainWnd::~NECMainWnd()
{
}

void NECMainWnd::closeEvent(QCloseEvent *e)
{
    NEC_DictFinal();
    Speakword_Final();
    QWidget::closeEvent(e);
}

NECMainWnd::NECMainWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_i0c8(-1), m_pListWnd(0)
{
    setCaption(tr("Newec"));
    setFixedSize(320, 214);

    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setFocus();
    m_pInput->setDefInputMethods(23, 1);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(tr("Enter"));
    m_pInput->setMaxLength(30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(inputChanged( const QString & )));

    m_pMainfun = new NMMainfunWidget(this, 0, 0);
    m_pMainfun->setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_NEWENCH_BG.png")));
    m_pMainfun->setFunction(MAINFUN_NEWWORD, 0, tr("New word"),
                            "/pics/np1000/dict/deco_wordbook.png", "/pics/np1000/dict/deco_wordbook_on.png");
    m_pMainfun->setFunction(MAINFUN_HISTORY, 1, tr("History Record"),
                            "/pics/np1000/dict/deco_history.png", "/pics/np1000/dict/deco_history_on.png");
    m_pMainfun->setFunction(MAINFUN_SETTING, 2, tr("Setting"),
                            "/pics/np1000/dict/deco_settings.png", "/pics/np1000/dict/deco_settings_on.png");
    m_pMainfun->setFunction(MAINFUN_ABOUT, 3, tr("About"),
                            "/pics/np1000/dict/deco_about.png", "/pics/np1000/dict/deco_about_on.png");
    m_pMainfun->setGeometry(0, 30, 320, 184);
    connect(m_pMainfun, SIGNAL(clicked(int)), this, SLOT(procMainEntryClicked(E_MainfunFlag)));

    setFocusProxy(m_pInput);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
#ifdef NOAH_HOST_RESIZE
    NoahPage *page = new NoahPage(this);
    page->add(m_pInput, 0, 0, NoahPage::End, 30);
    page->add(m_pMainfun, 0, 30, NoahPage::End, NoahPage::End + 2);
#endif
    /* The vendor shows the window from its own constructor; main() shows
       it again. */
    move(-1, -1);
    show();
}
