/*
 * cbinputwnd.cpp: CBInputWnd (see cbinputwnd.h): the input line on top and
 * the picture menu (new words, history, settings, about) below. Typing a
 * word (or Enter) opens the word list of the current list (CBListWnd).
 *
 * Reconstructed from the vendor binary.
 * The definition order is a search result (notes 27): gcc 4.1 emits
 * callees before callers, so this order, not the address order, gives
 * every function at the vendor's address.
 */
#include <qpixmap.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "cbinputwnd.h"
#include "cblistwnd.h"
#include "cbdictinfo.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "dictengine.h"

/* Defined here, not with the other globals in cbentrywnd.cpp: the vendor
   has it at the start of this object's .bss. */
unsigned short CHANGBEI_g_inputmethod;

CBInputWnd::CBInputWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pListWnd(0)
{
    setCaption(CAPTIONNAME);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);

    m_pInput = 0;
    m_pInput = new NMInputWidget(this, 0, 0);
    QString inputBg = Dict_qembed_findData("/pics/np1000/dict/DICT_INPUT_BG.png");
    m_pInput->setBackgroundPixmap(QPixmap(inputBg));
    m_pInput->setLabelText(tr("Enter"));
    m_pInput->setDefInputMethods(23, 1);
    m_pInput->setGeometry(0, 0, 320, 30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(inputChanged( const QString & )));
    m_pInput->clear();

    m_pMainfun = new NMMainfunWidget(this, 0, 0);
    m_pMainfun->setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_NONECOPYRIGHT_BG.png")));
    m_pMainfun->setFunction(MAINFUN_NEWWORD, 0, tr("New word"),
                            "/pics/np1000/dict/deco_wordbook.png", "/pics/np1000/dict/deco_wordbook_on.png");
    m_pMainfun->setFunction(MAINFUN_HISTORY, 1, tr("History Record"),
                            "/pics/np1000/dict/deco_history.png", "/pics/np1000/dict/deco_history_on.png");
    m_pMainfun->setFunction(MAINFUN_SETTING, 2, tr("Setting"),
                            "/pics/np1000/dict/deco_settings.png", "/pics/np1000/dict/deco_settings_on.png");
    m_pMainfun->setFunction(MAINFUN_ABOUT, 3, tr("About"),
                            "/pics/np1000/dict/deco_about.png", "/pics/np1000/dict/deco_about_on.png");
    m_pMainfun->setGeometry(0, 30, 320, 183);
    connect(m_pMainfun, SIGNAL(clicked(int)), this, SLOT(procMainEntryClicked(E_MainfunFlag)));

    m_pInput->setFocus();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    move(-1, -1);
    show();
}

CBInputWnd::~CBInputWnd()
{
}

bool CBInputWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        if (((QKeyEvent *)e)->key() == Key_Escape) {
            close(FALSE);
        } else if (((QKeyEvent *)e)->key() == Key_Enter) {
            CHANGBEI_g_inputmethod = m_pInput->getCurrentInputMethod();
            if (m_pListWnd) {
                delete m_pListWnd;
                m_pListWnd = 0;
            }
            m_pListWnd = new CBListWnd(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
            m_pListWnd->initWordList();
            m_pListWnd->initTextView();
            m_pInput->setText(QString((const char *)0));
            m_pListWnd->show();
        }
    } else if (e->type() == QEvent::WindowActivate) {
        if (isVisible()) {
            m_pInput->setFocus();
            Global::showInputMethod();
        }
    }
    return NMQWidget::event(e);
}

/* Never called (vendor); unexported in the binary. */
void CBInputWnd::resetInput()
{
    m_pInput->setFocus();
    m_pInput->setText(QString((const char *)0));
}

/* The first character typed opens the word list with the input (the
   argument is not used: the input is read back from the line); the list
   window gets it in its own input line. */
void CBInputWnd::inputChanged(const QString &)
{
    QString text = m_pInput->text();
    if ("" != text) {
        CHANGBEI_g_inputmethod = m_pInput->getCurrentInputMethod();
        if (m_pListWnd) {
            delete m_pListWnd;
            m_pListWnd = 0;
        }
        m_pListWnd = new CBListWnd(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
        m_pListWnd->m_pInput->setText(text);
        m_pListWnd->show();
        m_pInput->setText(QString((const char *)0));
    }
}

void CBInputWnd::procMainEntryClicked(E_MainfunFlag flag)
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
        qDebug("Rainleaf*******************F4 was clicked!\n");
        (new CBDictInfo(0, 0, 0, FALSE))->show();
        break;
    }
}

/* Closing the input window closes the list's dictionary file. */
void CBInputWnd::closeEvent(QCloseEvent *e)
{
    STD_DictFinal();
    QWidget::closeEvent(e);
}
