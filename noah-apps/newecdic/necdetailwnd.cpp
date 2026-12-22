/*
 * necdetailwnd.cpp: NECDetailWnd (see necdetailwnd.h), the entry window:
 * the headword on top ("Head"), the entry text below ("Detail"), the footer
 * buttons for the entry's attributes (examples, phrases, derivatives or
 * word roots, compounds, synonyms, antonyms, discrimination, word building,
 * classification, the extension study list) and title-bar buttons. TTS
 * reads the entry page by page through AutoScreen; the recorded
 * pronunciation comes from libspeakword.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qtimer.h>
#include <qlayout.h>
#include <qpopupmenu.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "necdetailwnd.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#include "necsxdetailwnd.h"
#include "necpropertywnd.h"
#include "translatecanceler.h"
#include "captureword.h"
#include "dictengine.h"
#include "dictdataparser.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "studyengine.h"
#include "speakword.h"
#include "readafter.h"
#include "tts.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif

NECPropertyWnd *necPropertyWnd;
unsigned int totalNum;
unsigned int dwOffset;
bool isListWnd;
bool isSelect = TRUE;
int iFlag = -1;

/* The head of NEC_GetWordrootAttr's result: the word root's entry
   (packed; the rest unused here). */
struct NECWordrootAttr {
    char c0;
    unsigned int index;
} __attribute__((packed));

/* The headword as searched in the extension dictionary (isExtendExist) and
   its index there, for the extension study list. */
static QString s_extWord("");
/* The selected text (handleTextSelected) for the popup menu's actions. */
static QString s_selText;

static unsigned int s_cbIndex;

/* The setup's first option word: 0 plays the pronunciation when an entry
   opens from the list (initTextView). */
static int s_autoSound;

int NECDetailWnd::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

/* Copies the Latin letters and spaces of an entry's headword; GBK
   characters (two bytes) and other ASCII are skipped. */
void NECDetailWnd::GetSearchWord(char *out, char *in)
{
    while (*in != 0) {
        if ((*in >= 'A' && *in <= 'Z') || (*in >= 'a' && *in <= 'z') || *in == ' ')
            *out++ = *in++;
        else if ((unsigned char)*in >= 0x80)
            in += 2;
        else
            in++;
    }
}

NECDetailWnd::~NECDetailWnd()
{
    if (m_pBuf) {
        free(m_pBuf);
        m_pBuf = 0;
    }
    if (m_pAttr) {
        free(m_pAttr);
        m_pAttr = 0;
    }
}

/* Shows the headword and records its text height; returns the text
   unchanged (the font is not used). */
/* The part of the window above the footer. */
#ifdef NOAH_HOST_RESIZE
#define NEC_WIDTH width()
#define NEC_HEIGHT (height() - 20)
#else
#define NEC_WIDTH 320
#define NEC_HEIGHT 194
#endif

QString NECDetailWnd::markEllipsis(QString text, QFont)
{
    QString result(text);
    m_pHead->setText(result);
    m_headHeight = m_pHead->heightForWidth(m_pHead->width() - 16) - 2;
    return result;
}

void NECDetailWnd::procSoundPressed()
{
    if (m_bSound)
        SpeakwordByMp3Name(m_pBuf + 3793);
}

void NECDetailWnd::procTtsPressed()
{
#ifdef NOAH_HOST_PORT       /* host builds: no speech engine */
    noahNotSupported();
    return;
#endif
    if (TTS_GetCurrentState() == 1)
        stopTTS();
    else
        testAutoScreen();
}

/* Plays the recorded pronunciation repeatedly; the setup's mode picks the
   count (mode 0: endless). */
void NECDetailWnd::procRepeatPressed()
{
    if (!m_bSound)
        return;
    CDictSetup setup;
    CDictSetup::Options *opt = setup.GetOptions();
    int repeat = opt->repeat;
    int count;
    switch (opt->soundMode) {
    case 0:
        count = -1;
        break;
    case 1:
        count = 1;
        break;
    case 2:
        count = 2;
        break;
    case 3:
        count = 3;
        break;
    case 4:
        count = 4;
        break;
    case 5:
        count = 5;
        break;
    default:
        count = -1;
        break;
    }
    SpeakwordSetRepeat(repeat);
    SpeakwordRepeatByMp3Name(m_pBuf + 3793, count);
}

void NECDetailWnd::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
    m_pDetail->clearSelection();
}

void NECDetailWnd::procSelTextCapture()
{
    captureWord(s_selText, m_pSel->rect, m_pSel->pos);
}

void NECDetailWnd::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                      NMQTextView::TextSelectionMethod method)
{
    stopTTS();
    SpeakwordStop();
    s_selText = "";
    if (method == NMQTextView::SelectByTap) {
        CaptureWord dlg(text, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
        m_pHead->clearSelection();
        m_pDetail->clearSelection();
    } else {
        s_selText = text;
        m_pSel->rect = rect;
        m_pSel->pos = pos;
        m_pSel->menu->popup(pos, 0);
    }
}

/* qApp's aboutToQuit(). */
void NECDetailWnd::procUninitSound()
{
    qDebug("uninit sound");
    TTS_Uninit();
    Speakword_Final();
    NEC_DictFinal();
}

void NECDetailWnd::procSelTextTranslate()
{
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

void NECDetailWnd::testAutoScreen()
{
    puts(" **************** testAutoScreen ");
    m_pAutoScreen->procScrollScreen(m_pDetail, this);
}

/* With isSelect FALSE (a word root's entry is shown) the close goes back
   to the saved entry instead. Opened from an attribute list (isListWnd)
   the window hides and the list shows again. */
void NECDetailWnd::closeEvent(QCloseEvent *e)
{
    stopTTS();
    m_pCanceler->m_bReported = TRUE;
    if (!isSelect) {
        m_index = m_savedIndex;
        initTextView();
        isSelect = TRUE;
    } else if (isListWnd) {
        g_isListWndFlag = FALSE;
        hide();
#ifdef NOAH_HOST_RESIZE
        noahShowPage(necPropertyWnd);
#else
        necPropertyWnd->showMaximized();
#endif
    } else {
        isEntryByList = TRUE;
        g_isListWndFlag = TRUE;
        g_isAddEngineFlag = FALSE;
        QWidget::closeEvent(e);
    }
}

/* Reads text aloud: with withHead the visible headword first. */
void NECDetailWnd::tts(QString text, bool withHead)
{
    QString s("");
    if (withHead)
        s = m_pHead->visibleText();
    s += text;
    TTSParam param;
    param.volume = 0;
    param.speed = 0;
    param.tone = 0;
    param.language = 0;
    param.role = 0;
    Config cfg(QString("tts"), Config::User);
    cfg.setGroup(QString("config"));
    param.volume = cfg.readNumEntry(QString("Volume"), 0);
    param.speed = cfg.readNumEntry(QString("VoiceSpeed"), 0);
    param.tone = cfg.readNumEntry(QString("VoiceTone"), 0);
    param.language = cfg.readNumEntry(QString("Language"), 2);
    param.role = cfg.readNumEntry(QString("Role"), 19);
    TTS_PlaySound(&param, s.local8Bit().data());
}

/* Enables the footer buttons the entry has attributes for. Derivatives and
   word roots share a place: the derivatives button shows when the entry
   has derivatives, else the (possibly disabled) word roots button. */
void NECDetailWnd::initButtonPic()
{
    m_pBtn1->setEnabled(m_pAttr->hasExample);
    m_pBtn3->setEnabled(m_pAttr->hasPhrase);
    m_pBtn5->setEnabled(m_pAttr->hasDerivative);
    if (m_pAttr->hasDerivative == 1) {
        m_pBtn5->show();
        m_pBtn6->hide();
        m_pBtn5->setEnabled(TRUE);
    } else if (m_pAttr->hasWordroot == 1) {
        m_pBtn6->show();
        m_pBtn5->hide();
        m_pBtn6->setEnabled(TRUE);
    } else {
        m_pBtn6->show();
        m_pBtn5->hide();
        m_pBtn6->setEnabled(FALSE);
    }
    m_pBtn14->setEnabled(m_pAttr->hasCompound);
    m_pBtn15->setEnabled(m_pAttr->hasSynonym);
    /* the antonym offset, not the flag (vendor) */
    m_pBtn16->setEnabled(m_pAttr->antonym != 0);
    m_pBtn17->setEnabled(m_pAttr->hasDiscrimination);
    m_pBtn18->setEnabled(m_pAttr->hasWordBuilding);
    m_pBtn7->setEnabled(m_pAttr->hasClassification);
    m_bExtend = isExtendExist();
    m_pBtn8->setEnabled(m_bExtend);
}

void NECDetailWnd::Tts(const char *text)
{
    TTSParam param;
    param.volume = 0;
    param.speed = 0;
    param.tone = 0;
    param.language = 0;
    param.role = 0;
    Config cfg(QString("tts"), Config::User);
    cfg.setGroup(QString("config"));
    param.volume = cfg.readNumEntry(QString("Volume"), 0);
    param.speed = cfg.readNumEntry(QString("VoiceSpeed"), 0);
    param.tone = cfg.readNumEntry(QString("VoiceTone"), 0);
    param.language = cfg.readNumEntry(QString("Language"), 2);
    param.role = cfg.readNumEntry(QString("Role"), 19);
    TTS_PlaySound(&param, text);
}

void NECDetailWnd::procSelTextSouci()
{
    DictQueryClient::Query(s_selText, DICT_SOUCI);
}

void NECDetailWnd::procSelTextTTS()
{
#ifdef NOAH_HOST_PORT
    noahNotSupported();
    return;
#endif
    Tts(QTextCodec::codecForName("gbk")->fromUnicode(s_selText).data());
}

/* Is the headword in the 诺亚词霸 (English) extension dictionary? Sets
   s_extWord and s_cbIndex. */
bool NECDetailWnd::isExtendExist()
{
    char word[120];
    memset(word, 0, 120);
    GetSearchWord(word, m_pBuf);
    s_extWord = QString(word);
    if (!CBInit("/mnt/UsrDisk/辞典/诺亚词霸/诺亚词霸（英）.bin"))
        return FALSE;
    if (CBSearchWordIndexByEnter(word, &s_cbIndex) != 1) {
        puts("=========KSSearchDict::g_CB_ptGlobalVar->inputWord.notfind()");
        return FALSE;
    }
    return TRUE;
}

void NECDetailWnd::procTranslate()
{
    stopTTS();
    SpeakwordStop();
    DictQueryClient::Query(s_selText, DICT_TRANSLATE);
}

void NECDetailWnd::procSelTextSouju()
{
    DictQueryClient::Query(s_selText, DICT_SOUJU);
}

/* TTSPlayer: AutoScreen hands over each page. */
void NECDetailWnd::playTTS(QString text, bool withHead)
{
    tts(text, withHead);
}

/* Zoom: the next font size (12, 16, 24, 12, ...), saved in the setup. */
void NECDetailWnd::magButtonClicked()
{
    CDictSetup setup;
    E_DICTSETUP_FONTSIZE size;      /* not set for another m_fontSize (vendor) */
#ifndef __mips__
    size = FONTSIZE_SMALL;
#endif
    if (m_fontSize == 12) {
        size = FONTSIZE_MEDIUM;
        m_fontSize = 16;
        m_fontIndex = 1;
    } else if (m_fontSize == 16) {
        size = FONTSIZE_LARGE;
        m_fontSize = 24;
        m_fontIndex = 2;
    } else if (m_fontSize == 24) {
        size = FONTSIZE_SMALL;
        m_fontSize = 12;
        m_fontIndex = 0;
    }
    setup.SetFontSize(size);
    QFont font(g_necFontFamily, m_fontSize, 50, FALSE);
    m_pHead->setFont(font);
    QString head = markEllipsis(m_pParser->ParseHeadword(m_pBuf), font);
    m_pHead->setGeometry(0, 0, NEC_WIDTH, m_headHeight);
    m_pHead->setFixedSize(NEC_WIDTH, m_headHeight);
    m_pDetail->setGeometry(0, m_headHeight, NEC_WIDTH, NEC_HEIGHT - m_headHeight);
    m_pDetail->setFixedSize(NEC_WIDTH, NEC_HEIGHT - m_headHeight);
    m_pHead->setUpdatesEnabled(FALSE);
    m_pDetail->setUpdatesEnabled(FALSE);
    m_pDetail->setFont(font);
    m_pHead->setFont(font);
    char color[7] = "000000";
    sprintf(color, "%06x", 0xff7319);
    m_pHead->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(head));
    m_pParser->m_parts &= ~1;
    m_pParser->m_fontSize = m_fontSize;
    m_pDetail->setText(m_pParser->Parse(m_pBuf));
}

void NECDetailWnd::InitConstructData()
{
    m_bSound = FALSE;
    m_index = 0;
    m_pAttr = 0;
    setCaption(tr("Newec"));
    clearWFlags(WStyle_Minimize);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
}

/* The entry view's example images: example id of the entry's examples. */
void NECDetailWnd::ImageClicked(unsigned int id)
{
    SpeakwordStop();
    iFlag = -1;
    dwOffset = m_pAttr->example;
    NECSXDetailWnd *w = new NECSXDetailWnd(this, "AttText", WType_TopLevel | WStyle_Dialog, FALSE);
    w->setCaption(tr("Examples"));
    w->m_example = id;
    w->initTextView();
    w->show();
}

/* Read-after: the pronunciation, then the user's recording. */
void NECDetailWnd::procFollowPressed()
{
    if (m_bSound)
        m_pReadAfter->readWord(QTextCodec::codecForName("gbk")->toUnicode(m_pBuf + 3793));
}

QString NECDetailWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("下一个");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("上一个");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("缩放");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = tr("保存到生词库");
        break;
    case WindowDecorationInterface::ExtraE:
        tip = tr("跟读");
        break;
    case WindowDecorationInterface::ExtraF:
        tip = tr("复读");
        break;
    case WindowDecorationInterface::ExtraG:
        tip = tr("TTS");
        break;
    case WindowDecorationInterface::ExtraH:
        tip = tr("发音");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

/* Previous entry (down to entry 1). */
void NECDetailWnd::lastButtonClicked()
{
    if (m_index == 1)
        return;
    memset(m_pAttr, 0, 50);
    memset(m_pBuf, 0, 3853);
    m_index--;
    qDebug("=====%d=======\n", m_index);
    if (!isListWnd)
        m_savedIndex = m_index;
    if (!g_isAddEngineFlag) {
        if ((unsigned int)m_index < totalNum)
            NEC_GetEntryByIndex(m_index, m_pBuf);
        else if ((unsigned int)m_index < NEC_GetDuplicatedEntryCount() + totalNum)
            NEC_GetDuplicatedEntryByIndex(m_index, m_pBuf);
    } else {
        NEC_GetEntryByIndex_Add(m_index, m_pBuf);
    }
    QString unused = m_pParser->ParseHeadword(m_pBuf);  /* never used (vendor) */
    if (m_bSpeakword)
        m_bSound = SpeakwordExistsByMp3Name(m_pBuf + 3793);
    *m_pAttr = *(NECAttr *)(m_pBuf + 83);
    m_bReadSetup = FALSE;
    initTextView();
}

/* Next entry (up to totalNum, the first duplicated entry). */
void NECDetailWnd::nextButtonClicked()
{
    if (m_index != (int)totalNum) {
        m_index++;
        memset(m_pAttr, 0, 50);
        memset(m_pBuf, 0, 3853);
        if (!g_isAddEngineFlag) {
            if ((unsigned int)m_index < totalNum)
                NEC_GetEntryByIndex(m_index, m_pBuf);
            else if ((unsigned int)m_index < NEC_GetDuplicatedEntryCount() + totalNum)
                NEC_GetDuplicatedEntryByIndex(m_index, m_pBuf);
        } else {
            NEC_GetEntryByIndex_Add(m_index, m_pBuf);
        }
        if (!isListWnd)
            m_savedIndex = m_index;
        QString unused = m_pParser->ParseHeadword(m_pBuf);  /* never used (vendor) */
        if (m_bSpeakword)
            m_bSound = SpeakwordExistsByMp3Name(m_pBuf + 3793);
        *m_pAttr = *(NECAttr *)(m_pBuf + 83);
        m_bReadSetup = FALSE;
        initTextView();
    }
}

/* Shows entry m_index: the headword (sized by markEllipsis) and the entry
   text, the footer buttons, the history record (opened from the desktop)
   and the automatic pronunciation. */
void NECDetailWnd::initTextView()
{
    if (m_bReadSetup) {
        CDictSetup setup;
        E_DICTSETUP_FONTSIZE size = setup.GetFontSize();
        s_autoSound = setup.GetOptions()->i0;
        if (size == FONTSIZE_SMALL) {
            m_fontSize = 12;
            m_fontIndex = 0;
        } else if (size == FONTSIZE_MEDIUM) {
            m_fontSize = 16;
            m_fontIndex = 1;
        } else if (size == FONTSIZE_LARGE) {
            m_fontSize = 24;
            m_fontIndex = 2;
        }
    }
    m_bReadSetup = TRUE;
    QFont font(g_necFontFamily, m_fontSize, 50, FALSE);
    memset(m_pBuf, 0, 3853);
    memset(m_pAttr, 0, 50);
    qDebug("*******%d********", m_index);
    if (!g_isAddEngineFlag) {
        if ((unsigned int)m_index < totalNum)
            NEC_GetEntryByIndex(m_index, m_pBuf);
        else if ((unsigned int)m_index < NEC_GetDuplicatedEntryCount() + totalNum)
            NEC_GetDuplicatedEntryByIndex(m_index, m_pBuf);
    } else {
        NEC_GetEntryByIndex_Add(m_index, m_pBuf);
    }
    if (isEntryByDesktop && !isListWnd && !g_isAddEngineFlag) {
        HR_Init((NEC_opiepath + "/Settings/" + "HistoryRecord.bin").ascii());
        HRWord w;
        w.dict = DICT_NEC;
        w.index = m_index;
        HRAddAWord(&w);
        HR_UnInit();
    }
    if (m_bSpeakword)
        m_bSound = SpeakwordExistsByMp3Name(m_pBuf + 3793);
    m_pHead->setFont(font);
    QString head = markEllipsis(m_pParser->ParseHeadword(m_pBuf), font);
    m_pHead->setGeometry(0, 0, NEC_WIDTH, m_headHeight);
    m_pHead->setFixedSize(NEC_WIDTH, m_headHeight);
    m_pDetail->setGeometry(0, m_headHeight, NEC_WIDTH, NEC_HEIGHT - m_headHeight);
    m_pDetail->setFixedSize(NEC_WIDTH, NEC_HEIGHT - m_headHeight);
    m_pHead->setUpdatesEnabled(FALSE);
    m_pDetail->setUpdatesEnabled(FALSE);
    m_pDetail->setFont(font);
    m_pDetail->verticalScrollBar()->setLineStep(m_fontSize + 4);
    *m_pAttr = *(NECAttr *)(m_pBuf + 83);
    initButtonPic();
    char color[7] = "000000";
    sprintf(color, "%06x", 0xff7319);
    m_pHead->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(head));
    m_pParser->m_parts &= ~1;
    m_pParser->m_fontSize = m_fontSize;
    m_pDetail->setText(m_pParser->Parse(m_pBuf));
    if (isEntryByList && s_autoSound == 0) {
        m_pSel->timer->stop();
        m_pSel->timer->start(500, TRUE);
    }
}

/* The title-bar button pictures: pressed (state 3) or normal; grey when
   the button has nothing to do (first/last entry, second dictionary, no
   recorded pronunciation, no TTS). */
QImage NECDetailWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    if ((state & 1) && (state & 2)) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if ((unsigned int)m_index == totalNum)
                path += QString("/pics/np1000/dict/pgdn_gry.png");
            else
                path += QString("/pics/np1000/dict/pgdn_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (m_index == 1)
                path += QString("/pics/np1000/dict/pgup_gry.png");
            else
                path += QString("/pics/np1000/dict/pgup_clk.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize != 24)
                path += QString("/pics/np1000/dict/zoomin_clk.png");
            else
                path += QString("/pics/np1000/dict/zoomout_clk.png");
            break;
        case WindowDecorationInterface::ExtraD:
            if (!g_isAddEngineFlag)
                path += QString("/pics/np1000/dict/save_clk.png");
            else
                path += QString("/pics/np1000/dict/save_gry.png");
            break;
        case WindowDecorationInterface::ExtraE:
            if (m_bSound)
                path += QString("/pics/np1000/dict/follow_clk.png");
            else
                path += QString("/pics/np1000/dict/follow_gry.png");
            break;
        case WindowDecorationInterface::ExtraF:
            if (m_bSound)
                path += QString("/pics/np1000/dict/repeat_clk.png");
            else
                path += QString("/pics/np1000/dict/repeat_gry.png");
            break;
        case WindowDecorationInterface::ExtraG:
            if (m_bTts)
                path += QString("/pics/np1000/dict/tts_clk.png");
            else
                path += QString("/pics/np1000/dict/tts_gry.png");
            break;
        case WindowDecorationInterface::ExtraH:
            if (m_bSound)
                path += QString("/pics/np1000/dict/truevoice_clk.png");
            else
                path += QString("/pics/np1000/dict/truevoice_gry.png");
            break;
        default:
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if ((unsigned int)m_index == totalNum)
                path += QString("/pics/np1000/dict/pgdn_gry.png");
            else
                path += QString("/pics/np1000/dict/pgdn.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (m_index == 1)
                path += QString("/pics/np1000/dict/pgup_gry.png");
            else
                path += QString("/pics/np1000/dict/pgup.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize != 24)
                path += QString("/pics/np1000/dict/zoomin.png");
            else
                path += QString("/pics/np1000/dict/zoomout.png");
            break;
        case WindowDecorationInterface::ExtraD:
            if (!g_isAddEngineFlag)
                path += QString("/pics/np1000/dict/save.png");
            else
                path += QString("/pics/np1000/dict/save_gry.png");
            break;
        case WindowDecorationInterface::ExtraE:
            if (m_bSound)
                path += QString("/pics/np1000/dict/follow.png");
            else
                path += QString("/pics/np1000/dict/follow_gry.png");
            break;
        case WindowDecorationInterface::ExtraF:
            if (m_bSound)
                path += QString("/pics/np1000/dict/repeat.png");
            else
                path += QString("/pics/np1000/dict/repeat_gry.png");
            break;
        case WindowDecorationInterface::ExtraG:
            if (m_bTts)
                path += QString("/pics/np1000/dict/tts.png");
            else
                path += QString("/pics/np1000/dict/tts_gry.png");
            break;
        case WindowDecorationInterface::ExtraH:
            if (m_bSound)
                path += QString("/pics/np1000/dict/truevoice.png");
            else
                path += QString("/pics/np1000/dict/truevoice_gry.png");
            break;
        default:
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

/* The extension button: the study list of the headword. */
void NECDetailWnd::extendStardy()
{
    if (m_pWordList) {
        delete m_pWordList;
        m_pWordList = 0;
    }
    m_pWordList = new StudyWordList(s_extWord, s_cbIndex, this, "searchWordList",
                                    WType_TopLevel | WStyle_Dialog, FALSE);
#ifdef NOAH_HOST_RESIZE
    noahShowPage(m_pWordList);
#else
    m_pWordList->showMaximized();
#endif
}

void NECDetailWnd::procButtonClicked(E_ButtonFlag flag, E_ButtonClickState)
{
    /* the second dictionary's entries: only the extension list */
    if (g_isAddEngineFlag && flag != BTN_EXTEND)
        return;
    isEntryByList = TRUE;
    stopTTS();
    switch (flag) {
    case BTN_EXAMPLE: {
        iFlag = 0;
        dwOffset = m_pAttr->example;
        NECSXDetailWnd *w = new NECSXDetailWnd(this, "AttText", WType_TopLevel | WStyle_Dialog, FALSE);
        w->setCaption(tr("Examples"));
        w->initTextView();
        w->show();
        break;
    }
    case BTN_PHRASE:
        iFlag = 1;
        dwOffset = m_pAttr->phrase;
        necPropertyWnd = new NECPropertyWnd(this, "AttList", WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
        necPropertyWnd->setCaption(tr("Phrase"));
#ifdef NOAH_HOST_RESIZE
        noahShowPage(necPropertyWnd);
#else
        necPropertyWnd->showMaximized();
#endif
        break;
    case BTN_DERIVATIVE:
        iFlag = 2;
        dwOffset = m_pAttr->derivative;
        necPropertyWnd = new NECPropertyWnd(this, "AttList", WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
        necPropertyWnd->setCaption(tr("Derivatives"));
#ifdef NOAH_HOST_RESIZE
        noahShowPage(necPropertyWnd);
#else
        necPropertyWnd->showMaximized();
#endif
        break;
    case BTN_WORDROOT: {
        /* the word root's own entry, in this window; closing comes back
           (isSelect) */
        iFlag = 3;
        isSelect = FALSE;
        isListWnd = TRUE;
        dwOffset = m_pAttr->wordroot;
        char *buf = (char *)malloc(513);
        memset(buf, 0, 513);
        NEC_GetWordrootAttr(dwOffset, buf);
        m_index = ((NECWordrootAttr *)buf)->index + 1;
        qDebug("*****%d******\n", m_index);
        initTextView();
        /* repaint the title bar strip (its buttons) */
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
        free(buf);
        isListWnd = FALSE;
        break;
    }
    case BTN_COMPOUND:
        iFlag = 4;
        dwOffset = m_pAttr->compound;
        necPropertyWnd = new NECPropertyWnd(this, "AttList", WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
        necPropertyWnd->setCaption(tr("Compound"));
#ifdef NOAH_HOST_RESIZE
        noahShowPage(necPropertyWnd);
#else
        necPropertyWnd->showMaximized();
#endif
        break;
    case BTN_SYNONYM:
        iFlag = 5;
        dwOffset = m_pAttr->synonym;
        necPropertyWnd = new NECPropertyWnd(this, "AttList", WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
        necPropertyWnd->setCaption(tr("Synonym"));
#ifdef NOAH_HOST_RESIZE
        noahShowPage(necPropertyWnd);
#else
        necPropertyWnd->showMaximized();
#endif
        break;
    case BTN_ANTONYM:
        iFlag = 6;
        dwOffset = m_pAttr->antonym;
        necPropertyWnd = new NECPropertyWnd(this, "AttList", WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
        necPropertyWnd->setCaption(tr("Antonym"));
#ifdef NOAH_HOST_RESIZE
        noahShowPage(necPropertyWnd);
#else
        necPropertyWnd->showMaximized();
#endif
        break;
    case BTN_DISCRIMINATION: {
        iFlag = 7;
        dwOffset = m_pAttr->discrimination;
        NECSXDetailWnd *w = new NECSXDetailWnd(this, "AttText", WType_TopLevel | WStyle_Dialog, FALSE);
        w->setCaption(tr("Discrimination"));
        w->initTextView();
        w->show();
        break;
    }
    case BTN_WORDBUILDING:
        iFlag = 8;
        dwOffset = m_pAttr->wordBuilding;
        necPropertyWnd = new NECPropertyWnd(this, "AttList", WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
        necPropertyWnd->setCaption(tr("WordBuilding"));
#ifdef NOAH_HOST_RESIZE
        noahShowPage(necPropertyWnd);
#else
        necPropertyWnd->showMaximized();
#endif
        break;
    case BTN_CLASSIFICATION: {
        iFlag = 9;
        dwOffset = m_pAttr->classification;
        NECSXDetailWnd *w = new NECSXDetailWnd(this, "AttText", WType_TopLevel | WStyle_Dialog, FALSE);
        w->setCaption(tr("Classification"));
        w->initTextView();
        w->show();
        break;
    }
    case BTN_EXTEND:
        extendStardy();
        break;
    default:
        break;
    }
}

/* The title-bar buttons. The wordbook gets the entry index; a duplicated
   entry (from totalNum on) is added by its headword's main entry. */
void NECDetailWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    SpeakwordStop();
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        stopTTS();
        nextButtonClicked();
        break;
    case WindowDecorationInterface::ExtraB:
        stopTTS();
        lastButtonClicked();
        break;
    case WindowDecorationInterface::ExtraC:
        stopTTS();
        magButtonClicked();
        break;
    case WindowDecorationInterface::ExtraD:
        stopTTS();
        if (!g_isAddEngineFlag) {
            if ((unsigned int)m_index < totalNum)
                DictQueryClient::AddWordToNewWord(0, m_index, DICT_NEC);
            else if ((unsigned int)m_index < NEC_GetDuplicatedEntryCount() + totalNum)
                DictQueryClient::AddWordToNewWord(0, NEC_GetEntryIndexByHeadword(m_pBuf, 0), DICT_NEC);
        }
        break;
    case WindowDecorationInterface::ExtraE:
        procFollowPressed();
        break;
    case WindowDecorationInterface::ExtraF:
        stopTTS();
        procRepeatPressed();
        break;
    case WindowDecorationInterface::ExtraG:
        if (m_bTts)
            procTtsPressed();
        break;
    case WindowDecorationInterface::ExtraH:
        stopTTS();
        procSoundPressed();
        break;
    default:
        break;
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void NECDetailWnd::stopTTS()
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
}

NECDetailWnd::NECDetailWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pAttr(0), m_pBuf(0), m_pAutoScreen(0),
      m_pWordList(0)
{
    InitConstructData();
    m_pCanceler = new TranslateCanceler(this);
    m_pSel = new NECDetailSel;
    m_pSel->timer = new QTimer(this);
    connect(m_pSel->timer, SIGNAL(timeout()), this, SLOT(procSoundPressed()));
    setFixedSize(320, 214);
    m_bReadSetup = TRUE;
    if (!g_isAddEngineFlag)
        totalNum = NEC_GetEntryCount();
    else
        totalNum = NEC_GetEntryCount_Add();
    /* never used (vendor) */
    m_pLayout = new QGridLayout(this, 3, 1, 0, -1, 0);
    m_pReadAfter = new ReadAfter(this, 0, TRUE, 0);
    m_pReadAfter->setMode(MODE_2);

    m_pHead = new NMQTextView(this, "Head");
    m_pHead->setGeometry(0, 0, 320, 26);
    m_pHead->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setFrameStyle(QFrame::NoFrame);
    m_pHead->setFocusPolicy(QWidget::NoFocus);
    m_pHead->setTextFormat(Qt::RichText);
    m_pHead->viewport()->installEventFilter(m_pCanceler);

    m_pDetail = new NMQTextView(this, "Detail");
    m_pDetail->setGeometry(0, 26, 320, 168);
    m_pDetail->setFixedSize(320, 168);
    m_pDetail->setFrameStyle(QFrame::NoFrame);
    m_pDetail->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pDetail->setTextFormat(Qt::RichText);
    m_pDetail->setPageKeyEnabled(FALSE);
    m_pDetail->viewport()->installEventFilter(m_pCanceler);

    if (Speakword_Init("/mnt/UsrDisk/") == 0) {
        m_bSpeakword = FALSE;
        qDebug("******************WARNING:Speakword_Init failed\n");
    } else {
        m_bSpeakword = TRUE;
        qDebug("******************WARNING:Speakword_Init seccess\n");
    }
    if (TTS_Init((NEC_opiepath + "/data/tts/" + "Resource.dat").ascii()) == 0) {
        m_bTts = TRUE;
        qDebug("******************WARNING:Tts_Init seccess\n");
    } else {
        m_bTts = FALSE;
        qDebug("******************WARNING:Tts_Init failed\n");
    }
    m_pAutoScreen = new AutoScreen;
    m_pSel->menu = new QPopupMenu(this, 0);
    m_pSel->menu->insertItem(tr("Cature Word"), this, SLOT(procSelTextCapture()));
    m_pSel->menu->insertItem(tr("TTS发音"), this, SLOT(procSelTextTTS()));
    m_pSel->menu->insertItem(tr("Translate"), this, SLOT(procSelTextTranslate()));
    m_pSel->menu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    m_pSel->menu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    connect(m_pDetail, SIGNAL(imageClicked(unsigned int)), this, SLOT(ImageClicked(unsigned int)));
    connect(m_pHead, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    connect(m_pDetail, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(procUninitSound()));
    m_bExtend = FALSE;
    if (m_pBuf) {
        free(m_pBuf);
        m_pBuf = 0;
    }
    if (m_pAttr) {
        free(m_pAttr);
        m_pAttr = 0;
    }
    m_pBuf = (char *)malloc(3853);
    m_pAttr = (NECAttr *)malloc(50);
    m_pParser = ParseFactory::Produce(DICT_NEC);

    m_pFooter = new NMWndFooter(this, 0, 0);
    m_pFooter->setAlignment(Qt::AlignLeft);
    m_pFooter->setGeometry(0, 194, 320, 20);
    m_pFooter->setFixedSize(320, 20);
    m_pBtn8 = new NMIcon3Button(m_pFooter, BTN_EXTEND, 0, 0);
    connect(m_pBtn8, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtn8);
    m_pBtn7 = new NMIcon3Button(m_pFooter, BTN_CLASSIFICATION, 0, 0);
    connect(m_pBtn7, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtn7);
    m_pBtn18 = new NMIcon3Button(m_pFooter, BTN_WORDBUILDING, 0, 0);
    connect(m_pBtn18, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtn18);
    m_pBtn17 = new NMIcon3Button(m_pFooter, BTN_DISCRIMINATION, 0, 0);
    connect(m_pBtn17, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtn17);
    m_pBtn16 = new NMIcon3Button(m_pFooter, BTN_ANTONYM, 0, 0);
    connect(m_pBtn16, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtn16);
    m_pBtn15 = new NMIcon3Button(m_pFooter, BTN_SYNONYM, 0, 0);
    connect(m_pBtn15, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtn15);
    m_pBtn14 = new NMIcon3Button(m_pFooter, BTN_COMPOUND, 0, 0);
    connect(m_pBtn14, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtn14);
    /* derivatives and word roots share a place (initButtonPic) */
    m_pBtn6 = new NMIcon3Button(m_pFooter, BTN_WORDROOT, 0, 0);
    m_pFooter->addButton(m_pBtn6);
    connect(m_pBtn6, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pBtn5 = new NMIcon3Button(m_pFooter, BTN_DERIVATIVE, 0, 0);
    m_pFooter->addButton(m_pBtn5);
    m_pBtn5->hide();
    connect(m_pBtn5, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pBtn3 = new NMIcon3Button(m_pFooter, BTN_PHRASE, 0, 0);
    connect(m_pBtn3, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtn3);
    m_pBtn1 = new NMIcon3Button(m_pFooter, BTN_EXAMPLE, 0, 0);
    connect(m_pBtn1, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtn1);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    SetCustomButtons(8);
#ifdef NOAH_HOST_RESIZE
    (new NoahPage(this))->add(m_pFooter, 0, NoahPage::End - 20, NoahPage::End, NoahPage::End);
#endif
}

/* Keys: Esc closes, Enter searches the headword in 搜词 (souci), Left/
   PageUp/F9 and Right/PageDown/F10 step through the entries, F5 plays the
   pronunciation. The window-deactivate event takes the same path and reads
   its key field as well (vendor). */
bool NECDetailWnd::event(QEvent *e)
{
#ifdef NOAH_HOST_RESIZE
    if (e->type() == QEvent::Resize) {
        m_pHead->setFixedSize(NEC_WIDTH, m_pHead->height());
        m_headHeight = m_pHead->heightForWidth(NEC_WIDTH - 16) - 2;
        m_pHead->setFixedSize(NEC_WIDTH, m_headHeight);
        m_pDetail->setFixedSize(NEC_WIDTH, NEC_HEIGHT - m_headHeight);
        m_pDetail->move(0, m_headHeight);
        return NMQWidget::event(e);
    }
#endif
    if (e->type() == QEvent::Accel || e->type() == QEvent::WindowDeactivate) {
        stopTTS();
        SpeakwordStop();
#ifdef NOAH_HOST_PORT       /* host builds: only a key event has a key */
        if (e->type() == QEvent::Accel)
#endif
        switch (((QKeyEvent *)e)->key()) {
        case Key_Left:
        case Key_F9:
            lastButtonClicked();
            break;
        case Key_Right:
        case Key_F10:
            nextButtonClicked();
            break;
        case Key_Prior:
            lastButtonClicked();
            break;
        case Key_Next:
            nextButtonClicked();
            break;
        case Key_F5:
            if (m_bSound)
                procSoundPressed();
            break;
        case Key_Enter: {
            isEntryByList = TRUE;
            char word[255] = "";
            if (!g_isAddEngineFlag) {
                if (NEC_GetHeadwordByIndex(m_index, 255, word)) {
                    QString hw = m_pParser->ParseHeadword(word);
                    QString w = m_pParser->StripHeadword(hw);
                    if (DictQueryClient::Query(w, DICT_SOUCI))
                        puts("====leon====Search all failed.====");
                }
            } else {
                QString hw = m_pParser->ParseHeadword(m_pBuf);
                QString w = m_pParser->StripHeadword(hw);
                if (DictQueryClient::Query(w, DICT_SOUCI))
                    puts("====leon====Search all failed.====");
            }
            break;
        }
        case Key_Escape:
            close(FALSE);
            break;
        }
        /* repaint the title bar strip (its buttons) */
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    }
    return NMQWidget::event(e);
}

