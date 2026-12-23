/*
 * cddetailwnd.cpp: CDDetailWnd (see cddetailwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qtimer.h>
#include <qevent.h>
#include <qregexp.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpopupmenu.h>
#include <qtextcodec.h>
#include <qapplication.h>
#include <qpe/config.h>
#include "cddetailwnd.h"
#include "clsfyengine.h"
/* the older TranslateCanceler revision: see translatecanceler_v1.h */
#include "translatecanceler_v1.h"
#include "captureword.h"
#include "dictquery.h"
#include "nmcommonwidget.h"
#include "speakword.h"
#include "tts.h"

/* The selected text (handleTextSelected) for the popup menu's actions. */
static QString s_selText;

QString CD_opiepath = getenv("OPIEDIR");

/* U+000B..U+001F in the texts: the private-use characters of the data's
   font (U+000D stays). As in libdictDataParser. */
static const unsigned short s_headwordChars[21] = {
    0xe54f, 0xe551, 0x000d, 0xe558, 0xe559, 0xe55a, 0xe55b, 0xe55c,
    0xe566, 0xe544, 0xe529, 0xe527, 0xe532, 0xe534, 0xe53b, 0xe535,
    0xe53d, 0xe565, 0xe533, 0xe52e, 0xe53a,
};

void CDDetailWnd::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
}

CDDetailWnd::CDDetailWnd(unsigned int index, QWidget *parent, const char *name, WFlags f,
                         bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_index(index)
{
    m_pSel = new CDDetailSel;
    m_pCanceler = new TranslateCanceler(this);
    setFixedSize(320, 240);
    clearWFlags(WStyle_Minimize);
    SetCustomButtons(0);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    TTS_Init((CD_opiepath + "/data/tts/" + "Resource.dat").ascii());
    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(0, 0, 320, 216);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setTextFormat(Qt::RichText);
    QFont font(g_cdFontFamily, 16, 50, FALSE);
    m_pView->setFont(font);
    initList();
    showMaximized();
    m_pSel->menu = new QPopupMenu(this, 0);
    m_pSel->menu->insertItem(tr("屏幕取词"), this, SLOT(procSelTextCapture()));
    m_pSel->menu->insertItem(tr("TTS发音"), this, SLOT(procSelTextTTS()));
    m_pSel->menu->insertItem(tr("双向翻译"), this, SLOT(procSelTextTranslate()));
    m_pSel->menu->insertItem(tr("诺亚词霸"), this, SLOT(procSelTextSouci()));
    m_pSel->menu->insertItem(tr("句子搜学"), this, SLOT(procSelTextSouju()));
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
}

CDDetailWnd::~CDDetailWnd()
{
}

void CDDetailWnd::closeEvent(QCloseEvent *e)
{
    TTS_PlayStop();
    QWidget::closeEvent(e);
}

void CDDetailWnd::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                     NMQTextView::TextSelectionMethod method)
{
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

void CDDetailWnd::procSelTextTranslate()
{
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

QString &CDDetailWnd::doHeadwordReplace(QString &s) const
{
    for (int i = 0; i < s.length(); i++) {
        QChar c = s.at(i);
        if (c.unicode() > 10 && c.unicode() < 0x20)
            s[i] = QChar(s_headwordChars[c.latin1() - 0xb]);
    }
    return s;
}

bool CDDetailWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel || e->type() == QEvent::WindowDeactivate) {
        TTS_PlayStop();
#ifdef NOAH_HOST_PORT
        if (e->type() == QEvent::WindowDeactivate)  /* no key event */
            return NMQWidget::event(e);
#endif
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Left || ke->key() == Key_F9) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Prior, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        } else if (ke->key() == Key_Right || ke->key() == Key_F10) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Next, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        } else if (ke->key() == Key_Enter) {
            return TRUE;
        } else if (ke->key() == Key_Escape) {
            Speakword_Final();
            close(FALSE);
            return TRUE;
        }
    }
    return NMQWidget::event(e);
}

void CDDetailWnd::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    p.drawPixmap(0, 196, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_attrsbanner_bg.png")));
    p.end();
}

void CDDetailWnd::initList()
{
    char *buf = (char *)malloc(0x24f6);
    memset(buf, 0, 0x24f6);
    if (ClsfyGetTextContByAddr(m_index, buf) == 0)
#ifdef NOAH_HOST_PORT
    {
        free(buf);
        return;
    }
#else
        return;                 /* buf leaks (vendor) */
#endif
    QString s = QTextCodec::codecForName("gbk")->toUnicode(buf);
    s = doHeadwordReplace(s);
    s = s.replace(QRegExp(QString("\t"), TRUE, FALSE), QString("<br>"));
    s = s.replace(QRegExp(QString("\n"), TRUE, FALSE), QString("<br>"));
    s = s.replace(QRegExp(QString("[\x01\x02\x03\x04\x05]"), TRUE, FALSE), QString(""));
    m_pView->setText(s);
    free(buf);
}

void CDDetailWnd::procSelTextCapture()
{
    captureWord(s_selText, m_pSel->rect, m_pSel->pos);
}

void CDDetailWnd::procSelTextTTS()
{
    tts(QTextCodec::codecForName("gbk")->fromUnicode(s_selText).data());
}

void CDDetailWnd::tts(const char *text)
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

void CDDetailWnd::procSelTextSouju()
{
    DictQueryClient::Query(s_selText, DICT_SOUJU);
}

void CDDetailWnd::procSelTextSouci()
{
    DictQueryClient::Query(s_selText, DICT_SOUCI);
}

void CDDetailWnd::procTranslate()
{
    if (!m_pCanceler->m_bReported) {
        TTS_PlayStop();
        DictQueryClient::Query(s_selText, DICT_TRANSLATE);
    }
}
