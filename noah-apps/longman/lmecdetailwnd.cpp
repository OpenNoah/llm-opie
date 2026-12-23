/*
 * lmecdetailwnd.cpp: LmecDetailWnd (see lmecdetailwnd.h), the entry window:
 * the headword on top ("Head"), the entry text below ("Detail"), the footer
 * buttons for the entry's attributes (examples, usage, derivatives,
 * phrases, compare, synonyms, see also, the extension study list) and
 * title-bar buttons. Pictures in the text open single examples and word
 * lists. TTS reads the entry page by page through AutoScreen; the recorded
 * pronunciation comes from libspeakword.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <qfont.h>
#include <qtimer.h>
#include <qlayout.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qfontmetrics.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include "lmecdetailwnd.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#include "lmecdetaiexample.h"
#include "lmecdetailusage.h"
#include "lmecpropertywnd.h"
#include "translatecanceler.h"
#include "captureword.h"
#include "lmecengine.h"
#include "longmanentryparser.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "studyengine.h"
#include "speakword.h"
#include "readafter.h"
#include "tts.h"

/* The entry was chosen in a word list (LmecPropertyWnd), which its window
   goes back to when it closes. */
bool isListWnd;
/* The attribute the example, usage or list window shows (the part of the
   data file). */
int iFlag = -1;

/* The headword as searched in the extension dictionary (isExtendExist) and
   its index there, for the extension study list. */
static QString s_extWord("");
/* The selected text (handleTextSelected) for the popup menu's actions. */
static QString s_selText;

/* The setup's first option word: 0 plays the pronunciation when an entry
   opens from the list (initTextView). */
static int s_autoSound;

static unsigned int s_cbIndex;

/* The head view's height (markEllipsis): a row for 1, 2 and 3 lines of the
   headword, a column for each font size. */
static const int s_headHeights[3][3] = {
    { 22, 26, 36 },
    { 43, 52, 70 },
    { 64, 76, 96 },
};
static const int s_headMargins[3] = { 6, 8, 12 };

LmecDetailWnd::LmecDetailWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pEntry(0), m_pAutoScreen(0), m_i1a4(0),
      m_pProperty(0), m_pWordList(0)
{
    m_index = 0;
    m_fontIndex = 1;
    m_b1b8 = TRUE;
    m_pEntry = (LmecEntry *)malloc(sizeof(LmecEntry));
    m_pTimer = new QTimer(this);
    connect(m_pTimer, SIGNAL(timeout()), this, SLOT(autoScreen()));
    s_cbIndex = 0;
    setCaption(tr("longman"));
    clearWFlags(WStyle_Minimize);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    m_bReadSetup = TRUE;
    m_bImages = FALSE;
    m_bSound = FALSE;
    m_pCanceler = new TranslateCanceler(this);
    m_pSel = new LmecDetailSel;
    m_pSel->timer = new QTimer(this);
    connect(m_pSel->timer, SIGNAL(timeout()), this, SLOT(procSoundPressed()));
    setFixedSize(320, 214);
    totalNum = Lmec_GetEntryCount();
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

    if (TTS_Init((Lmec_opiepath + "/data/tts/" + "Resource.dat").ascii()) == 0) {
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
    m_pAutoScreen = new AutoScreen;
    m_pSel->menu = new QPopupMenu(this, 0);
    m_pSel->menu->insertItem(tr("Cature Word"), this, SLOT(procSelTextCapture()));
    m_pSel->menu->insertItem(tr("TTS"), this, SLOT(procSelTextTTS()));
    m_pSel->menu->insertItem(tr("Translate"), this, SLOT(procSelTextTranslate()));
    m_pSel->menu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    m_pSel->menu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    connect(m_pDetail, SIGNAL(imageClicked(unsigned int)), this, SLOT(ImageClicked(unsigned int)));
    connect(m_pHead, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    connect(m_pDetail, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(procUninitSound()));
    m_pParser = new LongmanEntryParser("/opt/QtPalmtop/pics/np1000/dict/", 16);

    m_pFooter = new NMWndFooter(this, 0, 0);
    m_pFooter->setAlignment(Qt::AlignLeft);
    m_pFooter->setGeometry(0, 194, 320, 20);
    m_pFooter->setFixedSize(320, 20);
    m_pBtnExtend = new NMIcon3Button(m_pFooter, BTN_EXTEND, 0, 0);
    connect(m_pBtnExtend, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtnExtend);
    m_pBtnSee = new NMIcon3Button(m_pFooter, BTN_SEEALSO, 0, 0);
    connect(m_pBtnSee, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtnSee);
    m_pBtnSynonym = new NMIcon3Button(m_pFooter, BTN_ANTONYM, 0, 0);
    connect(m_pBtnSynonym, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtnSynonym);
    m_pBtnCompare = new NMIcon3Button(m_pFooter, BTN_COMPARE, 0, 0);
    connect(m_pBtnCompare, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtnCompare);
    m_pBtnDerive = new NMIcon3Button(m_pFooter, BTN_DERIVATIVE, 0, 0);
    connect(m_pBtnDerive, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtnDerive);
    m_pBtnPhrase = new NMIcon3Button(m_pFooter, BTN_PHRASE, 0, 0);
    connect(m_pBtnPhrase, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtnPhrase);
    m_pBtnUsage = new NMIcon3Button(m_pFooter, BTN_USAGE, 0, 0);
    connect(m_pBtnUsage, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtnUsage);
    m_pBtnExample = new NMIcon3Button(m_pFooter, BTN_EXAMPLE, 0, 0);
    connect(m_pBtnExample, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pBtnExample);
    SetCustomButtons(8);
    move(-1, -1);
}

/* The title-bar buttons. */
void LmecDetailWnd::ButtonClicked(WindowDecorationInterface::Button b)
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
        DictQueryClient::AddWordToNewWord(0, m_index, DICT_LONGMAN);
        break;
    case WindowDecorationInterface::ExtraE:
        stopTTS();
        if (m_bSound)
            procFollowPressed();
        break;
    case WindowDecorationInterface::ExtraF:
        stopTTS();
        if (m_bSound)
            procRepeatPressed();
        break;
    case WindowDecorationInterface::ExtraG:
        if (m_bTts)
            procTtsPressed();
        break;
    case WindowDecorationInterface::ExtraH:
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

/* Keys: Esc closes, Enter searches the headword in 搜词 (souci), Left/
   PageUp/F9 and Right/PageDown/F10 step through the entries, F5 plays the
   pronunciation. The window-deactivate event takes the same path and reads
   its key field as well (vendor). The sort option set for Enter is not put
   back (vendor).
   Not identical: the vendor binary has a second copy of the
   nextButtonClicked() block, which gcc merges here for every order of the
   cases tried. */
bool LmecDetailWnd::event(QEvent *e)
{
#ifndef NOAH_HOST_PORT
    printf("====%s:e-type():%d====\n", __PRETTY_FUNCTION__, e->type());
#endif
    if (e->type() == QEvent::Accel || e->type() == QEvent::WindowDeactivate || e->type() == QEvent::KeyPress) {
        stopTTS();
        SpeakwordStop();
#ifdef NOAH_HOST_PORT       /* host builds: only a key event has a key */
        if (e->type() != QEvent::WindowDeactivate)
#endif
        switch (((QKeyEvent *)e)->key()) {
        case Key_Enter: {
            char word[255] = "";
            if (Lmec_GetHeadwordByIndex(m_index, 255, word)) {
                GetSortHeadWordOption();
                SetSortHeadWordOption(0x40);
                PreprocHeadword(word);
                QString hw = QTextCodec::codecForName("gbk")->toUnicode(word);
                hw = hw.replace(QRegExp(QString("[\x03\x04\x05\x08]"), TRUE, FALSE), QString(""));
                if (DictQueryClient::Query(hw, DICT_SOUCI))
                    puts("====leon====Search all failed.====");
            }
            break;
        }
        case Key_Left:
        case Key_F9:
            lastButtonClicked();
            break;
        case Key_Next:
        case Key_Right:
        case Key_F10:
            nextButtonClicked();
            break;
        case Key_Prior:
            lastButtonClicked();
            break;
        case Key_F5:
            if (m_bSound)
                procSoundPressed();
            break;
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

/* Previous entry (down to entry 0). */
void LmecDetailWnd::lastButtonClicked()
{
    if (m_index == 0)
        return;
    m_index--;
    m_bImages = FALSE;
    memset(m_pEntry, 0, sizeof(LmecEntry));
    Lmec_GetEntryByIndex(m_index, m_pEntry);
    if (!isListWnd)
        m_savedIndex = m_index;
    if (m_bSpeakword)
        m_bSound = SpeakwordExistsByMp3Name(m_pEntry->sound);
    m_bReadSetup = FALSE;
    initTextView();
}

/* Steps through the entries, each one after the pronunciation of the last;
   after stopSound() the loop goes on without doing anything (vendor). Never
   started: only stopSound() starts its timer, and nothing calls that
   (vendor). */
void LmecDetailWnd::autoScreen()
{
    usleep(1500000);
    m_bStop = FALSE;
    while (m_index < totalNum) {
        qApp->processEvents();
        if (m_bStop)
            continue;
        if (s_autoSound == 0) {
            if (!SpeakwordIsPlaying()) {
                nextButtonClicked();
                usleep(1500000);
            }
        } else {
            nextButtonClicked();
            usleep(1500000);
        }
    }
}

/* Next entry. */
void LmecDetailWnd::nextButtonClicked()
{
    qApp->processEvents();
    if (m_index == totalNum - 1)
        return;
    m_index++;
    memset(m_pEntry, 0, sizeof(LmecEntry));
    m_bImages = FALSE;
    if (m_index < totalNum)
        Lmec_GetEntryByIndex(m_index, m_pEntry);
    if (!isListWnd)
        m_savedIndex = m_index;
    if (m_bSpeakword)
        m_bSound = SpeakwordExistsByMp3Name(m_pEntry->sound);
    m_bReadSetup = FALSE;
    initTextView();
}

/* Shows entry m_index: the headword (sized by markEllipsis) and the entry
   text, the footer buttons, the history record (opened from a list) and
   the automatic pronunciation. */
void LmecDetailWnd::initTextView()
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
    memset(m_pEntry, 0, sizeof(LmecEntry));
    m_bImages = FALSE;
    if (m_index < totalNum)
        Lmec_GetEntryByIndex(m_index, m_pEntry);
    if (m_bSpeakword)
        m_bSound = SpeakwordExistsByMp3Name(m_pEntry->sound);
    if (isEntryByDesktop && !isListWnd) {
        HR_Init((Lmec_opiepath + "/Settings/" + "HistoryRecord.bin").ascii());
        HRWord w;
        w.dict = DICT_LONGMAN;
        w.index = m_index;
        HRAddAWord(&w);
        HR_UnInit();
        isEntryByDesktop = FALSE;
    }
    QString text = QTextCodec::codecForName("gbk")->toUnicode(m_pEntry->head);
    text = MarkItalic(text);
    text = text.replace(QRegExp(QString("[\x05\x08]"), TRUE, FALSE), QString(""));
    QFont font(g_lmecFontFamily, m_fontSize, 50, FALSE);
    QString head = markEllipsis(text, font);
    m_pHead->setGeometry(0, 0, 320, m_headHeight);
    m_pHead->setFixedSize(320, m_headHeight);
    m_pDetail->setGeometry(0, m_headHeight, 320, 194 - m_headHeight);
    m_pDetail->setFixedSize(320, 194 - m_headHeight);
    m_pHead->setUpdatesEnabled(FALSE);
    m_pDetail->setUpdatesEnabled(FALSE);
    m_pHead->setFont(font);
    m_pDetail->setFont(font);
    m_pDetail->verticalScrollBar()->setLineStep(m_fontSize + 4);
    initButtonPic();
    char color[7] = "000000";
    sprintf(color, "%06x", 0xff7319);
    m_pHead->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(head));
    m_pParser->m_parts &= ~1;
    m_pParser->m_fontSize = m_fontSize;
    m_pDetail->setText(m_pParser->Parse(m_pEntry));
    if (isEntryByList && s_autoSound == 0) {
        m_pSel->timer->stop();
        m_pSel->timer->start(500, TRUE);
    }
}

/* The title-bar button pictures: pressed (state 3) or normal; grey when
   the button has nothing to do (first/last entry, no recorded
   pronunciation, no TTS). */
QImage LmecDetailWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    if ((state & 1) && (state & 2)) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_index >= totalNum - 1)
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
            path += QString("/pics/np1000/dict/save_clk.png");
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
            if (m_index >= totalNum - 1)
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
            path += QString("/pics/np1000/dict/save.png");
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

QString LmecDetailWnd::GetButtonTip(WindowDecorationInterface::Button b)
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
        tip = tr("save to new word");
        break;
    case WindowDecorationInterface::ExtraE:
        tip = tr("follow");
        break;
    case WindowDecorationInterface::ExtraF:
        tip = tr("repeat");
        break;
    case WindowDecorationInterface::ExtraG:
        tip = tr("TTS");
        break;
    case WindowDecorationInterface::ExtraH:
        tip = tr("sound");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

/* Zoom: the next font size (12, 16, 24, 12, ...), saved in the setup. */
void LmecDetailWnd::magButtonClicked()
{
    memset(m_pEntry, 0, sizeof(LmecEntry));
    m_bImages = FALSE;
    Lmec_GetEntryByIndex(m_index, m_pEntry);
    CDictSetup setup;
    E_DICTSETUP_FONTSIZE size;      /* not set for another m_fontSize (vendor) */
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
    QFont font(g_lmecFontFamily, m_fontSize, 50, FALSE);
    QString text = QTextCodec::codecForName("gbk")->toUnicode(m_pEntry->head);
    text = MarkItalic(text);
    text = text.replace(QRegExp(QString("[\x05\x08]"), TRUE, FALSE), QString(""));
    QString head = markEllipsis(text, font);
    m_pHead->setGeometry(0, 0, 320, m_headHeight);
    m_pHead->setFixedSize(320, m_headHeight);
    m_pDetail->setGeometry(0, m_headHeight, 320, 194 - m_headHeight);
    m_pDetail->setFixedSize(320, 194 - m_headHeight);
    m_pHead->setUpdatesEnabled(FALSE);
    m_pDetail->setUpdatesEnabled(FALSE);
    m_pDetail->setFont(font);
    m_pHead->setFont(font);
    char color[7] = "000000";
    sprintf(color, "%06x", 0xff7319);
    m_pHead->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(head));
    m_pParser->m_parts &= ~1;
    m_pParser->m_fontSize = m_fontSize;
    m_pDetail->setText(m_pParser->Parse(m_pEntry));
}

/* The footer buttons. */
void LmecDetailWnd::procButtonClicked(E_ButtonFlag flag, E_ButtonClickState)
{
    isEntryByList = TRUE;
    stopTTS();
    unsigned int offset;
    switch (flag) {
    case BTN_EXAMPLE: {
        iFlag = 0;
        offset = m_pEntry->off[iFlag];
        LmecDetaiExample *w = new LmecDetaiExample(offset, this, "longman-AttText",
                                                   WType_TopLevel | WStyle_Dialog, FALSE);
        w->setCaption(tr("Examples"));
        w->initTextView();
        w->show();
        break;
    }
    case BTN_USAGE: {
        iFlag = 1;
        offset = m_pEntry->off[iFlag];
        LmecDetailUsage *w = new LmecDetailUsage(offset, this, "longman-AttText",
                                                 WType_TopLevel | WStyle_Dialog, FALSE);
        w->setCaption(tr("Usage"));
        w->initTextView();
        w->show();
        break;
    }
    case BTN_DERIVATIVE:
        iFlag = 3;
        isListWnd = TRUE;
        offset = m_pEntry->off[iFlag];
        m_pProperty = new LmecPropertyWnd(offset, this, "longman-AttList",
                                          WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
        m_pProperty->setCaption(tr("derive"));
        m_pProperty->initWordList();
        m_pProperty->show();
        break;
    case BTN_PHRASE:
        iFlag = 4;
        isListWnd = TRUE;
        offset = m_pEntry->off[iFlag];
        m_pProperty = new LmecPropertyWnd(offset, this, "longman-AttList",
                                          WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
        m_pProperty->setCaption(tr("pharse"));
        m_pProperty->initWordList();
        m_pProperty->show();
        break;
    case BTN_COMPARE:
        iFlag = 5;
        isListWnd = TRUE;
        offset = m_pEntry->off[iFlag];
        m_pProperty = new LmecPropertyWnd(offset, this, "longman-AttList",
                                          WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
        m_pProperty->setCaption(tr("Compare"));
        m_pProperty->initWordList();
        m_pProperty->show();
        break;
    case BTN_ANTONYM:
        iFlag = 6;
        isListWnd = TRUE;
        offset = m_pEntry->off[iFlag];
        m_pProperty = new LmecPropertyWnd(offset, this, "longman-AttList",
                                          WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
        m_pProperty->setCaption(tr("synonym"));
        m_pProperty->initWordList();
        m_pProperty->show();
        break;
    case BTN_SEEALSO:
        iFlag = 7;
        isListWnd = TRUE;
        offset = m_pEntry->off[iFlag];
        m_pProperty = new LmecPropertyWnd(offset, this, "longman-AttList",
                                          WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
        m_pProperty->setCaption(tr("see"));
        m_pProperty->initWordList();
        m_pProperty->show();
        break;
    case BTN_EXTEND:
        extendStardy();
        break;
    default:
        break;
    }
}

/* A picture in the text (ids from 1 on): an example, or one group of the
   compare, synonym or see also words. */
void LmecDetailWnd::ImageClicked(unsigned int id)
{
    SpeakwordStop();
    if (!m_bImages)
        preProImageClicked();
    int i = id - 1;
    iFlag = m_images[i * 2];
    if (iFlag == 5 || iFlag == 6 || iFlag == 7) {
        isListWnd = TRUE;
        unsigned int offset = m_pEntry->off[iFlag];
        m_pProperty = new LmecPropertyWnd(offset, this, "AttList",
                                          WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
        if (iFlag == 5)
            m_pProperty->setCaption(tr("Compare"));
        else if (iFlag == 6)
            m_pProperty->setCaption(tr("synonym"));
        else
            m_pProperty->setCaption(tr("see"));
        m_pProperty->m_bAll = FALSE;
        m_pProperty->m_group = m_images[i * 2 + 1];
        m_pProperty->initWordList();
        m_pProperty->show();
    } else if (iFlag == 0) {
        unsigned int offset = m_pEntry->off[iFlag];
        LmecDetaiExample *w = new LmecDetaiExample(offset, this, "longman-AttText",
                                                   WType_TopLevel | WStyle_Dialog, FALSE);
        w->setCaption(tr("Examples"));
        w->m_bAll = FALSE;
        w->m_example = m_images[i * 2 + 1];
        w->initTextView();
        w->show();
    }
}

/* Read-after: the pronunciation, then the user's recording. */
void LmecDetailWnd::procFollowPressed()
{
    if (m_bSound)
        m_pReadAfter->readWord(QTextCodec::codecForName("gbk")->toUnicode(m_pEntry->sound));
}

/* TTSPlayer: AutoScreen hands over each page. */
void LmecDetailWnd::playTTS(QString text, bool withHead)
{
    tts(text, withHead);
}

/* Reads text aloud: with withHead the visible headword first. */
void LmecDetailWnd::tts(QString text, bool withHead)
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
    param.language = cfg.readNumEntry(QString("Language"), 1);
    param.role = cfg.readNumEntry(QString("Role"), 19);
    TTS_PlaySound(&param, s.local8Bit().data());
}

void LmecDetailWnd::procSelTextTTS()
{
    CaptureTts(QTextCodec::codecForName("gbk")->fromUnicode(s_selText).data());
}

void LmecDetailWnd::CaptureTts(const char *text)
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

void LmecDetailWnd::procTranslate()
{
    stopTTS();
    SpeakwordStop();
    DictQueryClient::Query(s_selText, DICT_TRANSLATE);
}

void LmecDetailWnd::procSelTextSouju()
{
    DictQueryClient::Query(s_selText, DICT_SOUJU);
}

void LmecDetailWnd::procSelTextSouci()
{
    DictQueryClient::Query(s_selText, DICT_SOUCI);
}

/* Cuts a headword that takes more than three lines of the head view and
   sets the view's height for its lines. For a cut one the vendor takes the
   index the wrong way round: the three-line height of the font size is
   s_headHeights[2][m_fontIndex], not [m_fontIndex][2].
   A headword that just fits (less than s_headMargins below the limit) gives
   lines = 3, a row the table does not have: the vendor's program reads the
   s_headMargins behind it, a height of 6, 8 or 12 pixels (vendor; another
   compiler may place something else there). */
QString LmecDetailWnd::markEllipsis(QString text, QFont font)
{
    QString result(text);
    QFontMetrics fm(font);
    int w = fm.width(text);
    int width = m_pHead->width();
    int max = width * 3 - 30;
    if (w > max) {
        result.truncate((unsigned int)(result.length() * ((double)(max - fm.width(QString("..."))) / w) - 3));
        qDebug("***%s***\n", result.local8Bit().data());
        result += QString("...");
#ifdef NOAH_HOST_PORT
        m_headHeight = s_headHeights[2][m_fontIndex];
#else
        m_headHeight = s_headHeights[m_fontIndex][2];
#endif
    } else {
        /* the lines after the first */
        int lines = 0;
        while (width * (lines + 1) - (lines + 1) * 10 - w < s_headMargins[m_fontIndex])
            lines++;
#ifdef NOAH_HOST_PORT
        if (lines > 2)
            lines = 2;
#endif
        m_headHeight = s_headHeights[lines][m_fontIndex];
    }
    return result;
}

/* The extension button: the study list of the headword. */
void LmecDetailWnd::extendStardy()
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

/* Enables the footer buttons the entry has attributes for. */
void LmecDetailWnd::initButtonPic()
{
    m_pBtnExample->setEnabled(m_pEntry->off[0] != 0xffffffff);
    m_pBtnUsage->setEnabled(m_pEntry->off[1] != 0xffffffff);
    m_pBtnDerive->setEnabled(m_pEntry->off[3] != 0xffffffff);
    m_pBtnPhrase->setEnabled(m_pEntry->off[4] != 0xffffffff);
    m_pBtnCompare->setEnabled(m_pEntry->off[5] != 0xffffffff);
    m_pBtnSynonym->setEnabled(m_pEntry->off[6] != 0xffffffff);
    m_pBtnSee->setEnabled(m_pEntry->off[7] != 0xffffffff);
    m_bExtend = isExtendExist();
    m_pBtnExtend->setEnabled(m_bExtend);
}

/* Is the headword in the 诺亚词霸 (English) extension dictionary? Sets
   s_extWord and s_cbIndex. */
bool LmecDetailWnd::isExtendExist()
{
    char word[255];
    memset(word, 0, 255);
    GetSearchWord(word, m_pEntry->head);
    s_extWord = QString(word);
    if (!CBInit("/mnt/UsrDisk/辞典/诺亚词霸/诺亚词霸（英）.bin"))
        return FALSE;
    if (CBSearchWordIndexByEnter(word, &s_cbIndex) != 1)
        return FALSE;
    return TRUE;
}

/* The text between two U+0005 marks in italics (as the library's
   ParserBase::MarkItalic, with the same residue: where gcc places the
   QCharRef code of the second store). */
QString LmecDetailWnd::MarkItalic(QString &text) const
{
    QString s = text;
    bool open = FALSE;
    unsigned int start = (unsigned int)-1;
    for (unsigned int i = 0; i < s.length(); i++) {
        if (!open) {
            if (s[i] == QChar(5)) {
                start = i;
                open = TRUE;
            }
        } else if (s[i] == QChar(5)) {
            s[start] = QChar(1);
            s[i] = QChar(2);
            open = FALSE;
        }
    }
    s = s.replace(QRegExp(QString("\x01"), TRUE, FALSE), QString("<i>"));
    s = s.replace(QRegExp(QString("\x02"), TRUE, FALSE), QString("</i>"));
    return s;
}

/* Opened from a word list (isListWnd) the window hides and the list shows
   again. */
void LmecDetailWnd::closeEvent(QCloseEvent *e)
{
    stopTTS();
    SpeakwordStop();
    m_pCanceler->m_bReported = TRUE;
    m_pTimer->stop();
    m_bStop = TRUE;
    if (isListWnd) {
        g_isListWndFlag = FALSE;
        hide();
        m_pProperty->show();
    } else {
        isEntryByList = TRUE;
        g_isListWndFlag = TRUE;
        QWidget::closeEvent(e);
    }
}

LmecDetailWnd::~LmecDetailWnd()
{
    if (m_pEntry) {
        free(m_pEntry);
        m_pEntry = 0;
    }
}

/* The parts and numbers of the pictures in the text (ImageClicked): GBK
   fe e1 compare, fe e2 see also, fe e0 synonyms, a7 c3 an example. The
   table is not limited to its 64 places, and the scan does not keep to
   character boundaries (vendor). */
void LmecDetailWnd::preProImageClicked()
{
    LmecEntry *entry = m_pEntry;
    int len = strlen(entry->text);
    m_bImages = TRUE;
    if (len == 0)
        return;
    int n = 0;
    int synonyms = 0;
    int sees = 0;
    int i = 0;
    int examples = 0;
    int compares = 0;
    int left = len;
    while (left > 0) {
#ifdef NOAH_HOST_PORT
        if (n >= (int)sizeof(m_images) / 2)
            break;
#endif
        if (entry->text[i] == (char)0xfe) {
            i++;
            switch ((unsigned char)entry->text[i]) {
            case 0xe0:
                m_images[n * 2] = 6;
                m_images[n * 2 + 1] = synonyms++;
                n++;
                i++;
                break;
            case 0xe1:
                m_images[n * 2] = 5;
                m_images[n * 2 + 1] = compares++;
                n++;
                i++;
                break;
            case 0xe2:
                m_images[n * 2] = 7;
                m_images[n * 2 + 1] = sees++;
                n++;
                i++;
                break;
            }
        } else if (entry->text[i] != (char)0xa7) {
            i++;
        } else {
            i++;
            if (entry->text[i] == (char)0xc3) {
                m_images[n * 2] = 0;
                m_images[n * 2 + 1] = examples++;
                n++;
                i++;
            }
        }
        left = len - i;
    }
}

void LmecDetailWnd::procSoundPressed()
{
    if (m_bSound)
        SpeakwordByMp3Name(m_pEntry->sound);
}

void LmecDetailWnd::procTtsPressed()
{
    if (TTS_GetCurrentState() == 1)
        stopTTS();
    else
        testAutoScreen();
}

/* Plays the recorded pronunciation repeatedly; the setup's mode picks the
   count (mode 0: endless). */
void LmecDetailWnd::procRepeatPressed()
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
    SpeakwordRepeatByMp3Name(m_pEntry->sound, count);
}

void LmecDetailWnd::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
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

void LmecDetailWnd::procSelTextCapture()
{
    captureWord(s_selText, m_pSel->rect, m_pSel->pos);
}

void LmecDetailWnd::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
    m_pDetail->clearSelection();
}

/* qApp's aboutToQuit(). */
void LmecDetailWnd::procUninitSound()
{
    TTS_Uninit();
    Speakword_Final();
    Lmec_DictFinal();
}

void LmecDetailWnd::procSelTextTranslate()
{
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

void LmecDetailWnd::testAutoScreen()
{
    puts(" **************** testAutoScreen ");
    m_pAutoScreen->procScrollScreen(m_pDetail, this);
}

void LmecDetailWnd::stopTTS()
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
}

void LmecDetailWnd::stopSound()
{
    if (m_bStop) {
        m_pTimer->start(10, TRUE);
    } else {
        SpeakwordStop();
        m_pTimer->stop();
        m_bStop = TRUE;
    }
}

/* Copies the Latin letters and spaces of an entry's headword; GBK
   characters (two bytes) and other ASCII are skipped. */
void LmecDetailWnd::GetSearchWord(char *out, char *in)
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

int LmecDetailWnd::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}
