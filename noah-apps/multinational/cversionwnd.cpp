/*
 * cversionwnd.cpp: CVersionWnd (see cversionwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qapplication.h>
#include <qfont.h>
#include <qpopupmenu.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qwsmanager_qws.h>
#include <qpe/applnk.h>
#include <qpe/config.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "cversionwnd.h"
#include "mulglobal.h"
#include "captureword.h"
#include "dictquery.h"
#include "longmanentryparser.h"
#include "mulengine.h"
#include "nmcommondefs.h"
#include "tts.h"

static const int s_fontSizes[3] = { 12, 16, 24 };

CVersionWnd::CVersionWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : CBaseWnd(parent, name, f, hasTaskBar), m_bTranslate(FALSE)
{
    GetAppPreDir();                 /* not used (vendor) */
    clearWFlags(WStyle_ContextHelp);
    setFixedSize(320, 216);
    m_picDir = QString(GetPicDir());
    SetCustomButtons(2);
    m_pView = new NMQTextView(this);
    m_pView->setFixedSize(320, 216);
    m_pView->setVScrollBarMode(QScrollView::AlwaysOn);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setTextFormat(Qt::RichText);
    if (!connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
                 this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& , NMQTextView::TextSelectionMethod ))))
        printf("WARNING: connect tvText textSelected signal failed. \n");
    m_pMenu = new QPopupMenu(this);
    m_pMenu->insertItem(QObject::tr("Cature Word"), this, SLOT(procSelTextCapture()));
    m_pMenu->insertItem(QObject::tr("Translate"), this, SLOT(procSelTextTranslate()));
    m_pMenu->insertItem(QObject::tr("TTS"), this, SLOT(procSelTextTTS()));
    m_pMenu->insertItem(QObject::tr("Search Word"), this, SLOT(procSelTextSouWord()));
    m_pMenu->insertItem(QObject::tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    move(-1, -1);
    setCaption(QObject::tr("About"));
    setIcon(AppLnk(QPEApplication::qpeDir() + QString("apps/3Dictionary/multinational.desktop")).pixmap());
}

QImage CVersionWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    path += QString("/pics/np1000/dict/");
    bool clicked = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_fontSize != 24)
            path += QString(clicked ? "zoomin_clk.png" : "zoomin.png");
        else
            path += QString(clicked ? "zoomout_clk.png" : "zoomout.png");
        break;
    case WindowDecorationInterface::ExtraB:
        path += QString(clicked ? "tts_clk.png" : "tts.png");
        break;
    default:
        break;
    }
    return QImage(Dict_qembed_findData(path.latin1()));
}

void CVersionWnd::show(unsigned short language, QString)
{
    ReadDictSetup();
    switch (m_options.fontSize) {
    case FONTSIZE_SMALL:
        m_fontSize = 12;
        break;
    case FONTSIZE_MEDIUM:
        m_fontSize = 16;
        break;
    case FONTSIZE_LARGE:
        m_fontSize = 24;
        break;
    }
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    switch (language) {
    case MUL_CHI_JPN:
        m_about = "<center><b><font >《汉日词典》</font></b></center><font >"
                  " 选收日语基本词、常用词及汉语基本词、常用词各25000余条。着重选收了当前国内外媒体上经常出现的大量新词，"
                  "如：笔记本电脑、纳米技术、网络技术、自助银行、冲浪、电脑警察，等等，体现了新世纪的时代风貌。"
                  "内容力求简明实用，收词精当，编排合理，便于检索和携带。词典释义力求精确、详尽。适用于初、中等日语程度的汉语读者学习使用，"
                  "并兼顾日语读者学习和使用汉语。</font>";
        break;
    case MUL_JPN_CHI:
        m_about = "<center><b><font >《日汉词典》</font></b></center><font >"
                  " 选收日语基本词、常用词及汉语基本词、常用词各25000余条。着重选收了当前国内外媒体上经常出现的大量新词，"
                  "如：笔记本电脑、纳米技术、网络技术、自助银行、冲浪、电脑警察，等等，体现了新世纪的时代风貌。"
                  "内容力求简明实用，收词精当，编排合理，便于检索和携带。词典释义力求精确、详尽。适用于初、中等日语程度的汉语读者学习使用，"
                  "并兼顾日语读者学习和使用汉语。</font>";
        break;
    case MUL_CHI_KOR:
        m_about = "<center><b><font >《汉韩词典》</font></b></center><font >"
                  " 共收词条五万个左右，韩汉、汉韩部分各约25,000条。本词典采用韩国文字拼写法，按韩国习惯编排，"
                  "有别于以往国内已出的各类朝鲜语词典。除基本日常用语外，侧重收录经贸、旅游用语和外来语，力求实用和现代化，"
                  "以适应当今中韩关系日益发展的实际需要。</font>";
        break;
    case MUL_KOR_CHI:
        m_about = "<center><b><font >《韩汉词典》</font></b></center><font >"
                  " 共收词条五万个左右，韩汉、汉韩部分各约25,000条。本词典采用韩国文字拼写法，按韩国习惯编排，"
                  "有别于以往国内已出的各类朝鲜语词典。除基本日常用语外，侧重收录经贸、旅游用语和外来语，力求实用和现代化，"
                  "以适应当今中韩关系日益发展的实际需要。</font>";
        break;
    case MUL_CHI_RUS:
        m_about = "<center><b><font >《汉俄词典》</font></b></center><font >"
                  " 本词典是一本实用型的袖珍语文工具书，包括俄汉和汉俄词典两大部分，适合于具有初、中级俄语程度的汉语读者学习使用，"
                  "也可供俄语读者学习汉语时作参考。本词典力求收词精当，编排紧凑，便于携带。本词典共收俄语和汉语词目各约20000条。"
                  "除基本词外，还着重选收了当前社会使用广泛的政治、经济、外贸、旅游和科技等方面的新词新义，并且适当选收了一些外来语和口语语词，"
                  "体现了时代风貌。</font>";
        break;
    case MUL_RUS_CHI:
        m_about = "<center><b><font >《俄汉词典》</font></b></center><font >"
                  " 本词典是一本实用型的袖珍语文工具书，包括俄汉和汉俄词典两大部分，适合于具有初、中级俄语程度的汉语读者学习使用，"
                  "也可供俄语读者学习汉语时作参考。本词典力求收词精当，编排紧凑，便于携带。本词典共收俄语和汉语词目各约20000条。"
                  "除基本词外，还着重选收了当前社会使用广泛的政治、经济、外贸、旅游和科技等方面的新词新义，并且适当选收了一些外来语和口语语词，"
                  "体现了时代风貌。</font>";
        break;
    case MUL_CHI_FRE:
        m_about = "<center><b><font >《汉法词典》</font></b></center><font >"
                  "包括法汉和汉法两部分,系在参考了国内外多种法语词典和资料的基础上编篡而成。两部分各收词约二万余条，"
                  "加上短语、复合词、派生词，全书共收有四万余词条。鉴于近年来国际上政治、经济、文化及科技诸领域发生了巨大的变化，"
                  "法语中新的词语及语法现象日新月异，本词典在这方面作了补充，收进新词一千余个，其中有属于纯粹新词，"
                  "有的旧词新义。本词典每个词条，除提供拼写、发音和基本释义外，在用法、搭配等方面作了若干说明，"
                  "同时也以醒目的字体列出有关的动词短语、派生词和复合词。</font>";
        break;
    case MUL_FRE_CHI:
        m_about = "<center><b><font >《法汉词典》</font></b></center><font >"
                  "包括法汉和汉法两部分,系在参考了国内外多种法语词典和资料的基础上编篡而成。两部分各收词约二万余条，"
                  "加上短语、复合词、派生词，全书共收有四万余词条。鉴于近年来国际上政治、经济、文化及科技诸领域发生了巨大的变化，"
                  "法语中新的词语及语法现象日新月异，本词典在这方面作了补充，收进新词一千余个，其中有属于纯粹新词，"
                  "有的旧词新义。本词典每个词条，除提供拼写、发音和基本释义外，在用法、搭配等方面作了若干说明，"
                  "同时也以醒目的字体列出有关的动词短语、派生词和复合词。</font>";
        break;
    case MUL_CHI_GER:
        m_about = "<center><b><font >《汉德词典》</font></b></center><font >"
                  " 共收词六万五千条左右，德汉部分收词约三万条，汉德部分收词约三万五千条。本词典德汉部分采用德语文字拼写法，"
                  "按德语字母顺序排列。汉德部分按汉语拼音字母顺序排列。在编写过程中，参考了国内外出版的德汉或汉德方面的多种词典，"
                  "学习和吸收了它们的长处。除基本日常用语外，侧重收录了经济、旅游、计算机、汽车用语和外来语，适用于初、"
                  "中等德语程度的汉语读者学习使用，并兼顾德语读者学习和使用汉语。</font>";
        break;
    case MUL_GER_CHI:
        m_about = "<center><b><font >《德汉词典》</font></b></center><font >"
                  " 共收词六万五千条左右，德汉部分收词约三万条，汉德部分收词约三万五千条。本词典德汉部分采用德语文字拼写法，"
                  "按德语字母顺序排列。汉德部分按汉语拼音字母顺序排列。在编写过程中，参考了国内外出版的德汉或汉德方面的多种词典，"
                  "学习和吸收了它们的长处。除基本日常用语外，侧重收录了经济、旅游、计算机、汽车用语和外来语，适用于初、"
                  "中等德语程度的汉语读者学习使用，并兼顾德语读者学习和使用汉语。</font>";
        break;
    }
    m_pView->setText(tr(m_about.latin1()));
    QWidget::show();
}

void CVersionWnd::procSelTextSouWord()
{
    if (DictQueryClient::Query(m_selText, DICT_SOUCI) != QUERY_OK)
        printf("=======span dictionary search  failed !====\n");
}

void CVersionWnd::procTranslate()
{
    if (m_bTranslate)
        DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

void CVersionWnd::close()
{
    QWidget::close();
}

void CVersionWnd::closeEvent(QCloseEvent *e)
{
    stopTTS();
    m_bTranslate = FALSE;
    QWidget::closeEvent(e);
}

void CVersionWnd::procSelTextTranslate()
{
    m_bTranslate = TRUE;
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

/* PageUp/F9 and PageDown/F10 page the text, F5 reads it aloud, Esc closes; any
   other key stops the reading, as does WindowDeactivate. */
bool CVersionWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        Global::hideInputMethod();
    } else if (e->type() == QEvent::WindowDeactivate) {
        stopTTS();
    } else if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        QKeyEvent *ev;
        if (ke->key() != Key_F5)
            stopTTS();
        switch (ke->key()) {
        case Key_Escape:
            close();
            break;
        case Key_F5:
            OnBtnTTSClick();
            break;
        case Key_PageUp:
        case Key_F9:
            ev = new QKeyEvent(QEvent::KeyPress, Key_PageUp, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        case Key_PageDown:
        case Key_F10:
            ev = new QKeyEvent(QEvent::KeyPress, Key_PageDown, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        default:
            break;
        }
    }
    return NMQWidget::event(e);
}

void CVersionWnd::keyPressEvent(QKeyEvent *)
{
}

void CVersionWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        OnBtnZoominClick();
        break;
    case WindowDecorationInterface::ExtraB:
        OnBtnTTSClick();
        break;
    default:
        break;
    }
}

int CVersionWnd::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

int CVersionWnd::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

QString CVersionWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraB:
        return QObject::tr("Click to play TTS voice of this screen.");
    case WindowDecorationInterface::ExtraA:
        return QObject::tr("Click to zoom in/out.");
    default:
        return QString();
    }
}

void CVersionWnd::OnBtnZoominClick()
{
    stopTTS();
    zoom();
}

void CVersionWnd::zoom()
{
    for (int i = 0; i < 3; i++) {
        if (m_fontSize == s_fontSizes[i]) {
            m_fontSize = s_fontSizes[(i + 1) % 3];
            break;
        }
    }
    printf("size=%d\n", m_fontSize);
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    m_pView->setText(tr(m_about.latin1()));
    SetFontSize();
    repaintTitleBar();
}

void CVersionWnd::OnBtnTTSClick()
{
    QString text = m_pView->visibleText();
    text.replace(QRegExp("<[^>]*>"), "...");
    procSound(QTextCodec::codecForName("gbk")->fromUnicode(text));
}

/* Reads text (GBK) aloud with the settings of the tts configuration. */
void CVersionWnd::procSound(const char *text)
{
    if (TTS_GetCurrentState() == 1) {
        TTS_PlayStop();
        return;
    }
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
    TTS_PlaySound(param, text);
    free(param);
}

void CVersionWnd::procSelTextSouju()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

void CVersionWnd::procSelTextCapture()
{
    CaptureWord dlg(m_selText, m_selRect, m_selPos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
}

/* A tap opens the capture-word popup, a drag the menu. */
void CVersionWnd::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                      NMQTextView::TextSelectionMethod method)
{
    QString dir = QPEApplication::qpeDir();
    dir += QString("/pics/np1000/dict/");
    LongmanEntryParser parser(dir, m_fontSize);
    text.ascii();                   /* not used (vendor) */
    m_selText = parser.StripHeadword(text);
    if (method == NMQTextView::SelectByTap) {
        text.ascii();               /* not used (vendor) */
        CaptureWord dlg(m_selText, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
    } else {
        m_selText = text;
        m_selRect = rect;
        m_selPos = pos;
        m_pMenu->popup(pos);
    }
}

void CVersionWnd::ReadDictSetup()
{
    CDictSetup *setup = new CDictSetup;
    m_options = *setup->GetOptions();       /* never freed (vendor) */
    delete setup;
}

void CVersionWnd::SetFontSize()
{
    CDictSetup *setup = new CDictSetup;
    E_DICTSETUP_FONTSIZE size;
    switch (m_fontSize) {
    case 12:
        size = FONTSIZE_SMALL;
        break;
    case 16:
        size = FONTSIZE_MEDIUM;
        break;
    case 24:
        size = FONTSIZE_LARGE;
        break;
    }
    setup->SetFontSize(size);
    delete setup;
}

void CVersionWnd::repaintTitleBar()
{
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void CVersionWnd::stopTTS()
{
    TTS_PlayStop();
}

void CVersionWnd::procSelTextTTS()
{
    procSound(QTextCodec::codecForName("gbk")->fromUnicode(m_selText));
}

CVersionWnd::~CVersionWnd()
{
    if (m_pView) {
        delete m_pView;
        m_pView = 0;
    }
}
