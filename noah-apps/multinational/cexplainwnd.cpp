/*
 * cexplainwnd.cpp: CExplainWnd (see cexplainwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <qapplication.h>
#include <qfont.h>
#include <qlabel.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qpe/config.h>
#include <qpe/global.h>
#include "cexplainwnd.h"
#include "dictquery.h"
#include "madplayer.h"
#include "madplayerbuf.h"
#include "mulengine.h"
#include "mulglobal.h"
#include "mulparser.h"
#include "nmcommondefs.h"
#include "nmgui.h"
#include "tts.h"

static const int s_fontSizes[3] = { 12, 16, 24 };

/* Shows the current entry; the height of the headword's view follows its
   text. */
void CExplainWnd::showWordDetail()
{
    MulEntry *entry = (MulEntry *)malloc(sizeof(MulEntry));
    if (!entry)
        return;
    memset(entry, 0, sizeof(MulEntry));
    if (Mul_GetDataByIndex(m_dwCurIndex, 0, entry) != -1) {
        MulLangParser parser(m_picDir, m_fontSize);
        parser.m_parts &= ~1;
        char color[] = "000000";
        sprintf(color, "%06x", 0xff7319);
        QString word;
        if (m_language == MUL_CHI_JPN) {
            word = QTextCodec::codecForName("gbk")->toUnicode(entry->word);
            word = word.replace(QRegExp("\x08"), "");
        } else {
            word = parser.ParseHeadword(entry->word);
            word = word.replace(QRegExp("<[^>]*>"), "");
            word = word.replace(QRegExp("[\x04\x06\x07\x03\x08]"), "");
        }
        m_pHeadView->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(word));
        m_pView->setText(parser.Parse(entry));
        m_headHeight = m_pHeadView->heightForWidth(m_pHeadView->width() - 16) - 2;
        m_pHeadView->setGeometry(0, 0, 320, m_headHeight);
        m_pHeadView->setFixedSize(320, m_headHeight);
        m_pView->setGeometry(0, m_headHeight, 320, 196 - m_headHeight);
        m_pView->setFixedSize(320, 196 - m_headHeight);
    }
    free(entry);
    if (m_soundModel == 0) {
        m_voiceTimer.stop();
        m_voiceTimer.start(500, TRUE);
    }
}

/* Nothing is shown for an unknown language. */
void CExplainWnd::show(INT32 index, INT32 language)
{
    char name[256];
    memset(name, 0, sizeof(name));
    m_language = language;
    m_fontSize = 16;
    m_dwCurIndex = index;
    memset(name, 0, sizeof(name));
    switch (m_language) {
    case MUL_CHI_JPN:
        strcpy(name, "汉日词典");
        break;
    case MUL_JPN_CHI:
        strcpy(name, "日汉词典");
        m_bHasSound = TRUE;
        break;
    case MUL_CHI_KOR:
        strcpy(name, "汉韩词典");
        break;
    case MUL_KOR_CHI:
        strcpy(name, "韩汉词典");
        m_bHasSound = TRUE;
        break;
    case MUL_CHI_RUS:
        strcpy(name, "汉俄词典");
        break;
    case MUL_RUS_CHI:
        strcpy(name, "俄汉词典");
        m_bHasSound = TRUE;
        break;
    case MUL_CHI_FRE:
        strcpy(name, "汉法词典");
        break;
    case MUL_FRE_CHI:
        strcpy(name, "法汉词典");
        m_bHasSound = TRUE;
        break;
    case MUL_CHI_GER:
        strcpy(name, "汉德词典");
        break;
    case MUL_GER_CHI:
        strcpy(name, "德汉词典");
        m_bHasSound = TRUE;
        break;
    default:
        return;
    }
    ReadDictSetup();
    m_soundModel = m_options.i0;
    QFont font;
    font.setPointSize(m_fontSize);
    m_pHeadView->setFont(font);
    m_pView->setFont(font);
    setCaption(tr(name));
    showWordDetail();
    m_count = Mul_GetWordCount();
    QWidget::show();
}

void CExplainWnd::zoom()
{
    for (int i = 0; i < 3; i++) {
        if (m_fontSize == s_fontSizes[i]) {
            m_fontSize = s_fontSizes[(i + 1) % 3];
            break;
        }
    }
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    m_pHeadView->setFont(font);
    showWordDetail();
    SetFontSize();
    repaintTitleBar();
}

void CExplainWnd::OnBtnPageDownClick()
{
    if (m_dwCurIndex >= m_count - 1)
        return;
    m_dwCurIndex++;
    showWordDetail();
    repaintTitleBar();
}

void CExplainWnd::close()
{
    QWidget::close();
}

/* Left/PageUp/F9 and Right/PageDown/F10: the previous and next entry, F5
   speaks the word, Esc closes. */
bool CExplainWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        Global::hideInputMethod();
    } else if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_Escape:
            close();
            break;
        case Key_F5:
            if (m_bHasSound)
                OnBtnTrueVoiceClick();
            break;
        case Key_Left:
        case Key_PageUp:
        case Key_F9:
            OnBtnPageUpClick();
            break;
        case Key_Right:
        case Key_PageDown:
        case Key_F10:
            OnBtnPageDownClick();
            break;
        default:
            break;
        }
    }
    return NMQWidget::event(e);
}

void CExplainWnd::keyReleaseEvent(QKeyEvent *)
{
}

void CExplainWnd::paintEvent(QPaintEvent *)
{
}

void CExplainWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        OnBtnPageDownClick();
        break;
    case WindowDecorationInterface::ExtraB:
        OnBtnPageUpClick();
        break;
    case WindowDecorationInterface::ExtraD:
        switch (m_language) {
        case MUL_JPN_CHI:
        case MUL_KOR_CHI:
        case MUL_RUS_CHI:
        case MUL_FRE_CHI:
        case MUL_GER_CHI:
            OnBtnTrueVoiceClick();
            break;
        }
        break;
    default:
        break;
    }
}

void CExplainWnd::OnBtnPageUpClick()
{
    if (m_dwCurIndex == 0)
        return;
    m_dwCurIndex--;
    showWordDetail();
    repaintTitleBar();
}

/* Unused (vendor). */
void CExplainWnd::OnBtnZoominClick()
{
    zoom();
}

/* The next three do nothing (vendor). */
void CExplainWnd::OnBtnFollowClick()
{
}

void CExplainWnd::OnBtnRepeatClick()
{
}

void CExplainWnd::OnBtnTTSClick()
{
}

/* Reads text (GBK) aloud with the settings of the tts configuration. Unused
   (vendor). */
void CExplainWnd::procSound(char *text)
{
    TTSParam *param = (TTSParam *)malloc(sizeof(TTSParam));
    param->volume = 0;
    param->speed = 0;
    param->tone = 0;
    param->language = 0;
    param->role = 0;
    Config cfg(QString("tts"), Config::User);
    cfg.setGroup(QString("config"));
    param->volume = cfg.readNumEntry(QString("Volume"), 0);
    param->speed = cfg.readNumEntry(QString("VoiceSpeed"), 0);
    param->tone = cfg.readNumEntry(QString("VoiceTone"), 0);
    param->language = cfg.readNumEntry(QString("Language"), 2);
    param->role = cfg.readNumEntry(QString("Role"), 19);
    TTS_PlaySound(param, text);
    free(param);
}

CExplainWnd::CExplainWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : CBaseWnd(parent, name, f, hasTaskBar)
{
    m_picDir = QString(GetPicDir());
    SetCustomButtons(6);
    m_bHasSound = FALSE;
    m_headHeight = 32;
    m_pHeadView = new NMQTextView(this);
    m_pHeadView->setGeometry(0, 0, 320, m_headHeight);
    m_pHeadView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pHeadView->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pHeadView->setFrameStyle(QFrame::NoFrame);
    m_pHeadView->setFocusPolicy(NoFocus);
    m_pHeadView->clearSelection();
    m_pHeadView->setPageKeyEnabled(FALSE);
    m_pView = new NMQTextView(this);
    m_pView->setGeometry(0, m_headHeight, 320, 196 - m_headHeight);
    m_pView->setVScrollBarMode(QScrollView::Auto);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->clearSelection();
    m_pView->setPageKeyEnabled(FALSE);
    QPixmap pix(Dict_qembed_findData("/pics/np1000/dict/deco_attrsbanner_bg.png"));
    m_pBanner = new QLabel(this);
    m_pBanner->setGeometry(0, 196, pix.width(), pix.height());
    m_pBanner->setPixmap(pix);
#ifdef NOAH_HOST_RESIZE         /* follows the window's width */
    m_pBanner->setScaledContents(TRUE);
#endif
    m_pBanner->setFocusPolicy(ClickFocus);
    connect(&m_voiceTimer, SIGNAL(timeout()), this, SLOT(OnBtnTrueVoiceClick()));
    m_soundModel = 0;
    setFixedSize(320, 216);
    clearWFlags(WStyle_Minimize);
    move(-1, -1);
}

CExplainWnd::~CExplainWnd()
{
    if (m_pHeadView) {
        delete m_pHeadView;
        m_pHeadView = 0;
    }
    if (m_pView) {
        delete m_pView;
        m_pView = 0;
    }
    if (m_pBanner) {
        delete m_pBanner;
        m_pBanner = 0;
    }
}

QImage CExplainWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    path += QString("/pics/np1000/dict/");
    bool clicked = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_dwCurIndex < m_count - 1)
            path += QString(clicked ? "pgdn_clk.png" : "pgdn.png");
        else
            path += QString("pgdn_gry.png");
        break;
    case WindowDecorationInterface::ExtraB:
        if (m_dwCurIndex != 0)
            path += QString(clicked ? "pgup_clk.png" : "pgup.png");
        else
            path += QString("pgup_gry.png");
        break;
    case WindowDecorationInterface::ExtraC:
        path += QString("zoomin_gry.png");
        break;
    case WindowDecorationInterface::ExtraH:
        path += QString("save_gry.png" "save_clk.png");     /* sic: no such picture */
        break;
    case WindowDecorationInterface::ExtraD:
        switch (m_language) {
        case MUL_JPN_CHI:
        case MUL_KOR_CHI:
        case MUL_RUS_CHI:
        case MUL_FRE_CHI:
        case MUL_GER_CHI:
            path += QString(clicked ? "truevoice_clk.png" : "truevoice.png");
            break;
        default:
            path += QString("truevoice_gry.png");
            break;
        }
        break;
    default:
        break;
    }
    return QImage(Dict_qembed_findData(path.latin1()));
}

int CExplainWnd::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

int CExplainWnd::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

QString CExplainWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        return QObject::tr("Click to show next word.");
    case WindowDecorationInterface::ExtraB:
        return QObject::tr("Click to show previous word.");
    case WindowDecorationInterface::ExtraC:
        return QObject::tr("Click to zoom in/out.");
    case WindowDecorationInterface::ExtraD:
        return QObject::tr("Click to play human voice of the headword.");
    case WindowDecorationInterface::ExtraE:
        return QObject::tr("Click to play human voice repeatedly. You can follow the voice during the interval.");
    case WindowDecorationInterface::ExtraF:
        return QObject::tr("Click to play human voice repeatedly.");
    case WindowDecorationInterface::ExtraG:
        return QObject::tr("Click to play TTS voice of this screen.");
    case WindowDecorationInterface::ExtraH:
        return QObject::tr("Click to add the headword to wordbook.");
    default:
        return QString();
    }
}

void CExplainWnd::ReadDictSetup()
{
    CDictSetup *setup = new CDictSetup;
    m_options = *setup->GetOptions();       /* never freed (vendor) */
    delete setup;
}

void CExplainWnd::SetFontSize()
{
    CDictSetup *setup = new CDictSetup;
    E_DICTSETUP_FONTSIZE size;
    switch (m_fontSize) {
    case 12:
        size = FONTSIZE_SMALL;
        break;
    case 16:
        size = FONTSIZE_MEDIUM;
        break;
    case 24:
        size = FONTSIZE_LARGE;
        break;
    }
    setup->SetFontSize(size);
    delete setup;
}

void CExplainWnd::closeEvent(QCloseEvent *e)
{
    m_voiceTimer.stop();
    QWidget::closeEvent(e);
}

void CExplainWnd::repaintTitleBar()
{
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

/* Adds the entry to the Chinese word book. Unused (vendor): the button is
   grey. The ids have no names in dictquery.h. */
void CExplainWnd::OnBtnSaveClick()
{
    int dict;
    switch (m_language) {
    case MUL_CHI_JPN:
        dict = 47;
        break;
    case MUL_JPN_CHI:
        dict = DICT_MULTINATIONAL;
        break;
    case MUL_CHI_KOR:
        dict = 49;
        break;
    case MUL_KOR_CHI:
        dict = 48;
        break;
    case MUL_CHI_RUS:
        dict = 51;
        break;
    case MUL_RUS_CHI:
        dict = 50;
        break;
    case MUL_CHI_FRE:
        dict = 55;
        break;
    case MUL_FRE_CHI:
        dict = 54;
        break;
    case MUL_CHI_GER:
        dict = 53;
        break;
    case MUL_GER_CHI:
        dict = 52;
        break;
    }
    DictQueryClient::AddWordToNewWord(1, m_dwCurIndex, (E_NM_DICTNAME)dict);
}

/* Plays the entry's mp3. Vendor quirks: a short mp3 is played with 2000 bytes
   more than it has; the sound switch is opened each time and never closed. */
void CExplainWnd::OnBtnTrueVoiceClick()
{
    unsigned int len = 0x19000;
    char *buf = (char *)malloc(len);
    memset(buf, 0, len);
    if (Mul_GetSoundDataByIndex(m_dwCurIndex, &len, buf) == -1) {
        if (buf)
            free(buf);
        return;
    }
    StopMp3();
    len = len < 2000 ? len + 2000 : len;
    if (IsMp3OnIdle()) {
        int fd = open("/dev/jz-sw", O_RDONLY);
        if (fd) {
            ioctl(fd, 2);
            PlayMP3_Buf((unsigned char *)buf, len, 0, 9999, 0);
        }
    }
    if (buf)
        free(buf);
}
