/*
 * hydcddetailwnd.cpp: HYDCDDetailWnd (see hydcddetailwnd.h), the entry
 * window: the headword on top ("Head"), the entry text below ("Detail"),
 * the footer buttons for the entry's attributes (examples, see also,
 * compounds, extension study list) and title-bar buttons for next,
 * previous, zoom, wordbook and TTS. TTS reads the entry page by page
 * through AutoScreen.
 *
 * Reconstructed from the vendor binary.
 *
 * The definition order below is not the natural one: it makes g++ 4.1
 * emit the functions (and lay out the file statics) in the vendor's order
 * (unit-at-a-time; see notes 19).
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
#include <qfontmetrics.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "hydcddetailwnd.h"
#include "hydcdsxdetailwnd.h"
#include "hydcdpropertywnd.h"
#include "translatecanceler.h"
#include "captureword.h"
#include "dictengine.h"
#include "dictdataparser.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "studyengine.h"
#include "tts.h"

extern QString g_imageDir;
extern QString HYDCD_opiepath;
extern unsigned int g_totalNum;

unsigned int g_dwOffset;
bool g_bListWnd;
bool g_bSelect = TRUE;
short g_AttrIndex = -1;

/* The headword as found in the extension dictionary (isExtendExist) and
   its index there, for the extension study list. */
static QString s_extWord("");
/* The selected text (handleTextSelected) for the popup menu's actions. */
static QString s_selText;

static unsigned int s_cbIndex;

/* 1 while TTS reads the entry: the TTS button then stops it. */
static unsigned short s_ttsState;

/* TTS_Init done (shared by all entry windows; procUninitSound undoes it). */
static bool s_soundInit;

/* Height of the headword view per line, for font sizes 12, 16, 24. */
static const int s_headLineHeight[] = { 16, 20, 28 };

static const int s_fontSizes[] = { 12, 16, 24 };

int HYDCDDetailWnd::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

/* AutoScreen's finishAutoScreen(). */
void HYDCDDetailWnd::SetTTSStateFlag()
{
    if (s_ttsState == 1)
        s_ttsState = 0;
}

void HYDCDDetailWnd::keyPressEvent(QKeyEvent *)
{
}

/* Back to the scroll position saved by ImageClicked. */
void HYDCDDetailWnd::recorverCoordinate()
{
    m_pDetail->setContentsPos(m_contentsX, m_contentsY);
}

void HYDCDDetailWnd::procTtsPressed()
{
    if (s_ttsState == 0) {
        s_ttsState = 1;
        testAutoScreen();
    } else {
        s_ttsState = 0;
        TTS_PlayStop();
    }
}

void HYDCDDetailWnd::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
    m_pDetail->clearSelection();
}

void HYDCDDetailWnd::procSelTextCapture()
{
    captureWord(s_selText, m_pSel->rect, m_pSel->pos);
}

/* The extension button: the study list of the headword. */
void HYDCDDetailWnd::extendStardy()
{
    if (m_pWordList) {
        delete m_pWordList;
        m_pWordList = 0;
    }
    m_pWordList = new StudyWordList(s_extWord, s_cbIndex, this, "searchWordList",
                                    WType_TopLevel | WStyle_Dialog, FALSE);
    m_pWordList->showMaximized();
}

void HYDCDDetailWnd::initButtonPic()
{
    m_pExampleBtn->setEnabled(m_pAttr->hasExample != 0);
    m_pSeeAlsoBtn->setEnabled(m_pAttr->hasSeeAlso != 0);
    m_pCompoundBtn->setEnabled(m_pAttr->hasCompound != 0);
    m_bExtend = isExtendExist();
    m_pExtendBtn->setEnabled(m_bExtend);
}

/* Reads text aloud: with withHead the visible headword first. Bracketed
   parts become "..." and tags "...". */
void HYDCDDetailWnd::tts(QString text, bool withHead)
{
    QString s("");
    if (withHead) {
        s = m_pHead->visibleText();
        s += QString("<br>");
    }
    s += text;
    s.replace(QRegExp(QString("\\[[^\\]]*\\]"), TRUE, FALSE), QString("..."));
    s.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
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
    TTS_PlaySound(&param, s.local8Bit().data());
}

void HYDCDDetailWnd::procSelTextTTS()
{
    Tts(QTextCodec::codecForName("gbk")->fromUnicode(s_selText).data());
}

void HYDCDDetailWnd::InitConstructData()
{
    m_index = 0;
    m_pAttr = 0;
    setCaption(tr("CE Dictionary"));
    clearWFlags(WStyle_Minimize);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
}

void HYDCDDetailWnd::Tts(const char *text)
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

/* TTSPlayer: AutoScreen hands over each page. */
void HYDCDDetailWnd::playTTS(QString text, bool withHead)
{
    tts(text, withHead);
}

QImage HYDCDDetailWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    if ((state & 1) && (state & 2)) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_index == g_totalNum - 1)
                path += QString("/pics/np1000/dict/pgdn_gry.png");
            else
                path += QString("/pics/np1000/dict/pgdn_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (m_index == 0)
                path += QString("/pics/np1000/dict/pgup_gry.png");
            else
                path += QString("/pics/np1000/dict/pgup_clk.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize != 24)
                path += QString("/pics/np1000/dict/zoomin_clk.png");
            else
                path += QString("/pics/np1000/dict/zoomout_clk.png");
            break;
        case WindowDecorationInterface::ExtraD:
            path += QString("/pics/np1000/dict/save_clk.png");
            break;
        case WindowDecorationInterface::ExtraE:
            path += QString("/pics/np1000/dict/tts_clk.png");
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_index == g_totalNum - 1)
                path += QString("/pics/np1000/dict/pgdn_gry.png");
            else
                path += QString("/pics/np1000/dict/pgdn.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (m_index == 0)
                path += QString("/pics/np1000/dict/pgup_gry.png");
            else
                path += QString("/pics/np1000/dict/pgup.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize != 24)
                path += QString("/pics/np1000/dict/zoomin.png");
            else
                path += QString("/pics/np1000/dict/zoomout.png");
            break;
        case WindowDecorationInterface::ExtraD:
            path += QString("/pics/np1000/dict/save.png");
            break;
        case WindowDecorationInterface::ExtraE:
            path += QString("/pics/np1000/dict/tts.png");
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

/* Escape closes, Enter searches all dictionaries for the headword,
   Left/F9 and Right/F10 step through the entries; any other key event
   repaints the title bar. */
bool HYDCDDetailWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        if (m_pAutoScreen)
            m_pAutoScreen->stopTimer();
        TTS_PlayStop();
        s_ttsState = 0;
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Enter: {
            g_bEntryByList = TRUE;
            char headword[128];
            char word[128];
            memset(headword, 0, 128);
            memset(word, 0, 128);
            if (Lmce_GetHeadwordByIndex(m_index, 128, headword)) {
                Lmce_ConvertString(word, headword);
                if (DictQueryClient::Query(QTextCodec::codecForName("gbk")->toUnicode(word), DICT_SOUCI))
                    puts("====leon====Search all failed.====");
            }
            break;
        }
        case Key_Left:
        case Key_F9:
            lastButtonClicked();
            break;
        case Key_Right:
        case Key_F10:
            nextButtonClicked();
            break;
        }
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    } else if (e->type() == QEvent::WindowDeactivate) {
        if (m_pAutoScreen)
            m_pAutoScreen->stopTimer();
        TTS_PlayStop();
        s_ttsState = 0;
    }
    return NMQWidget::event(e);
}

QString HYDCDDetailWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("Click to show next word.");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("Click to show previous word.");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("Click to zoom in/out.");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = tr("Click to add the headword to wordbook.");
        break;
    case WindowDecorationInterface::ExtraE:
        tip = tr("Click to play TTS voice of this screen.");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

/* Previous entry; debounced 100 ms through changeflag(). */
void HYDCDDetailWnd::lastButtonClicked()
{
    if (!m_bKeyBusy && m_index != 0) {
        m_bKeyBusy = TRUE;
        memset(m_pAttr, 0, sizeof(HYDCDAttr));
        memset(m_pBuf, 0, 5207);
        m_index--;
        if (!g_bListWnd)
            m_savedIndex = m_index;
        if ((unsigned int)m_index < g_totalNum)
            Lmce_GetEntryByIndex(m_index, m_pBuf);
        QString unused = m_pParser->ParseHeadword(m_pBuf);   /* never used (vendor) */
        *m_pAttr = *(HYDCDAttr *)(m_pBuf + 128);
        initButtonPic();
        char color[7] = "000000";
        sprintf(color, "%06x", 0xff7319);
        QString head = markEllipsis(m_pParser->ParseHeadword(m_pBuf), m_pHead->font(), m_pHead->width());
        m_pHead->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(head));
        m_pParser->m_parts = 10;
        m_pDetail->setText(m_pParser->Parse(m_pBuf));
        QTimer::singleShot(100, this, SLOT(changeflag()));
    }
}

/* Next entry; debounced 100 ms through changeflag(). */
void HYDCDDetailWnd::nextButtonClicked()
{
    if (!m_bKeyBusy && m_index < g_totalNum - 1) {
        m_index++;
        m_bKeyBusy = TRUE;
        memset(m_pAttr, 0, sizeof(HYDCDAttr));
        memset(m_pBuf, 0, 5207);
        if (m_index < g_totalNum)
            Lmce_GetEntryByIndex(m_index, m_pBuf);
        if (!g_bListWnd)
            m_savedIndex = m_index;
        QString unused = m_pParser->ParseHeadword(m_pBuf);   /* never used (vendor) */
        *m_pAttr = *(HYDCDAttr *)(m_pBuf + 128);
        initButtonPic();
        char color[7] = "000000";
        sprintf(color, "%06x", 0xff7319);
        QString head = markEllipsis(m_pParser->ParseHeadword(m_pBuf), m_pHead->font(), m_pHead->width());
        m_pHead->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(head));
        m_pParser->m_parts = 10;
        m_pDetail->setText(m_pParser->Parse(m_pBuf));
        QTimer::singleShot(100, this, SLOT(changeflag()));
    }
}

/* Shows the entry m_index. The entry and attribute buffers are allocated
   again on every call; only closeEvent's normal path frees them (the
   previous ones leak, vendor). Opened from the desktop (not from a list),
   the entry goes into the history record. */
void HYDCDDetailWnd::initTextView()
{
    CDictSetup setup;
    int size = setup.GetFontSize();
    if (size == FONTSIZE_SMALL)
        m_fontSize = 12;
    else if (size == FONTSIZE_MEDIUM)
        m_fontSize = 16;
    else if (size == FONTSIZE_LARGE)
        m_fontSize = 24;
    for (int i = 0; i < 3; i++) {
        if (m_fontSize == s_fontSizes[i]) {
            int h = s_headLineHeight[i % 3];
            m_pHead->setGeometry(0, 0, 320, h);
            m_pHead->setFixedSize(320, h);
            m_pDetail->setGeometry(0, h, 320, 194 - h);
            m_pDetail->setFixedSize(320, 194 - h);
        }
    }
    QFont font;
    font.setPointSize(m_fontSize);
    /* updates of the views' frames stay off; their viewports still paint
       (vendor) */
    m_pHead->setUpdatesEnabled(FALSE);
    m_pDetail->setUpdatesEnabled(FALSE);
    m_pHead->setFont(font);
    m_pDetail->setFont(font);
    m_pDetail->verticalScrollBar()->setLineStep(m_fontSize + 4);
    m_pBuf = (char *)malloc(5207);
    m_pAttr = (HYDCDAttr *)malloc(sizeof(HYDCDAttr));
    memset(m_pBuf, 0, 5207);
    memset(m_pAttr, 0, sizeof(HYDCDAttr));
    qDebug("*******%d********", m_index);
    if ((unsigned int)m_index < g_totalNum)
        Lmce_GetEntryByIndex(m_index, m_pBuf);
    if (g_bEntryByDesktop && !g_bListWnd) {
        HR_Init((HYDCD_opiepath + "/Settings/" + "HistoryRecord.bin").ascii());
        HRWord word;
        word.dict = DICT_HYDCD;
        word.index = m_index;
        HRAddAWord(&word);
        HR_UnInit();
    }
    QString unused = m_pParser->ParseHeadword(m_pBuf);   /* never used (vendor) */
    *m_pAttr = *(HYDCDAttr *)(m_pBuf + 128);
    initButtonPic();
    char color[7] = "000000";
    sprintf(color, "%06x", 0xff7319);
    QString head = markEllipsis(m_pParser->ParseHeadword(m_pBuf), m_pHead->font(), m_pHead->width());
    m_pHead->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(head));
    m_pParser->m_parts = 10;
    m_pParser->m_fontSize = m_fontSize;
    m_pDetail->setText(m_pParser->Parse(m_pBuf));
}

void HYDCDDetailWnd::magButtonClicked()
{
    memset(m_pBuf, 0, 5207);
    Lmce_GetEntryByIndex(m_index, m_pBuf);
    CDictSetup setup;
    E_DICTSETUP_FONTSIZE size;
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
    m_pDetail->setFont(font);
    m_pHead->setFont(font);
    char color[7] = "000000";
    sprintf(color, "%06x", 0xff7319);
    QString head = markEllipsis(m_pParser->ParseHeadword(m_pBuf), m_pHead->font(), m_pHead->width());
    m_pHead->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(head));
    m_pParser->m_parts = 10;
    m_pParser->m_fontSize = m_fontSize;
    m_pDetail->setText(m_pParser->Parse(m_pBuf));
}

/* The footer buttons. */
void HYDCDDetailWnd::procButtonClicked(E_ButtonFlag flag, E_ButtonClickState)
{
    g_bEntryByList = TRUE;
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    s_ttsState = 0;
    switch (flag) {
    case BTN_EXTEND:
        extendStardy();
        break;
    case BTN_EXAMPLE: {
        g_AttrIndex = 0;
        g_dwOffset = m_pAttr->example;
        HYDCDSXDetailWnd *w = new HYDCDSXDetailWnd(this, "AttText", WType_TopLevel | WStyle_Dialog, FALSE);
        w->setCaption(tr("Example"));
        w->initTextView();
        w->show();
        break;
    }
    case BTN_SEEALSO:
        g_AttrIndex = 1;
        g_dwOffset = m_pAttr->seeAlso;
        m_pProperty = new HYDCDPropertyWnd(this, "AttList", WType_TopLevel | WStyle_Dialog, FALSE);
        m_pProperty->setCaption(tr("Refer to"));
        m_pProperty->initWordList();
        m_pProperty->show();
        break;
    case BTN_COMPOUND: {
        g_AttrIndex = 2;
        g_dwOffset = m_pAttr->compound;
        HYDCDSXDetailWnd *w = new HYDCDSXDetailWnd(this, "AttText", WType_TopLevel | WStyle_Dialog, FALSE);
        w->setCaption(tr("Compound"));
        w->initTextView();
        w->show();
        break;
    }
    }
}

/* If TTS_Init fails the constructor stops there: no AutoScreen, popup
   menu, parser, footer or buttons (vendor). */
HYDCDDetailWnd::HYDCDDetailWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_bKeyBusy(FALSE), m_pProperty(0),
      m_pAutoScreen(0), m_pWordList(0), m_contentsX(0), m_contentsY(0)
{
    InitConstructData();
    m_pCanceler = new TranslateCanceler(this);
    m_pSel = new HYDCDDetailSel;
    m_pSel->timer = new QTimer(this);
    setFixedSize(320, 214);
    QString family("noah");
    QFont font(family, 16);
    setFont(font);
    g_totalNum = Lmce_GetEntryCount();

    m_pHead = new NMQTextView(this, "Head");
    m_pHead->setGeometry(0, 0, 320, 20);
    m_pHead->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setFrameStyle(QFrame::NoFrame);
    m_pHead->setFocusPolicy(QWidget::NoFocus);
    m_pHead->setTextFormat(Qt::RichText);
    m_pHead->viewport()->installEventFilter(m_pCanceler);

    m_pDetail = new NMQTextView(this, "Detail");
    m_pDetail->setGeometry(0, 20, 320, 174);
    m_pDetail->setFixedSize(320, 174);
    m_pDetail->setFrameStyle(QFrame::NoFrame);
    m_pDetail->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pDetail->setTextFormat(Qt::RichText);
    m_pDetail->setPageKeyEnabled(FALSE);
    m_pDetail->viewport()->installEventFilter(m_pCanceler);

    if (!s_soundInit) {
        if (TTS_Init((HYDCD_opiepath + "/data/tts/" + "Resource.dat").ascii()) != 0)
            return;
        s_ttsState = 0;
        qDebug("******************WARNING:Tts_Init seccess\n");
        s_soundInit = TRUE;
    }
    m_pAutoScreen = new AutoScreen;
    connect(m_pAutoScreen, SIGNAL(finishAutoScreen()), this, SLOT(SetTTSStateFlag()));
    m_pSel->menu = new QPopupMenu(this, 0);
    m_pSel->menu->insertItem(tr("Capture Word"), this, SLOT(procSelTextCapture()));
    m_pSel->menu->insertItem(tr("TTS"), this, SLOT(procSelTextTTS()));
    m_pSel->menu->insertItem(tr("Translate"), this, SLOT(procSelTextTranslate()));
    m_pSel->menu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    m_pSel->menu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    connect(m_pDetail, SIGNAL(imageClicked(unsigned int)), this, SLOT(ImageClicked(unsigned int)));
    connect(m_pHead, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    connect(m_pDetail, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(procUninitSound()));
    m_pParser = new LmceParser(g_imageDir, 12);

    m_pFooter = new NMWndFooter(this, 0, 0);
    m_pFooter->setAlignment(Qt::AlignLeft);
    m_pFooter->setGeometry(0, 194, 320, 20);
    m_pFooter->setFixedSize(320, 20);
    m_pExtendBtn = new NMIcon3Button(m_pFooter, BTN_EXTEND, 0, 0);
    connect(m_pExtendBtn, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pExtendBtn);
    m_pCompoundBtn = new NMIcon3Button(m_pFooter, BTN_COMPOUND, 0, 0);
    connect(m_pCompoundBtn, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pCompoundBtn);
    m_pSeeAlsoBtn = new NMIcon3Button(m_pFooter, BTN_SEEALSO, 0, 0);
    connect(m_pSeeAlsoBtn, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pSeeAlsoBtn);
    m_pExampleBtn = new NMIcon3Button(m_pFooter, BTN_EXAMPLE, 0, 0);
    connect(m_pExampleBtn, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pExampleBtn);
    SetCustomButtons(8);
    move(-1, -1);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
}

HYDCDDetailWnd::~HYDCDDetailWnd()
{
}

void HYDCDDetailWnd::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                        NMQTextView::TextSelectionMethod method)
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    s_ttsState = 0;
    s_selText = "";
    if (method == NMQTextView::SelectByTap) {
        CaptureWord dlg(text, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
        m_pHead->clearSelection();
        m_pDetail->clearSelection();
    } else {
        s_selText = text;
        m_pSel->rect = rect;
        m_pSel->pos = pos;
        m_pSel->menu->popup(pos);
    }
}

/* qApp's aboutToQuit(). */
void HYDCDDetailWnd::procUninitSound()
{
    qDebug("uninit sound");
    TTS_Uninit();
    s_soundInit = FALSE;
    Lmce_DictFinal();
}

void HYDCDDetailWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        nextButtonClicked();
        s_ttsState = 0;
        break;
    case WindowDecorationInterface::ExtraB:
        lastButtonClicked();
        s_ttsState = 0;
        break;
    case WindowDecorationInterface::ExtraC:
        magButtonClicked();
        s_ttsState = 0;
        break;
    case WindowDecorationInterface::ExtraD:
        DictQueryClient::AddWordToNewWord(1, m_index, DICT_HYDCD);
        s_ttsState = 0;
        break;
    case WindowDecorationInterface::ExtraE:
        procTtsPressed();
        break;
    default:
        s_ttsState = 0;
        break;
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

/* With g_bSelect FALSE (a "see also" entry is shown) the close goes back
   to the saved entry instead. Opened from the "see also" list
   (g_bListWnd), the window hides and the list shows again. */
void HYDCDDetailWnd::closeEvent(QCloseEvent *e)
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    m_pCanceler->m_bReported = TRUE;
    s_ttsState = 0;
    if (g_bSelect) {
        if (g_bListWnd) {
            hide();
            m_pProperty->show();
        } else {
            g_bEntryByList = TRUE;
            emit clicked();
            free(m_pBuf);
            free(m_pAttr);
            m_pAttr = 0;
            m_pBuf = 0;
            QWidget::closeEvent(e);
        }
    } else {
        m_index = m_savedIndex;
        initTextView();
        g_bSelect = TRUE;
    }
}

/* The entry view's attribute images: ids up to the example count open
   that example (if the entry has examples), larger ids the "see also"
   list at id - count. */
void HYDCDDetailWnd::ImageClicked(unsigned int id)
{
    TTS_PlayStop();
    s_ttsState = 0;
    m_contentsX = m_pDetail->contentsX();
    m_contentsY = m_pDetail->contentsY();
    g_dwOffset = m_pAttr->example;
    unsigned int count = Lmce_GetExampleCount(g_dwOffset);
    if (id <= count && m_pAttr->hasExample) {
        g_AttrIndex = -1;
        g_dwOffset = m_pAttr->example;
        HYDCDSXDetailWnd *w = new HYDCDSXDetailWnd(this, "AttText", WType_TopLevel | WStyle_Dialog, FALSE);
        w->setCaption(tr("Example"));
        w->m_example = id;
        w->initTextView();
        w->show();
    } else {
        g_AttrIndex = -1;
        g_dwOffset = m_pAttr->seeAlso;
        m_pProperty = new HYDCDPropertyWnd(this, "AttList", WType_TopLevel | WStyle_Dialog, FALSE);
        m_pProperty->setCaption(tr("Refer to"));
        m_pProperty->m_index = id - count;
        m_pProperty->initWordList();
        m_pProperty->show();
    }
}

void HYDCDDetailWnd::procTranslate()
{
    TTS_PlayStop();
    s_ttsState = 0;
    DictQueryClient::Query(s_selText, DICT_TRANSLATE);
}

void HYDCDDetailWnd::procSelTextTranslate()
{
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

void HYDCDDetailWnd::testAutoScreen()
{
    puts(" **************** testAutoScreen ");
    m_pAutoScreen->procScrollScreen(m_pDetail, this);
}

/* Sizes the headword view to the lines the headword needs (and the entry
   view to the rest); returns the text unchanged. */
QString HYDCDDetailWnd::markEllipsis(QString text, QFont font, int width)
{
    QString result(text);
    QFontMetrics fm(font);
    int w = fm.width(text);
    int lines;
    if (w % width == 0)
        lines = w / width;
    else
        lines = w / width + 1;
    int h = lines * s_headLineHeight[m_fontSize / 8 - 1] + 10;
    m_pHead->setGeometry(0, 0, 320, h);
    m_pHead->setFixedSize(320, h);
    m_pDetail->setGeometry(0, h, 320, 194 - h);
    m_pDetail->setFixedSize(320, 194 - h);
    return result;
}

/* Is the headword in the 诺亚词霸 extension dictionary? Sets s_extWord and
   s_cbIndex. */
bool HYDCDDetailWnd::isExtendExist()
{
    char headword[128];
    char word[128];
    memset(headword, 0, 128);
    memset(word, 0, 128);
    if (!Lmce_GetHeadwordByIndex(m_index, 128, headword))
        return FALSE;
    Lmce_ConvertString(word, headword);
    s_extWord = QString(word);
    if (!CBInit("/mnt/UsrDisk/辞典/诺亚词霸/诺亚词霸（汉）.bin"))
        return FALSE;
    if (CBSearchWordIndexByEnter(word, &s_cbIndex) != 1) {
        puts("=========KSSearchDict::g_CB_ptGlobalVar->inputWord.notfind()");
        return FALSE;
    }
    return TRUE;
}

void HYDCDDetailWnd::procSelTextSouju()
{
    DictQueryClient::Query(s_selText, DICT_SOUJU);
}

/* A selection longer than 128 characters is reported but still converted
   into the 128-byte buffer (vendor). */
void HYDCDDetailWnd::procSelTextSouci()
{
    char word[128];
    memset(word, 0, 128);
    if (s_selText.length() > 128)
        puts("out of headword length!");
    Lmce_ConvertString(word, QTextCodec::codecForName("gbk")->fromUnicode(s_selText).data());
    DictQueryClient::Query(QTextCodec::codecForName("gbk")->toUnicode(word), DICT_SOUCI);
}
