/*
 * gradedetailwnd.cpp: GRADEDetailWnd (see gradedetailwnd.h), the entry
 * window of gradedic: the entry text, the footer with the extension button
 * (the 诺亚词霸 study list of the headword) and the title-bar buttons
 * (next, previous, zoom, read-after, repeat, TTS, pronunciation). TTS reads
 * the entry page by page through AutoScreen; the recorded pronunciation
 * comes from libspeakword.
 *
 * Reconstructed from the vendor binary. The definition order is the
 * search result (notes 26) closest to the vendor's address order (54 of
 * 55 functions in order); it is not the address order itself.
 * Like the list window, the vendor asks ParseFactory::Produce for the
 * parser at every use.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qtimer.h>
#include <qregexp.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpopupmenu.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "gradedetailwnd.h"
/* the older TranslateCanceler revision: see translatecanceler_v1.h */
#include "translatecanceler_v1.h"
#include "captureword.h"
#include "gradeengine.h"
#include "dictdataparser.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "studyengine.h"
#include "speakword.h"
#include "readafter.h"
#include "tts.h"

/* PROVISIONAL until dictquery.h names it (requested): the gradedic id. */
#define GRADE_DICT ((E_NM_DICTNAME)20)

/* The selected text (handleTextSelected) for the popup menu's actions. */
static QString s_selText;

/* The title-bar buttons. Read-after, repeat and the pronunciation need a
   recorded pronunciation, TTS needs TTS_Init. */
void GRADEDetailWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    SpeakwordStop();
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        nextButtonClicked();
        break;
    case WindowDecorationInterface::ExtraB:
        lastButtonClicked();
        break;
    case WindowDecorationInterface::ExtraC:
        magButtonClicked();
        break;
    case WindowDecorationInterface::ExtraD:
        stopTTS();
        if (m_bSound)
            procFollowPressed();
        break;
    case WindowDecorationInterface::ExtraE:
        stopTTS();
        if (m_bSound)
            procRepeatPressed();
        break;
    case WindowDecorationInterface::ExtraF:
        if (m_bTts)
            procTtsPressed();
        break;
    case WindowDecorationInterface::ExtraG:
        stopTTS();
        if (m_bSound)
            procSoundPressed();
        break;
    default:
        break;
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

static unsigned int s_cbIndex;

/* The setup's first option word: 0 plays the pronunciation when an entry
   is shown (initTextView). */
static int s_autoSound;

int GRADEDetailWnd::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

/* Copies the Latin letters and spaces of an entry's headword; GBK
   characters (two bytes) and other ASCII are skipped. */
void GRADEDetailWnd::GetSearchWord(char *out, char *in)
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

void GRADEDetailWnd::lastButtonClicked()
{
    stopTTS();
    if (m_index == 0)
        return;
    m_index--;
    initTextView();
}

void GRADEDetailWnd::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
}

void GRADEDetailWnd::procSelTextCapture()
{
    captureWord(s_selText, m_pSel->rect, m_pSel->pos);
}

GRADEDetailWnd::GRADEDetailWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_fontSize(16), m_pAutoScreen(0), m_pBuf(0),
      m_pWordList(0)
{
    m_bSound = FALSE;
    m_bSpeakword = FALSE;
    m_pBuf = (char *)malloc(766);
    setCaption(g_tGrade.caption);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    clearWFlags(WStyle_Minimize);
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);
    m_pCanceler = new TranslateCanceler(this);
    m_pSel = new GRADEDetailSel;
    m_pAutoScreen = new AutoScreen;
    m_count = GRADE_GetEntryCount(g_tGrade.grade);
    if (TTS_Init((g_tGrade.opiePath + "/data/tts/" + "Resource.dat").ascii()) == 0) {
        m_bTts = TRUE;
        qDebug("******************WARNING:Tts_Init seccess\n");
    } else {
        m_bTts = FALSE;
        qDebug("******************WARNING:Tts_Init failed\n");
    }
    if (Speakword_Init("/mnt/UsrDisk/") == 0) {
        m_bSpeakword = FALSE;
        qDebug("******************WARNING:Speakword_Init failed\n");
    } else {
        m_bSpeakword = TRUE;
        qDebug("******************WARNING:Speakword_Init seccess\n");
    }
    m_pReadAfter = new ReadAfter(this, 0, TRUE, 0);
    m_pReadAfter->setMode(MODE_2);
    m_pTimer = new QTimer(this);
    connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(procUninitSound()));
    connect(m_pTimer, SIGNAL(timeout()), this, SLOT(procSoundPressed()));

    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(0, 0, 320, 196);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setPageKeyEnabled(FALSE);
    CDictSetup setup;
    E_DICTSETUP_FONTSIZE size = setup.GetFontSize();
    if (size == FONTSIZE_SMALL)
        m_fontSize = 12;
    else if (size == FONTSIZE_MEDIUM)
        m_fontSize = 16;
    else if (size == FONTSIZE_LARGE)
        m_fontSize = 24;
    m_pSel->menu = new QPopupMenu(this, 0);
    m_pSel->menu->insertItem(tr("Cature Word"), this, SLOT(procSelTextCapture()));
    m_pSel->menu->insertItem(tr("TTS"), this, SLOT(procSelTextTTS()));
    m_pSel->menu->insertItem(tr("Translate"), this, SLOT(procSelTextTranslate()));
    m_pSel->menu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    m_pSel->menu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setUpdatesEnabled(FALSE);
    m_pView->setFont(font);
    m_pView->verticalScrollBar()->setLineStep(m_fontSize + 4);
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));

    m_pFooter = new NMWndFooter(this, 0, 0);
    m_pFooter->setAlignment(Qt::AlignLeft);
    m_pFooter->setGeometry(0, 194, 320, 20);
    m_pFooter->setFixedSize(320, 20);
    m_pBtnExtend = new NMIcon3Button(m_pFooter, BTN_EXTEND, 0, 0);
    connect(m_pBtnExtend, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtnExtend);
    SetCustomButtons(7);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    move(-1, -1);
}

/* qApp's aboutToQuit(). */
void GRADEDetailWnd::procUninitSound()
{
    qDebug("uninit sound");
    TTS_Uninit();
    Speakword_Final();
}

GRADEDetailWnd::~GRADEDetailWnd()
{
    if (m_pBuf) {
        free(m_pBuf);
        m_pBuf = 0;
    }
    if (m_pAutoScreen) {
        delete m_pAutoScreen;
        m_pAutoScreen = 0;
    }
}

void GRADEDetailWnd::closeEvent(QCloseEvent *e)
{
    stopTTS();
    QWidget::closeEvent(e);
}

void GRADEDetailWnd::procTtsPressed()
{
    if (TTS_GetCurrentState() == 1)
        stopTTS();
    else
        m_pAutoScreen->procScrollScreen(m_pView, this);
}

/* The footer's background. */
void GRADEDetailWnd::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    p.drawPixmap(0, 196, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_attrsbanner_bg.png")));
    p.end();
}

void GRADEDetailWnd::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                        NMQTextView::TextSelectionMethod method)
{
    stopTTS();
    s_selText = "";
    if (method == NMQTextView::SelectByTap) {
        CaptureWord dlg(text, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
        m_pView->clearSelection();
    } else {
        s_selText = text;
        m_pSel->rect = rect;
        m_pSel->pos = pos;
        m_pSel->menu->popup(pos, 0);
    }
}

void GRADEDetailWnd::procSelTextTranslate()
{
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

void GRADEDetailWnd::procSoundPressed()
{
    qDebug("声音接口");
    SpeakwordByMp3Name(m_pBuf + 128);
}

/* Plays the recorded pronunciation repeatedly; the setup's mode picks the
   count (mode 0: endless). */
void GRADEDetailWnd::procRepeatPressed()
{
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
    SpeakwordRepeatByMp3Name(m_pBuf + 128, count);
}

void GRADEDetailWnd::initButtonPic()
{
    m_bExtend = isExtendExist();
    m_pBtnExtend->setEnabled(m_bExtend);
}

/* Vendor quirk, kept: the tips of ExtraD..ExtraF are shifted against the
   buttons (read-after shows "TTS", repeat "follow", TTS "repeat"). */
QString GRADEDetailWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("next");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("last");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("zoom");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = tr("TTS");
        break;
    case WindowDecorationInterface::ExtraE:
        tip = tr("follow");
        break;
    case WindowDecorationInterface::ExtraF:
        tip = tr("repeat");
        break;
    case WindowDecorationInterface::ExtraG:
        tip = tr("sound");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void GRADEDetailWnd::procButtonClicked(E_ButtonFlag flag, E_ButtonClickState)
{
    stopTTS();
    if (flag == BTN_EXTEND)
        extendStardy();
}

/* The title-bar button pictures: pressed (state 3) or normal; grey when
   the button has nothing to do (first/last entry, no recorded
   pronunciation, no TTS). */
QImage GRADEDetailWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    if ((state & 1) && (state & 2)) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_index == m_count - 1)
                path += QString("/pics/np1000/dict/pgdn_gry.png");
            else
                path += QString("/pics/np1000/dict/pgdn_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (m_index == 0)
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
            if (m_bSound)
                path += QString("/pics/np1000/dict/follow_clk.png");
            else
                path += QString("/pics/np1000/dict/follow_gry.png");
            break;
        case WindowDecorationInterface::ExtraE:
            if (m_bSound)
                path += QString("/pics/np1000/dict/repeat_clk.png");
            else
                path += QString("/pics/np1000/dict/repeat_gry.png");
            break;
        case WindowDecorationInterface::ExtraF:
            if (m_bTts)
                path += QString("/pics/np1000/dict/tts_clk.png");
            else
                path += QString("/pics/np1000/dict/tts_gry.png");
            break;
        case WindowDecorationInterface::ExtraG:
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
            if (m_index == m_count - 1)
                path += QString("/pics/np1000/dict/pgdn_gry.png");
            else
                path += QString("/pics/np1000/dict/pgdn.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (m_index == 0)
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
            if (m_bSound)
                path += QString("/pics/np1000/dict/follow.png");
            else
                path += QString("/pics/np1000/dict/follow_gry.png");
            break;
        case WindowDecorationInterface::ExtraE:
            if (m_bSound)
                path += QString("/pics/np1000/dict/repeat.png");
            else
                path += QString("/pics/np1000/dict/repeat_gry.png");
            break;
        case WindowDecorationInterface::ExtraF:
            if (m_bTts)
                path += QString("/pics/np1000/dict/tts.png");
            else
                path += QString("/pics/np1000/dict/tts_gry.png");
            break;
        case WindowDecorationInterface::ExtraG:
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

/* Shows entry m_index; plays its pronunciation after 500 ms when the setup
   says so. */
void GRADEDetailWnd::initTextView()
{
    CDictSetup setup;
    s_autoSound = setup.GetOptions()->i0;
    memset(m_pBuf, 0, 766);
    GRADE_GetEntryByIndex(g_tGrade.grade, m_index, m_pBuf);
    if (m_bSpeakword)
        m_bSound = SpeakwordExistsByMp3Name(m_pBuf + 128);
    initButtonPic();
    m_pView->setText(ParseFactory::Produce(GRADE_DICT)->Parse(m_pBuf));
    if (s_autoSound == 0) {
        m_pTimer->stop();
        m_pTimer->start(500, TRUE);
    }
}

/* Zoom: the next font size (12, 16, 24, 12, ...), saved in the setup. */
void GRADEDetailWnd::magButtonClicked()
{
    stopTTS();
    memset(m_pBuf, 0, 766);
    GRADE_GetEntryByIndex(g_tGrade.grade, m_index, m_pBuf);
    CDictSetup setup;
    E_DICTSETUP_FONTSIZE size;      /* not set for another m_fontSize (vendor) */
    if (m_fontSize == 12) {
        size = FONTSIZE_MEDIUM;
        m_fontSize = 16;
    } else if (m_fontSize == 16) {
        size = FONTSIZE_LARGE;
        m_fontSize = 24;
    } else if (m_fontSize == 24) {
        size = FONTSIZE_SMALL;
        m_fontSize = 12;
    }
    setup.SetFontSize(size);
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    m_pView->setText(ParseFactory::Produce(GRADE_DICT)->Parse(m_pBuf));
}

void GRADEDetailWnd::tts(const char *text)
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

void GRADEDetailWnd::procSelTextSouju()
{
    DictQueryClient::Query(s_selText, DICT_SOUJU);
}

void GRADEDetailWnd::procSelTextTTS()
{
    tts(QTextCodec::codecForName("gbk")->fromUnicode(s_selText).data());
}

void GRADEDetailWnd::procSelTextSouci()
{
    DictQueryClient::Query(s_selText, DICT_SOUCI);
}

void GRADEDetailWnd::procTranslate()
{
    stopTTS();
    if (!m_pCanceler->m_bReported)
        DictQueryClient::Query(s_selText, DICT_TRANSLATE);
}

void GRADEDetailWnd::nextButtonClicked()
{
    stopTTS();
    if ((unsigned int)m_index < (unsigned int)(m_count - 1)) {
        m_index++;
        initTextView();
    }
}

void GRADEDetailWnd::stopTTS()
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
}

/* Not identical (fdiff 18 lines): as in newecdic, the vendor places the
   F5 block between the PageDown and Enter blocks, ours after the others;
   same instructions. Neither the case order (all 120 orders of the case
   groups tried) nor the shape of the F5 test changes it; behaviour checked
   with emu.py (see notes 26).
   Keys: Esc closes, Enter searches the headword in 搜词 (souci), Left/
   PageUp/F9 and Right/PageDown/F10 step through the entries, F5 plays the
   pronunciation. The window-deactivate event takes the same path and reads
   its key field as well (vendor). */
bool GRADEDetailWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel || e->type() == QEvent::WindowDeactivate) {
        stopTTS();
        SpeakwordStop();
        switch (((QKeyEvent *)e)->key()) {
        case Key_Left:
            lastButtonClicked();
            break;
        case Key_Right:
            nextButtonClicked();
            break;
        case Key_Prior:
            lastButtonClicked();
            break;
        case Key_Next:
            nextButtonClicked();
            break;
        case Key_F9:
            lastButtonClicked();
            break;
        case Key_F10:
            nextButtonClicked();
            break;
        case Key_F5:
            if (m_bSound)
                procSoundPressed();
            break;
        case Key_Enter: {
            QString hw = ParseFactory::Produce(GRADE_DICT)->ParseHeadword(m_pBuf);
            QString w = ParseFactory::Produce(GRADE_DICT)->StripHeadword(hw);
            DictQueryClient::Query(w, DICT_SOUCI);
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

/* The headword as searched in the extension dictionary (isExtendExist) and
   its index there, for the extension study list. */
static QString s_extWord = "";

/* Read-after: the pronunciation, then the user's recording. */
void GRADEDetailWnd::procFollowPressed()
{
    m_pReadAfter->readWord(QTextCodec::codecForName("gbk")->toUnicode(m_pBuf + 128));
}

/* The extension button: the study list of the headword. */
void GRADEDetailWnd::extendStardy()
{
    if (m_pWordList) {
        delete m_pWordList;
        m_pWordList = 0;
    }
    m_pWordList = new StudyWordList(s_extWord, s_cbIndex, this, "searchWordList",
                                    WType_TopLevel | WStyle_Dialog, FALSE);
    m_pWordList->showMaximized();
}

/* Is the headword in the 诺亚词霸 (English) extension dictionary? Sets
   s_extWord and s_cbIndex. */
bool GRADEDetailWnd::isExtendExist()
{
    char word[120];
    memset(word, 0, 120);
    GetSearchWord(word, m_pBuf);
    s_extWord = QString(word);
    if (!CBInit("/mnt/UsrDisk/辞典/诺亚词霸/诺亚词霸（英）.bin"))
        return FALSE;
    return CBSearchWordIndexByEnter(word, &s_cbIndex) == 1;
}

/* TTSPlayer: AutoScreen hands over each page; tags are read as "...",
   dashes are dropped. withHead is not used. */
void GRADEDetailWnd::playTTS(QString text, bool)
{
    QString s("");
    s = text;
    s.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    s.replace(QRegExp(QString("-"), TRUE, FALSE), QString(""));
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
    TTS_PlaySound(param, QTextCodec::codecForName("GBK")->fromUnicode(s).data());
    free(param);
}
