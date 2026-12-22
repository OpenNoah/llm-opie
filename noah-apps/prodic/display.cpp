/*
 * display.cpp: NETDisplay, the entry window (see display.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include "netglobal.h"
#include "display.h"
#include "nkbparser.h"
#include "translatecanceler_v3.h"
#include "captureword.h"
#include "dictquery.h"
#include "dictsetup.h"
#include "readafter.h"
#include "speakword.h"
#include "tts.h"

/* Never used (vendor; the names are ours): newstandard's entry window has
   its study window's word and index here. */
static unsigned int s_extIndex;
static QString s_extWord("");

/* The headword view's height for one, two and three lines with the font
   sizes 12, 16 and 24. */
static const int s_headHeight[3][3] = {
    { 22, 26, 36 },
    { 43, 52, 70 },
    { 64, 76, 96 }
};

/* Only for a window that opens the engines itself; prodic opens none (it
   would open newstandard's dictionary, vendor). */
void NETDisplay::initEngine()
{
    if (!m_bInitEngine)
        return;
    QString file = g_NET_Opie_Data_Path + QString("NewKeBiao.bin");
    const char *name = file.latin1();
    if (CENET_DictInit(name) < 2) {
        g_engine = TRUE;
    } else {
        g_engine = FALSE;
        ECNET_DictInit(name);
    }
    QString path = g_NET_Opie_Path + QString("/data/");
    QString resource = g_NET_Opie_Path + QString("/data/tts/") + QString("Resource.dat");
    if (TTS_Init(resource.ascii()) != 0)
        g_bCanTTSSpeak = FALSE;
    else
        g_bCanTTSSpeak = TRUE;
}

/* m_bCE is read through a character pointer: only so is the order of the
   instructions the vendor's. */
NETDisplay::NETDisplay(bool initEngine, QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f, FALSE), m_bCE(*(unsigned char *)&g_engine)
{
    memset(&m_entry, 0, sizeof(m_entry));
    m_bZoomIn = TRUE;
    m_bToggle = TRUE;
    m_bHasSound = FALSE;
    m_pDetail = 0;
    m_pHead = 0;
    m_fontIndex = 1;
    m_unusedB10 = TRUE;
    m_selText = "";
    m_bInitEngine = initEngine;
    m_pReadAfter = 0;
    m_pCanceler = 0;
    m_key = (unsigned int)-1;
    setCaption(g_strCaption);
    setBackgroundColor(QColor(0xa9, 0xd1, 0xff));
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_Minimize);
    this->initEngine();
    createWidget();
    createFollowReadWidget();
    getFontSizeFromDictSetup();
    initTrans();
    SetCustomButtons(8);
    getDisplayContext(g_NET_dwWordIndex);
    m_pMenu = new QPopupMenu(this, 0);
    m_pMenu->insertItem(tr("屏幕取词"), this, SLOT(procSelTextCapture()));
    m_pMenu->insertItem(tr("TTS发音"), this, SLOT(procSelTextTTS()));
    m_pMenu->insertItem(tr("双向翻译"), this, SLOT(procSelTextTranslate()));
    m_pMenu->insertItem(tr("诺亚词霸"), this, SLOT(procSelTextSouci()));
    m_pMenu->insertItem(tr("句子搜学"), this, SLOT(procSelTextSouju()));
    setFixedSize(320, 214);
}

void NETDisplay::displayContext()
{
    QString lt("&lt;");
    QString gt("&gt;");
    QFont font;
    font.setPointSize(m_wFontSize);
    QString word = QTextCodec::codecForName("gbk")->toUnicode(m_entry.headword);
    word = markEllipsis(word, font);
    m_pHead->setGeometry(0, 0, 320, m_headHeight);
    m_pHead->setFixedSize(320, m_headHeight);
    m_pDetail->setGeometry(0, m_headHeight, 320, 194 - m_headHeight);
    m_pDetail->setFixedSize(320, 194 - m_headHeight);
    m_pHead->setUpdatesEnabled(FALSE);
    m_pDetail->setUpdatesEnabled(FALSE);
    m_pDetail->setFont(font);
    m_pHead->setFont(font);
    char color[7] = "000000";
    sprintf(color, "%06x", 0xff7319);
    QString text = QTextCodec::codecForName("gbk")->toUnicode(m_entry.text);
    /* Vendor bug: a replaced '<' moves the '>' found before, so a later
       character is replaced for it (the '>' itself in the next round). */
    int l = text.find('<');
    int g = text.find('>');
    while (l >= 0 || g >= 0) {
        if (l >= 0)
            text.replace(l, 1, lt);
        if (g >= 0)
            text.replace(g, 1, gt);
        l = text.find('<');
        g = text.find('>');
    }
    m_pHead->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(word));
    m_pDetail->setText(text);
    repaint();
}

void NETDisplay::procSelTextCapture()
{
    captureWord(m_selText, m_selRect, m_selPos);
}

/* The picture of a title button, as GetButtonImage() picks it. */
QString NETDisplay::loadBtnPic(WindowDecorationInterface::Button b, QString next, QString prev,
                               QString zoom, QString follow, QString repeat, QString tts,
                               QString voice) const
{
    QString pic;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        pic = next;
        break;
    case WindowDecorationInterface::ExtraB:
        pic = prev;
        break;
    case WindowDecorationInterface::ExtraC:
        pic = zoom;
        break;
    case WindowDecorationInterface::ExtraD:
        pic = follow;
        break;
    case WindowDecorationInterface::ExtraE:
        pic = repeat;
        break;
    case WindowDecorationInterface::ExtraF:
        pic = tts;
        break;
    case WindowDecorationInterface::ExtraG:
        pic = voice;
        break;
    default:
        break;
    }
    return pic;
}

void NETDisplay::createWidget()
{
    m_pHead = new NMQTextView(this, 0);
    m_pHead->setGeometry(0, 26, 320, 167);
    m_pHead->setTextFormat(Qt::RichText);
    m_pHead->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setFrameStyle(QFrame::NoFrame);
    m_pDetail = new NMQTextView(this, 0);
    m_pDetail->setTextFormat(Qt::RichText);
    m_pDetail->setFrameStyle(QFrame::NoFrame);
    m_pDetail->setGeometry(0, 0, 320, 26);
    m_pDetail->setFocusPolicy(QWidget::NoFocus);
    m_pDetail->setFixedWidth(320);
    m_pDetail->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pDetail->setVScrollBarMode(QScrollView::Auto);
    connect(m_pHead, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& , NMQTextView::TextSelectionMethod )));
    if (!connect(m_pDetail, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
                 this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& , NMQTextView::TextSelectionMethod ))))
        qDebug("No Connect to TextSelected");
    m_pFooter = new NMWndFooter(this, 0, 0);
    m_pFooter->setAlignment(Qt::AlignLeft);
    m_pFooter->setGeometry(0, 194, 320, 20);
    m_pFooter->setFixedSize(320, 20);
}

void NETDisplay::procSelTextSouju()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

QString NETDisplay::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("下一个单词");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("上一个单词");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("字体放大缩小");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = tr("跟读");
        break;
    case WindowDecorationInterface::ExtraE:
        tip = tr("复读");
        break;
    case WindowDecorationInterface::ExtraF:
        tip = tr("真人发音");
        break;
    case WindowDecorationInterface::ExtraG:
        tip = tr("发音");
        break;
    default:
        tip = NMQWidget::GetButtonTip(b);
        break;
    }
    return tip;
}

QImage NETDisplay::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path("");
    QString zoom, unused;
    /* Stand-ins for unused locals of the vendor's. They generate no code, but
       gcc 4.1 groups its alias sets when a function has 500 or more virtual
       operands (max-aliased-vops), and only then is this function the
       vendor's. What the vendor really read here can't be known (notes 35). */
    int font = m_fontIndex, height = m_headHeight;
    bool toggle = m_bToggle, sound = m_bHasSound, init = m_bInitEngine;
    if ((state & 1) && (state & 2)) {
        if (m_bZoomIn)
            zoom = "/pics/np1000/dict/zoomin_clk.png";
        else
            zoom = "/pics/np1000/dict/zoomout_clk.png";
        path += loadBtnPic(b, QString("/pics/np1000/dict/pgdn_clk.png"), QString("/pics/np1000/dict/pgup_clk.png"),
                           zoom, QString("/pics/np1000/dict/follow_gry.png"),
                           QString("/pics/np1000/dict/repeat_gry.png"), QString("/pics/np1000/dict/tts_clk.png"),
                           QString("/pics/np1000/dict/truevoice_gry.png"));
    } else {
        QString voice, tts, follow, repeat, prev, next;
        if (m_bZoomIn)
            zoom = "/pics/np1000/dict/zoomin.png";
        else
            zoom = "/pics/np1000/dict/zoomout.png";
        if (!g_bCanSpeak || !m_bHasSound) {
            voice = "/pics/np1000/dict/truevoice_gry.png";
            follow = "/pics/np1000/dict/follow_gry.png";
            repeat = "/pics/np1000/dict/repeat_gry.png";
        } else {
            voice = "/pics/np1000/dict/truevoice.png";
            follow = "/pics/np1000/dict/follow.png";
            repeat = "/pics/np1000/dict/repeat.png";
        }
        if (!g_bCanTTSSpeak)
            tts = "/pics/np1000/dict/tts_gry.png";
        else
            tts = "/pics/np1000/dict/tts.png";
        if (g_NET_dwWordIndex == 0)
            prev = "/pics/np1000/dict/pgup_gry.png";
        else
            prev = "/pics/np1000/dict/pgup.png";
        if (g_NET_dwWordIndex >= g_dwWordMax - 1)
            next = "/pics/np1000/dict/pgdn_gry.png";
        else
            next = "/pics/np1000/dict/pgdn.png";
        path += loadBtnPic(b, next, prev, zoom, follow, repeat, tts, voice);
    }
    if (path.isEmpty())
        return QImage(0);
    return QImage(Dict_qembed_findData(path.latin1()));
}

bool NETDisplay::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        SpeakwordStop();
        m_key = ((QKeyEvent *)e)->key();
        procPressKey();
    } else if (e->type() == QEvent::WindowDeactivate) {
        TTS_PlayStop();
        SpeakwordStop();
    }
    return NMQWidget::event(e);
}

void NETDisplay::initTrans()
{
    if (m_pCanceler) {
        delete m_pCanceler;
        m_pCanceler = 0;
    }
    m_pCanceler = new TranslateCanceler(this);
    m_pHead->viewport()->installEventFilter(m_pCanceler);
}

/* Reads text (GBK) with the settings of the "tts" Config. */
void NETDisplay::tts(const char *text)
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

void NETDisplay::procTranslate()
{
    if (m_pCanceler->m_bReported)
        return;
    DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

NETDisplay::~NETDisplay()
{
    FinalEngine();
    if (m_pCanceler) {
        delete m_pCanceler;
        m_pCanceler = 0;
    }
}

/* A tap selection captures the word; other selections open the menu. */
void NETDisplay::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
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

/* Shows the entry index. */
bool NETDisplay::getDisplayContext(unsigned int index)
{
    memset(&m_entry, 0, sizeof(m_entry));
    bool ret = (unsigned char)NET_GetEntryByIndex(index, (char *)&m_entry);
    if (ret) {
        /* The word is not used any more (vendor): newstandard looks its
           pronunciation up. */
        QString word = QTextCodec::codecForName("gbk")->toUnicode(m_entry.headword);
        disposeString(word);
        TTS_PlayStop();
        repaintTitleBar();
        displayContext();
    }
    return ret;
}

/* m_bHasSound is never set: the three pronunciation functions below end at
   once. */
void NETDisplay::procFollow()
{
    TTS_PlayStop();
    if (g_bCanSpeak && m_bHasSound) {
        QString word = QTextCodec::codecForName("gbk")->toUnicode(m_entry.headword);
        disposeString(word);
        m_pReadAfter->readWord(word);
    }
}

/* Reads the headword as often as the settings say. */
void NETDisplay::procRead2()
{
    TTS_PlayStop();
    if (!g_bCanSpeak || !m_bHasSound)
        return;
    CDictSetup setup;
    CDictSetup::Options *opt = setup.GetOptions();
    int count;
    int repeat = opt->repeat;
    switch (opt->soundMode) {
    case 0:
        count = -1;
        break;
    case 1:
        count = 1;
        break;
    case 2:
        count = 2;
        break;
    case 3:
        count = 3;
        break;
    case 4:
        count = 4;
        break;
    case 5:
        count = 5;
        break;
    default:
        count = -1;
        break;
    }
    SpeakwordSetRepeat(repeat);
    QString word = QTextCodec::codecForName("gbk")->toUnicode(m_entry.headword);
    disposeString(word);
    SpeakwordRepeatByHeadword(word.latin1(), count);
}

/* A headword or a selected word without its mark ('+' or '*' in front) and
   newstandard's own marks. */
void NETDisplay::disposeString(QString &s)
{
    QString text(s);
    if (text.isEmpty() || text.isNull())
        return;
    if (text[0] == '+' || text[0] == '*')
        text = text.right(text.length() - 1);
    NkbParser parser(QString(""), 16);
    s = parser.StripHeadword(text);
}

void NETDisplay::procZoom()
{
    TTS_PlayStop();
    if (m_wFontSize == 12) {
        m_wFontSize = 16;
        m_fontIndex = 1;
    } else if (m_wFontSize == 16) {
        m_wFontSize = 24;
        m_fontIndex = 2;
    } else if (m_wFontSize == 24) {
        m_wFontSize = 12;
        m_fontIndex = 0;
    }
    repaintTitleBar();
    displayContext();
}

/* text cut to three lines of the headword view in font, with "..." for the
   rest; sets the view's height. */
QString NETDisplay::markEllipsis(const QString text, const QFont font)
{
    QString s(text);
    QFontMetrics fm(font);
    int width = fm.width(text);
    int max = m_pHead->width() * 3 - 30;
    if (width > max) {
        s.truncate((unsigned int)(s.length() * ((double)(max - fm.width(QString("..."))) / width) - 3));
        qDebug("***%s***\n", s.local8Bit().data());
        s += QString("...");
        /* Vendor bug: the indices are swapped ([2][m_fontIndex] would be three
           lines): with the 12 and 16 pixel fonts the text does not fit. */
        m_headHeight = s_headHeight[m_fontIndex][2];
    } else {
        int lines = 0;
        while (m_pHead->width() * (lines + 1) - width - 10 * lines < 20)
            lines++;
        m_headHeight = s_headHeight[lines][m_fontIndex];
    }
    return s;
}

void NETDisplay::procSelTextTranslate()
{
    m_pCanceler->m_bReported = FALSE;
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

void NETDisplay::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        procNext();
        break;
    case WindowDecorationInterface::ExtraB:
        SpeakwordStop();
        procPrior();
        break;
    case WindowDecorationInterface::ExtraC:
        SpeakwordStop();
        procZoom();
        break;
    case WindowDecorationInterface::ExtraD:
        break;
    case WindowDecorationInterface::ExtraE:
        break;
    case WindowDecorationInterface::ExtraF:
        SpeakwordStop();
        procTTS();
        break;
    case WindowDecorationInterface::ExtraG:
        break;
    default:
        NMQWidget::ButtonClicked(b);
        break;
    }
}

void NETDisplay::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord cw(word, rect, pos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
}

void NETDisplay::procNext()
{
    m_bToggle = !m_bToggle;
    if (g_NET_dwWordIndex >= g_dwWordMax - 1)
        return;
    g_NET_dwWordIndex++;
    getDisplayContext(g_NET_dwWordIndex);
}

void NETDisplay::getFontSizeFromDictSetup()
{
    CDictSetup *setup = new CDictSetup;
    E_DICTSETUP_FONTSIZE size = setup->GetFontSize();
    delete setup;
    switch (size) {
    case FONTSIZE_SMALL:
        m_wFontSize = 12;
        m_fontIndex = 0;
        break;
    case FONTSIZE_MEDIUM:
        m_wFontSize = 16;
        m_fontIndex = 1;
        break;
    case FONTSIZE_LARGE:
        m_wFontSize = 24;
        m_fontIndex = 2;
        break;
    default:
        m_wFontSize = 16;
        m_fontIndex = 1;
        break;
    }
}

void NETDisplay::closeEvent(QCloseEvent *e)
{
    TTS_PlayStop();
    SpeakwordStop();
    setFontSizeToDictSetup();
    emit signal_close();
    QWidget::closeEvent(e);
}

int NETDisplay::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

void NETDisplay::setFontSizeToDictSetup()
{
    E_DICTSETUP_FONTSIZE size;
    switch (m_wFontSize) {
    case 12:
        size = FONTSIZE_SMALL;
        m_fontIndex = 0;
        break;
    case 16:
        size = FONTSIZE_MEDIUM;
        m_fontIndex = 1;
        break;
    case 24:
        size = FONTSIZE_LARGE;
        m_fontIndex = 2;
        break;
    default:
        size = FONTSIZE_MEDIUM;
        m_fontIndex = 1;
        break;
    }
    CDictSetup *setup = new CDictSetup;
    setup->SetFontSize(size);
    delete setup;
}

/* Vendor quirk: the word is prepared, but nothing plays it. */
void NETDisplay::procSound()
{
    TTS_PlayStop();
    if (g_bCanSpeak && m_bHasSound) {
        QString word = QTextCodec::codecForName("gbk")->toUnicode(m_entry.headword);
        disposeString(word);
    }
}

void NETDisplay::procSave()
{
}

void NETDisplay::procSelTextTTS()
{
    tts(QTextCodec::codecForName("gbk")->fromUnicode(m_selText).data());
}

int NETDisplay::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
    case WindowDecorationInterface::ExtraC:
    case WindowDecorationInterface::ExtraD:
    case WindowDecorationInterface::ExtraE:
    case WindowDecorationInterface::ExtraF:
    case WindowDecorationInterface::ExtraG:
        return 1;
    default:
        /* the result is dropped (vendor) */
        NMQWidget::GetButtonIntervalWidth(b);
        break;
    }
    return 0;
}

void NETDisplay::procPressKey()
{
    switch (m_key) {
    case Key_Escape:
        close();
        break;
    case Key_Enter: {
        if (m_bInitEngine)
            close();
        char word[255];
        memset(word, 0, sizeof(word));
        GetSearchWord(word, m_entry.headword);
        QString s = QTextCodec::codecForName("gbk")->toUnicode(word);
        DictQueryClient::Query(s, DICT_SOUCI);
        break;
    }
    case Key_Left:
    case Key_Prior:
    case Key_F9:
        procPrior();
        break;
    case Key_Right:
    case Key_Next:
    case Key_F10:
        procNext();
        break;
    case Key_Up:
    case Key_Down:
        TTS_PlayStop();
        break;
    default:
        break;
    }
}

/* The letters and spaces of src; two-byte characters are skipped. dst has
   to be cleared. */
void NETDisplay::GetSearchWord(char *dst, char *src)
{
    while (*src != 0) {
        if ((*src >= 'A' && *src <= 'Z') || (*src >= 'a' && *src <= 'z') || *src == ' ') {
            *dst = *src;
            src++;
            dst++;
        } else if ((unsigned char)*src >= 0x80) {
            src += 2;
        } else {
            src++;
        }
    }
}

/* Repaints the title bar strip (its buttons). */
void NETDisplay::repaintTitleBar()
{
    if (m_wFontSize == 24)
        m_bZoomIn = FALSE;
    else
        m_bZoomIn = TRUE;
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -21, width(), 21), FALSE));
}

void NETDisplay::createFollowReadWidget()
{
    if (m_pReadAfter) {
        delete m_pReadAfter;
        m_pReadAfter = 0;
    }
    m_pReadAfter = new ReadAfter(this, 0, TRUE, 0);
}

void NETDisplay::FinalEngine()
{
    if (!m_bInitEngine)
        return;
    TTS_Uninit();
    if (g_engine)
        CENET_DictFinal();
    else
        ECNET_DictFinal();
}

/* Reads the entry, or stops the reading. */
void NETDisplay::procTTS()
{
    if (TTS_GetCurrentState() == 1) {
        TTS_PlayStop();
        return;
    }
    QString s = QTextCodec::codecForName("gbk")->toUnicode(m_entry.headword);
    disposeString(s);
    s += QString("<br>");
    s += m_pDetail->visibleText();
    s.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    s = QTextCodec::codecForName("gbk")->fromUnicode(s);
    tts(s.latin1());
}

void NETDisplay::procSelTextSouci()
{
    DictQueryClient::Query(m_selText, DICT_SOUCI);
}

void NETDisplay::procPrior()
{
    if (g_NET_dwWordIndex == 0)
        return;
    g_NET_dwWordIndex--;
    getDisplayContext(g_NET_dwWordIndex);
}
