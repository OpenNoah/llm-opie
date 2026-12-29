/*
 * nm_wnd_ee_detail.cpp: NM_WND_EE_Detail (see nm_wnd_ee_detail.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qtimer.h>
#include <qimage.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "nm_wnd_ee_detail.h"
#include "initthreads.h"
/* the second TranslateCanceler revision: see translatecanceler_v2.h */
#include "translatecanceler_v2.h"
#include "nmwndfooter.h"
#include "nmmessagedialog.h"
#include "engengparser.h"
#include "captureword.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "speakword.h"
#include "readafter.h"
#include "tts.h"

struct DetailPrivate {
    NMWndFooter *footer;        /* +0x00 */
    NMQTextView *detail;        /* +0x04 the entry */
    NMQTextView *head;          /* +0x08 the headword */
    bool b00c;                  /* +0x0c not used */
    int fontSize;               /* +0x10 12, 16 or 24 */
    T_WndFlag flag;             /* +0x14 */
    bool first;                 /* +0x18 the first entry */
    bool last;                  /* +0x19 the last entry */
    bool hasSound;              /* +0x1a there is a pronunciation; never TRUE (vendor) */
    bool speakInited;           /* +0x1b not used */
    int lastIndex;              /* +0x1c the entry shown (autoSound) */
    bool canSpeak;              /* +0x20 not used */
    TTSInitThread ttsThread;    /* +0x24 */
    TranslateCanceler *canceler;        /* +0x50 */
    ReadAfter *readAfter;       /* +0x54 */
    int i058;                   /* +0x58 not used */
    QPopupMenu *menu;           /* +0x5c for a selected text; not initialised */
    QString selText;            /* +0x60 the selection */
    QRect selRect;              /* +0x64 */
    QPoint selPos;              /* +0x74 */
    bool canTts;                /* +0x7c libTTS is ready */
    AutoScreen *autoScreen;     /* +0x80 */

    DetailPrivate()
        : b00c(TRUE), fontSize(16), flag(WND_DETAIL), first(TRUE), last(TRUE), hasSound(FALSE),
          speakInited(FALSE), lastIndex(-1), canceler(0), readAfter(0), canTts(FALSE), autoScreen(0) {}
    ~DetailPrivate()
    {
        if (detail) {
            delete detail;
            detail = 0;
        }
        if (footer) {
            delete footer;
            footer = 0;
        }
        if (readAfter) {
            delete readAfter;
            readAfter = 0;
        }
        if (autoScreen) {
            delete autoScreen;
            autoScreen = 0;
        }
    }
};

int gs_LongmanPointSize = 16;

/* The title-bar buttons: normal, pressed, disabled. */
static char s_buttonPics[8][3][50] = {
    { "pgdn.png", "pgdn_clk.png", "pgdn_gry.png" },
    { "pgup.png", "pgup_clk.png", "pgup_gry.png" },
    { "zoomin.png", "zoomin_clk.png", "zoomin_gry.png" },
    { "save.png", "save_clk.png", "save_gry.png" },
    { "follow.png", "follow_clk.png", "follow_gry.png" },
    { "repeat.png", "repeat_clk.png", "repeat_gry.png" },
    { "tts.png", "tts_clk.png", "tts_clk_gry.png" },     /* sic; never shown disabled */
    { "truevoice.png", "truevoice_clk.png", "truevoice_gry.png" }
};

/* The headword's height, by point size. */
static const int s_headHeights[3] = { 22, 26, 36 };

/* Left over from eedic, which keeps the word of the extension dictionary here. */
static QString s_extWord("");

void NM_WND_EE_Detail::ProcParameter(const BaseParameter &p)
{
    if (p.m_bFromList)
        m_pParam->m_bFromList = FALSE;
    showWordDetail();
    repaintTitleBar();
}

void NM_WND_EE_Detail::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        stopTTS();
        nextWord();
        break;
    case WindowDecorationInterface::ExtraB:
        stopTTS();
        prevWord();
        break;
    case WindowDecorationInterface::ExtraC:
        stopTTS();
        zoom();
        break;
    case WindowDecorationInterface::ExtraD:
        stopTTS();
        addToWorkbook();
        break;
    case WindowDecorationInterface::ExtraG:
        tts();
        break;
    default:
        break;
    }
}

/* The next point size: 12, 16, 24, 12, ... */
void NM_WND_EE_Detail::zoom()
{
    static const int sizes[3] = { 12, 16, 24 };
    for (int i = 0; i < 3; i++) {
        if (d->fontSize == sizes[i]) {
            d->fontSize = sizes[(i + 1) % 3];
            gs_LongmanPointSize = d->fontSize;
            break;
        }
    }
    procFontSizeChanged(TRUE);
    showWordDetail();
    repaintTitleBar();
}

void NM_WND_EE_Detail::showWordDetail()
{
    int index = m_pParam->m_index;
    d->lastIndex = index;
    memset(&m_entry, 0, sizeof(m_entry));
    if (ABBREV_GetEntryByIndex(index, &m_entry) == 0) {
        QString path = QPEApplication::qpeDir();
        path += QString("/pics/np1000/dict/");
        EngEngParser parser(path, 16);
        parser.m_parts &= ~1;           /* the headword has its own view */
        char color[7] = "000000";
        sprintf(color, "%06x", 0xff7319);
        QString head = markEllipsis(parser.ParseHeadword(m_entry.head), d->head->font(), d->head->width());
        d->head->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(head));
        d->detail->setText(parser.Parse(&m_entry));
        d->first = index == 0;
        d->last = index == ABBREV_GetWordCount() - 1;
    }
}

/* Keys: Enter searches the headword in 搜词 (souci), Left/PageUp/F9 and
   Right/PageDown/F10 step through the entries. */
bool NM_WND_EE_Detail::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (isVisible())
            repaintTitleBar();
    } else if (e->type() == QEvent::WindowDeactivate) {
        stopTTS();
    } else if (e->type() == QEvent::Accel) {
        stopTTS();
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Enter) {
            universalDictSearch();
        } else if (ke->key() == Key_PageUp) {
            prevWord();
            return FALSE;
        } else if (ke->key() == Key_PageDown) {
            nextWord();
            return FALSE;
        } else if (ke->key() == Key_Left || ke->key() == Key_F9) {
            prevWord();
            return FALSE;
        } else if (ke->key() == Key_Right || ke->key() == Key_F10) {
            nextWord();
            return FALSE;
        }
    }
    return AbstractWnd::event(e);
}

void NM_WND_EE_Detail::prevWord()
{
    if (d->first)
        return;
    if (m_pParam->m_index > 0) {
        m_pParam->m_index--;
        m_pParam->m_bRestored = FALSE;
        ProcParameter(*m_pParam);
    } else {
        NMMessageDialog::information(this, tr("Top of the dictionary."), 1000, 155, 68);
    }
    repaintTitleBar();
}

void NM_WND_EE_Detail::nextWord()
{
    if (d->last)
        return;
    if (m_pParam->m_index != ABBREV_GetWordCount() - 1) {
        m_pParam->m_index++;
        m_pParam->m_bRestored = FALSE;
        ProcParameter(*m_pParam);
    } else {
        NMMessageDialog::information(this, tr("End of the dictionary."), 1000, 155, 68);
    }
    repaintTitleBar();
}

QImage NM_WND_EE_Detail::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path("/pics/np1000/dict/");
    bool pressed = (state & 1) && (state & 2);
    if (d->first && b == WindowDecorationInterface::ExtraB)
        path += QString(s_buttonPics[1][2]);
    else if (d->last && b == WindowDecorationInterface::ExtraA)
        path += QString(s_buttonPics[0][2]);
    else if (!d->hasSound && (b == WindowDecorationInterface::ExtraH || b == WindowDecorationInterface::ExtraF
                              || b == WindowDecorationInterface::ExtraE))
        path += QString(s_buttonPics[b - WindowDecorationInterface::ExtraA][2]);
    else if (b == WindowDecorationInterface::ExtraC) {
        if (d->fontSize != 24)
            path += QString(pressed ? "zoomin_clk.png" : "zoomin.png");
        else
            path += QString(pressed ? "zoomout_clk.png" : "zoomout.png");
    } else {
        int i = b - WindowDecorationInterface::ExtraA;
        path += QString(pressed ? s_buttonPics[i][1] : s_buttonPics[i][0]);
    }
    return QImage(Dict_qembed_findData(path.latin1()));
}

/* Read-after: the pronunciation, then the user's recording. Not called: the
   buttons E, F and H do nothing, and autoSound() is not connected. */
void NM_WND_EE_Detail::follow()
{
    stopTTS();
    if (d->hasSound)
        d->readAfter->readWord(m_word);
}

/* text cut so that it fits width with "...", by the average character
   width. */
QString NM_WND_EE_Detail::markEllipsis(QString text, QFont font, int width)
{
    QString result(text);
    QFontMetrics fm(font);
    int w = fm.width(text);
    if (w > width) {
        result.truncate((unsigned int)(result.length() * ((double)(width - fm.width(QString(" ..."))) / w) - 3));
        result += QString("...");
    }
    return result;
}

void NM_WND_EE_Detail::procTranslate()
{
    DictQueryClient::Query(d->selText, DICT_TRANSLATE);
}

/* TTSPlayer: AutoScreen hands over each page; tags are read as "...". */
void NM_WND_EE_Detail::playTTS(QString text, bool withHead)
{
    if (!d->canTts)
        return;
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
    QString s("");
    if (withHead) {
        s += d->head->visibleText();
        s += QString("<br>");
    }
    s += text;
    s.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    TTS_PlaySound(&param, QTextCodec::codecForName("gbk")->fromUnicode(s).data());
}

void NM_WND_EE_Detail::procSelTextSouju()
{
    DictQueryClient::Query(d->selText, DICT_SOUJU);
}

void NM_WND_EE_Detail::procSelTextSouci()
{
    DictQueryClient::Query(d->selText, DICT_SOUCI);
}

void NM_WND_EE_Detail::procSelTextTTS()
{
    tts(QTextCodec::codecForName("gbk")->fromUnicode(d->selText).data());
}

void NM_WND_EE_Detail::tts(const char *text)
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

NM_WND_EE_Detail::NM_WND_EE_Detail(QWidget *parent, const char *name, WFlags f)
    : AbstractWnd(parent, name, f, FALSE), d(0)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    SetCustomButtons(8);
    qt_vendor_reserved = TRUE;
    char path[128] = "";
    strcpy(path, getenv("OPIEDIR"));
    /* eedic's file name (vendor); the word list or the message receiver has
       opened breviary.bin before, and an open engine ignores the call. */
    strcat(path, "/data/EngEng.bin");
    ABBREV_EngineInit(path);
    InitConstructData();
    clearWFlags(WStyle_Minimize);
}

int NM_WND_EE_Detail::InitConstructData()
{
    setFixedSize(320, 214);
    d = new DetailPrivate;
    d->autoScreen = new AutoScreen;
    connect(&d->ttsThread, SIGNAL(finished()), this, SLOT(procTTSInited()));
    d->ttsThread.start();
    d->canceler = new TranslateCanceler(this);
    setCaption(tr("English dictionary"));

    d->head = new NMQTextView(this, "Head");
    d->head->setGeometry(0, 0, 320, 26);
    d->head->setHScrollBarMode(QScrollView::AlwaysOff);
    d->head->setVScrollBarMode(QScrollView::AlwaysOff);
    d->head->setFrameStyle(QFrame::NoFrame);
    d->head->setFocusPolicy(QWidget::NoFocus);
    d->head->setTextFormat(Qt::RichText);
    d->head->viewport()->installEventFilter(d->canceler);

    d->detail = new NMQTextView(this, "Detail");
    d->detail->setGeometry(0, 26, 320, 170);
    d->detail->setFrameStyle(QFrame::NoFrame);
    d->detail->setTextFormat(Qt::RichText);
    d->detail->setHScrollBarMode(QScrollView::AlwaysOff);
    d->detail->verticalScrollBar()->setLineStep(d->fontSize + 4);
    d->detail->viewport()->installEventFilter(d->canceler);
    d->detail->setPageKeyEnabled(FALSE);

    CDictSetup setup;
    E_DICTSETUP_FONTSIZE size = setup.GetFontSize();
    if (size == FONTSIZE_SMALL)
        d->fontSize = 12;
    else if (size == FONTSIZE_MEDIUM)
        d->fontSize = 16;
    else if (size == FONTSIZE_LARGE)
        d->fontSize = 24;
    gs_LongmanPointSize = d->fontSize;
    if (d->fontSize != 16)
        procFontSizeChanged(FALSE);

    d->footer = new NMWndFooter(this, 0, 0);
    d->footer->setGeometry(0, d->detail->height() + d->head->height(), 320, 20);
    d->footer->setAlignment(Qt::AlignLeft);
    if (!connect(d->detail, SIGNAL(textSelected(const QString&, const QRect&, const QPoint&, NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString&, const QRect&, const QPoint&, NMQTextView::TextSelectionMethod))))
        printf("WARNING: connect pExplainWidget textSelected signal failed. \n");
    if (!connect(d->head, SIGNAL(textSelected(const QString &, const QRect &, const QPoint &, NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString &, const QRect &, const QPoint &, NMQTextView::TextSelectionMethod))))
        printf("WARNING: connect pHeadwordView textSelected signal failed. \n");
    d->readAfter = new ReadAfter(this, 0, TRUE, 0);
    d->menu = new QPopupMenu(this, 0);
    d->menu->insertItem(tr("Cature Word"), this, SLOT(procSelTextCapture()));
    d->menu->insertItem(tr("TTS"), this, SLOT(procSelTextTTS()));
    d->menu->insertItem(tr("Translate"), this, SLOT(procSelTextTranslate()));
    d->menu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    d->menu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    return 1;
}

/* The Enter key: the headword in 搜词 (souci). */
void NM_WND_EE_Detail::universalDictSearch()
{
    int index = m_pParam->m_index;
    char word[128] = "";
    if (ABBREV_GetHeadwordByIndex(index, 128, word) == 0)
        DictQueryClient::Query(QString(word), DICT_SOUCI);
}

NM_WND_EE_Detail::~NM_WND_EE_Detail()
{
    FreeConstructData();
}

int NM_WND_EE_Detail::FreeConstructData()
{
    if (d) {
        delete d;
        d = 0;
    }
    return 1;
}

/* Not connected: abbrevdic does not start SpeakwordInitThread. */
void NM_WND_EE_Detail::procSpeakwordInited()
{
    d->speakInited = TRUE;
    repaintTitleBar();
}

/* Repaints the title bar strip (its buttons). */
void NM_WND_EE_Detail::repaintTitleBar()
{
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

QString NM_WND_EE_Detail::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraF:
        return tr("Click to play human voice repeatedly.");
    case WindowDecorationInterface::ExtraE:
        return tr("Click to play human voice repeatedly. You can follow the voice during the interval.");
    case WindowDecorationInterface::ExtraG:
        return tr("Click to play TTS voice of this screen.");
    case WindowDecorationInterface::ExtraH:
        return tr("Click to play human voice of the headword.");
    case WindowDecorationInterface::ExtraA:
        return tr("Click to show next word.");
    case WindowDecorationInterface::ExtraB:
        return tr("Click to show previous word.");
    case WindowDecorationInterface::ExtraC:
        return tr("Click to zoom in/out.");
    case WindowDecorationInterface::ExtraD:
        return tr("Click to add the headword to wordbook.");
    default:
        return QString();
    }
}

void NM_WND_EE_Detail::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                          NMQTextView::TextSelectionMethod method)
{
    stopTTS();
    if (method == NMQTextView::SelectByTap) {
        CaptureWord dlg(text, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
        d->head->clearSelection();
        d->detail->clearSelection();
    } else {
        d->selText = text;
        d->selRect = rect;
        d->selPos = pos;
        d->menu->popup(pos, 0);
    }
}

int NM_WND_EE_Detail::FreeActivateData()
{
    stopTTS();
    return 1;
}

/* In eedic a timer calls this, here nothing does: the pronunciation, if the settings say so
   and it is not the entry shown before. */
void NM_WND_EE_Detail::autoSound()
{
    if (m_pParam->m_bRestored && d->lastIndex == m_pParam->m_index)
        return;
    d->lastIndex = m_pParam->m_index;
    CDictSetup setup;
    if (setup.GetOptions()->i0 == 0)
        speakword();
}

void NM_WND_EE_Detail::speakword()
{
    stopTTS();
    if (!d->hasSound)
        return;
    if (SpeakwordExistsByHeadword(m_word))
        SpeakwordByHeadword(m_word);
}

/* Not called. Plays the pronunciation repeatedly; the settings give the count (mode 0:
   endless). */
void NM_WND_EE_Detail::repeat()
{
    stopTTS();
    if (!d->hasSound)
        return;
    CDictSetup setup;
    CDictSetup::Options *opt = setup.GetOptions();
    int mode = opt->repeat;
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
    SpeakwordSetRepeat(mode);
    SpeakwordRepeatByHeadword(m_word, count);
}

/* Reads the entry page by page, or stops. */
void NM_WND_EE_Detail::tts()
{
    if (TTS_GetCurrentState() == 1) {
        if (d->autoScreen)
            d->autoScreen->stopTimer();
        TTS_PlayStop();
    } else
        d->autoScreen->procScrollScreen(d->detail, this);
}

void NM_WND_EE_Detail::stopTTS()
{
    if (d->autoScreen)
        d->autoScreen->stopTimer();
    TTS_PlayStop();
}

void NM_WND_EE_Detail::addToWorkbook()
{
    DictQueryClient::AddWordToNewWord(0, m_pParam->m_index, DICT_ABBREV);
}

int NM_WND_EE_Detail::InitActivateData()
{
    if (d->fontSize != gs_LongmanPointSize) {
        d->fontSize = gs_LongmanPointSize;
        procFontSizeChanged(TRUE);
    }
    return 1;
}

/* Lays the views out for d->fontSize; save: also into the settings. */
void NM_WND_EE_Detail::procFontSizeChanged(bool save)
{
    static const int sizes[3] = { 12, 16, 24 };
    for (int i = 0; i < 3; i++) {
        if (d->fontSize == sizes[i]) {
            int h = s_headHeights[i % 3];
            d->head->setFixedSize(320, h);
            d->head->setGeometry(0, 0, 320, d->head->height());
            d->detail->setFixedSize(320, 196 - h);
            d->detail->setGeometry(0, d->head->height(), 320, 200 - d->head->height());
        }
    }
    QFont font(g_fontFamily, d->fontSize, QFont::Normal, FALSE);
    d->head->setUpdatesEnabled(FALSE);
    d->detail->setUpdatesEnabled(FALSE);
    d->head->setFont(font);
    d->detail->setFont(font);
    d->detail->verticalScrollBar()->setLineStep(d->fontSize + 4);
    if (save) {
        CDictSetup setup;
        E_DICTSETUP_FONTSIZE size;      /* not set for another fontSize (vendor) */
#ifndef __mips__
        size = FONTSIZE_SMALL;
#endif
        if (d->fontSize == 12)
            size = FONTSIZE_SMALL;
        else if (d->fontSize == 16)
            size = FONTSIZE_MEDIUM;
        else if (d->fontSize == 24)
            size = FONTSIZE_LARGE;
        setup.SetFontSize(size);
    }
    d->head->setUpdatesEnabled(TRUE);
    d->detail->setUpdatesEnabled(TRUE);
}

void NM_WND_EE_Detail::procSelTextTranslate()
{
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

void NM_WND_EE_Detail::procSelTextCapture()
{
    captureWord(d->selText, d->selRect, d->selPos);
}

void NM_WND_EE_Detail::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
    d->head->clearSelection();
    d->detail->clearSelection();
}

/* A slot nothing uses. */
void NM_WND_EE_Detail::StrToLower(char *s)
{
    if (s) {
        int len = strlen(s);
        for (int i = 0; i < len; i++) {
            *s = tolower(*s);
            s++;
        }
    }
}

/* Empty and not used; the name is ours, after eedic's. */
void NM_WND_EE_Detail::checkSound()
{
}

void NM_WND_EE_Detail::procTTSInited()
{
    d->canTts = d->ttsThread.m_bOk;
}

int NM_WND_EE_Detail::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

T_WndFlag NM_WND_EE_Detail::Flag() const
{
    return d->flag;
}
