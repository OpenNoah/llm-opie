/*
 * display.cpp: GCDisplay, the entry window (see display.h). Also defines
 * the entry state the windows share (gcglobal.h) and the character lists
 * of delSomeWord.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qpainter.h>
#include <qpopupmenu.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include "display.h"
#include "attrdisplay.h"
#include "translatecanceler_v2.h"
#include "captureword.h"
#include "dictquery.h"
#include "studyengine.h"
#include "dictengine.h"
#include "dictdataparser.h"

unsigned char g_GC_bAttrFlag;
long g_GC_lAttrAddr;
unsigned int g_GC_imageIndex;

/* The bytes and the GBK characters (2 bytes each) delSomeWord leaves out
   of a headword: brackets, pinyin letters, punctuation and the toned
   vowels. */
char *pcDelByte = "()bcdfhijklmnopqrstuwxyz{}";
char *pcDelWord = "、·…【】△（）［］āáǎàēéěèīíǐìōóǒòūúǔùǘǚǜɡ";

/* The start of an entry record (GCGetWordContentByIndex): the headword,
   then whether the entry has attributes and where they are. */
struct GCEntryHead {
    char headword[51];
    unsigned char attrFlag;
    long attrAddr;
} __attribute__((packed));

/* The headword view's height per number of extra headword lines (rows)
   and font index (columns 1 and 2 used). */
static const int s_headHeights[3][3] = {
    { 22, 26, 36 },
    { 43, 52, 70 },
    { 64, 76, 96 }
};

bool GCDisplay::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Left:
            procPrev();
            break;
        case Key_Right:
            procNext();
            break;
        case Key_Prior:
        case Key_F9:
            procPrev();
            break;
        case Key_Next:
        case Key_F10:
            procNext();
            break;
        case Key_Enter: {
            /* the headword in all dictionaries */
            char word[51] = { 0 };
            strncpy(word, m_pBuf, 51);
            delSomeWord(word);
            QString w = QTextCodec::codecForName("gbk")->toUnicode(word);
            if (DictQueryClient::Query(w, DICT_SOUCI))
                puts("====zouyongjun====Search all failed.====");
            break;
        }
        case Key_Escape:
            close(FALSE);
            break;
        }
    }
    return NMQWidget::event(e);
}

/* The headword (delSomeWord'ed) looked up in the extension dictionary
   (isExtendExist) and its index there, for extendStardy. */
static QString s_extendWord = "";

static unsigned int s_extendIndex;

/* A copy of the entry's start (display); never read (vendor). */
static char s_entryHead[51];

void GCDisplay::procSound()
{
}

void GCDisplay::procTTS()
{
}

void GCDisplay::resizeView()
{
    switch (m_fontSize) {
    case 16:
    case 12:
        m_fontIndex = 1;
        break;
    case 24:
        m_fontIndex = 2;
        break;
    }
}

int GCDisplay::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

int GCDisplay::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

QString GCDisplay::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = QObject::tr("Click to show next word.");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = QObject::tr("Click to show previous word.");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = QObject::tr("Click to zoom in/out.");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = QObject::tr("Click to open wordbood");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void GCDisplay::closeEvent(QCloseEvent *e)
{
    m_pCanceler->m_bReported = TRUE;
    QWidget::closeEvent(e);
}

void GCDisplay::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.begin(this);
    p.end();
}

void GCDisplay::procTranslate()
{
    m_pCanceler->m_bReported = FALSE;
    DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

QImage GCDisplay::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    bool pressed = (state & 1) && (state & 2);
    path += QString("/pics/np1000/dict/");
    if (pressed) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (g_GC_dwWordIndex == GC_LAST_INDEX)
                path += QString("pgdn_gry.png");
            else
                path += QString("pgdn_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (g_GC_dwWordIndex == 0)
                path += QString("pgup_gry.png");
            else
                path += QString("pgup_clk.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize != 24)
                path += QString("zoomin_clk.png");
            else
                path += QString("zoomout_clk.png");
            break;
        case WindowDecorationInterface::ExtraD:
            path += QString("save_clk.png");
            break;
        default:
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (g_GC_dwWordIndex == GC_LAST_INDEX)
                path += QString("pgdn_gry.png");
            else
                path += QString("pgdn.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (g_GC_dwWordIndex == 0)
                path += QString("pgup_gry.png");
            else
                path += QString("pgup.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize != 24)
                path += QString("zoomin.png");
            else
                path += QString("zoomout.png");
            break;
        case WindowDecorationInterface::ExtraD:
            path += QString("save.png");
            break;
        default:
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.latin1()));
}

void GCDisplay::procSave()
{
    DictQueryClient::AddWordToNewWord(1, g_GC_dwWordIndex, DICT_ANCIENTCHI);
}

void GCDisplay::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                   NMQTextView::TextSelectionMethod method)
{
    m_selText = text;
    m_selRect = rect;
    m_selPos = pos;
    if (method == 0)
        procCaptureWord();
}

void GCDisplay::procButtonClicked(E_ButtonFlag flag, E_ButtonClickState)
{
    switch (flag) {
    case BTN_EXAMPLE:
        /* all attributes (never deleted, vendor) */
        g_GC_imageIndex = 0;
        m_pAttr = new GCAttrDisplay(this, "AttText", WType_TopLevel | WStyle_Dialog, FALSE);
        break;
    case BTN_EXTEND:
        extendStardy();
        break;
    default:
        break;
    }
}

GCDisplay::GCDisplay(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pAutoScreen(0), m_pStudy(0)
{
    setCaption(QObject::tr("ancientchi"));
    clearWFlags(WStyle_Minimize);
    m_fontIndex = 1;
    m_pCanceler = new TranslateCanceler(this);
    m_bExtend = FALSE;
    m_pBuf = (char *)malloc(0x4e8);

    m_pHead = new NMQTextView(this, "Head");
    m_pHead->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setFrameStyle(QFrame::NoFrame);
    m_pHead->setFocusPolicy(QWidget::NoFocus);
    m_pHead->setTextFormat(Qt::RichText);
    m_pHead->setPageKeyEnabled(FALSE);
    m_pHead->viewport()->installEventFilter(m_pCanceler);

    m_pDetail = new NMQTextView(this, "Detail");
    m_pDetail->setTextFormat(Qt::RichText);
    m_pDetail->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pDetail->setFrameStyle(QFrame::NoFrame);
    m_pDetail->setPageKeyEnabled(FALSE);
    m_pDetail->viewport()->installEventFilter(m_pCanceler);

    m_pFooter = new NMWndFooter(this, 0, 0);
    m_pFooter->setAlignment(Qt::AlignLeft);
    m_pFooter->setGeometry(0, 196, 320, 32);
    m_pStudyBtn = new NMIcon3Button(m_pFooter, BTN_EXTEND, 0, 0);
    connect(m_pStudyBtn, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pStudyBtn);
    m_pAttrBtn = new NMIcon3Button(m_pFooter, BTN_EXAMPLE, 0, 0);
    connect(m_pAttrBtn, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pAttrBtn);

    connect(m_pDetail, SIGNAL(imageClicked(unsigned int)), this, SLOT(ImageClicked(unsigned int)));
    connect(m_pHead, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    connect(m_pDetail, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));

    m_pMenu = new QPopupMenu(this, 0);
    m_pMenu->insertItem(tr("Capture Word"), this, SLOT(procCaptureWord()));
    m_pMenu->insertItem(tr("Translate"), this, SLOT(procTranslate()));
    m_pMenu->insertItem(tr("UDStech"), this, SLOT(proSelTextSouci()));
    m_pMenu->insertItem(tr("Search Sentences"), this, SLOT(procCaptureSentences()));

    m_pAutoScreen = new AutoScreen;
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFocusProxy(m_pDetail);
    SetCustomButtons(4);
    setFixedSize(320, 215);
    move(-1, -1);
}

GCDisplay::~GCDisplay()
{
    if (m_pAutoScreen) {
        delete m_pAutoScreen;
        m_pAutoScreen = 0;
    }
    if (m_pBuf) {
        free(m_pBuf);
        m_pBuf = 0;
    }
}

/* Shows entry g_GC_dwWordIndex. The parser is never deleted (vendor). */
void GCDisplay::display()
{
    QString dir = g_GC_opiepath + "/pics/np1000/dict/";
    GCParser *parser = new GCParser(dir, m_fontSize);
    char color[7] = "000000";
    memset(m_pBuf, 0, 0x4e8);
    GCGetWordContentByIndex(g_GC_dwWordIndex, m_pBuf);
    strcpy(s_entryHead, m_pBuf);
    QFont font(g_gcFontFamily, m_fontSize, 50, FALSE);
    font.setPointSize(m_fontSize);
    QString head = parser->ParseHeadword(m_pBuf);
    QString headword = markEllipsis(head, font);
    m_pHead->setGeometry(0, 0, 320, m_headHeight);
    m_pHead->setFixedSize(320, m_headHeight);
    m_pDetail->setGeometry(0, m_headHeight, 320, 194 - m_headHeight);
    m_pDetail->setFixedSize(320, 194 - m_headHeight);
    m_pHead->setUpdatesEnabled(FALSE);
    m_pDetail->setUpdatesEnabled(FALSE);
    m_pDetail->setFont(font);
    m_pHead->setFont(font);
    sprintf(color, "%06x", 0xff7319);
    m_pHead->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(headword));
    parser->m_parts = 2;
    m_pDetail->setText(parser->Parse(m_pBuf));
    g_GC_bAttrFlag = ((GCEntryHead *)m_pBuf)->attrFlag;
    g_GC_lAttrAddr = ((GCEntryHead *)m_pBuf)->attrAddr;
    m_pAttrBtn->setEnabled(g_GC_bAttrFlag);
    m_bExtend = isExtendExist();
    m_pStudyBtn->setEnabled(m_bExtend);
}

/* A tap on an attribute image: that attribute (never deleted, vendor). */
void GCDisplay::ImageClicked(unsigned int index)
{
    g_GC_imageIndex = index;
    m_pAttr = new GCAttrDisplay(this, "AttText", WType_TopLevel | WStyle_Dialog, FALSE);
}

void GCDisplay::procCaptureWord()
{
    CaptureWord cw(m_selText, m_selRect, m_selPos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
    m_pHead->clearSelection();
    m_pDetail->clearSelection();
}

void GCDisplay::procCaptureSentences()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

void GCDisplay::proSelTextSouci()
{
    DictQueryClient::Query(m_selText, DICT_SOUCI);
}

/* The extension dictionary's study word list for the headword. */
void GCDisplay::extendStardy()
{
    if (m_pStudy) {
        delete m_pStudy;
        m_pStudy = 0;
    }
    m_pStudy = new StudyWordList(s_extendWord, s_extendIndex, this, "searchWordList",
                                 WType_TopLevel | WStyle_Dialog, FALSE);
    m_pStudy->showMaximized();
}

/* The headword in the extension dictionary (诺亚词霸（汉）, user disk)? */
bool GCDisplay::isExtendExist()
{
    char word[51] = { 0 };
    strncpy(word, m_pBuf, 51);
    delSomeWord(word);
    s_extendWord = QString(word);
    if (CBInit("/mnt/UsrDisk/辞典/诺亚词霸/诺亚词霸（汉）.bin") == 0)
        return FALSE;
    if (CBSearchWordIndexByEnter(word, &s_extendIndex) == 1)
        return TRUE;
    puts("=========KSSearchDict::g_CB_ptGlobalVar->inputWord.notfind()");
    return FALSE;
}

void GCDisplay::procPrev()
{
    if (g_GC_dwWordIndex != 0) {
        g_GC_dwWordIndex--;
        display();
        if (g_GC_dwWordIndex == 0 || g_GC_dwWordIndex == GC_LAST_INDEX - 1)
            QApplication::postEvent(topData()->qwsManager,
                                    new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    }
}

void GCDisplay::procNext()
{
    if (g_GC_dwWordIndex < GC_LAST_INDEX) {
        g_GC_dwWordIndex++;
        display();
        if (g_GC_dwWordIndex == GC_LAST_INDEX || g_GC_dwWordIndex == 1)
            QApplication::postEvent(topData()->qwsManager,
                                    new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    }
}

void GCDisplay::procZoom()
{
    /* 24 and any other size give 16 (two branches, vendor) */
    if (m_fontSize == 16) {
        m_fontSize = 24;
        m_fontIndex = 2;
    } else if (m_fontSize == 24) {
        m_fontSize = 16;
        m_fontIndex = 1;
    } else {
        m_fontSize = 16;
        m_fontIndex = 1;
    }
    GCSetFontSize(m_fontSize);
    display();
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void GCDisplay::procReceiveMessage(const QString &word)
{
    qDebug("Zhangbiao************word = %s\n", QTextCodec::codecForName("gbk")->fromUnicode(word).data());
    if (GCSearchWordIndexByEnter(QTextCodec::codecForName("gbk")->fromUnicode(word).data(), 0,
                                 &g_GC_dwWordIndex) == 1)
        display();
}

void GCDisplay::initData()
{
    int size = GCGetFontSize();
    m_fontSize = size;
    if (size == 12) {
        m_fontSize = 16;
        m_fontIndex = 1;
    }
    resizeView();
    display();
}

void GCDisplay::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        procNext();
        break;
    case WindowDecorationInterface::ExtraB:
        procPrev();
        break;
    case WindowDecorationInterface::ExtraC:
        procZoom();
        break;
    case WindowDecorationInterface::ExtraD:
        procSave();
        break;
    default:
        break;
    }
}

void GCDisplay::procPopupMenu()
{
    m_pMenu->exec(QCursor::pos(), 0);
}

/* The headword, shortened with "..." when it is wider than 910 pixels
   (about three lines); sets m_headHeight for the number of lines. */
QString GCDisplay::markEllipsis(QString str, QFont font)
{
    QString ret = str;
    QFontMetrics fm(font);
    int w = fm.width(str);
    if (w <= 910) {
        /* the lines after the first, 320 pixels each (counted on the
           negated width: the form that compiles to the vendor code) */
        int lines = 0;
        for (int x = -w; x < -320; x += 320)
            lines++;
        m_headHeight = s_headHeights[lines][m_fontIndex];
    } else {
        ret.truncate((unsigned int)(ret.length() * ((double)(910 - fm.width(QString("..."))) / w) - 3));
        qDebug("***%s***\n", ret.local8Bit().data());
        ret += QString("...");
        m_headHeight = s_headHeights[0][m_fontIndex];
    }
    return ret;
}

/* Copies s without the characters of pcDelByte and pcDelWord; stops at
   the first \a or at 【. The length is taken before the null check
   (vendor). */
void GCDisplay::delSomeWord(char *s)
{
    char tmp[3];
    char src[1200];
    char dst[1200];
    memset(src, 0, 1200);
    memset(dst, 0, 1200);
    short len = strlen(s);
    if (s == 0 || len == 0)
        return;
    memcpy(src, s, strlen(s));
    memset(s, 0, len);
    int i = 0;
    int j = 0;
    char c;
    for (i = 0; (c = src[i]) != '\0'; i++) {
        memset(tmp, 0, 3);
        memcpy(tmp, src + i, 2);
        char *delByte = pcDelByte;
        char *delWord = pcDelWord;
        char *p;
        for (p = delByte; *p != '\0'; p++) {
            if (*p == tmp[0] || tmp[0] == '\b')
                goto next;
            if (tmp[0] == '\a')
                goto done;
        }
        for (p = delWord; *p != '\0'; p += 2) {
            if (strncmp(tmp, p, 2) == 0) {
                if (strncmp(tmp, "】", 2) == 0)
                    goto done;
                i++;
                goto next;
            }
        }
        if ((unsigned char)c > 0x80) {
            dst[j++] = c;
            dst[j++] = src[++i];
        } else {
            dst[j++] = c;
        }
    next:
        ;
    }
done:
    strcpy(s, dst);
}
