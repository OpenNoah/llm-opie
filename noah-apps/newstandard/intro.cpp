/*
 * intro.cpp: NKBIntro, the about window (see intro.h).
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
#include "intro.h"
#include "nkbparser.h"
#include "translatecanceler_v3.h"
#include "captureword.h"
#include "dictquery.h"
#include "dictsetup.h"
#include "tts.h"

int NKBIntro::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

QString NKBIntro::GetButtonTip(WindowDecorationInterface::Button b)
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

void NKBIntro::procSelTextSouci()
{
    DictQueryClient::Query(m_selText, DICT_SOUCI);
}

void NKBIntro::procSelTextTTS()
{
    tts(QTextCodec::codecForName("gbk")->fromUnicode(m_selText).data());
}

NKBIntro::NKBIntro(const QString &text, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, 0)
{
    setCaption(tr("词典介绍"));
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    m_pCanceler = 0;
    m_text = text;
    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(0, 0, 320, 214);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setBackgroundColor(Qt::white);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setVScrollBarMode(QScrollView::Auto);
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    getFontSizeFromDictSetup();
    displayContent();
    SetCustomButtons(2);
    initTrans();
    m_pMenu = new QPopupMenu(this, 0);
    m_pMenu->insertItem(tr("屏幕取词"), this, SLOT(procSelTextCapture()));
    m_pMenu->insertItem(tr("TTS发音"), this, SLOT(procSelTextTTS()));
    m_pMenu->insertItem(tr("双向翻译"), this, SLOT(procSelTextTranslate()));
    m_pMenu->insertItem(tr("诺亚词霸"), this, SLOT(procSelTextSouci()));
    m_pMenu->insertItem(tr("句子搜学"), this, SLOT(procSelTextSouju()));
    showMaximized();
}

/* The arguments are not used (vendor). */
void NKBIntro::soundTTS(QString, bool)
{
    procTTS();
}

bool NKBIntro::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() != Key_F5)
            TTS_PlayStop();
        if (ke->key() == Key_Escape) {
            close();
        } else if (ke->key() == Key_Left || ke->key() == Key_F9) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Prior, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        } else if (ke->key() == Key_Right || ke->key() == Key_F10) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Next, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        } else if (ke->key() == Key_F5) {
            procTTS();
            return FALSE;
        }
    } else if (e->type() == QEvent::WindowDeactivate) {
        TTS_PlayStop();
    }
    return NMQDialog::event(e);
}

void NKBIntro::ButtonClicked(WindowDecorationInterface::Button b)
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

void NKBIntro::procTranslate()
{
    if (m_pCanceler->m_bReported)
        return;
    DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

/* Reads text (GBK) with the settings of the "tts" Config. */
void NKBIntro::tts(const char *text)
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

/* A tap selection captures the word; other selections open the menu. */
void NKBIntro::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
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

/* A headword or a selected word without its mark ('+' or '*' in front) and
   the dictionary's own marks. */
void NKBIntro::disposeString(QString &s)
{
    QString text(s);
    if (text.isEmpty() || text.isNull())
        return;
    if (text[0] == '+' || text[0] == '*')
        text = text.right(text.length() - 1);
    NkbParser parser(QString(""), 16);
    s = parser.StripHeadword(text);
}

void NKBIntro::playTTS(QString text, bool b)
{
    soundTTS(text, b);
}

void NKBIntro::procZoom()
{
    TTS_PlayStop();
    if (m_wFontSize == 12)
        m_wFontSize = 16;
    else if (m_wFontSize == 16)
        m_wFontSize = 24;
    else if (m_wFontSize == 24)
        m_wFontSize = 12;
    repaintTitleBar();
    displayContent();
}

void NKBIntro::displayContent()
{
    QFont font;
    font.setPointSize(m_wFontSize);
    m_pView->setFont(font);
    if (m_text.isNull() || m_text.isEmpty()) {
        m_text = tr("<p><b><center>《中学英语新课标词汇》</center></b></p>");
        m_text += tr("《中学英语新课标词汇》是根据国家教育部颁发的最新教学大纲及新课程标准中规定中小学英语教材"
                      "中应当使用的单词为基础，配以精确的解释和音标，语音专家屠蓓教授亲身录音，具实用性、规范性"
                      "和权威性。是一本不可多得的中小学生学习考试必备的词典。<br>");
        m_text += tr("<b>1．记忆点拨：</b>分析较难的词汇的构成、词源、词形变化等，点拨记忆诀窍，提高记"
                      "忆效率；<br>");
        m_text += tr("<b>2．用法精选：</b>列出使用频率较高的实用短语、口语短语和谚语，使学习者不拘泥于"
                      "词条的词义，熟悉短语搭配，又能以短语助记，并适量做到“词不离句”，活学活用，这一部分可以"
                      "大量地避免出现China English和其他低级错误；<br>");
        m_text += tr("<b>3．词汇联想：</b>依次列出词条的相关词性变化、同义近义词、同类词汇、反义词（以"
                      "下划线表示），增加常用易混词汇的复现率，举一反三，这一部分可以大大提高记忆和巩固效率；<"
                      "br>");
        m_text += tr("<b>4．词语辨析：</b>详细辨析相近词汇的用法异同点，并附有适量的例句帮助理解，使学"
                      "习者不仅能认词，还能辩词，这一部分可以大大提高用词的精确性和得体性；<br>");
        m_text += tr("<b>5．典型考题：</b>精选自历届高考英语真题和CET四级真题（中学英语八级相当于C"
                      "ET四级），使学习者明确词条所对应的主要考点，熟悉高考考点设置的常见思路和高考试题常见的"
                      "陷阱类型，全面掌握词汇的用法、搭配和考点，及时反馈词汇掌握程度，使学习者胸有成竹、有的放"
                      "矢；<br>");
        m_text += tr("<b>考题分析：</b>进一步对精选的考题进行详略得当的分析点评，强化词汇用法辨析，使学"
                      "习者做到词不离句，系统掌握词汇的音、形、性、惯用法和考点设置角度，依据词义又不困于词义，"
                      "活学活用，如良师相伴、轻松自学。<br>");
    }
    m_pView->setText(m_text);
}

NKBIntro::~NKBIntro()
{
    if (m_pView) {
        delete m_pView;
        m_pView = 0;
    }
}

QImage NKBIntro::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

void NKBIntro::procSelTextSouju()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

/* The picture of a title button, as GetButtonImage() picks it. */
QString NKBIntro::loadBtnPic(WindowDecorationInterface::Button b, QString zoom, QString tts) const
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

/* Reads the text, or stops the reading. */
void NKBIntro::procTTS()
{
    if (TTS_GetCurrentState() == 1) {
        TTS_PlayStop();
        return;
    }
    QString s = QTextCodec::codecForName("gbk")->fromUnicode(m_pView->visibleText());
    s.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    tts(s.latin1());
}

void NKBIntro::initTrans()
{
    if (m_pCanceler) {
        delete m_pCanceler;
        m_pCanceler = 0;
    }
    m_pCanceler = new TranslateCanceler(this);
    m_pView->viewport()->installEventFilter(m_pCanceler);
}

void NKBIntro::procSelTextTranslate()
{
    m_pCanceler->m_bReported = FALSE;
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

void NKBIntro::procSelTextCapture()
{
    captureWord(m_selText, m_selRect, m_selPos);
}

void NKBIntro::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord cw(word, rect, pos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
}

void NKBIntro::getFontSizeFromDictSetup()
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
    if (m_wFontSize == 24)
        m_bZoomIn = FALSE;
    else
        m_bZoomIn = TRUE;
}

void NKBIntro::closeEvent(QCloseEvent *e)
{
    TTS_PlayStop();
    setFontSizeToDictSetup();
    NMQDialog::closeEvent(e);
}

void NKBIntro::setFontSizeToDictSetup()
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

int NKBIntro::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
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
void NKBIntro::repaintTitleBar()
{
    if (m_wFontSize == 24)
        m_bZoomIn = FALSE;
    else
        m_bZoomIn = TRUE;
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}
