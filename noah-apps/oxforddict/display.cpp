/*
 * display.cpp: OXDisplay, the entry window (see display.h).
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
#include <qpainter.h>
#include <qpixmap.h>
#include <qpopupmenu.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include "display.h"
#include "translatecanceler_v2.h"
#include "captureword.h"
#include "dictquery.h"
#include "tts.h"
#include "dictengine.h"
#include "parser.h"

void OXDisplay::closeEvent(QCloseEvent *e)
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    g_OX_ptGlobalVar->bTTSPlaying = FALSE;
    m_pCanceler->m_bReported = TRUE;
    QWidget::closeEvent(e);
}

OXDisplay::OXDisplay(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pTimer(0)
{
    setCaption(QObject::tr("oxford"));
    setFixedSize(320, 214);
    m_pCanceler = new TranslateCanceler(this);
    QString family("noah");
    QFont font(family, 16, QFont::Normal, FALSE);
    setFont(font);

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

    g_OX_ptGlobalVar->bTTSPlaying = FALSE;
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
    connect(m_pMenu, SIGNAL(aboutToHide()), this, SLOT(procPopupMenuHide()));

    m_pAutoScreen = new AutoScreen;
    connect(m_pAutoScreen, SIGNAL(finishAutoScreen()), this, SLOT(SetTTSStateFlag()));
    m_pTimer = new QTimer(this, 0);
    connect(m_pTimer, SIGNAL(timeout()), this, SLOT(procQTimerTimeout()));
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFocusProxy(m_pDetail);
    SetCustomButtons(8);
    clearWFlags(WStyle_Minimize);
    move(-1, -1);
    show();
}

void OXDisplay::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.begin(this);
    p.drawPixmap(0, 214, QPixmap(OX_Loadbmp("/pics/np1000/dict/", "deco_attrsbanner_bg.png")));
    p.end();
}

OXDisplay::~OXDisplay()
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

int OXDisplay::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

int OXDisplay::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

QImage OXDisplay::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    bool pressed = (state & 1) && (state & 2);
    path += QString("/pics/np1000/dict/");
    if (pressed) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (g_OX_ptGlobalVar->dwWordIndex == g_OX_ptGlobalVar->dwWordCount - 1)
                path += QString("pgdn_gry.png");
            else
                path += QString("pgdn_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (g_OX_ptGlobalVar->dwWordIndex == 0)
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
            if (g_OX_ptGlobalVar->bTTS)
                path += QString("tts_clk.png");
            else
                path += QString("tts_gry.png");
            break;
        default:
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (g_OX_ptGlobalVar->dwWordIndex == g_OX_ptGlobalVar->dwWordCount - 1)
                path += QString("pgdn_gry.png");
            else
                path += QString("pgdn.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (g_OX_ptGlobalVar->dwWordIndex == 0)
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
            if (g_OX_ptGlobalVar->bTTS)
                path += QString("tts.png");
            else
                path += QString("tts_gry.png");
            break;
        default:
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

QString OXDisplay::GetButtonTip(WindowDecorationInterface::Button b)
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
        tip = QObject::tr("Click to play TTS voice of this screen.");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

/* The current entry's headword (display), looked up and spoken. */
static char s_head[128];

/* Keys repaint the title bar strip (its buttons). Enter looks the
   headword up in all dictionaries (its GBK bytes taken as Latin-1,
   vendor). */
bool OXDisplay::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Enter:
            DictQueryClient::Query(QString(s_head), DICT_SOUCI);
            break;
        case Key_Left:
        case Key_F9:
            procPrev();
            break;
        case Key_Right:
        case Key_F10:
            procNext();
            break;
        }
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    } else if (e->type() == QEvent::WindowDeactivate) {
        if (m_pAutoScreen)
            m_pAutoScreen->stopTimer();
        TTS_PlayStop();
        g_OX_ptGlobalVar->bTTSPlaying = FALSE;
    }
    return NMQWidget::event(e);
}

void OXDisplay::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        procNext();
        g_OX_ptGlobalVar->bTTSPlaying = FALSE;
        break;
    case WindowDecorationInterface::ExtraB:
        procPrev();
        g_OX_ptGlobalVar->bTTSPlaying = FALSE;
        break;
    case WindowDecorationInterface::ExtraC:
        procZoom();
        g_OX_ptGlobalVar->bTTSPlaying = FALSE;
        break;
    case WindowDecorationInterface::ExtraD:
        procTTS();
        break;
    default:
        g_OX_ptGlobalVar->bTTSPlaying = FALSE;
        break;
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void OXDisplay::procPrev()
{
    if (g_OX_ptGlobalVar->dwWordIndex != 0) {
        g_OX_ptGlobalVar->dwWordIndex--;
        display();
    }
}

void OXDisplay::procNext()
{
    if (g_OX_ptGlobalVar->dwWordIndex < g_OX_ptGlobalVar->dwWordCount - 1) {
        g_OX_ptGlobalVar->dwWordIndex++;
        display();
    }
}

void OXDisplay::procZoom()
{
    QFont font;
    switch (m_fontSize) {
    case 16:
        m_fontSize = 24;
        break;
    case 24:
        m_fontSize = 12;
        break;
    case 12:
        m_fontSize = 16;
        break;
    }
    font.setPointSize(m_fontSize);
    m_pHead->setFont(font);
    m_pDetail->setFont(font);
    OXSetFontSize(m_fontSize);
    m_bZoomed = TRUE;
    display();
}

void OXDisplay::initData()
{
    m_bZoomed = FALSE;
    m_fontSize = OXGetFontSize();
    QFont font;
    font.setPointSize(m_fontSize);
    m_pHead->setFont(font);
    m_pDetail->setFont(font);
    display();
}

/* The entry g_OX_ptGlobalVar->dwWordIndex. The parser is never deleted
   (vendor). */
void OXDisplay::display()
{
    OXParser *parser = new OXParser(QString(" "), 12);
    char color[7] = "000000";
    char *buf = (char *)malloc(0x538c);
    memset(buf, 0, 0x538c);
    OXGetWordContentByIndex(g_OX_ptGlobalVar->dwWordIndex, buf);
    strcpy(s_head, buf);
    sprintf(color, "%06x", 0xff7319);
    QString head = markEllipsis(parser->ParseHeadword(buf), m_pHead->font(), m_pHead->width() - 30);
    m_pHead->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(head));
    parser->m_parts = 6;
    m_pDetail->setText(parser->Parse(buf));
    if (!m_bZoomed)
        m_pTimer->start(500, TRUE);
    else
        m_bZoomed = FALSE;
    free(buf);
}

void OXDisplay::procTranslate()
{
    m_pCanceler->m_bReported = FALSE;
    DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

void OXDisplay::procCaptureSentences()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

void OXDisplay::proSelTextSouci()
{
    DictQueryClient::Query(m_selText, DICT_SOUCI);
}

void OXDisplay::proSelTextTTS()
{
    if (g_OX_ptGlobalVar->bTTS)
        soundTTS(m_selText, 0);
}

void OXDisplay::playTTS(QString text, bool b)
{
    soundTTS(text, b);
}

/* Speaks text without tags; mode 1 says the headword first. */
void OXDisplay::soundTTS(QString text, unsigned char mode)
{
    QString s("");
    if (mode == 1) {
        s = QString(s_head);
        s += QString(".");
    }
    s += text;
    s.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    OXTTSSetMode(QString(QTextCodec::codecForName("gbk")->fromUnicode(s)).latin1());
}

/* The headword view's line height per font size (12, 16, 24 points). */
static const int s_lineHeights[3] = { 16, 20, 28 };

/* Reads the visible text aloud, scrolling with it; again stops. */
void OXDisplay::procTTS()
{
    if (g_OX_ptGlobalVar->bTTS) {
        if (g_OX_ptGlobalVar->bTTSPlaying) {
            g_OX_ptGlobalVar->bTTSPlaying = FALSE;
        } else {
            g_OX_ptGlobalVar->bTTSPlaying = TRUE;
            m_pAutoScreen->procScrollScreen(m_pDetail, this);
        }
    }
}

/* A tap selection captures the word; other selections open the menu. */
void OXDisplay::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                   NMQTextView::TextSelectionMethod method)
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    g_OX_ptGlobalVar->bTTSPlaying = FALSE;
    m_selText = text;
    m_selRect = rect;
    m_selPos = pos;
    if (method == 0)
        procCaptureWord();
    else
        QTimer::singleShot(0, this, SLOT(procPopupMenu()));
}

void OXDisplay::procCaptureWord()
{
    CaptureWord cw(m_selText, m_selRect, m_selPos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
    m_pHead->clearSelection();
    m_pDetail->clearSelection();
}

void OXDisplay::procPopupMenu()
{
    m_pMenu->exec(QCursor::pos(), 0);
}

/* The headword's height: the lines it takes at width, 10 pixels more;
   the entry view gets the rest. */
QString OXDisplay::markEllipsis(QString str, QFont font, int width)
{
    QString ret(str);
    QFontMetrics fm(font);
    int w = fm.width(str);
    int lines;
    if (w % width == 0)
        lines = w / width;
    else
        lines = w / width + 1;
    int h = lines * s_lineHeights[m_fontSize / 8 - 1] + 10;
    m_pHead->setGeometry(0, 0, 320, h);
    m_pDetail->setGeometry(0, h, 320, 214 - h);
    return ret;
}

void OXDisplay::procPopupMenuHide()
{
    m_pHead->clearSelection();
    m_pDetail->clearSelection();
}

/* Connected to nothing (vendor); m_pNextTimer is never created. */
void OXDisplay::stopgonext()
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    m_pNextTimer->stop();
    m_bAutoNext = FALSE;
}

/* Connected to nothing (vendor); m_pNextTimer is never created. */
void OXDisplay::autogonext()
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    m_pNextTimer->stop();
    procNext();
    m_pNextTimer->start(2000, FALSE);
    m_bAutoNext = TRUE;
}

void OXDisplay::keyReleaseEvent(QKeyEvent *)
{
}

/* Does nothing (vendor). */
void OXDisplay::procQTimerTimeout()
{
}

void OXDisplay::SetTTSStateFlag()
{
    if (g_OX_ptGlobalVar->bTTSPlaying)
        g_OX_ptGlobalVar->bTTSPlaying = FALSE;
}

void OXDisplay::keyPressEvent(QKeyEvent *)
{
}
