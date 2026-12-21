/*
 * display.cpp: NTDisplay, the English->Chinese entry window (see
 * display.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qtimer.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include "display.h"
#include "translatecanceler_v2.h"
#include "captureword.h"
#include "dictquery.h"
#include "dictsetup.h"
#include "dictdataparser.h"
#include "speakword.h"
#include "readafter.h"
#include "tts.h"
#include "dictengine.h"

/* The last entry of the English->Chinese direction. */
#define NT_EC_LAST_INDEX 283697

/* Never used (vendor). */
static QString s_unused("");

NTDisplay::NTDisplay(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pAutoScreen(0), m_pReadAfter(0)
{
    m_fontIndex = 1;
    m_bUnused = TRUE;
    m_pTimer = 0;
    g_NT_ptGlobalVar->bSpeakword = FALSE;
    setCaption(QObject::tr("newtechec"));
    setFixedSize(320, 216);
    m_pCanceler = new TranslateCanceler(this);

    m_pHead = new NMQTextView(this, "Head");
    m_pHead->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setFrameStyle(QFrame::NoFrame);
    m_pHead->setFocusPolicy(QWidget::NoFocus);
    m_pHead->setTextFormat(Qt::RichText);
    m_pHead->setPageKeyEnabled(FALSE);
    m_pHead->viewport()->installEventFilter(m_pCanceler);

    m_pDetail = new NMQTextView(this, 0);
    m_pDetail->setTextFormat(Qt::RichText);
    m_pDetail->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pDetail->setFrameStyle(QFrame::NoFrame);
    m_pDetail->setPageKeyEnabled(FALSE);
    m_pDetail->viewport()->installEventFilter(m_pCanceler);

    m_pBuf = (char *)malloc(0x2d0);
    m_pReadAfter = new ReadAfter(this, 0, TRUE, 0);

    connect(m_pHead, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    connect(m_pDetail, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));

    m_pMenu = new QPopupMenu(this, 0);
    m_pMenu->insertItem(tr("Capture Word"), this, SLOT(procCaptureWord()));
    m_pMenu->insertItem(tr("Translate"), this, SLOT(procTranslate()));
    m_pMenu->insertItem(tr("TTS"), this, SLOT(proSelTextTTS()));
    m_pMenu->insertItem(tr("UDStech"), this, SLOT(proSelTextSouci()));
    m_pMenu->insertItem(tr("Search Sentences"), this, SLOT(procCaptureSentences()));

    m_pAutoScreen = new AutoScreen;
    m_pFooter = new NMWndFooter(this, 0, 0);
    m_pFooter->setAlignment(Qt::AlignLeft);
    m_pFooter->setGeometry(0, 194, 320, 20);
    m_pFooter->setFixedSize(320, 20);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFocusProxy(m_pDetail);
    SetCustomButtons(8);
    clearWFlags(WStyle_Minimize);
    move(-1, -1);
    show();
}

NTDisplay::~NTDisplay()
{
    if (m_pMenu) {
        delete m_pMenu;
        m_pMenu = 0;
    }
    if (m_pAutoScreen) {
        delete m_pAutoScreen;
        m_pAutoScreen = 0;
    }
    if (m_pTimer) {
        delete m_pTimer;
        m_pTimer = 0;
    }
}

int NTDisplay::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

int NTDisplay::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

/* The current entry's headword (display), spoken and looked up. 128
   bytes: the vendor's .bss leaves room for 117 to 132. */
static char s_head[128];

/* The setup's first option (initData): 0 lets procQTimerTimeout speak. */
static int s_autoSound;

/* The headword view's height per number of extra headword lines (rows)
   and font index (columns). */
static const int s_headHeights[3][3] = { { 22, 26, 36 }, { 43, 52, 70 }, { 64, 76, 96 } };

QImage NTDisplay::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    bool pressed = (state & 1) && (state & 2);
    path += QString("/pics/np1000/dict/");
    if (pressed) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (g_NT_ptGlobalVar->dwWordIndex == NT_EC_LAST_INDEX)
                path += QString("pgdn_gry.png");
            else
                path += QString("pgdn_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (g_NT_ptGlobalVar->dwWordIndex == 0)
                path += QString("pgup_gry.png");
            else
                path += QString("pgup_clk.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize == 24)
                path += QString("zoomout_clk.png");
            else
                path += QString("zoomin_clk.png");
            break;
        case WindowDecorationInterface::ExtraD:
            path += QString("save_clk.png");
            break;
        case WindowDecorationInterface::ExtraE:
            if (g_NT_ptGlobalVar->bSpeakword)
                path += QString("follow_clk.png");
            else
                path += QString("follow_gry.png");
            break;
        case WindowDecorationInterface::ExtraF:
            if (g_NT_ptGlobalVar->bSpeakword)
                path += QString("repeat_clk.png");
            else
                path += QString("repeat_gry.png");
            break;
        case WindowDecorationInterface::ExtraG:
            if (g_NT_ptGlobalVar->bTTS)
                path += QString("tts_clk.png");
            else
                path += QString("tts_gry.png");
            break;
        case WindowDecorationInterface::ExtraH:
            if (g_NT_ptGlobalVar->bSpeakword)
                path += QString("truevoice_clk.png");
            else
                path += QString("truevoice_gry.png");
            break;
        default:
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (g_NT_ptGlobalVar->dwWordIndex == NT_EC_LAST_INDEX)
                path += QString("pgdn_gry.png");
            else
                path += QString("pgdn.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (g_NT_ptGlobalVar->dwWordIndex == 0)
                path += QString("pgup_gry.png");
            else
                path += QString("pgup.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize == 24)
                path += QString("zoomout.png");
            else
                path += QString("zoomin.png");
            break;
        case WindowDecorationInterface::ExtraD:
            path += QString("save.png");
            break;
        case WindowDecorationInterface::ExtraE:
            if (g_NT_ptGlobalVar->bSpeakword)
                path += QString("follow.png");
            else
                path += QString("follow_gry.png");
            break;
        case WindowDecorationInterface::ExtraF:
            if (g_NT_ptGlobalVar->bSpeakword)
                path += QString("repeat.png");
            else
                path += QString("repeat_gry.png");
            break;
        case WindowDecorationInterface::ExtraG:
            if (g_NT_ptGlobalVar->bTTS)
                path += QString("tts.png");
            else
                path += QString("tts_gry.png");
            break;
        case WindowDecorationInterface::ExtraH:
            if (g_NT_ptGlobalVar->bSpeakword)
                path += QString("truevoice.png");
            else
                path += QString("truevoice_gry.png");
            break;
        default:
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

QString NTDisplay::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = QObject::tr("Click to show next word.");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = QObject::tr("Click to show previous word.");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = QObject::tr("Click to zoom in/out.");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = QObject::tr("Click to add the headword to wordbook.");
        break;
    case WindowDecorationInterface::ExtraE:
        tip = QObject::tr("Click to play human voice repeatedly. You can follow the voice during the interval.");
        break;
    case WindowDecorationInterface::ExtraF:
        tip = QObject::tr("Click to play human voice repeatedly.");
        break;
    case WindowDecorationInterface::ExtraG:
        tip = QObject::tr("Click to play TTS voice of this screen.");
        break;
    case WindowDecorationInterface::ExtraH:
        tip = QObject::tr("Click to play human voice of the headword.");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

/* Keys stop reading aloud and repaint the title bar strip (its buttons).
   Enter looks the headword up in all dictionaries (its GBK bytes taken as
   Latin-1, vendor). */
bool NTDisplay::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        stopTTS();
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Enter:
            DictQueryClient::Query(QString(s_head), DICT_SOUCI);
            break;
        case Key_Left:
            procPrev();
            break;
        case Key_Right:
            procNext();
            break;
        case Key_Prior:
        case Key_F9:
            procPrev();
            break;
        case Key_Next:
        case Key_F10:
            procNext();
            break;
        }
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    } else if (e->type() == QEvent::WindowDeactivate) {
        stopTTS();
        SpeakwordStop();
    }
    return NMQWidget::event(e);
}

/* The read-after (ExtraE), repeat (ExtraF) and pronunciation (ExtraH)
   buttons do nothing here (vendor). */
void NTDisplay::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        stopTTS();
        procNext();
        break;
    case WindowDecorationInterface::ExtraB:
        stopTTS();
        procPrev();
        break;
    case WindowDecorationInterface::ExtraC:
        stopTTS();
        procZoom();
        break;
    case WindowDecorationInterface::ExtraD:
        stopTTS();
        procSave();
        break;
    case WindowDecorationInterface::ExtraG:
        procTTS();
        break;
    default:
        break;
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void NTDisplay::procPrev()
{
    if (g_NT_ptGlobalVar->dwWordIndex != 0) {
        g_NT_ptGlobalVar->dwWordIndex--;
        display();
    }
}

void NTDisplay::procNext()
{
    if (g_NT_ptGlobalVar->dwWordIndex < NT_EC_LAST_INDEX) {
        g_NT_ptGlobalVar->dwWordIndex++;
        display();
    }
}

/* 16 -> 24 -> 12 -> 16 points. */
void NTDisplay::procZoom()
{
    QFont font;
    switch (m_fontSize) {
    case 16:
        m_fontSize = 24;
        m_fontIndex = 2;
        break;
    case 24:
        m_fontSize = 12;
        m_fontIndex = 0;
        break;
    case 12:
        m_fontSize = 16;
        m_fontIndex = 1;
        break;
    }
    font.setPointSize(m_fontSize);
    NTSetFontSize(m_fontSize);
    m_bZoomed = TRUE;
    display();
}

void NTDisplay::initData()
{
    CDictSetup setup;
    s_autoSound = setup.GetOptions()->i0;
    m_bZoomed = FALSE;
    int size = NTGetFontSize();
    m_fontSize = size;
    switch (size) {
    case 16:
        m_fontIndex = 1;
        break;
    case 24:
        m_fontIndex = 2;
        break;
    case 12:
        m_fontIndex = 0;
        break;
    }
    /* never used (vendor) */
    QFont font;
    font.setPointSize(m_fontSize);
    display();
}

/* Shows entry dwWordIndex. */
void NTDisplay::display()
{
    ParserBase *parser = ParseFactory::Produce(DICT_NEWTECH);
    char color[7] = "000000";
    memset(m_pBuf, 0, 0x2d0);
    NTGetWordContentByIndex(g_NT_ptGlobalVar->dwWordIndex, m_pBuf);
    strcpy(s_head, m_pBuf);
    sprintf(color, "%06x", 0xff7319);
    QFont font;
    font.setPointSize(m_fontSize);
    QString head = parser->ParseHeadword(m_pBuf);
    QString headword = markEllipsis(head, font);
    m_pHead->setGeometry(0, 0, 320, m_headHeight);
    m_pHead->setFixedSize(320, m_headHeight);
    m_pDetail->setGeometry(0, m_headHeight, 320, 194 - m_headHeight);
    m_pDetail->setFixedSize(320, 194 - m_headHeight);
    m_pHead->setUpdatesEnabled(FALSE);
    m_pDetail->setUpdatesEnabled(FALSE);
    m_pDetail->setFont(font);
    m_pHead->setFont(font);
    m_pHead->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(headword));
    parser->m_parts = 6;
    m_pDetail->setText(parser->Parse(m_pBuf));
}

/* Read-after: the user repeats the headword after the pronunciation. */
void NTDisplay::procFollow()
{
    if (g_NT_ptGlobalVar->bSpeakword)
        m_pReadAfter->readWord(QTextCodec::codecForName("gbk")->toUnicode(s_head));
}

void NTDisplay::procTranslate()
{
    m_pCanceler->m_bReported = FALSE;
    DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

void NTDisplay::procCaptureSentences()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

void NTDisplay::proSelTextSouci()
{
    DictQueryClient::Query(m_selText, DICT_SOUCI);
}

void NTDisplay::proSelTextTTS()
{
    if (g_NT_ptGlobalVar->bTTS)
        soundTTS(m_selText, 0);
}

void NTDisplay::playTTS(QString text, bool b)
{
    soundTTS(text, b);
}

/* Speaks text without tags; mode 1 says the headword first. */
void NTDisplay::soundTTS(QString text, unsigned char mode)
{
    QString s("");
    if (mode == 1) {
        s = QString(s_head);
        s += QString(".");
    }
    s += text;
    s.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    NTTTSSetMode(QString(QTextCodec::codecForName("gbk")->fromUnicode(s)).latin1());
}

/* The headword, shortened with "..." when it is wider than 930 pixels
   (about three lines); sets m_headHeight for the number of lines. */
QString NTDisplay::markEllipsis(QString str, QFont font)
{
    QString ret = str;
    QFontMetrics fm(font);
    int w = fm.width(str);
    if (w <= 930) {
        /* the lines after the first, 310 pixels each (counted on the
           negated width: the form that compiles to the vendor code) */
        int lines = 0;
        for (int x = -w; x < -300; x += 310)
            lines++;
        m_headHeight = s_headHeights[lines][m_fontIndex];
    } else {
        ret.truncate((unsigned int)(ret.length() * ((double)(930 - fm.width(QString("..."))) / w) - 3));
        qDebug("***%s***\n", ret.local8Bit().data());
        ret += QString("...");
        /* row and column swapped (vendor): the height of three lines of
           the font index row, not of the font index at three lines */
        m_headHeight = s_headHeights[m_fontIndex][2];
    }
    return ret;
}

void NTDisplay::closeEvent(QCloseEvent *e)
{
    stopTTS();
    m_pCanceler->m_bReported = TRUE;
    QWidget::closeEvent(e);
}

void NTDisplay::procSound()
{
    if (g_NT_ptGlobalVar->bSpeakword)
        SpeakwordByHeadword(s_head);
}

/* The pronunciation repeated as often as the setup says (mode 0: until
   stopped). */
void NTDisplay::procRepeat()
{
    if (!g_NT_ptGlobalVar->bSpeakword)
        return;
    CDictSetup setup;
    int count;
    switch (setup.GetOptions()->soundMode) {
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
    SpeakwordRepeatByHeadword(s_head, count);
}

void NTDisplay::procQTimerTimeout()
{
    if (s_autoSound == 0)
        procSound();
}

/* Reads the visible text aloud, scrolling with it. */
void NTDisplay::procTTS()
{
    if (TTS_GetCurrentState() == 1) {
        stopTTS();
        return;
    }
    if (g_NT_ptGlobalVar->bTTS)
        m_pAutoScreen->procScrollScreen(m_pDetail, this);
}

void NTDisplay::procSave()
{
    DictQueryClient::AddWordToNewWord(0, g_NT_ptGlobalVar->dwWordIndex, DICT_NEWTECH);
}

/* A tap selection captures the word; other selections open the menu. */
void NTDisplay::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                   NMQTextView::TextSelectionMethod method)
{
    stopTTS();
    m_selText = text;
    m_selRect = rect;
    m_selPos = pos;
    if (method == 0)
        procCaptureWord();
    else
        QTimer::singleShot(0, this, SLOT(procPopupMenu()));
}

void NTDisplay::procCaptureWord()
{
    CaptureWord cw(m_selText, m_selRect, m_selPos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
    m_pHead->clearSelection();
    m_pDetail->clearSelection();
}

void NTDisplay::procPopupMenu()
{
    m_pMenu->exec(QCursor::pos(), 0);
}

void NTDisplay::procPopupMenuHide()
{
    m_pHead->clearSelection();
    m_pDetail->clearSelection();
}

/* Stops reading aloud (the automatic scrolling too). */
void NTDisplay::stopTTS()
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
}

/* Empty and never called (vendor): ancientchi's resizeView sets the font
   index here; newtech's initData and procZoom do. Not exported, as old ld
   leaves unreferenced globals out of the dynamic symbols. */
void NTDisplay::resizeView()
{
}
