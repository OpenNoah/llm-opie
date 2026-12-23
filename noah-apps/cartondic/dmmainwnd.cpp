/*
 * dmmainwnd.cpp: DMMainWnd (see dmmainwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "dmmainwnd.h"
#include "dmglobal.h"
#include "dmversionwnd.h"
#include "dmwordlistwnd.h"
#include "dictquery.h"
#include "dictsetup.h"
#include "nminputwidget.h"
#include "nmmainfunwidget.h"

DMMainWnd::DMMainWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    m_pWordList = 0;
    m_pVersion = 0;
    m_pSetup = 0;
    printf("===========AppPreDir=======%s=====\n", GetAppPreDir());
    m_picDir = QString(GetPicDir());
    m_pMainfun = new NMMainfunWidget(this);
    m_pMainfun->setGeometry(0, 30, 320, 167);
    m_pMainfun->setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_NONECOPYRIGHT_BG.png")));
    m_pMainfun->setFunction(MAINFUN_NEWWORD, 0, QObject::tr("Wordbook"),
                            "/pics/np1000/dict/deco_wordbook.png", "/pics/np1000/dict/deco_wordbook_on.png");
    m_pMainfun->setFunction(MAINFUN_HISTORY, 1, QObject::tr("History"),
                            "/pics/np1000/dict/deco_history.png", "/pics/np1000/dict/deco_history_on.png");
    m_pMainfun->setFunction(MAINFUN_SETTING, 2, QObject::tr("Settings"),
                            "/pics/np1000/dict/deco_settings.png", "/pics/np1000/dict/deco_settings_on.png");
    m_pMainfun->setFunction(MAINFUN_ABOUT, 3, QObject::tr("About"),
                            "/pics/np1000/dict/deco_about.png", "/pics/np1000/dict/deco_about_on.png");
    connect(m_pMainfun, SIGNAL(clicked(int)), this, SLOT(procMainEntryClicked(E_MainfunFlag)));
    m_pInput = new NMInputWidget(this);
    m_pInput->setLabelText(QObject::tr("Input"));
    m_pInput->setGeometry(0, 0, 274, 30);
    m_pInput->setDefInputMethods(19, 1);
    m_pInput->setFocusPolicy(ClickFocus);
    connect(m_pInput, SIGNAL(textChanged ( const QString & )),
            this, SLOT(OnEdtInputChange ( const QString & )));
    connect(m_pInput, SIGNAL(pressFunKey(int )), this, SLOT(procFunKey(int )));
    qt_vendor_reserved = FALSE;
    setFixedSize(320, 216);
    move(-1, -1);
    setCaption(QObject::tr("CartoonWord"));
    setIcon(AppLnk(QPEApplication::qpeDir() + QString("apps/3Dictionary/cartondic.desktop")).pixmap());
    setFocusProxy(m_pInput);
}

DMMainWnd::~DMMainWnd()
{
    if (m_pMainfun) {
        delete m_pMainfun;
        m_pMainfun = 0;
    }
    if (m_pInput) {
        delete m_pInput;
        m_pInput = 0;
    }
    if (m_pWordList) {
        delete m_pWordList;
        m_pWordList = 0;
    }
    if (m_pVersion) {
        delete m_pVersion;
        m_pVersion = 0;
    }
    if (m_pSetup) {
        delete m_pSetup;
        m_pSetup = 0;
    }
}

/* Enter opens the word list with the input, F1 the word book, Esc ends the
   program. */
bool DMMainWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        m_pInput->setFocus();
        Global::showInputMethod();
        update();
    } else if (e->type() == QEvent::WindowDeactivate) {
        Global::hideInputMethod();
        update();
    } else if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_Escape:
            qApp->closeAllWindows();
            break;
        case Key_Enter:
            OnEdtInputChange(m_pInput->text());
            break;
        case Key_F1:
            procMainEntryClicked(MAINFUN_NEWWORD);
            break;
        default:
            break;
        }
    }
    return NMQWidget::event(e);
}

void DMMainWnd::keyReleaseEvent(QKeyEvent *)
{
}

void DMMainWnd::closeEvent(QCloseEvent *e)
{
    printf("===========DMMainWnd::closeEvent=============\n");
    close(FALSE);
    QWidget::closeEvent(e);
}

/* Opens the word list (a new one each time) and empties the input line. */
void DMMainWnd::OnEdtInputChange(const QString &text)
{
    printf("==========DMMainWnd::OnEdtInputChange==========\n");
    if (text.isNull() || text.isEmpty())
        return;
    m_inputMethod = m_pInput->getCurrentInputMethod();
    if (m_pWordList) {
        delete m_pWordList;
        m_pWordList = 0;
    }
    m_pWordList = new DMWordListWnd(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
    m_pWordList->show();
    m_pWordList->raise();
    m_pWordList->init(text, m_inputMethod);
    disconnect(m_pInput, 0, 0, 0);
    m_pInput->clear();
    connect(m_pInput, SIGNAL(textChanged ( const QString & )),
            this, SLOT(OnEdtInputChange ( const QString & )));
}

void DMMainWnd::procMainEntryClicked(E_MainfunFlag flag)
{
    switch (flag) {
    case MAINFUN_NEWWORD:
        Global::execute("newword");
        break;
    case MAINFUN_HISTORY:
        DictQueryClient::Query("", DICT_HISTORY);
        break;
    case MAINFUN_SETTING:
        if (!m_pSetup)
            m_pSetup = new SetupDialog(this, "Settings", TRUE);
        m_pSetup->exec(FALSE);
        break;
    case MAINFUN_ABOUT:
        if (!m_pVersion)
            m_pVersion = new DMVersionWnd(0, "About", WType_TopLevel, TRUE);
        m_pVersion->show();
        break;
    default:
        break;
    }
}

/* Whether text has a letter. Unused (vendor). */
bool DMMainWnd::CheckStrRight(QString text)
{
    QRegExp re("[A-Za-z]");
    int len;
    return re.match(text.ascii(), 0, &len) >= 0;
}

/* The next five are not used (vendor). */
void DMMainWnd::OnBtnFOneClick()
{
    printf("==========DMMainWnd::OnBtnFOneClick==========\n");
}

void DMMainWnd::OnBtnFTwoClick()
{
    printf("==========DMMainWnd::OnBtnFTwoClick==========\n");
}

void DMMainWnd::OnBtnFThreeClick()
{
    printf("==========DMMainWnd::OnBtnFThreeClick==========\n");
}

void DMMainWnd::OnBtnFFourClick()
{
    printf("==========DMMainWnd::OnBtnFFourClick==========\n");
}

void DMMainWnd::procFunKey(int)
{
}
