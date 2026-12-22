/*
 * necsxdetailwnd.cpp: NECSXDetailWnd (see necsxdetailwnd.h), a text
 * attribute of the entry shown in NECDetailWnd (its parent): the examples
 * (iFlag 0: all of them, -1: the one in m_example), the discrimination (7)
 * or the classification (9). Text selection offers capture, TTS,
 * translation and the 搜词/搜句 queries; the title bar has zoom and TTS.
 *
 * Reconstructed from the vendor binary.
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
#include "necsxdetailwnd.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif
#include "necdetailwnd.h"
#include "translatecanceler.h"
#include "captureword.h"
#include "nmcommonwidget.h"
#include "dictengine.h"
#include "dictdataparser.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "tts.h"

/* The selected text (handleTextSelected) for the popup menu's actions. */
static QString s_selText;

/* The attribute text (m_count * 800 bytes; the constructor allocates it,
   closeEvent frees it). */
static char *s_buf;

int NECSXDetailWnd::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

void NECSXDetailWnd::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
}

void NECSXDetailWnd::procSelTextCapture()
{
    captureWord(s_selText, m_pSel->rect, m_pSel->pos);
}

/* Zoom: the next font size (12, 16, 24, 12, ...), saved in the setup. */
void NECSXDetailWnd::magButtonClicked()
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
    QFont font(g_necFontFamily, m_fontSize, 50, FALSE);
    m_pView->setFont(font);
    QString text;
    NECEntryParser parser(QString::null, 16);
    text = parser.NecParseAttribute(s_buf);
    m_pView->setText(text);
}

QString NECSXDetailWnd::GetButtonTip(WindowDecorationInterface::Button b)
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

NECSXDetailWnd::~NECSXDetailWnd()
{
}

QImage NECSXDetailWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

/* The parent entry window is redrawn only when the font size changed. */
void NECSXDetailWnd::closeEvent(QCloseEvent *e)
{
    TTS_PlayStop();
    free(s_buf);
    s_buf = 0;
    isEntryByList = FALSE;
    if (m_baseFontSize != m_fontSize)
        ((NECDetailWnd *)parentWidget())->initTextView();
    isEntryByList = TRUE;
    QWidget::closeEvent(e);
}

void NECSXDetailWnd::tts(const char *text)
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

void NECSXDetailWnd::procSelTextSouju()
{
    DictQueryClient::Query(s_selText, DICT_SOUJU);
}

void NECSXDetailWnd::procSelTextSouci()
{
    DictQueryClient::Query(s_selText, DICT_SOUCI);
}

/* Does nothing once the view has seen a tap (TranslateCanceler). */
void NECSXDetailWnd::procTranslate()
{
    if (!m_pCanceler->m_bReported) {
        TTS_PlayStop();
        DictQueryClient::Query(s_selText, DICT_TRANSLATE);
    }
}

void NECSXDetailWnd::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    p.drawPixmap(0, 200, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_attrsbanner_bg.png")));
    p.drawPixmap(0, 196, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_attrsbanner_bg.png")));
    p.end();
}

NECSXDetailWnd::NECSXDetailWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    m_fontSize = 16;
    clearWFlags(WStyle_Minimize);
    m_example = 1;
    m_count = 0;
    setFixedSize(320, 214);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    m_pCanceler = new TranslateCanceler(this);
    m_pSel = new NECSXDetailSel;
    if (iFlag == -1 || iFlag == 0)
        m_count = NEC_GetExampleCount(dwOffset);
    else if (iFlag == 7)
        m_count = 1;
    else if (iFlag == 9)
        m_count = 5;
    qDebug("*****%d******\n", m_count);
    s_buf = (char *)malloc(m_count * 800);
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
    QFont font(g_necFontFamily, m_fontSize, 50, FALSE);
    m_pView->setUpdatesEnabled(FALSE);
    m_pView->setFont(font);
    m_pView->verticalScrollBar()->setLineStep(m_fontSize + 4);
    m_pSel->menu = new QPopupMenu(this, 0);
    m_pSel->menu->insertItem(tr("Cature Word"), this, SLOT(procSelTextCapture()));
    m_pSel->menu->insertItem(tr("TTS发音"), this, SLOT(procSelTextTTS()));
    m_pSel->menu->insertItem(tr("Translate"), this, SLOT(procSelTextTranslate()));
    m_pSel->menu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    m_pSel->menu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    SetCustomButtons(2);
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
#ifdef NOAH_HOST_RESIZE
    (new NoahPage(this))->add(m_pView, 0, 0, NoahPage::End, NoahPage::End);
#endif
}

void NECSXDetailWnd::procSelTextTTS()
{
#ifdef NOAH_HOST_PORT       /* host builds: no speech engine */
    noahNotSupported();
    return;
#endif
    tts(QTextCodec::codecForName("gbk")->fromUnicode(s_selText).data());
}

void NECSXDetailWnd::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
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

void NECSXDetailWnd::procSelTextTranslate()
{
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

/* Reads the visible text aloud (tags become "..."); pressed again while
   reading, stops. The GBK copy gets 2 * length - 1 bytes: a text of only
   double-byte characters loses its last byte and has no terminating NUL
   (strncpy), so TTS reads past the buffer (vendor). */
void NECSXDetailWnd::procTtsPressed()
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

/* Keys: Left/F9 and Right/F10 page the text, Esc closes, F5 reads aloud
   (any other key stops the reading first); other keys repaint the title
   bar. */
bool NECSXDetailWnd::event(QEvent *e)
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

void NECSXDetailWnd::ButtonClicked(WindowDecorationInterface::Button b)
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

/* The attribute text at dwOffset: example m_example (iFlag -1), all
   examples numbered (0; the closing tag is "<\b>", a backspace, vendor),
   the discrimination (7) or the classification (9). The numbered examples
   go back into s_buf (m_count * 800 bytes) with their markup added, which
   can overflow it when the examples come close to 800 bytes each
   (vendor). */
void NECSXDetailWnd::initTextView()
{
    if (iFlag == -1) {
        memset(s_buf, 0, m_count * 800);
        NEC_GetExample(dwOffset, m_example, m_count * 800, s_buf);
    }
    if (iFlag == 0) {
        QString examples;
        for (unsigned int i = 0; i < m_count; ) {
            memset(s_buf, 0, m_count * 800);
            if (m_count != 1)
                examples += QString("%1%2%3%4%5").arg(QString("&nbsp;&nbsp;")).arg(QString("<b>"))
                        .arg((int)(i + 1)).arg(QString("<\b>")).arg(QString("."));
            else
                examples += QString("%1").arg(QString("&nbsp;&nbsp;"));
            i++;
            NEC_GetExample(dwOffset, i, 800, s_buf);
            examples += QString(s_buf) + "<br>";
        }
        memset(s_buf, 0, m_count * 800);
#ifdef __mips__
        strcpy(s_buf, examples.latin1());
#else
        if (examples.length() >= m_count * 800) {
            free(s_buf);
            s_buf = (char *)malloc(examples.length() + 1);
        }
        strcpy(s_buf, examples.latin1());
#endif
    }
    if (iFlag == 7) {
        memset(s_buf, 0, m_count * 800);
        NEC_GetDiscrimination(dwOffset, m_count * 800, s_buf);
    }
    if (iFlag == 9) {
        memset(s_buf, 0, m_count * 800);
        NEC_GetClassification(dwOffset, m_count * 800, s_buf);
    }
    if (!m_pView)
        return;
    QString text;
    NECEntryParser parser(QString::null, 16);
    text = parser.NecParseAttribute(s_buf);
    m_pView->setText(text);
}
