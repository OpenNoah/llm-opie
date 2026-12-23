/*
 * lmecdetaiexample.cpp: LmecDetaiExample (see lmecdetaiexample.h), the
 * examples of the entry shown in LmecDetailWnd (its parent): all of them, or
 * the one whose picture was tapped (m_example). Text selection offers
 * capture, TTS, translation and the 搜词/搜句 queries; the title bar has
 * zoom and TTS.
 *
 * Reconstructed from the vendor binary.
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
#include "lmecdetaiexample.h"
#include "lmecdetailwnd.h"
#include "translatecanceler.h"
#include "captureword.h"
#include "nmcommonwidget.h"
#include "lmecengine.h"
#include "longmanentryparser.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "tts.h"

/* The selected text (handleTextSelected) for the popup menu's actions. */
static QString s_selText;

LmecDetaiExample::LmecDetaiExample(unsigned int offset, QWidget *parent, const char *name, WFlags f,
                                   bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_bAll(TRUE)
{
    m_fontSize = 16;
    m_offset = offset;
    m_example = 0;
    m_count = 0;
    m_text = QString::null;
    clearWFlags(WStyle_Minimize);
    setFixedSize(320, 214);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    m_pCanceler = new TranslateCanceler(this);
    m_pSel = new LmecDetaiExampleSel;
    if (m_bAll) {
        m_count = Lmec_GetSubAttrCntByAddr(0, m_offset);
        if (m_count == 0xffffffff)
            return;
    } else {
        m_count = 1;
    }
    m_pBuf = (char *)malloc(m_count * 832);
    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(0, 0, 320, 214);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->installEventFilter(m_pCanceler);
    CDictSetup setup;
    E_DICTSETUP_FONTSIZE size = setup.GetFontSize();
    if (size == FONTSIZE_SMALL)
        m_fontSize = 12;
    else if (size == FONTSIZE_MEDIUM)
        m_fontSize = 16;
    else if (size == FONTSIZE_LARGE)
        m_fontSize = 24;
    m_baseFontSize = m_fontSize;
    QFont font(g_lmecFontFamily, m_fontSize, 50, FALSE);
    m_pView->setUpdatesEnabled(FALSE);
    m_pView->setFont(font);
    m_pView->verticalScrollBar()->setLineStep(m_fontSize + 4);
    m_pSel->menu = new QPopupMenu(this, 0);
    m_pSel->menu->insertItem(tr("Cature Word"), this, SLOT(procSelTextCapture()));
    m_pSel->menu->insertItem(tr("TTS"), this, SLOT(procSelTextTTS()));
    m_pSel->menu->insertItem(tr("Translate"), this, SLOT(procSelTextTranslate()));
    m_pSel->menu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    m_pSel->menu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    SetCustomButtons(2);
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
}

LmecDetaiExample::~LmecDetaiExample()
{
}

QString LmecDetaiExample::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("zoom");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("TTS");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

QImage LmecDetaiExample::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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
        default:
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
        default:
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

void LmecDetaiExample::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        TTS_PlayStop();
        magButtonClicked();
        break;
    case WindowDecorationInterface::ExtraB:
        procTtsPressed();
        break;
    default:
        break;
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

/* Zoom: the next font size (12, 16, 24, 12, ...), saved in the setup. */
void LmecDetaiExample::magButtonClicked()
{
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
    QFont font(g_lmecFontFamily, m_fontSize, 50, FALSE);
    m_pView->setFont(font);
    initTextView();
}

/* Several examples are numbered. The buffer's first 4 bytes are cleared
   only: the vendor took sizeof the pointer. */
void LmecDetaiExample::initTextView()
{
    m_text = QString::null;
    LongmanEntryParser parser("/opt/QtPalmtop/pics/np1000/dict/", 16);
    if (m_bAll) {
        for (unsigned int i = 0; i < m_count; i++) {
            memset(m_pBuf, 0, 4);
            Lmec_GetExampAttrContentByIndex(m_offset, i, m_pBuf);
            if (m_count != 1)
                m_text += QString("%1%2%3%4%5").arg(QString("&nbsp;&nbsp;")).arg(QString("<b>"))
                        .arg(i + 1).arg(QString("</b>")).arg(QString("."));
            else
                m_text += QString("%1").arg(QString("&nbsp;&nbsp;"));
            m_text += parser.ParseAttribute(m_pBuf);
            m_text += QString("<br>");
        }
    } else {
        memset(m_pBuf, 0, 4);
        Lmec_GetExampAttrContentByIndex(m_offset, m_example, m_pBuf);
        m_text += QString("%1").arg(QString("  "));
        m_text += parser.ParseAttribute(m_pBuf);
    }
    m_pView->setText(m_text);
}

/* Keys: Left/F9 and Right/F10 page the text, Esc closes, F5 reads aloud
   (any other key stops the reading first); other keys repaint the title
   bar. */
bool LmecDetaiExample::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() != Key_F5)
            TTS_PlayStop();
        if (ke->key() == Key_Left || ke->key() == Key_F9) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_PageUp, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        } else if (ke->key() == Key_Right || ke->key() == Key_F10) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_PageDown, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        } else if (ke->key() == Key_Enter) {
            return TRUE;
        } else if (ke->key() == Key_Escape) {
            close(FALSE);
            return TRUE;
        } else if (ke->key() == Key_F5) {
            procTtsPressed();
            return TRUE;
        }
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    } else if (e->type() == QEvent::WindowDeactivate) {
        TTS_PlayStop();
    }
    return NMQWidget::event(e);
}

/* Reads the visible text aloud (tags become "..."); pressed again while
   reading, stops. The GBK copy gets 2 * length - 1 bytes: a text of only
   double-byte characters loses its last byte and has no terminating NUL
   (strncpy), so TTS reads past the buffer (vendor). */
void LmecDetaiExample::procTtsPressed()
{
    if (TTS_GetCurrentState() == 1) {
        TTS_PlayStop();
        return;
    }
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
    TTS_PlaySound(param, buf);
    free(param);
    free(buf);
}

void LmecDetaiExample::procSelTextTTS()
{
    tts(QTextCodec::codecForName("gbk")->fromUnicode(s_selText).data());
}

void LmecDetaiExample::tts(const char *text)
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

void LmecDetaiExample::procSelTextSouju()
{
    DictQueryClient::Query(s_selText, DICT_SOUJU);
}

void LmecDetaiExample::procSelTextSouci()
{
    DictQueryClient::Query(s_selText, DICT_SOUCI);
}

/* Does nothing once the view has seen a tap (TranslateCanceler). */
void LmecDetaiExample::procTranslate()
{
    if (!m_pCanceler->m_bReported) {
        TTS_PlayStop();
        DictQueryClient::Query(s_selText, DICT_TRANSLATE);
    }
}

/* The parent entry window is redrawn only when the font size changed. */
void LmecDetaiExample::closeEvent(QCloseEvent *e)
{
    TTS_PlayStop();
    if (m_pBuf) {
        free(m_pBuf);
        m_pBuf = 0;
    }
    isEntryByList = FALSE;
    if (m_baseFontSize != m_fontSize) {
        LmecDetailWnd *detail = (LmecDetailWnd *)parentWidget();
        printf("LmecDetaiExample::closeEvent");
        detail->initTextView();
    }
    isEntryByList = TRUE;
    QWidget::closeEvent(e);
}

void LmecDetaiExample::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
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
        m_pSel->menu->popup(pos, 0);
    }
}

void LmecDetaiExample::procSelTextCapture()
{
    captureWord(s_selText, m_pSel->rect, m_pSel->pos);
}

void LmecDetaiExample::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
}

void LmecDetaiExample::procSelTextTranslate()
{
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

int LmecDetaiExample::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}
