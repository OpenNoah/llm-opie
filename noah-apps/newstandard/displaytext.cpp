/*
 * displaytext.cpp: NKBDisplayText, the attribute and test analysis window
 * (see displaytext.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <qfont.h>
#include <qtimer.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include "nkbglobal.h"
#include "displaytext.h"
#include "nkbparser.h"
#include "translatecanceler_v3.h"
#include "captureword.h"
#include "dictquery.h"
#include "dictsetup.h"
#include "tts.h"

int NKBDisplayText::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

int NKBDisplayText::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
        return 1;
    default:
        /* the result is dropped (vendor) */
        NMQDialog::GetButtonIntervalWidth(b);
        break;
    }
    return 0;
}

/* Repaints the title bar strip (its buttons). */
void NKBDisplayText::repaintTitleBar()
{
    if (m_wFontSize == 24)
        m_bZoomIn = FALSE;
    else
        m_bZoomIn = TRUE;
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void NKBDisplayText::parseAndShow()
{
    QFont font;
    font.setPointSize(m_wFontSize);
    m_pView->setFont(font);
    m_pView->setText(m_text);
}

void NKBDisplayText::procZoom()
{
    TTS_PlayStop();
    if (m_wFontSize == 12)
        m_wFontSize = 16;
    else if (m_wFontSize == 16)
        m_wFontSize = 24;
    else if (m_wFontSize == 24)
        m_wFontSize = 12;
    repaintTitleBar();
    parseAndShow();
}

void NKBDisplayText::setFontSizeToDictSetup()
{
    E_DICTSETUP_FONTSIZE size;
    switch (m_wFontSize) {
    case 12:
        size = FONTSIZE_SMALL;
        break;
    case 24:
        size = FONTSIZE_LARGE;
        break;
    default:
        size = FONTSIZE_MEDIUM;
        break;
    }
    CDictSetup *setup = new CDictSetup;
    setup->SetFontSize(size);
    delete setup;
}

void NKBDisplayText::closeEvent(QCloseEvent *e)
{
    TTS_PlayStop();
    setFontSizeToDictSetup();
    emit sgl_close();
    NMQDialog::closeEvent(e);
}

void NKBDisplayText::getFontSizeFromDictSetup()
{
    CDictSetup *setup = new CDictSetup;
    E_DICTSETUP_FONTSIZE size = setup->GetFontSize();
    delete setup;
    switch (size) {
    case FONTSIZE_SMALL:
        m_wFontSize = 12;
        break;
    case FONTSIZE_MEDIUM:
        m_wFontSize = 16;
        break;
    case FONTSIZE_LARGE:
        m_wFontSize = 24;
        break;
    default:
        m_wFontSize = 16;
        break;
    }
}

void NKBDisplayText::initTrans()
{
    if (m_pCanceler) {
        delete m_pCanceler;
        m_pCanceler = 0;
    }
    m_pCanceler = new TranslateCanceler(this);
    m_pView->viewport()->installEventFilter(m_pCanceler);
}

void NKBDisplayText::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord cw(word, rect, pos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
}

void NKBDisplayText::procSelTextCapture()
{
    captureWord(m_selText, m_selRect, m_selPos);
}

void NKBDisplayText::procSelTextTranslate()
{
    m_pCanceler->m_bReported = FALSE;
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

/* The picture of a title button, as GetButtonImage() picks it. */
QString NKBDisplayText::loadBtnPic(WindowDecorationInterface::Button b, QString zoom, QString tts) const
{
    QString pic;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        pic = zoom;
        break;
    case WindowDecorationInterface::ExtraB:
        pic = tts;
        break;
    default:
        break;
    }
    return pic;
}

QString NKBDisplayText::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("字体放大缩小");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("TTS发音");
        break;
    default:
        tip = NMQDialog::GetButtonTip(b);
        break;
    }
    return tip;
}

void NKBDisplayText::procSelTextSouju()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

void NKBDisplayText::procSelTextSouci()
{
    DictQueryClient::Query(m_selText, DICT_SOUCI);
}

void NKBDisplayText::createWidget()
{
    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(0, 0, 320, 214);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->setBackgroundColor(Qt::white);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setVScrollBarMode(QScrollView::Auto);
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    m_pMenu = new QPopupMenu(this, 0);
    m_pMenu->insertItem(tr("屏幕取词"), this, SLOT(procSelTextCapture()));
    m_pMenu->insertItem(tr("TTS发音"), this, SLOT(procSelTextTTS()));
    m_pMenu->insertItem(tr("双向翻译"), this, SLOT(procSelTextTranslate()));
    m_pMenu->insertItem(tr("诺亚词霸"), this, SLOT(procSelTextSouci()));
    m_pMenu->insertItem(tr("句子搜学"), this, SLOT(procSelTextSouju()));
}

NKBDisplayText::NKBDisplayText(QString text, QWidget *parent, const char *name)
    : NMQDialog(parent, name, FALSE, 0)
{
    setCaption(tr("新课标"));
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setBackgroundColor(Qt::white);
    clearWFlags(WStyle_Minimize);
    m_text = text;
    m_pView = 0;
    m_pCanceler = 0;
    createWidget();
    parseAndShow();
    SetCustomButtons(2);
    initTrans();
    if (m_wFontSize == 24)
        m_bZoomIn = FALSE;
    else
        m_bZoomIn = TRUE;
    showMaximized();
}

QImage NKBDisplayText::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path("");
    QString tts("");
    QString zoom("");
    bool pressed = (state & 1) && (state & 2);
    if (pressed) {
        if (m_bZoomIn)
            zoom = "/pics/np1000/dict/zoomin_clk.png";
        else
            zoom = "/pics/np1000/dict/zoomout_clk.png";
        if (!g_bCanTTSSpeak)
            tts = "/pics/np1000/dict/tts_gry.png";
        else
            tts = "/pics/np1000/dict/tts_clk.png";
        path += loadBtnPic(b, zoom, tts);
    } else {
        if (m_bZoomIn)
            zoom = "/pics/np1000/dict/zoomin.png";
        else
            zoom = "/pics/np1000/dict/zoomout.png";
        if (!g_bCanTTSSpeak)
            tts = "/pics/np1000/dict/tts_gry.png";
        else
            tts = "/pics/np1000/dict/tts.png";
        path += loadBtnPic(b, zoom, tts);
    }
    if (path.isEmpty())
        return QImage(0);
    return QImage(Dict_qembed_findData(path.latin1()));
}

NKBDisplayText::~NKBDisplayText()
{
    if (m_pCanceler) {
        delete m_pCanceler;
        m_pCanceler = 0;
    }
    if (m_pView) {
        delete m_pView;
        m_pView = 0;
    }
}

/* A headword or a selected word without its mark ('+' or '*' in front) and
   the dictionary's own marks. */
void NKBDisplayText::disposeString(QString &s)
{
    QString text(s);
    if (text.isEmpty() || text.isNull())
        return;
    if (text[0] == '+' || text[0] == '*')
        text = text.right(text.length() - 1);
    NkbParser parser(QString(""), 16);
    s = parser.StripHeadword(text);
}

/* A tap selection captures the word; other selections open the menu. */
void NKBDisplayText::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                        NMQTextView::TextSelectionMethod method)
{
    QString word(text);
    TTS_PlayStop();
    if (method == 0) {
        disposeString(word);
        captureWord(word, rect, pos);
    } else {
        m_selText = text;
        m_selRect = rect;
        m_selPos = pos;
        m_pMenu->popup(pos, 0);
    }
}

void NKBDisplayText::procTranslate()
{
    if (m_pCanceler->m_bReported)
        return;
    DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

/* Reads text (GBK) with the settings of the "tts" Config. */
void NKBDisplayText::tts(const char *text)
{
    if (!g_bCanTTSSpeak)
        return;
    TTSParam *param = (TTSParam *)malloc(sizeof(TTSParam));
    if (param == 0)
        return;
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
    TTS_PlayStop();
    TTS_PlaySound(param, text);
    free(param);
}

/* Reads the text, or stops the reading. */
void NKBDisplayText::procTTS()
{
    if (TTS_GetCurrentState() == 1) {
        TTS_PlayStop();
        return;
    }
    QString s = QTextCodec::codecForName("gbk")->fromUnicode(m_pView->visibleText());
    s.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    tts(s.latin1());
}

void NKBDisplayText::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        procZoom();
        break;
    case WindowDecorationInterface::ExtraB:
        procTTS();
        break;
    default:
        NMQDialog::ButtonClicked(b);
        break;
    }
}

bool NKBDisplayText::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Escape) {
            close();
        } else if (ke->key() == Key_Left || ke->key() == Key_F9) {
            TTS_PlayStop();
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Prior, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        } else if (ke->key() == Key_Right || ke->key() == Key_F10) {
            TTS_PlayStop();
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Next, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        } else if (ke->key() == Key_Up || ke->key() == Key_Down || ke->key() == Key_Prior || ke->key() == Key_Next) {
            TTS_PlayStop();
            return FALSE;
        } else if (ke->key() == Key_F5) {
            procTTS();
            return FALSE;
        }
    } else if (e->type() == QEvent::WindowDeactivate) {
        TTS_PlayStop();
    }
    return NMQDialog::event(e);
}

void NKBDisplayText::procSelTextTTS()
{
    tts(QTextCodec::codecForName("gbk")->fromUnicode(m_selText).data());
}
