/*
 * cinputwnd.cpp: CInputWnd (see cinputwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qdatastream.h>
#include <qpixmap.h>
#include <qpe/global.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/qpeapplication.h>
#include "cinputwnd.h"
#include "cversionwnd.h"
#include "cwordlistwnd.h"
#include "dictquery.h"
#include "dictsetup.h"
#include "mulengine.h"
#include "mulglobal.h"
#include "nminputwidget.h"
#include "nmmainfunwidget.h"

unsigned short usGroup;
unsigned short usDefVal;

CInputWnd::CInputWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : CBaseWnd(parent, name, f, hasTaskBar), m_pWordList(0), m_bEnter(FALSE)
{
    m_picDir = QString(GetPicDir());
    m_pMainfun = new NMMainfunWidget(this);
    m_pMainfun->setGeometry(0, 30, 320, 187);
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
    m_pInput->setGeometry(0, 0, 248, 30);
    m_pInput->setLabelText(QObject::tr("Input"));
    m_pInput->setFocusPolicy(StrongFocus);
    connect(m_pInput, SIGNAL(textChanged ( const QString & )),
            this, SLOT(OnEdtInputChange( const QString & )));
    connect(m_pInput, SIGNAL(pressFunKey(int )), this, SLOT(procFunKey(int )));
    m_pVersion = 0;
    m_pSetup = 0;
    setFixedSize(320, 216);
    move(-1, -1);
}

CInputWnd::~CInputWnd()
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

/* Vendor quirk: for the other ids the input methods of the dictionary opened
   before stay. */
void CInputWnd::show(QString path, INT32 language, QString caption)
{
    QByteArray data;
    QDataStream stream(data, IO_WriteOnly);
    m_language = language;
    switch (m_language) {
    case MUL_CHI_JPN:
        usGroup = 0x3918;
        usDefVal = 8;
        break;
    case MUL_JPN_CHI:
        usGroup = 32;
        usDefVal = 32;
        break;
    case MUL_CHI_KOR:
        usGroup = 0x3918;
        usDefVal = 8;
        break;
    case MUL_KOR_CHI:
        usGroup = 64;
        usDefVal = 64;
        break;
    case MUL_CHI_RUS:
        usGroup = 0x3918;
        usDefVal = 8;
        break;
    case MUL_RUS_CHI:
        usGroup = 128;
        usDefVal = 128;
        break;
    case MUL_CHI_FRE:
        usGroup = 0x3918;
        usDefVal = 8;
        break;
    case MUL_FRE_CHI:
        usGroup = 21;
        usDefVal = 1;
        break;
    case MUL_CHI_GER:
        usGroup = 0x3918;
        usDefVal = 8;
        break;
    case MUL_GER_CHI:
        usGroup = 21;
        usDefVal = 1;
        break;
    }
    m_pInput->setDefInputMethods(usGroup, usDefVal);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    stream << (short)usGroup;
    QCopChannel::send("QPE/IME", "setInputMethods(unsigned short)", data);
    m_caption = caption;
    setCaption(m_caption);
    path.ascii();                   /* not used (vendor) */
    if (Mul_EngineInit(path.ascii()) != 0) {
        QWidget::close();
        return;
    }
    m_pInput->setText("");
    m_pInput->setFocus();
    QWidget::show();
}

void CInputWnd::close()
{
    QWidget::close();
}

void CInputWnd::closeEvent(QCloseEvent *e)
{
    Mul_EngineUninit();
    QWidget::closeEvent(e);
}

/* Esc closes, Enter opens the word list with the input, F1 the word book. */
bool CInputWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_Escape:
            close();
            break;
        case Key_Enter:
            m_bEnter = TRUE;
            OnEdtInputChange(m_pInput->text());
            m_bEnter = FALSE;
            break;
        case Key_F1:
            procMainEntryClicked(MAINFUN_NEWWORD);
            break;
        }
    }
    return NMQWidget::event(e);
}

void CInputWnd::paintEvent(QPaintEvent *)
{
    QPixmap pix;
    pix.load(m_picDir + "NP_MULANG_BG.png");
    bitBlt(this, 0, 30, &pix);
}

void CInputWnd::keyReleaseEvent(QKeyEvent *)
{
}

/* Opens the word list (a new one each time) and empties the input line. 日汉:
   not while the cursor is at the start, unless Enter was pressed. */
void CInputWnd::OnEdtInputChange(const QString &)
{
    if (!m_bEnter && m_language == MUL_JPN_CHI && m_pInput->getCursorPosition() == 0)
        return;
    QString text = m_pInput->text();
    unsigned short inputMethod = m_pInput->getCurrentInputMethod();
    if (m_pWordList) {
        delete m_pWordList;
        m_pWordList = 0;
    }
    m_pWordList = new CWordListWnd(this, "FollowList", WType_TopLevel | WStyle_Dialog, TRUE);
    m_pWordList->show(m_language, text, m_caption, inputMethod);
    m_pWordList->setActiveWindow();
    m_pWordList->m_pInputWnd = this;
    m_pWordList->raise();
    disconnect(m_pInput, 0, 0, 0);
    m_pInput->clear();
    connect(m_pInput, SIGNAL(textChanged ( const QString & )),
            this, SLOT(OnEdtInputChange( const QString & )));
}

void CInputWnd::procMainEntryClicked(E_MainfunFlag flag)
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
            m_pVersion = new CVersionWnd(0, "About", WType_TopLevel, TRUE);
        m_pVersion->show(m_language, m_caption);
        break;
    default:
        break;
    }
}

/* Unused (vendor). */
void CInputWnd::initLineedit()
{
    m_pInput->clear();
}

/* Called by the word list when it is closed. */
void CInputWnd::AfreshWindow()
{
    QWidget::show();
}

/* Does nothing (vendor). */
void CInputWnd::procFunKey(int)
{
}
