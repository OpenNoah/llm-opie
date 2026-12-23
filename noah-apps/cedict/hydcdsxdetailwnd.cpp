/*
 * hydcdsxdetailwnd.cpp: HYDCDSXDetailWnd (see hydcdsxdetailwnd.h), the
 * attribute window of the entry shown in HYDCDDetailWnd (its parent):
 * the examples (g_AttrIndex 0: all of them, -1: the one in m_example) or
 * the compounds (g_AttrIndex 2). Selection, zoom and TTS work as in
 * HYDCDDictInfo.
 *
 * Reconstructed from the vendor binary.
 *
 * The definition order below is not the natural one: it makes g++ 4.1
 * emit the functions (and lay out the file statics) in the vendor's order
 * (unit-at-a-time; see notes 19).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qregexp.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpopupmenu.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include "hydcdsxdetailwnd.h"
#include "hydcddetailwnd.h"
#include "dictengine.h"
#include "dictdataparser.h"
#include "translatecanceler.h"
#include "captureword.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "nmcommonwidget.h"
#include "tts.h"

extern QString g_imageDir;

/* The selected text (handleTextSelected) for the popup menu's actions. */
static QString s_selText;

/* 1 while TTS is speaking: the TTS button then stops it. */
static unsigned short s_ttsState;

/* The attribute text from the engine (m_count * 2048 bytes; the
   constructor allocates it, closeEvent frees it). */
static char *s_buf;

void HYDCDSXDetailWnd::procSelTextSouci()
{
    DictQueryClient::Query(s_selText, DICT_SOUCI);
}

void HYDCDSXDetailWnd::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
}

void HYDCDSXDetailWnd::procSelTextCapture()
{
    captureWord(s_selText, m_pSel->rect, m_pSel->pos);
}

int HYDCDSXDetailWnd::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

/* Left/Right page the text; other keys repaint the title bar. The
   WindowDeactivate test inside the Accel branch can never be true
   (vendor). */
bool HYDCDSXDetailWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        TTS_PlayStop();
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Left) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_PageUp, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        } else if (ke->key() == Key_Right) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_PageDown, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        } else if (e->type() == QEvent::WindowDeactivate) {
            TTS_PlayStop();
        } else if (ke->key() == Key_Enter) {
            return TRUE;
        } else if (ke->key() == Key_Escape) {
            close(FALSE);
            return TRUE;
        }
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    } else if (e->type() == QEvent::WindowDeactivate) {
        TTS_PlayStop();
    }
    return NMQWidget::event(e);
}

/* Does nothing once the view has seen a tap (TranslateCanceler). */
void HYDCDSXDetailWnd::procTranslate()
{
    if (!m_pCanceler->m_bReported) {
        TTS_PlayStop();
        DictQueryClient::Query(s_selText, DICT_TRANSLATE);
    }
}

/* The TTS button: reads the visible text (tags replaced by "...") or stops
   the reading. The GBK copy gets 2 * length - 1 bytes: a text of only
   double-byte characters loses its last byte and has no terminating NUL
   (strncpy), so TTS reads past the buffer (vendor). */
void HYDCDSXDetailWnd::procTtsPressed()
{
    if (s_ttsState == 1 && TTS_GetCurrentState() == 0)
        s_ttsState = 0;
    QString text("");
    text = m_pView->visibleText();
    text.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    int len = text.length();
    printf(" length = %d \n ", len * 2);
#ifdef NOAH_HOST_PORT       /* room for all of it and the NUL */
    int size = len * 2 + 1;
#else
    int size = len * 2 - 1;
#ifndef __mips__
    if (len)
        size += 2;      /* vendor: no room for the NUL */
#endif
#endif
    char *buf = (char *)malloc(size);
    /* frees the NULL it just got (vendor) */
    if (!buf) {
        free(buf);
        return;
    }
    memset(buf, 0, size);
    strncpy(buf, QTextCodec::codecForName("gbk")->fromUnicode(text).data(), size);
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
    if (s_ttsState == 0) {
        TTS_PlayStop();
        s_ttsState = 1;
        TTS_PlaySound(param, buf);
    } else {
        s_ttsState = 0;
        TTS_PlayStop();
    }
    free(param);
    free(buf);
}

void HYDCDSXDetailWnd::tts(const char *text)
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

void HYDCDSXDetailWnd::procSelTextTTS()
{
    tts(QTextCodec::codecForName("gbk")->fromUnicode(s_selText).data());
}

void HYDCDSXDetailWnd::procSelTextSouju()
{
    DictQueryClient::Query(s_selText, DICT_SOUJU);
}

HYDCDSXDetailWnd::HYDCDSXDetailWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    clearWFlags(WStyle_Minimize);
    m_example = 1;
    m_count = 0;
    m_fontSize = 16;
    setFixedSize(320, 214);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    QString family("noah");
    QFont font0(family, 16);
    setFont(font0);
    m_pParser = new LmceParser(g_imageDir, 12);
    m_pCanceler = new TranslateCanceler(this);
    m_pSel = new HYDCDSXDetailSel;
    if (g_AttrIndex == -1 || g_AttrIndex == 0) {
        m_count = Lmce_GetExampleCount(g_dwOffset);
        printf("example count=====%d\n", m_count);
    }
    if (g_AttrIndex == 2)
        m_count = 25;
    qDebug("*****%d******\n", m_count);
    s_buf = (char *)malloc(m_count * 2048);
    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(0, 0, 320, 214);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->installEventFilter(m_pCanceler);
    CDictSetup setup;
    int size = setup.GetFontSize();
    if (size == FONTSIZE_SMALL)
        m_fontSize = 12;
    else if (size == FONTSIZE_MEDIUM)
        m_fontSize = 16;
    else if (size == FONTSIZE_LARGE)
        m_fontSize = 24;
    QFont font;
    font.setPointSize(m_fontSize);
    /* updates of the view's frame stay off; its viewport still paints
       (vendor) */
    m_pView->setUpdatesEnabled(FALSE);
    m_pView->setFont(font);
    m_pView->verticalScrollBar()->setLineStep(m_fontSize + 4);
    m_pSel->menu = new QPopupMenu(this, 0);
    m_pSel->menu->insertItem(tr("Capture Word"), this, SLOT(procSelTextCapture()));
    m_pSel->menu->insertItem(tr("TTS"), this, SLOT(procSelTextTTS()));
    m_pSel->menu->insertItem(tr("Translate"), this, SLOT(procSelTextTranslate()));
    m_pSel->menu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    m_pSel->menu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    SetCustomButtons(2);
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
}

void HYDCDSXDetailWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        TTS_PlayStop();
        magButtonClicked();
        break;
    case WindowDecorationInterface::ExtraB:
        procTtsPressed();
        break;
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

HYDCDSXDetailWnd::~HYDCDSXDetailWnd()
{
}

QString HYDCDSXDetailWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("Click to zoom in/out.");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("Click to play TTS voice of this screen.");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void HYDCDSXDetailWnd::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    p.drawPixmap(0, 200, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_attrsbanner_bg.png")));
    p.drawPixmap(0, 196, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_attrsbanner_bg.png")));
    p.end();
}

QImage HYDCDSXDetailWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    if ((state & 1) && (state & 2)) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_fontSize != 24)
                path += QString("/pics/np1000/dict/zoomin_clk.png");
            else
                path += QString("/pics/np1000/dict/zoomout_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            path += QString("/pics/np1000/dict/tts_clk.png");
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_fontSize != 24)
                path += QString("/pics/np1000/dict/zoomin.png");
            else
                path += QString("/pics/np1000/dict/zoomout.png");
            break;
        case WindowDecorationInterface::ExtraB:
            path += QString("/pics/np1000/dict/tts.png");
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

/* The attribute text of the entry at g_dwOffset. */
void HYDCDSXDetailWnd::initTextView()
{
    QString text;
    if (!m_pView)
        return;
    if (g_AttrIndex == -1 || g_AttrIndex == 0) {
        if (g_AttrIndex == -1) {
            memset(s_buf, 0, m_count * 2048);
            Lmce_GetExample(g_dwOffset, m_example, m_count * 2048, s_buf);
            text = QTextCodec::codecForName("gbk")->toUnicode(s_buf);
        }
        if (g_AttrIndex == 0) {
            for (unsigned int i = 0; i < m_count; i++) {
                memset(s_buf, 0, m_count * 2048);
                if (m_count > 1)
                    text += QString("%1%2%3%4").arg(QString("<b>")).arg((int)(i + 1))
                            .arg(QString("</b>")).arg(QString("."));
                Lmce_GetExample(g_dwOffset, i + 1, 2048, s_buf);
                text += QTextCodec::codecForName("gbk")->toUnicode(s_buf);
            }
        }
        text = m_pParser->ParseExample(text);
    } else if (g_AttrIndex == 2) {
        memset(s_buf, 0, m_count * 2048);
        Lmce_GetCompoundAttr(g_dwOffset, m_count * 2048, s_buf);
        text = m_pParser->ParseCompound(s_buf);
    } else {
        return;
    }
    m_text = text;
    m_pView->setText(m_text);
}

void HYDCDSXDetailWnd::closeEvent(QCloseEvent *e)
{
    TTS_PlayStop();
    s_ttsState = 0;
    free(s_buf);
    s_buf = 0;
    HYDCDDetailWnd *detail = (HYDCDDetailWnd *)parentWidget();
    g_bEntryByList = FALSE;
    detail->initTextView();
    detail->recorverCoordinate();
    QWidget::closeEvent(e);
}

/* The zoom button: 12 -> 16 -> 24 -> 12 points, saved in the settings. */
void HYDCDSXDetailWnd::magButtonClicked()
{
    CDictSetup setup;
    E_DICTSETUP_FONTSIZE size;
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
    m_pView->setText(m_text);
}

void HYDCDSXDetailWnd::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                       NMQTextView::TextSelectionMethod method)
{
    TTS_PlayStop();
    s_selText = "";
    if (method == NMQTextView::SelectByTap) {
        CaptureWord dlg(text, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
    } else {
        s_selText = text;
        m_pSel->rect = rect;
        m_pSel->pos = pos;
        m_pSel->menu->popup(pos);
    }
}

void HYDCDSXDetailWnd::procSelTextTranslate()
{
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}
