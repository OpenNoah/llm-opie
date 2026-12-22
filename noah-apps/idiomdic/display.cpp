/*
 * display.cpp: IdiomDisplay, the entry window (see display.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qframe.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "display.h"
#include "displaytext.h"
#include "mybutton.h"
#include "translatecanceler_v2.h"
#include "captureword.h"
#include "dictquery.h"
#include "dictsetup.h"
#include "dictengine.h"
#include "tts.h"

/* The head view's height for the headword's lines; a headword longer than
   three lines is cut and ends in "...". */
static const int s_headHeights[3][3] = {
    { 22, 26, 36 },
    { 43, 52, 70 },
    { 64, 76, 105 }
};

/* Printed by the Enter key's trace line, never written (vendor). */
static char s_word[32];

/* The entry's index in the extension dictionary (LoadImage). */
static unsigned int s_cbIndex;

int IdiomDisplay::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

int IdiomDisplay::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

/* Empty (vendor). */
void IdiomDisplay::procFollow()
{
}

void IdiomDisplay::testAutoScreen()
{
    puts(" **************** testAutoScreen ");
    m_pAutoScreen->procScrollScreen(m_pDetail, this);
}

void IdiomDisplay::procSave()
{
    DictQueryClient::AddWordToNewWord(WB_DICT_CHINESE, m_index, DICT_IDIOM);
}

/* Reads the entry, or stops the reading. */
void IdiomDisplay::procSound()
{
    if (TTS_GetCurrentState() == 1)
        stopTTS();
    else
        testAutoScreen();
}

/* s without the parts in braces (nested). */
QString IdiomDisplay::delBraces(const QString &s)
{
    QString ret(s);
    int len = ret.length();
    int depth = 0;
    bool in = FALSE;
    int skip = 0;
    int i;
    int j = 0;
    for (i = 0; i < len; i++, j++) {
        QChar c = ret.at(i);
        ret[j] = c;
        if (!in) {
            if (c == '{') {
                depth++;
                skip++;
                in = TRUE;
            }
        } else {
            skip++;
            if (c == '{') {
                depth++;
            } else if (c == '}') {
                depth--;
                if (depth == 0) {
                    j -= skip;
                    in = FALSE;
                    skip = 0;
                }
            }
        }
    }
    ret.truncate(j);
    return ret;
}

/* The picture of a title button, as GetButtonImage() picks it. */
QString IdiomDisplay::loadBtnPic(WindowDecorationInterface::Button b, QString next, QString prev,
                                 QString zoom, QString save, QString, QString tts) const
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
        pic = save;
        break;
    case WindowDecorationInterface::ExtraE:
        pic = tts;
        break;
    default:
        break;
    }
    return pic;
}

/* The argument is not used: the window looks its own input up again. The
   first conversion's result is not used (vendor). */
void IdiomDisplay::procReceiveMessage(const QString &)
{
    QTextCodec::codecForName("gbk")->fromUnicode(m_word);
    IdiomSearchWordIndexByEnter(QTextCodec::codecForName("gbk")->fromUnicode(m_word).data(), &m_index);
}

IdiomDisplay::~IdiomDisplay()
{
    TTS_Uninit();
    if (m_pParser) {
        delete m_pParser;
        m_pParser = 0;
    }
    if (m_pDetail) {
        delete m_pDetail;
        m_pDetail = 0;
    }
    if (m_pHead) {
        delete m_pHead;
        m_pHead = 0;
    }
    if (m_pFooter) {
        delete m_pFooter;
        m_pFooter = 0;
    }
    if (m_pCanceler) {
        delete m_pCanceler;
        m_pCanceler = 0;
    }
    if (m_pAutoScreen) {
        delete m_pAutoScreen;
        m_pAutoScreen = 0;
    }
    if (m_pMenu) {
        delete m_pMenu;
        m_pMenu = 0;
    }
    if (m_pText) {
        delete m_pText;
        m_pText = 0;
    }
    if (m_pEntry) {
        free(m_pEntry);
        m_pEntry = 0;
    }
    if (m_pCB) {
        free(m_pCB);
        m_pCB = 0;
    }
}

/* Reads text: in mode 1 the headword first. A "~" in the text stands for
   the headword (a headword with "…" in it: its characters one by one). */
/* Not identical to the vendor code (1524 instructions against the
   vendor's 1523): register allocation and the order of the blocks around
   the "~" replacement, as in modernchi. emu.py: 100 seeds for each mode, 0
   mismatching, coverage 63 % and 73 %. */
void IdiomDisplay::soundTTS(QString text, unsigned char mode)
{
    QString s("");
    QString head("");
    QString body("");
    QChar chars[4];
    body = text;
    if (mode == 1) {
        s = m_pHead->visibleText();
        s.replace(QRegExp(QString("\n"), TRUE, FALSE), QString(""));
        s.replace(QRegExp(QString("([^)]*)"), TRUE, FALSE), QString(""));
        s = m_pParser->StripHeadword(s);
        s += QString("<br>");
        int pos = body.find(QRegExp(QString("\n"), TRUE, FALSE), 0);
        if (pos != -1)
            body = body.right(text.length() - pos);
    }
    head = m_pHead->visibleText();
    head.replace(QRegExp(QString("\n"), TRUE, FALSE), QString(""));
    head.replace(QRegExp(QString("([^)]*)"), TRUE, FALSE), QString(""));
    head = m_pParser->StripHeadword(head);
    int n = head.contains(tr("…"), TRUE);
    if (n == 0) {
        s += body;
        s.replace(QRegExp(QString("~"), TRUE, FALSE), head);
    } else {
        int count = 0;
        for (int i = 0; i < (int)head.length(); i++) {
            if (tr("…").compare(QString(head.at(i))) != 0) {
                chars[count] = head.at(i);
                count++;
            }
        }
        int k = 0;
        for (int i = 0; i < (int)body.length(); i++) {
            if (body.at(i) == '~') {
                if (n != 1)
                    body[i] = chars[k % n];
                else
                    body.replace(i, 1, chars, count);
                k++;
            }
        }
        s += body;
    }
    /* The tags become "..."; the third pattern was meant as "</font>":
       "\f" is a form feed (vendor). */
    s.replace(QRegExp(QString("<image[^>]*>"), TRUE, FALSE), QString("..."));
    s.replace(QRegExp(QString("<font[^>]*>"), TRUE, FALSE), QString("..."));
    s.replace(QRegExp(QString("<\font>"), TRUE, FALSE), QString("..."));
    s.replace(QRegExp(QString("<br>"), TRUE, FALSE), QString("..."));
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
    TTS_PlaySound(param, s.local8Bit().data());
    free(param);
}

void IdiomDisplay::playTTS(QString text, bool b)
{
    soundTTS(text, b);
}

void IdiomDisplay::procSelTextSouju()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

void IdiomDisplay::procTipClicked()
{
    parseString(0);
    if (m_pText) {
        delete m_pText;
        m_pText = 0;
    }
    m_pText = new IdiomDisplayText(m_attrText, this, "idiomdic-cb-attr-dlg",
                                   WType_TopLevel | WStyle_Dialog);
    m_pText->showMaximized();
}

void IdiomDisplay::procPhraseClicked()
{
    parseString(1);
    if (m_pText) {
        delete m_pText;
        m_pText = 0;
    }
    m_pText = new IdiomDisplayText(m_attrText, this, "idiomdic-cb-attr-dlg",
                                   WType_TopLevel | WStyle_Dialog);
    m_pText->showMaximized();
}

/* A tap selection captures the word; other selections open the menu. */
void IdiomDisplay::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                      NMQTextView::TextSelectionMethod method)
{
    stopTTS();
    m_selText = "";
    if (method == 0) {
        m_selText = m_pParser->StripHeadword(text);
        printf(" ********* m_savedWord = %s \n", m_selText.local8Bit().data());
        CaptureWord cw(m_selText, rect, pos, this, "CaptureWord", TRUE, 0);
        cw.exec(FALSE);
        m_pHead->clearSelection();
        m_pDetail->clearSelection();
    } else {
        m_selText = text;
        m_selRect = rect;
        m_selPos = pos;
        m_pMenu->popup(pos, 0);
    }
}

void IdiomDisplay::procTranslate()
{
    if (m_pCanceler->m_bReported)
        return;
    stopTTS();
    DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

void IdiomDisplay::procSelTextCapture()
{
    m_selText = m_pParser->StripHeadword(m_selText);
    CaptureWord cw(m_selText, m_selRect, m_selPos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
    m_pHead->clearSelection();
    m_pDetail->clearSelection();
}

void IdiomDisplay::procDianGuClicked()
{
    parseString(3);
    if (m_pText) {
        delete m_pText;
        m_pText = 0;
    }
    m_pText = new IdiomDisplayText(m_attrText, this, "idiomdic-cb-attr-dlg",
                                   WType_TopLevel | WStyle_Dialog);
    m_pText->showMaximized();
}

void IdiomDisplay::procSourceClicked()
{
    parseString(2);
    if (m_pText) {
        delete m_pText;
        m_pText = 0;
    }
    m_pText = new IdiomDisplayText(m_attrText, this, "idiomdic-cb-attr-dlg",
                                   WType_TopLevel | WStyle_Dialog);
    m_pText->showMaximized();
}

void IdiomDisplay::procSelTextTTS()
{
    soundTTS(m_selText, 0);
}

void IdiomDisplay::procSelTextSouci()
{
    DictQueryClient::Query(m_selText, DICT_SOUCI);
}

QString IdiomDisplay::markEllipsis(QString str, QFont font)
{
    QString ret = str;
    QFontMetrics fm(font);
    int w = fm.width(str);
    int width = m_pHead->width();
    int max = width * 3 - 50;
    if (w > max) {
        ret.truncate((unsigned int)(ret.length() * ((double)(max - fm.width(QString("..."))) / w) - 3));
        ret.local8Bit();
        ret += QString("...");
        m_headHeight = 105;
    } else {
        /* the lines after the first */
        int lines = 0;
        while (width * (lines + 1) - w < 0)
            lines++;
        m_headHeight = s_headHeights[lines][m_fontIndex];
    }
    return ret;
}

/* The text of attribute attr (0 提示, 1 同反义辨析, 2 出处, 3 典故) of the
   headword in the extension dictionary. */
void IdiomDisplay::parseString(UINT32 attr)
{
    m_attrText = QString::null;
    char buf[0x5000];
    /* clears 4 bytes (vendor) */
    memset(buf, 0, 4);
    CBGetDirAttrContentByIndex(m_pCB->attr[attr].addr, buf);
    QString s = QTextCodec::codecForName("gbk")->toUnicode(buf);
    s.replace(QRegExp(QString(QChar(0x0d)), TRUE, FALSE), QString("<br>"));
    s.replace(QRegExp(QString("\n"), TRUE, FALSE), QString("<br>"));
    s.replace(QRegExp(QString(QChar(0x08)), TRUE, FALSE), QString(""));
    m_attrText += ParserBase::ParseInlineColorPinyin(s, QChar(0x07));
}

void IdiomDisplay::display()
{
    if (m_pEntry) {
        free(m_pEntry);
        m_pEntry = 0;
    }
    m_pEntry = (IdiomEntry *)malloc(sizeof(IdiomEntry));
    memset(m_pEntry, 0, sizeof(IdiomEntry));
    IdiomGetWordContentByIndex(m_index, (char *)m_pEntry);
    QString head = m_pParser->ParseHeadword(m_pEntry->word);
    QFont font(g_idiomFontFamily, m_fontSize, QFont::Normal, FALSE);
    QString text = markEllipsis(head, font);
    text = QString("<font color=#FF7319>").append(text).append(QString("</font>"));
    m_pHead->setGeometry(0, 0, 320, m_headHeight);
    m_pHead->setFixedSize(320, m_headHeight);
    m_pDetail->setGeometry(0, m_headHeight, 320, 194 - m_headHeight);
    m_pDetail->setFixedSize(320, 194 - m_headHeight);
    m_pHead->setUpdatesEnabled(FALSE);
    m_pDetail->setUpdatesEnabled(FALSE);
    m_pDetail->setFont(font);
    m_pHead->setFont(font);
    text = text.replace(QRegExp(QString("<br>"), TRUE, FALSE), QString(""));
    m_pHead->setText(text);
    m_pParser->m_parts = 10;
    QString detail = m_pParser->Parse(m_pEntry);
    m_pDetail->setText(detail);
    LoadImage();
}

/* Closing a 另见 entry goes back to the entry it was opened from. */
void IdiomDisplay::closeEvent(QCloseEvent *e)
{
    if (m_bSee != 0) {
        stopTTS();
        m_index = m_seeFrom;
        m_pCanceler->m_bReported = TRUE;
        display();
        m_bSee = 0;
        return;
    }
    emit pressCloseButton();
    stopTTS();
    m_pCanceler->m_bReported = TRUE;
    NMQWidget::closeEvent(e);
}

void IdiomDisplay::procSeeClicked()
{
    handleImageClicked(0);
}

void IdiomDisplay::procPrev()
{
    if (m_index != 0) {
        m_index--;
        display();
    }
    repaintTitleBar();
}

void IdiomDisplay::procNext()
{
    if (m_index < m_count - 1) {
        m_index++;
        display();
    }
    repaintTitleBar();
}

void IdiomDisplay::procZoom()
{
    CDictSetup setup;
    if (m_fontSize == 16) {
        m_fontSize = 24;
        m_fontIndex = 2;
        setup.SetFontSize(FONTSIZE_LARGE);
    } else if (m_fontSize == 24) {
        m_fontSize = 12;
        m_fontIndex = 0;
        setup.SetFontSize(FONTSIZE_SMALL);
    } else {
        m_fontSize = 16;
        m_fontIndex = 1;
        setup.SetFontSize(FONTSIZE_MEDIUM);
    }
    display();
    repaintTitleBar();
}

void IdiomDisplay::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        stopTTS();
        procNext();
        break;
    case WindowDecorationInterface::ExtraB:
        stopTTS();
        procPrev();
        break;
    case WindowDecorationInterface::ExtraC:
        stopTTS();
        procZoom();
        break;
    case WindowDecorationInterface::ExtraD:
        stopTTS();
        procSave();
        break;
    case WindowDecorationInterface::ExtraE:
        procSound();
        break;
    default:
        break;
    }
}

/* 另见 (and the explanation's cross-reference picture): the referred
   entry; closing the window comes back. */
void IdiomDisplay::handleImageClicked(unsigned int)
{
    m_seeFrom = m_index;
    stopTTS();
    m_index = m_pEntry->seeIndex;
    display();
    m_bSee++;
}

bool IdiomDisplay::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (isVisible())
            repaintTitleBar();
    } else if (e->type() == QEvent::WindowDeactivate) {
        stopTTS();
    } else if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() != Key_F5)
            stopTTS();
        if (ke->key() == Key_Left || ke->key() == Key_F9) {
            procPrev();
            return FALSE;
        }
        if (ke->key() == Key_Right || ke->key() == Key_F10) {
            procNext();
            return FALSE;
        }
        if (ke->key() == Key_PageUp) {
            procPrev();
            return FALSE;
        }
        if (ke->key() == Key_PageDown) {
            procNext();
            return FALSE;
        }
        if (ke->key() == Key_F5) {
            procSound();
            return FALSE;
        }
        if (ke->key() == Key_Enter) {
            printf("Xiaohf******Key_Enter**********In XKJDict word 调用跨词典查询 = %s\n", s_word);
            QString word;
            word = m_pHead->visibleText();
            word.replace(QRegExp(QString("\n"), TRUE, FALSE), QString(""));
            /* the text "0x0a", not a newline (vendor) */
            word.replace(QRegExp(QString("0x0a"), TRUE, FALSE), QString(""));
            word.replace(QRegExp(QString("([^)]*)"), TRUE, FALSE), QString(""));
            word = m_pParser->StripHeadword(word);
            puts("====xiaohf==== enter Search====");
            if (DictQueryClient::Query(word, DICT_SOUCI) != QUERY_OK)
                puts("====xiaohf====Search all failed.====");
            return FALSE;
        }
        if (ke->key() == Key_Escape)
            return close();
    }
    return NMQWidget::event(e);
}

/* The footer buttons: the extension dictionary's attributes of the
   headword (提示, 同反义辨析, 出处, 典故), and 另见 when the entry has a
   cross-reference. */
void IdiomDisplay::LoadImage()
{
    memset(m_pCB, 0, sizeof(CBEntry));
    if (CBSearchWordIndexByEnter(m_pEntry->word, &s_cbIndex) == 1) {
        CBGetWordContentByIndex(s_cbIndex, m_pCB);
        if (m_pCB->hasAttr[0] == 1)
            m_pTipBtn->setEnabled(TRUE);
        else
            m_pTipBtn->setEnabled(FALSE);
        if (m_pCB->hasAttr[1] == 1)
            m_pPhraseBtn->setEnabled(TRUE);
        else
            m_pPhraseBtn->setEnabled(FALSE);
        if (m_pCB->hasAttr[2] == 1)
            m_pSourceBtn->setEnabled(TRUE);
        else
            m_pSourceBtn->setEnabled(FALSE);
        if (m_pCB->hasAttr[3] == 1)
            m_pDianGuBtn->setEnabled(TRUE);
        else
            m_pDianGuBtn->setEnabled(FALSE);
    } else {
        m_pTipBtn->setEnabled(FALSE);
        m_pSourceBtn->setEnabled(FALSE);
        m_pPhraseBtn->setEnabled(FALSE);
        m_pDianGuBtn->setEnabled(FALSE);
    }
    if (m_pEntry->hasSee != 0)
        m_pSeeBtn->setEnabled(TRUE);
    else
        m_pSeeBtn->setEnabled(FALSE);
}

QImage IdiomDisplay::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    bool pressed = (state & 1) && (state & 2);
    path += QString("/pics/np1000/dict/");
    if (pressed) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_index == m_count - 1)
                path += QString("pgdn_gry.png");
            else
                path += QString("pgdn_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (m_index == 0)
                path += QString("pgup_gry.png");
            else
                path += QString("pgup_clk.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize == 12)
                path += QString("zoomin_clk.png");
            else if (m_fontSize == 16)
                path += QString("zoomin_clk.png");
            else
                path += QString("zoomout_clk.png");
            break;
        case WindowDecorationInterface::ExtraD:
            path += QString("save_clk.png");
            break;
        case WindowDecorationInterface::ExtraE:
            path += QString("tts_clk.png");
            break;
        default:
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_index == m_count - 1)
                path += QString("pgdn_gry.png");
            else
                path += QString("pgdn.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (m_index == 0)
                path += QString("pgup_gry.png");
            else
                path += QString("pgup.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize == 12)
                path += QString("zoomin.png");
            else if (m_fontSize == 16)
                path += QString("zoomin.png");
            else
                path += QString("zoomout.png");
            break;
        case WindowDecorationInterface::ExtraD:
            path += QString("save.png");
            break;
        case WindowDecorationInterface::ExtraE:
            path += QString("tts.png");
            break;
        default:
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

QString IdiomDisplay::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("Next");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("Prev");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("Zoom");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = tr("Save");
        break;
    case WindowDecorationInterface::ExtraE:
        tip = tr("TTS");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void IdiomDisplay::displayWidget(unsigned int index)
{
    m_index = index;
    puts("displayWidge");
    CDictSetup setup;
    switch ((unsigned short)setup.GetFontSize()) {
    case FONTSIZE_MEDIUM:
        m_fontSize = 16;
        m_fontIndex = 1;
        break;
    case FONTSIZE_SMALL:
        m_fontSize = 12;
        m_fontIndex = 0;
        break;
    case FONTSIZE_LARGE:
        m_fontSize = 24;
        m_fontIndex = 2;
        break;
    }
    display();
    repaintTitleBar();
    QWidget::show();
    if (HR_Init((m_opieDir + "/Settings/" + "HistoryRecord.bin").ascii()) == 0) {
        HRWord w;
        w.dict = DICT_IDIOM;
        w.index = m_index;
        HRAddAWord(&w);
        HR_UnInit();
    }
}

IdiomDisplay::IdiomDisplay(QString word, QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pParser(0), m_pHead(0), m_pDetail(0), m_pFooter(0),
      m_pText(0), m_pCanceler(0), m_pMenu(0), m_pAutoScreen(0), m_pEntry(0), m_unused118(0),
      m_bSee(0), m_fontIndex(1), m_unused150(TRUE)
{
    m_opieDir = getenv("OPIEDIR");
    m_word = word;
    QString imageDir = QString(m_opieDir) + "/pics/np1000/dict/";
    if (!m_pParser)
        m_pParser = new IDIOMParser(imageDir, 16);
    m_pCB = (CBEntry *)malloc(sizeof(CBEntry));
    memset(m_pCB, 0, sizeof(CBEntry));
    m_count = IdiomGetWordCount();
    m_pCanceler = new TranslateCanceler(this);
    CDictSetup setup;
    switch ((unsigned short)setup.GetFontSize()) {
    case FONTSIZE_MEDIUM:
        m_fontSize = 16;
        m_fontIndex = 1;
        break;
    case FONTSIZE_SMALL:
        m_fontSize = 12;
        m_fontIndex = 0;
        break;
    case FONTSIZE_LARGE:
        m_fontSize = 24;
        m_fontIndex = 2;
        break;
    }
    QFont font(g_idiomFontFamily, m_fontSize, QFont::Normal, FALSE);
    QFontMetrics fm(font);

    m_pHead = new NMQTextView(this, "Head");
    m_pHead->setGeometry(0, 0, 320, fm.height() + 8);
    m_pHead->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setFrameStyle(QFrame::NoFrame);
    m_pHead->setTextFormat(Qt::RichText);
    m_pHead->setFocusPolicy(QWidget::NoFocus);
    m_pHead->setFont(font);
    m_pHead->viewport()->installEventFilter(m_pCanceler);

    m_pDetail = new NMQTextView(this, "Detail");
    m_pDetail->setGeometry(0, fm.height() + 8, 320, 206 - fm.height());
    m_pDetail->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pDetail->setFrameStyle(QFrame::NoFrame);
    m_pDetail->setTextFormat(Qt::RichText);
    m_pDetail->setFont(font);
    m_pDetail->viewport()->installEventFilter(m_pCanceler);
    m_pDetail->setPageKeyEnabled(FALSE);
    connect(m_pDetail, SIGNAL(imageClicked(unsigned int)), this, SLOT(handleImageClicked(unsigned int)));

    m_pFooter = new QFrame(this, 0, 0, TRUE);
    m_pFooter->setBackgroundPixmap(QPixmap(QString("/opt/QtPalmtop/pics/np1000/dict/deco_attrsbanner_bg.png")));
    m_pFooter->setFixedHeight(20);
    m_pFooter->setGeometry(0, 194, 320, 196);
    m_pTipBtn = new MyButton(QString("cb_attr_tip.png"), QString("cb_attr_tip_clk.png"),
                             QString("cb_attr_tip_gry.png"), m_pFooter, 0);
    m_pTipBtn->setBackgroundPixmap(QPixmap(QString("/opt/QtPalmtop/pics/np1000/dict/deco_attrsbanner_bg.png")));
    connect(m_pTipBtn, SIGNAL(clicked()), this, SLOT(procTipClicked()));
    m_pPhraseBtn = new MyButton(QString("cb_attr_phrase.png"), QString("cb_attr_phrase_clk.png"),
                                QString("cb_attr_phrase_gry.png"), m_pFooter, "Phrase");
    m_pPhraseBtn->setBackgroundPixmap(QPixmap(QString("/opt/QtPalmtop/pics/np1000/dict/deco_attrsbanner_bg.png")));
    connect(m_pPhraseBtn, SIGNAL(clicked()), this, SLOT(procPhraseClicked()));
    m_pSourceBtn = new MyButton(QString("cb_attr_source.png"), QString("cb_attr_source_clk.png"),
                                QString("cb_attr_source_gry.png"), m_pFooter, "Source");
    m_pSourceBtn->setBackgroundPixmap(QPixmap(QString("/opt/QtPalmtop/pics/np1000/dict/deco_attrsbanner_bg.png")));
    connect(m_pSourceBtn, SIGNAL(clicked()), this, SLOT(procSourceClicked()));
    m_pDianGuBtn = new MyButton(QString("cb_attr_diangu.png"), QString("cb_attr_diangu_clk.png"),
                                QString("cb_attr_diangu_gry.png"), m_pFooter, "DianGu");
    m_pDianGuBtn->setBackgroundPixmap(QPixmap(QString("/opt/QtPalmtop/pics/np1000/dict/deco_attrsbanner_bg.png")));
    connect(m_pDianGuBtn, SIGNAL(clicked()), this, SLOT(procDianGuClicked()));
    m_pSeeBtn = new MyButton(QString("dui_att_see.png"), QString("dui_att_see_clk.png"),
                             QString("dui_att_see_gry.png"), m_pFooter, "See");
    m_pSeeBtn->setBackgroundPixmap(QPixmap(QString("/opt/QtPalmtop/pics/np1000/dict/deco_attrsbanner_bg.png")));
    connect(m_pSeeBtn, SIGNAL(clicked()), this, SLOT(procSeeClicked()));
    QHBoxLayout *layout = new QHBoxLayout(m_pFooter, 0, -1, 0);
    layout->addWidget(m_pTipBtn);
    layout->addWidget(m_pSourceBtn);
    layout->addWidget(m_pPhraseBtn);
    layout->addWidget(m_pDianGuBtn);
    layout->addWidget(m_pSeeBtn);
    layout->addSpacing(124);

    connect(m_pHead, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    connect(m_pDetail, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    setFocusProxy(m_pDetail);
    SetCustomButtons(5);
    setFixedSize(320, 215);
    move(-1, -1);
    QString resource = m_opieDir + "/data/tts/" + "Resource.dat";
    TTS_Init(resource.ascii());
    clearWFlags(WStyle_Minimize);
    setCaption(tr("成语大辞典"));
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    m_pAutoScreen = new AutoScreen;
    m_pMenu = new QPopupMenu(this, 0);
    /* "Cature" (vendor) */
    m_pMenu->insertItem(tr("Cature Word"), this, SLOT(procSelTextCapture()));
    m_pMenu->insertItem(tr("TTS"), this, SLOT(procSelTextTTS()));
    m_pMenu->insertItem(tr("Translate"), this, SLOT(procSelTextTranslate()));
    m_pMenu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    m_pMenu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));
}

/* Repaints the title bar strip (its buttons). */
void IdiomDisplay::repaintTitleBar()
{
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void IdiomDisplay::procSelTextTranslate()
{
    m_pCanceler->m_bReported = FALSE;
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

void IdiomDisplay::stopTTS()
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
}
