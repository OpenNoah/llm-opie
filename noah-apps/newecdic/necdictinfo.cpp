/*
 * necdictinfo.cpp: NECDictInfo (see necdictinfo.h), the "About" window:
 * the dictionary's introduction in a text view. Selected text can be
 * captured, read out, translated or searched for; the title bar has a
 * zoom button (three font sizes) and a TTS button (reads the visible text).
 *
 * Reconstructed from the vendor binary. The functions are defined in the
 * vendor's address order.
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
#include "necdictinfo.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif
#include "translatecanceler.h"
#include "captureword.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "nmcommonwidget.h"
#include "tts.h"

extern QString NEC_opiepath;

/* The selected text (handleTextSelected) for the popup menu's actions. */
static QString s_selText;

int NECDictInfo::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

void NECDictInfo::ButtonClicked(WindowDecorationInterface::Button b)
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

void NECDictInfo::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
}

void NECDictInfo::procSelTextCapture()
{
    captureWord(s_selText, m_pSel->rect, m_pSel->pos);
}

void NECDictInfo::procSelTextSouju()
{
    DictQueryClient::Query(s_selText, DICT_SOUJU);
}

void NECDictInfo::procSelTextSouci()
{
    DictQueryClient::Query(s_selText, DICT_SOUCI);
}

NECDictInfo::~NECDictInfo()
{
}

/* Does nothing once the view has seen a tap (TranslateCanceler). */
void NECDictInfo::procTranslate()
{
    if (!m_pCanceler->m_bReported) {
        TTS_PlayStop();
        DictQueryClient::Query(s_selText, DICT_TRANSLATE);
    }
}

void NECDictInfo::closeEvent(QCloseEvent *e)
{
    TTS_PlayStop();
    QWidget::closeEvent(e);
}

/* The zoom button: 12 -> 16 -> 24 -> 12 points, saved in the settings. */
void NECDictInfo::magButtonClicked()
{
    TTS_PlayStop();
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

void NECDictInfo::tts(const char *text)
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

NECDictInfo::NECDictInfo(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    clearWFlags(WStyle_ContextHelp);
    m_pCanceler = new TranslateCanceler(this);
    m_pSel = new NECDictInfoSel;
    setCaption(tr("concisece"));
    setFixedSize(320, 214);
    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(0, 0, 320, 214);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->installEventFilter(m_pCanceler);
    if (TTS_Init((NEC_opiepath + "/data/tts/" + "Resource.dat").ascii()) == 0)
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
    m_pSel->menu = new QPopupMenu(this, 0);
    m_pSel->menu->insertItem(tr("Cature Word"), this, SLOT(procSelTextCapture()));
    m_pSel->menu->insertItem(tr("TTS发音"), this, SLOT(procSelTextTTS()));
    m_pSel->menu->insertItem(tr("Translate"), this, SLOT(procSelTextTranslate()));
    m_pSel->menu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    m_pSel->menu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    QFont font;
    font.setPointSize(m_fontSize);
    /* updates of the view's frame stay off; its viewport still paints
       (vendor) */
    m_pView->setUpdatesEnabled(FALSE);
    m_pView->setFont(font);
    m_pView->verticalScrollBar()->setLineStep(m_fontSize + 4);
    m_pView->setText(tr("Introduction"));
    SetCustomButtons(2);
    setFocusProxy(m_pView);
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
#ifdef NOAH_HOST_RESIZE
    (new NoahPage(this))->add(m_pView, 0, 0, NoahPage::End, NoahPage::End);
#endif
    move(-1, -1);
    show();
}

QImage NECDictInfo::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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
   other key stops the reading first). Also taken for WindowDeactivate
   (25), whose plain QEvent has no key field: the "key" read there is
   whatever follows the event object (vendor). */
bool NECDictInfo::event(QEvent *e)
{
    if (e->type() == QEvent::Accel || e->type() == QEvent::WindowDeactivate) {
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
    }
    return NMQWidget::event(e);
}

void NECDictInfo::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                     NMQTextView::TextSelectionMethod method)
{
    TTS_PlayStop();
    s_selText = "";
    if (method == NMQTextView::SelectByTap) {
        CaptureWord dlg(text, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
        m_pView->clearSelection();
    } else {
        s_selText = text;
        m_pSel->rect = rect;
        m_pSel->pos = pos;
        m_pSel->menu->popup(pos);
    }
}

void NECDictInfo::procSelTextTranslate()
{
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

QString NECDictInfo::GetButtonTip(WindowDecorationInterface::Button b)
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

/* The TTS button: reads the visible text (tags replaced by "...") or,
   while reading, stops. The GBK copy gets 2 * length - 1 bytes: a text of
   only double-byte characters loses its last byte and has no terminating
   NUL (strncpy), so TTS reads past the buffer (vendor). */
void NECDictInfo::procTtsPressed()
{
#ifdef NOAH_HOST_PORT       /* host builds: no speech engine */
    noahNotSupported();
    return;
#endif
    if (TTS_GetCurrentState() == 1) {
        TTS_PlayStop();
        return;
    }
    QString text("");
    text = m_pView->visibleText();
    text.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    int len = text.length();
    printf(" length = %d \n ", len * 2);
    int size = len * 2 - 1;
#ifndef __mips__
    if (len)
        size += 2;      /* vendor: no room for the NUL */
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

void NECDictInfo::procSelTextTTS()
{
#ifdef NOAH_HOST_PORT       /* host builds: no speech engine */
    noahNotSupported();
    return;
#endif
    tts(QTextCodec::codecForName("gbk")->fromUnicode(s_selText).data());
}
