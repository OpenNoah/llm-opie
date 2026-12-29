/*
 * nm_wnd_version.cpp: NM_WND_Version (see nm_wnd_version.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qtimer.h>
#include <qimage.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include "nm_wnd_version.h"
#include "nm_wnd_ee_detail.h"
#include "captureword.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "tts.h"

/* The selected text and its popup menu. */
struct VersionSel {
    QPopupMenu *menu;           /* +0x00 */
    QString text;               /* +0x04 */
    QRect rect;                 /* +0x08 */
    QPoint pos;                 /* +0x18 */
    int i020;                   /* +0x20 not used */
};

NM_WND_Version::NM_WND_Version(QWidget *parent, const char *name, WFlags f)
    : AbstractWnd(parent, name, f, FALSE), m_fontSize(16), m_pSel(0), m_flag(WND_VERSION)
{
    clearWFlags(WStyle_ContextHelp);
    SetCustomButtons(2);
    qt_vendor_reserved = TRUE;
    InitConstructData();
}

int NM_WND_Version::InitConstructData()
{
    setFixedSize(320, 214);
    m_pSel = new VersionSel;
    setCaption(tr("Introduction"));
    m_pView = new NMQTextView(this, 0);
    m_pView->setFixedSize(320, 214);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    CDictSetup setup;
    E_DICTSETUP_FONTSIZE size = setup.GetFontSize();
    if (size == FONTSIZE_SMALL)
        m_fontSize = 12;
    else if (size == FONTSIZE_MEDIUM)
        m_fontSize = 16;
    else if (size == FONTSIZE_LARGE)
        m_fontSize = 24;
    gs_LongmanPointSize = m_fontSize;
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setUpdatesEnabled(FALSE);
    m_pView->setFont(font);
    m_pView->verticalScrollBar()->setLineStep(m_fontSize + 4);
    m_pView->setUpdatesEnabled(TRUE);
    m_pView->setText(tr("IntroductionDetail"));
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& , NMQTextView::TextSelectionMethod )));
    char path[128] = "";
    strcpy(path, getenv("OPIEDIR"));
    strcat(path, "/data/tts/");
    strcat(path, "Resource.dat");
    TTS_Init(path);
    m_pSel->menu = new QPopupMenu(this, 0);
    m_pSel->menu->insertItem(tr("Cature Word"), this, SLOT(procSelTextCapture()));
    m_pSel->menu->insertItem(tr("TTS"), this, SLOT(procSelTextTTS()));
    m_pSel->menu->insertItem(tr("Translate"), this, SLOT(procSelTextTranslate()));
    m_pSel->menu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    m_pSel->menu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    return 1;
}

void NM_WND_Version::procTranslate()
{
    DictQueryClient::Query(m_pSel->text, DICT_TRANSLATE);
}

/* Left/F9 and Right/F10 page the text, F5 reads aloud (any other key stops
   the reading). */
bool NM_WND_Version::event(QEvent *e)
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
        } else if (ke->key() == Key_F5) {
            tts();
            return TRUE;
        }
    }
    return AbstractWnd::event(e);
}

void NM_WND_Version::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        stopTTS();
        zoom();
        break;
    case WindowDecorationInterface::ExtraB:
        tts();
        break;
    default:
        break;
    }
}

/* Reads the visible text aloud (tags as "..."), or stops. */
void NM_WND_Version::tts()
{
    if (TTS_GetCurrentState() == 1) {
        stopTTS();
        return;
    }
    QString text = m_pView->visibleText();
    text = text.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    tts(QTextCodec::codecForName("gbk")->fromUnicode(text).data());
}

void NM_WND_Version::procSelTextTTS()
{
    tts(QTextCodec::codecForName("gbk")->fromUnicode(m_pSel->text).data());
}

void NM_WND_Version::tts(const char *text)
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

NM_WND_Version::~NM_WND_Version()
{
    FreeConstructData();
}

int NM_WND_Version::FreeConstructData()
{
    if (m_pView) {
        delete m_pView;
        m_pView = 0;
    }
    if (m_pSel) {
        delete m_pSel;
        m_pSel = 0;
    }
    return 1;
}

int NM_WND_Version::InitActivateData()
{
    if (m_fontSize != gs_LongmanPointSize) {
        m_fontSize = gs_LongmanPointSize;
        procFontSizeChanged();
        m_pView->setText(tr("IntroductionDetail"));
    }
    return 1;
}

QImage NM_WND_Version::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path("/pics/np1000/dict/");
    bool pressed = (state & 1) && (state & 2);
    if (b == WindowDecorationInterface::ExtraA) {
        if (m_fontSize != 24)
            path += QString(pressed ? "zoomin_clk.png" : "zoomin.png");
        else
            path += QString(pressed ? "zoomout_clk.png" : "zoomout.png");
    } else if (b == WindowDecorationInterface::ExtraB) {
        path += QString(pressed ? "tts_clk.png" : "tts.png");
    }
    return QImage(Dict_qembed_findData(path.latin1()));
}

/* The next point size: 12, 16, 24, 12, ... */
void NM_WND_Version::zoom()
{
    static const int sizes[3] = { 12, 16, 24 };
    for (int i = 0; i < 3; i++) {
        if (m_fontSize == sizes[i]) {
            m_fontSize = sizes[(i + 1) % 3];
            gs_LongmanPointSize = m_fontSize;
            break;
        }
    }
    procFontSizeChanged();
    m_pView->setText(m_pView->text());
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void NM_WND_Version::procSelTextSouju()
{
    DictQueryClient::Query(m_pSel->text, DICT_SOUJU);
}

void NM_WND_Version::procSelTextSouci()
{
    DictQueryClient::Query(m_pSel->text, DICT_SOUCI);
}

QString NM_WND_Version::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        return tr("Click to zoom in/out.");
    case WindowDecorationInterface::ExtraB:
        return tr("Click to play TTS voice of this screen.");
    default:
        return QString();
    }
}

void NM_WND_Version::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                        NMQTextView::TextSelectionMethod method)
{
    stopTTS();
    if (method == NMQTextView::SelectByTap) {
        CaptureWord dlg(text, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
    } else {
        m_pSel->text = text;
        m_pSel->rect = rect;
        m_pSel->pos = pos;
        m_pSel->menu->popup(pos, 0);
    }
}

void NM_WND_Version::stopTTS()
{
    TTS_PlayStop();
}

void NM_WND_Version::procFontSizeChanged()
{
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setUpdatesEnabled(FALSE);
    m_pView->setFont(font);
    m_pView->verticalScrollBar()->setLineStep(m_fontSize + 4);
    CDictSetup setup;
    E_DICTSETUP_FONTSIZE size;          /* not set for another m_fontSize (vendor) */
#ifndef __mips__
    size = FONTSIZE_SMALL;
#endif
    if (m_fontSize == 12)
        size = FONTSIZE_SMALL;
    else if (m_fontSize == 16)
        size = FONTSIZE_MEDIUM;
    else if (m_fontSize == 24)
        size = FONTSIZE_LARGE;
    setup.SetFontSize(size);
    m_pView->setUpdatesEnabled(TRUE);
}

void NM_WND_Version::procSelTextTranslate()
{
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

void NM_WND_Version::procSelTextCapture()
{
    captureWord(m_pSel->text, m_pSel->rect, m_pSel->pos);
}

void NM_WND_Version::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
    m_pView->clearSelection();
}

int NM_WND_Version::FreeActivateData()
{
    return 1;
}

T_WndFlag NM_WND_Version::Flag() const
{
    return m_flag;
}
