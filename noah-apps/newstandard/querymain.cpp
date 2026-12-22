/*
 * querymain.cpp: NKBQueryMain, the start window (see querymain.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "querymain.h"
#include "wordlist.h"
#include "intro.h"
#include "nkbengine.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "speakword.h"
#include "tts.h"

extern bool g_bInitEngine;

NKBQueryMain::NKBQueryMain(QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f, TRUE)
{
    setCaption(tr("新课标"));
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
    m_pMainfun = 0;
    m_pWordList = 0;
    initEngine();
    createTopBar();
    createInputWidget();
    SetCustomButtons(0);
    setFixedSize(320, 214);
}

QString NKBQueryMain::GetButtonImageSrc(WindowDecorationInterface::Button, int) const
{
    return QString("");
}

void NKBQueryMain::initEngine()
{
    QString file = g_NKB_Opie_Data_Path + QString("NewKeBiao.bin");
    if (Nkb_DictInit(file.latin1()) != 0)
        printf("Nkb_DictInit fail!path=%s\n", file.latin1());
    QString path = g_NKB_Opie_Path + QString("/data/");
    if (Speakword_Init(path.ascii()) == 0)
        g_bCanSpeak = FALSE;
    else
        g_bCanSpeak = TRUE;
    QString resource = g_NKB_Opie_Path + QString("/data/tts/") + QString("Resource.dat");
    if (TTS_Init(resource.ascii()) != 0)
        g_bCanTTSSpeak = FALSE;
    else
        g_bCanTTSSpeak = TRUE;
}

void NKBQueryMain::prcoWordListClose()
{
    m_pInput->clear();
    show();
}

void NKBQueryMain::procTextChanged(const QString &text)
{
    if (text.isNull() || text.isEmpty())
        return;
    showWordList(text);
}

void NKBQueryMain::FinalEngine()
{
    TTS_Uninit();
    Speakword_Final();
    Nkb_DictFinal();
}

void NKBQueryMain::procSetting()
{
    showSetting();
}

void NKBQueryMain::setDefInput()
{
    m_pInput->setDefInputMethods(0x17, 1);
}

void NKBQueryMain::showSetting()
{
    SetupDialog *dlg = new SetupDialog(this, "Settings", TRUE);
    dlg->exec(FALSE);
    delete dlg;
}

NKBQueryMain::~NKBQueryMain()
{
    FinalEngine();
    if (m_pInput) {
        delete m_pInput;
        m_pInput = 0;
    }
    if (m_pMainfun) {
        delete m_pMainfun;
        m_pMainfun = 0;
    }
    if (m_pWordList) {
        delete m_pWordList;
        m_pWordList = 0;
    }
}

bool NKBQueryMain::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Escape)
            close();
        if (ke->key() == Key_Enter || ke->key() == Key_Return)
            showWordList(m_pInput->text());
    }
    return NMQWidget::event(e);
}

void NKBQueryMain::showWordList(const QString &text)
{
    if (m_pWordList) {
        delete m_pWordList;
        m_pWordList = 0;
    }
    m_pWordList = new NKBWordList(text, 0, "FollowList", 0);
    connect(m_pWordList, SIGNAL(signal_close()), this, SLOT(prcoWordListClose()));
    m_pWordList->setDefInputMethods(0x13, m_pInput->getCurrentInputMethod());
    m_pWordList->show();
}

void NKBQueryMain::createTopBar()
{
    m_pInput = 0;
    m_pInput = new NMInputWidget(this, 0, 0);
    QString bg = Dict_qembed_findData("/pics/np1000/dict/DICT_INPUT_BG.png");
    m_pInput->setBackgroundPixmap(QPixmap(bg));
    m_pInput->setLabelText(tr("输入"));
    m_pInput->setGeometry(0, 0, 320, 30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(procTextChanged( const QString & )));
    setDefInput();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    m_pInput->clear();
}

void NKBQueryMain::procMainEntryClicked(E_MainfunFlag flag)
{
    switch (flag) {
    case MAINFUN_NEWWORD:
        procNewWord();
        break;
    case MAINFUN_HISTORY:
        procReview();
        break;
    case MAINFUN_SETTING:
        procSetting();
        break;
    case MAINFUN_ABOUT:
        showIntro();
        break;
    }
}

void NKBQueryMain::createInputWidget()
{
    m_pMainfun = new NMMainfunWidget(this, 0, 0);
    QString bg = Dict_qembed_findData("/pics/np1000/dict/NP_XKB_BG.png");
    m_pMainfun->setBackgroundPixmap(QPixmap(bg));
    m_pMainfun->setFunction(MAINFUN_NEWWORD, 0, tr("生 词 库"),
                            "/pics/np1000/dict/deco_wordbook.png", "/pics/np1000/dict/deco_wordbook_on.png");
    m_pMainfun->setFunction(MAINFUN_HISTORY, 1, tr("回    顾"),
                            "/pics/np1000/dict/deco_history.png", "/pics/np1000/dict/deco_history_on.png");
    m_pMainfun->setFunction(MAINFUN_SETTING, 2, tr("词典设置"),
                            "/pics/np1000/dict/deco_settings.png", "/pics/np1000/dict/deco_settings_on.png");
    m_pMainfun->setFunction(MAINFUN_ABOUT, 3, tr("词典介绍"),
                            "/pics/np1000/dict/deco_about.png", "/pics/np1000/dict/deco_about_on.png");
    m_pMainfun->setGeometry(0, 30, 320, 211);
    connect(m_pMainfun, SIGNAL(clicked(int)), this, SLOT(procMainEntryClicked(E_MainfunFlag)));
}

void NKBQueryMain::showIntro()
{
    NKBIntro *dlg = new NKBIntro(QString(""), this, "About");
    dlg->exec(FALSE);
    delete dlg;
}

void NKBQueryMain::doReview()
{
    DictQueryClient::Query(QString(""), DICT_HISTORY);
}

void NKBQueryMain::procReview()
{
    g_bInitEngine = FALSE;
    g_pDispParent = this;
    QTimer::singleShot(200, this, SLOT(doReview()));
}

void NKBQueryMain::procNewWord()
{
    Global::execute(QString("newword"));
}

int NKBQueryMain::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 0;
}
