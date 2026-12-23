/*
 * nm_wnd_mainentry.cpp: NM_WND_MainEntry (see nm_wnd_mainentry.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpixmap.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "nm_wnd_mainentry.h"
#include "wndcontroller.h"
#include "nminputwidget.h"
#include "nmmainfunwidget.h"
#include "dictsetup.h"
#include "dictquery.h"

unsigned short g_usDefaultInputMethod = 0;

NM_WND_MainEntry::NM_WND_MainEntry(QWidget *parent, const char *name, WFlags f)
    : AbstractWnd(parent, name, f, TRUE), m_pInput(0), m_pMainfun(0), m_bClearing(FALSE),
      m_flag(WND_MAINENTRY)
{
    InitConstructData();
}

int NM_WND_MainEntry::InitConstructData()
{
    setCaption(tr("English dictionary"));
    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setGeometry(0, 0, width(), 30);
    m_pInput->setLabelText(tr("Input"));
    m_pInput->setDefInputMethods(23, 1);
    connect(m_pInput, SIGNAL(textChanged ( const QString & )), this, SLOT(ChangeInputText ( const QString & )));
    m_pMainfun = new NMMainfunWidget(this, 0, 0);
    m_pMainfun->setGeometry(0, 30, width(), height() - 29);
    m_pMainfun->setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_NONECOPYRIGHT_BG.png")));
    m_pMainfun->setFunction(MAINFUN_NEWWORD, 0, tr("Wordbook"), "/pics/np1000/dict/deco_wordbook.png",
                            "/pics/np1000/dict/deco_wordbook_on.png");
    m_pMainfun->setFunction(MAINFUN_HISTORY, 1, tr("History"), "/pics/np1000/dict/deco_history.png",
                            "/pics/np1000/dict/deco_history_on.png");
    m_pMainfun->setFunction(MAINFUN_SETTING, 2, tr("Settings"), "/pics/np1000/dict/deco_settings.png",
                            "/pics/np1000/dict/deco_settings_on.png");
    m_pMainfun->setFunction(MAINFUN_ABOUT, 3, tr("About"), "/pics/np1000/dict/deco_about.png",
                            "/pics/np1000/dict/deco_about_on.png");
    connect(m_pMainfun, SIGNAL(clicked(int)), this, SLOT(procMainEntryClicked(E_MainfunFlag)));
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    return 1;
}

void NM_WND_MainEntry::procMainEntryClicked(E_MainfunFlag flag)
{
    switch (flag) {
    case MAINFUN_NEWWORD:
        Global::execute(QString("newword"));
        break;
    case MAINFUN_HISTORY:
        DictQueryClient::Query(QString(""), DICT_HISTORY);
        break;
    case MAINFUN_SETTING: {
        SetupDialog *dlg = new SetupDialog(this, "Settings", TRUE);
        dlg->exec(FALSE);       /* never deleted (vendor) */
        break;
    }
    case MAINFUN_ABOUT:
        WndController::Instance(FALSE)->SetActiveWndAndBackupSelf(WND_VERSION, 0);
        break;
    default:
        break;
    }
}

void NM_WND_MainEntry::ChangeInputText(const QString &)
{
    if (!m_bClearing)
        showFollowList();
    else
        m_bClearing = FALSE;
}

bool NM_WND_MainEntry::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        if (((QKeyEvent *)e)->key() == Key_Enter)
            showFollowList();
    }
    return AbstractWnd::event(e);
}

/* The word list takes over the input line's text and input method. */
void NM_WND_MainEntry::showFollowList()
{
    m_pInput->setCommonText();
    BaseParameter p(0, FALSE, QString(0), -1, -1, (unsigned int)-1, FALSE, FALSE, FALSE);
    g_usDefaultInputMethod = m_pInput->getCurrentInputMethod();
    WndController::Instance(FALSE)->SetActiveWndAndBackupSelf(WND_FOLLOWLIST, &p);
}

int NM_WND_MainEntry::InitActivateData()
{
    if (m_pInput && m_pInput->text().length()) {
        m_bClearing = TRUE;
        m_pInput->clear();
        m_bClearing = FALSE;
    }
    if (g_usDefaultInputMethod)
        m_pInput->setDefInputMethods(23, g_usDefaultInputMethod);
    return 1;
}

NM_WND_MainEntry::~NM_WND_MainEntry()
{
    FreeConstructData();
}

void NM_WND_MainEntry::ProcParameter(const BaseParameter &)
{
    /* libqte's np1500 QWidget field: the Close button's tip becomes "Click
       to back to the prev window." */
    if (m_pParam && m_pParam->m_start != -1)
        qt_vendor_reserved = TRUE;
}

int NM_WND_MainEntry::FreeActivateData()
{
    return 1;
}

int NM_WND_MainEntry::FreeConstructData()
{
    if (m_pMainfun) {
        delete m_pMainfun;
        m_pMainfun = 0;
    }
    if (m_pInput) {
        delete m_pInput;
        m_pInput = 0;
    }
    return 1;
}

T_WndFlag NM_WND_MainEntry::Flag() const
{
    return m_flag;
}
