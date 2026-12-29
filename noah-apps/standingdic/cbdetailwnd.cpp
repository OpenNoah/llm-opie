/*
 * cbdetailwnd.cpp: CBDetailWnd (see cbdetailwnd.h), the entry window of
 * standingdic: the entry text and the title-bar buttons (next, previous,
 * zoom, TTS). TTS reads the entry page by page through AutoScreen. Unlike
 * gradedic there is no recorded pronunciation, read-after or extension
 * button; the read-after and repeat pictures are always grey.
 *
 * Reconstructed from the vendor binary. Like the list window, the vendor
 * asks ParseFactory::Produce for the parser at every use.
 * The definition order is the search result (notes 27): the class's
 * functions are in the vendor's order except the static initialiser, which
 * gcc puts after the 11th function whatever the order (the vendor after
 * the 24th), and the constructor copies (vendor C1 first, ours C2). The
 * weak inline copies and vtables also come out in another order.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qtimer.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "cbdetailwnd.h"
/* the older TranslateCanceler revision: see translatecanceler_v1.h */
#include "translatecanceler_v1.h"
#include "captureword.h"
#include "dictengine.h"
#include "dictdataparser.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "speakword.h"
#include "tts.h"

/* The selected text (handleTextSelected) for the popup menu's actions. */
static QString s_selText;

void CBDetailWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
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
        procTtsPressed();
        break;
    default:
        break;
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

int CBDetailWnd::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

void CBDetailWnd::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
}

void CBDetailWnd::procSelTextCapture()
{
    captureWord(s_selText, m_pSel->rect, m_pSel->pos);
}

/* TTSPlayer: AutoScreen hands over each page; tags are read as "...",
   dashes are dropped. withHead is not used. */
void CBDetailWnd::playTTS(QString text, bool)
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

QString CBDetailWnd::GetButtonTip(WindowDecorationInterface::Button b)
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
        tip = tr("TTS");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void CBDetailWnd::nextButtonClicked()
{
    stopTTS();
    if (m_index < m_count) {
        m_index++;
        memset(m_pBuf, 0, 0x480);
        STD_GetEntryByIndex(m_index, m_pBuf);
        m_pView->setText(ParseFactory::Produce(g_CBDict)->Parse(m_pBuf));
    }
}

CBDetailWnd::~CBDetailWnd()
{
    if (m_pAutoScreen) {
        delete m_pAutoScreen;
        m_pAutoScreen = 0;
    }
}

/* Zoom: the next font size (12, 16, 24, 12, ...), saved in the setup. */
void CBDetailWnd::magButtonClicked()
{
    stopTTS();
    memset(m_pBuf, 0, 0x480);
    STD_GetEntryByIndex(m_index, m_pBuf);
    CDictSetup setup;
    E_DICTSETUP_FONTSIZE size;      /* not set for another m_fontSize (vendor) */
#ifndef __mips__
    size = FONTSIZE_SMALL;
#endif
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
    QFont font(g_cbFontFamily, m_fontSize, 50, FALSE);
    m_pView->setFont(font);
    m_pView->setText(ParseFactory::Produce(g_CBDict)->Parse(m_pBuf));
}

void CBDetailWnd::closeEvent(QCloseEvent *e)
{
    stopTTS();
    Speakword_Final();
    if (m_pBuf) {
        free(m_pBuf);
        m_pBuf = 0;
    }
    QWidget::closeEvent(e);
}

void CBDetailWnd::tts(const char *text)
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

void CBDetailWnd::procSelTextSouju()
{
    DictQueryClient::Query(s_selText, DICT_SOUJU);
}

void CBDetailWnd::procSelTextSouci()
{
    DictQueryClient::Query(s_selText, DICT_SOUCI);
}

void CBDetailWnd::procSelTextTTS()
{
    tts(QTextCodec::codecForName("gbk")->fromUnicode(s_selText).data());
}

void CBDetailWnd::procTranslate()
{
    stopTTS();
    if (!m_pCanceler->m_bReported)
        DictQueryClient::Query(s_selText, DICT_TRANSLATE);
}

/* The title-bar button pictures: pressed (state 3) or normal; grey at the
   first/last entry. Vendor quirk, kept: ExtraE..ExtraG (read-after, repeat,
   a second TTS) are always grey; only four buttons are shown
   (SetCustomButtons(4)). */
QImage CBDetailWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    if ((state & 1) && (state & 2)) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_index == m_count)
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
            path += QString("/pics/np1000/dict/tts_clk.png");
            break;
        case WindowDecorationInterface::ExtraE:
            path += QString("/pics/np1000/dict/follow_gry.png");
            break;
        case WindowDecorationInterface::ExtraF:
            path += QString("/pics/np1000/dict/repeat_gry.png");
            break;
        case WindowDecorationInterface::ExtraG:
            path += QString("/pics/np1000/dict/tts_gry.png");
            break;
        default:
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_index == m_count)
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
            path += QString("/pics/np1000/dict/tts.png");
            break;
        case WindowDecorationInterface::ExtraE:
            path += QString("/pics/np1000/dict/follow_gry.png");
            break;
        case WindowDecorationInterface::ExtraF:
            path += QString("/pics/np1000/dict/repeat_gry.png");
            break;
        case WindowDecorationInterface::ExtraG:
            path += QString("/pics/np1000/dict/tts_gry.png");
            break;
        default:
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

/* Keys: Esc closes, Left/PageUp/F9 and Right/PageDown/F10 step through the
   entries, F5 starts or stops TTS. The window-deactivate event takes the
   same path and reads its key field as well (vendor). The case order is
   the one (of those tried) that gives the vendor's block order. */
bool CBDetailWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel || e->type() == QEvent::WindowDeactivate) {
        if (((QKeyEvent *)e)->key() != Key_F5)
            stopTTS();
        switch (((QKeyEvent *)e)->key()) {
        case Key_Prior:
            lastButtonClicked();
            break;
        case Key_F10:
            nextButtonClicked();
            break;
        case Key_Right:
            nextButtonClicked();
            break;
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Left:
            lastButtonClicked();
            break;
        case Key_F9:
            lastButtonClicked();
            break;
        case Key_Next:
            nextButtonClicked();
            break;
        case Key_F5:
            procTtsPressed();
            break;
        }
        /* repaint the title bar strip (its buttons) */
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    }
    return NMQWidget::event(e);
}

/* Never used (vendor): only the object's static initialiser and
   destructor touch it. */
static QString s_unused = "";

/* Shows entry m_index in a fresh buffer. */
void CBDetailWnd::initTextView()
{
    if (m_pBuf) {
        free(m_pBuf);
        m_pBuf = 0;
    }
    m_pBuf = (char *)malloc(0x480);
    STD_GetEntryByIndex(m_index, m_pBuf);
    m_pView->setText(ParseFactory::Produce(g_CBDict)->Parse(m_pBuf));
}

void CBDetailWnd::lastButtonClicked()
{
    stopTTS();
    if (m_index != 1) {
        m_index--;
        memset(m_pBuf, 0, 0x480);
        STD_GetEntryByIndex(m_index, m_pBuf);
        m_pView->setText(ParseFactory::Produce(g_CBDict)->Parse(m_pBuf));
    }
}

void CBDetailWnd::procTtsPressed()
{
    if (TTS_GetCurrentState() == 1)
        stopTTS();
    else
        m_pAutoScreen->procScrollScreen(m_pView, this);
}

void CBDetailWnd::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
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

void CBDetailWnd::procSelTextTranslate()
{
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

void CBDetailWnd::stopTTS()
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
}

CBDetailWnd::CBDetailWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_fontSize(16), m_pAutoScreen(0), m_pBuf(0)
{
    setCaption(CAPTIONNAME);
    clearWFlags(WStyle_Minimize);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);
    m_pCanceler = new TranslateCanceler(this);
    m_pSel = new CBDetailSel;
    m_pAutoScreen = new AutoScreen;
    m_count = STD_GetEntryCount();
    if (TTS_Init((CHANGBEI_opiepath + "/data/tts/" + "Resource.dat").ascii()) == 0)
        qDebug("******************WARNING:Tts_Init seccess\n");
    else
        qDebug("******************WARNING:Tts_Init failed\n");

    m_pFooter = new NMWndFooter(this, 0, 0);
    m_pFooter->setAlignment(Qt::AlignLeft);
    m_pFooter->setGeometry(0, 194, 320, 20);
    m_pFooter->setFixedSize(320, 20);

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
    m_pSel->menu->insertItem(tr("屏幕取词"), this, SLOT(procSelTextCapture()));
    m_pSel->menu->insertItem(tr("TTS发音"), this, SLOT(procSelTextTTS()));
    m_pSel->menu->insertItem(tr("双向翻译"), this, SLOT(procSelTextTranslate()));
    m_pSel->menu->insertItem(tr("诺亚词霸"), this, SLOT(procSelTextSouci()));
    m_pSel->menu->insertItem(tr("句子搜学"), this, SLOT(procSelTextSouju()));
    QFont font(g_cbFontFamily, m_fontSize, 50, FALSE);
    m_pView->setUpdatesEnabled(FALSE);
    m_pView->setFont(font);
    m_pView->verticalScrollBar()->setLineStep(m_fontSize + 4);
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    SetCustomButtons(4);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    move(-1, -1);
}
