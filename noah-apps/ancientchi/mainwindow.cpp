/*
 * mainwindow.cpp: GCMainWindow, the start window (see mainwindow.h). Also
 * defines the input state the windows share (gcglobal.h).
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

unsigned short g_GC_wInputMethod = 256;
QString g_GC_Enter;

GCMainWindow::~GCMainWindow()
{
    if (m_pUnused) {
        delete m_pUnused;
        m_pUnused = 0;
    }
}

void GCMainWindow::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);
}

bool GCMainWindow::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Enter:
            g_GC_Enter = "";
            g_GC_wInputMethod = m_pInput->getCurrentInputMethod();
            m_pWordList = new GCWordList(0, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
            m_pWordList->show();
            break;
        }
    }
    return NMQWidget::event(e);
}

/* The first character typed opens the word list with the input; the list
   window gets it in its own input line. */
void GCMainWindow::procTextChanged(const QString &text)
{
    if (!text.isNull() && !text.isEmpty()) {
        g_GC_Enter = text;
        g_GC_wInputMethod = m_pInput->getCurrentInputMethod();
        m_pWordList = new GCWordList(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
        m_pWordList->setText(g_GC_Enter);
        m_pWordList->show();
        m_pInput->clear();
    }
}

void GCMainWindow::procMainEntryClicked(E_MainfunFlag flag)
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
        m_pSetup = new SetupDialog(this, "Settings", TRUE);
        m_pSetup->show();
        break;
    case MAINFUN_ABOUT:
        m_pDictInfo = new GCDictInfo(0, "About", WType_TopLevel | WStyle_Dialog, FALSE);
        m_pDictInfo->show();
        break;
    }
}

GCMainWindow::GCMainWindow(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pUnused(0)
{
    setCaption(QObject::tr("ancientchi"));
    setFixedSize(320, 214);

    m_pInput = 0;
    m_pInput = new NMInputWidget(this, 0, 0);
    QString inputBg = Dict_qembed_findData("/pics/np1000/dict/DICT_INPUT_BG.png");
    m_pInput->setBackgroundPixmap(QPixmap(inputBg));
    m_pInput->setLabelText(QObject::tr("Enter"));
    m_pInput->setDefInputMethods(0x3910, g_GC_wInputMethod);
    m_pInput->setGeometry(0, 0, 320, 30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(procTextChanged( const QString & )));
    m_pInput->clear();
    setFocusProxy(m_pInput);

    m_pMainfun = new NMMainfunWidget(this, 0, 0);
    m_pMainfun->setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_GUHY_BG.png")));
    m_pMainfun->setFunction(MAINFUN_NEWWORD, 0, QObject::tr("生 词 库"),
                            "/pics/np1000/dict/deco_wordbook.png", "/pics/np1000/dict/deco_wordbook_on.png");
    m_pMainfun->setFunction(MAINFUN_HISTORY, 1, QObject::tr("History"),
                            "/pics/np1000/dict/deco_history.png", "/pics/np1000/dict/deco_history_on.png");
    m_pMainfun->setFunction(MAINFUN_SETTING, 2, QObject::tr("Setting"),
                            "/pics/np1000/dict/deco_settings.png", "/pics/np1000/dict/deco_settings_on.png");
    m_pMainfun->setFunction(MAINFUN_ABOUT, 3, QObject::tr("About"),
                            "/pics/np1000/dict/deco_about.png", "/pics/np1000/dict/deco_about_on.png");
    m_pMainfun->setGeometry(0, 30, 320, 264);
    connect(m_pMainfun, SIGNAL(clicked(int)), this, SLOT(procMainEntryClicked(E_MainfunFlag)));

    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    move(-1, -1);
    show();
}
