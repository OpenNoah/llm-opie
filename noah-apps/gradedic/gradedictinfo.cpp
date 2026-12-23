/*
 * gradedictinfo.cpp: GRADEDictInfo (see gradedictinfo.h), the "About"
 * window: the dictionary's introduction in a text view. Selected text can
 * be captured, read out, translated or searched for; the title bar has a
 * zoom button (three font sizes) and a TTS button (reads the visible text).
 *
 * Reconstructed from the vendor binary. The definition order is the
 * search result (notes 26) closest to the vendor's address order (32 of
 * 35 functions in order); it is not the address order itself.
 * Same window as newecdic's NECDictInfo, with a stopTTS() wrapper, a
 * background picture and no closeEvent.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qtimer.h>
#include <qregexp.h>
#include <qpixmap.h>
#include <qpopupmenu.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include "gradedictinfo.h"
/* the newer TranslateCanceler revision, not translatecanceler_v1.h: see there. */
#include "translatecanceler.h"
#include "captureword.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "nmcommonwidget.h"
#include "tts.h"

/* The selected text (handleTextSelected) for the popup menu's actions. */
static QString s_selText;

void GRADEDictInfo::procSelTextTTS()
{
    tts(QTextCodec::codecForName("gbk")->fromUnicode(s_selText).data());
}

GRADEDictInfo::~GRADEDictInfo()
{
}

void GRADEDictInfo::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
}

void GRADEDictInfo::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                       NMQTextView::TextSelectionMethod method)
{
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

void GRADEDictInfo::procSelTextTranslate()
{
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

void GRADEDictInfo::stopTTS()
{
    TTS_PlayStop();
}

/* The zoom button: 12 -> 16 -> 24 -> 12 points, saved in the settings. */
void GRADEDictInfo::magButtonClicked()
{
    stopTTS();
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
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    m_pView->setText(tr("Introduction"));
}

QString GRADEDictInfo::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("缩放");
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

GRADEDictInfo::GRADEDictInfo(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_fontSize(16)
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("concisece"));
    setFixedSize(320, 214);
    setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_CATEGORY_BG.png")));
    m_pCanceler = new TranslateCanceler(this);
    m_pSel = new GRADEDictInfoSel;
    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(0, 0, 320, 214);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setText(tr("Introduction"));
    if (TTS_Init((g_tGrade.opiePath + "/data/tts/" + "Resource.dat").ascii()) == 0)
        qDebug("******************WARNING:Tts_Init seccess\n");
    else
        qDebug("******************WARNING:Tts_Init failed\n");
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
    m_pSel->menu->insertItem(tr("屏幕取词"), this, SLOT(procSelTextCapture()));
    m_pSel->menu->insertItem(tr("TTS发音"), this, SLOT(procSelTextTTS()));
    m_pSel->menu->insertItem(tr("双向翻译"), this, SLOT(procSelTextTranslate()));
    m_pSel->menu->insertItem(tr("诺亚词霸"), this, SLOT(procSelTextSouci()));
    m_pSel->menu->insertItem(tr("句子搜学"), this, SLOT(procSelTextSouju()));
    SetCustomButtons(2);
    setFocusProxy(m_pView);
    move(-1, -1);
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
}

void GRADEDictInfo::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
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

/* The TTS button: reads the visible text (tags replaced by "...") or,
   while reading, stops. The GBK copy gets 2 * length - 1 bytes: a text of
   only double-byte characters loses its last byte and has no terminating
   NUL (strncpy), so TTS reads past the buffer (vendor). */
void GRADEDictInfo::procTtsPressed()
{
    if (TTS_GetCurrentState() == 1) {
        stopTTS();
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
    if (buf) {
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
}

void GRADEDictInfo::procSelTextCapture()
{
    captureWord(s_selText, m_pSel->rect, m_pSel->pos);
}

void GRADEDictInfo::tts(const char *text)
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

int GRADEDictInfo::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

void GRADEDictInfo::procSelTextSouju()
{
    DictQueryClient::Query(s_selText, DICT_SOUJU);
}

void GRADEDictInfo::procSelTextSouci()
{
    DictQueryClient::Query(s_selText, DICT_SOUCI);
}

/* Does nothing once the view has seen a tap (TranslateCanceler). */
void GRADEDictInfo::procTranslate()
{
    if (!m_pCanceler->m_bReported)
        DictQueryClient::Query(s_selText, DICT_TRANSLATE);
}

QImage GRADEDictInfo::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

/* Left/F9 and Right/F10 page the text, Esc closes, F5 reads aloud (any
   other key stops the reading first). WindowDeactivate stops the reading. */
bool GRADEDictInfo::event(QEvent *e)
{
    if (e->type() == QEvent::WindowDeactivate) {
        stopTTS();
    } else if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() != Key_F5)
            stopTTS();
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
    }
    return NMQWidget::event(e);
}
