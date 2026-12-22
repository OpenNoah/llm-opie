/*
 * querymain.cpp: NETQueryMain, the query window (see querymain.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qfileinfo.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "netglobal.h"
#include "querymain.h"
#include "wordlist.h"
#include "intro.h"
#include "netengine.h"
#include "nmgui.h"
#include "dictsetup.h"
#include "dictquery.h"

unsigned short usDefVal;
unsigned short usGroup;

void NETQueryMain::initData()
{
    QString file(m_path.local8Bit());
    const char *path = file.latin1();
    unsigned int ret = CENET_DictInit(path);
    if (ret < 2) {
        g_engine = TRUE;
    } else {
        g_engine = FALSE;
        ret = ECNET_DictInit(path);
    }
    if (ret != 0) {
        QMessageBox box(tr("提示"), tr("辞典数据被破坏或不支持该辞典格式!"), QMessageBox::Information,
                        QMessageBox::Yes | QMessageBox::Default, 0, 0, this, 0, TRUE, WStyle_DialogBorder);
        box.setButtonText(QMessageBox::Yes, tr("确定"));
        box.exec();
    }
    setDefInput();
}

void NETQueryMain::setDefInput()
{
    QFileInfo info(m_path);
    QString tail = info.baseName().right(2);
    QString ce("ce");
    if (tail.lower() == ce.lower()) {
        m_bCE = TRUE;
        usGroup = 0x3818;
        m_pInput->setDefInputMethods(usGroup, 8);
    } else {
        m_bCE = FALSE;
        usGroup = 0x17;
        m_pInput->setDefInputMethods(usGroup, 1);
    }
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
}

void NETQueryMain::procMainEntryClicked(E_MainfunFlag flag)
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

void NETQueryMain::showIntro()
{
    NETIntro *dlg = new NETIntro(QString(""), this, "About");
    dlg->exec(FALSE);
    delete dlg;
}

void NETQueryMain::procReview()
{
    DictQueryClient::Query(QString(""), DICT_HISTORY);
}

void NETQueryMain::procNewWord()
{
    Global::execute(QString("newword"));
}

bool NETQueryMain::event(QEvent *e)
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

NETQueryMain::~NETQueryMain()
{
    finalData();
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

NETQueryMain::NETQueryMain(QString path, QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f, TRUE)
{
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);
    setCaption(g_strCaption);
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
    clearWFlags(WStyle_Minimize);
    m_pMainfun = 0;
    m_pWordList = 0;
    m_path = path;
    m_bCE = FALSE;
    createTopBar();
    createInputWidget();
    initData();
    SetCustomButtons(0);
}

void NETQueryMain::createTopBar()
{
    m_pInput = 0;
    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/DICT_INPUT_BG.png")));
    m_pInput->setLabelText(tr("输入"));
    m_pInput->setGeometry(0, 0, 320, 30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(procTextChanged( const QString & )));
    m_pInput->clear();
}

void NETQueryMain::createInputWidget()
{
    m_pMainfun = new NMMainfunWidget(this, 0, 0);
    m_pMainfun->setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_NONECOPYRIGHT_BG.png")));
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

void NETQueryMain::finalData()
{
    if (g_engine)
        CENET_DictFinal();
    else
        ECNET_DictFinal();
}

void NETQueryMain::closeEvent(QCloseEvent *e)
{
    emit signal_close();
    QWidget::closeEvent(e);
}

void NETQueryMain::procSetting()
{
    showSetting();
}

void NETQueryMain::showSetting()
{
    SetupDialog *dlg = new SetupDialog(this, "Settings", TRUE);
    dlg->exec(FALSE);
    delete dlg;
}

void NETQueryMain::procTextChanged(const QString &text)
{
    if (text.isNull() || text.isEmpty())
        return;
    showWordList(text);
}

void NETQueryMain::showWordList(const QString &text)
{
    if (m_pWordList) {
        delete m_pWordList;
        m_pWordList = 0;
    }
    usDefVal = m_pInput->getCurrentInputMethod();
    m_pWordList = new NETWordList(text, 0, "FollowList", 0);
    connect(m_pWordList, SIGNAL(signal_close()), this, SLOT(prcoWordListClose()));
    m_pWordList->move(-1, -1);
    m_pWordList->show();
    hide();
}

void NETQueryMain::prcoWordListClose()
{
    m_pInput->clear();
    show();
}

QString NETQueryMain::GetButtonImageSrc(WindowDecorationInterface::Button, int) const
{
    return QString("");
}

int NETQueryMain::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 0;
}
