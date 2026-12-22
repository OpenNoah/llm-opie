/*
 * display.cpp: XHSYDisplay, the entry window (see display.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qtimer.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "display.h"
#include "refertodialog.h"
#include "translatecanceler.h"
#include "captureword.h"
#include "dictquery.h"
#include "dictsetup.h"
#include "dictengine.h"
#include "studyengine.h"
#include "tts.h"

/* The headword as isExtendExist() last looked it up in the extension
   dictionary (诺亚词霸（汉）), and its index there. */
static QString s_word("");
static unsigned int s_index;

int XHSYDisplay::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

int XHSYDisplay::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

/* Empty (vendor). */
void XHSYDisplay::paintEvent(QPaintEvent *)
{
}

void XHSYDisplay::unused()
{
}

/* Empty (vendor). */
void XHSYDisplay::procFollow()
{
}

/* Empty (vendor). */
void XHSYDisplay::procRepeat()
{
}

void XHSYDisplay::procSelTextTTS()
{
    soundTTS(m_selText, 0);
}

/* Closing an entry opened from this window's list goes back to the list. */
void XHSYDisplay::closeEvent(QCloseEvent *e)
{
    stopTTS();
    m_pCanceler->m_bReported = TRUE;
    if (m_bReDisplayed) {
        g_isListWndFlag = FALSE;
        m_bReDisplayed = 0;
        hide();
        m_pReferDlg->show();
    } else {
        g_isListWndFlag = TRUE;
        emit pressCloseButton();
        NMQWidget::closeEvent(e);
    }
}

void XHSYDisplay::testAutoScreen()
{
    puts(" **************** testAutoScreen ");
    m_pAutoScreen->procScrollScreen(m_pDetail, this);
}

void XHSYDisplay::procSelTextTranslate()
{
    m_pCanceler->m_bReported = FALSE;
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

/* An image of the explanation (a see-also mark, 1-based) lists that
   see-also entry. */
void XHSYDisplay::handleImageClicked(unsigned int index)
{
    if (m_seeNum == 0)
        return;
    if (m_pReferDlg) {
        delete m_pReferDlg;
        m_pReferDlg = 0;
    }
    m_pReferDlg = new XHSYReferToDialog(index - 1, this, "AttList",
                                        WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
    m_pReferDlg->displayWidget(m_seeNum, m_seeAddr, REFER_SEEALSO);
}

void XHSYDisplay::procSave()
{
    stopTTS();
    DictQueryClient::AddWordToNewWord(WB_DICT_CHINESE, m_index, DICT_MODERNCHI);
}

/* The synonyms. */
void XHSYDisplay::procSame()
{
    if (m_synoNum == 0)
        return;
    stopTTS();
    if (m_pReferDlg) {
        delete m_pReferDlg;
        m_pReferDlg = 0;
    }
    m_pReferDlg = new XHSYReferToDialog(-1, this, "AttList",
                                        WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
    m_pReferDlg->displayWidget(m_synoNum, m_synoAddr, REFER_SYNONYM);
}

/* Repaints the title bar strip (its buttons). */
void XHSYDisplay::repaintTitleBar()
{
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

/* 反义: the antonyms. */
void XHSYDisplay::procFanYi()
{
    if (m_reveNum == 0)
        return;
    stopTTS();
    if (m_pReferDlg) {
        delete m_pReferDlg;
        m_pReferDlg = 0;
    }
    m_pReferDlg = new XHSYReferToDialog(-1, this, "AttList",
                                        WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
    m_pReferDlg->displayWidget(m_reveNum, m_reveAddr, REFER_ANTONYM);
}

/* Reads the entry, or stops the reading. */
void XHSYDisplay::procSound()
{
    if (TTS_GetCurrentState() == 1)
        stopTTS();
    else
        testAutoScreen();
}

void XHSYDisplay::stopTTS()
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
}

/* A tap selection captures the word (its rect and point are not kept);
   other selections open the menu. */
void XHSYDisplay::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                     NMQTextView::TextSelectionMethod method)
{
    stopTTS();
    m_selText = "";
    if (method == 0) {
        m_selText = m_pParser->StripHeadword(text);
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

/* The two trace lines print __PRETTY_FUNCTION__ and __LINE__ of the
   vendor's display.cpp (1316 and 1318). */
void XHSYDisplay::procTranslate()
{
    if (m_pCanceler->m_bReported)
        return;
    stopTTS();
    printf("%s :: %d\n", __PRETTY_FUNCTION__, 1316);
    DictQueryClient::Query(m_selText, DICT_TRANSLATE);
    printf("%s :: %d\n", __PRETTY_FUNCTION__, 1318);
}

void XHSYDisplay::procSelTextCapture()
{
    m_selText = m_pParser->StripHeadword(m_selText);
    CaptureWord cw(m_selText, m_selRect, m_selPos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
    m_pHead->clearSelection();
    m_pDetail->clearSelection();
}

void XHSYDisplay::procSelTextSouci()
{
    DictQueryClient::Query(m_selText, DICT_SOUCI);
}

void XHSYDisplay::procSelTextSouju()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

QString XHSYDisplay::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("next word");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("previous word");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("font Zoom in/out");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = tr("save newwords");
        break;
    case WindowDecorationInterface::ExtraE:
        tip = tr("TTS word sound");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

XHSYDisplay::XHSYDisplay(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pHead(0), m_pDetail(0), m_pFooter(0),
      m_pSeeAlsoBtn(0), m_pSynonymBtn(0), m_pAntonymBtn(0), m_pBilingualBtn(0),
      m_pChineseBtn(0), m_pParser(0), m_pReferDlg(0), m_pCanceler(0), m_pMenu(0),
      m_pAutoScreen(0), m_pStudyList(0)
{
    CDictSetup setup;
    E_DICTSETUP_FONTSIZE size = setup.GetFontSize();
    m_pEntry = (XHEntry *)malloc(sizeof(XHEntry));
    m_bExtend = FALSE;
    switch ((unsigned short)size) {
    case FONTSIZE_MEDIUM:
        m_fontSize = 16;
        break;
    case FONTSIZE_SMALL:
        m_fontSize = 12;
        break;
    case FONTSIZE_LARGE:
        m_fontSize = 24;
        break;
    }
    QFont font(g_xhFontFamily, m_fontSize, QFont::Normal, FALSE);
    QFontMetrics fm(font);
    m_count = XH_GetWordCount();
    m_pCanceler = new TranslateCanceler(this);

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
    m_pDetail->setGeometry(0, fm.height() + 8, 320, 188 - fm.height());
    m_pDetail->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pDetail->setFrameStyle(QFrame::NoFrame);
    m_pDetail->setTextFormat(Qt::RichText);
    m_pDetail->setFont(font);
    m_pDetail->viewport()->installEventFilter(m_pCanceler);
    m_pDetail->setPageKeyEnabled(FALSE);

    m_pFooter = new NMWndFooter(this, 0, 0);
    m_pFooter->setGeometry(0, 194, 320, 20);
    m_pFooter->setAlignment(Qt::AlignLeft);
    m_pExtendBtn = new NMIcon3Button(m_pFooter, BTN_EXTEND, 0, 0);
    connect(m_pExtendBtn, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pExtendBtn);
    m_pBilingualBtn = new NMIcon3Button(m_pFooter, BTN_BILINGUAL, 0, 0);
    m_pFooter->addButton(m_pBilingualBtn);
    m_pBilingualBtn->hide();
    connect(m_pBilingualBtn, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(DoubleExplainClicked(E_ButtonFlag,E_ButtonClickState)));
    m_pChineseBtn = new NMIcon3Button(m_pFooter, BTN_CHINESE, 0, 0);
    m_pFooter->addButton(m_pChineseBtn);
    connect(m_pChineseBtn, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(DoubleExplainClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pSynonymBtn = new NMIcon3Button(m_pFooter, BTN_SYNONYM, 0, 0);
    connect(m_pSynonymBtn, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procSame()));
    m_pFooter->addButton(m_pSynonymBtn);
    m_pAntonymBtn = new NMIcon3Button(m_pFooter, BTN_ANTONYM, 0, 0);
    connect(m_pAntonymBtn, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procFanYi()));
    m_pFooter->addButton(m_pAntonymBtn);
    m_pSeeAlsoBtn = new NMIcon3Button(m_pFooter, BTN_SEEALSO, 0, 0);
    connect(m_pSeeAlsoBtn, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)),
            this, SLOT(procButtonClicked(E_ButtonFlag ,E_ButtonClickState)));
    m_pFooter->addButton(m_pSeeAlsoBtn);

    connect(m_pHead, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    connect(m_pDetail, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    connect(m_pDetail, SIGNAL(imageClicked(unsigned int)), this, SLOT(handleImageClicked(unsigned int)));
    QString imageDir;
    imageDir = QString(getenv("OPIEDIR")) + "/pics/np1000/dict/";
    if (!m_pParser)
        m_pParser = new XHSYParser(imageDir, 16);
    QString resource = QString(getenv("OPIEDIR")) + "/data/tts/" + "Resource.dat";
    TTS_Init(resource.ascii());
    clearWFlags(WStyle_Minimize);
    setCaption(tr("现代汉语"));
    setFixedSize(320, 214);
    SetCustomButtons(5);
    move(-1, -1);
    QWidget::show();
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

/* Reads text. Mode 1 (the auto-scroll's first page) puts the headword
   first and starts the text at its first line break. A "~" in the text
   stands for the headword: replaced by it, or, when the headword has "…"
   (a headword of several forms), by its characters other than "…" (all
   of them when there is one "…", else one per "~" in turn). Only four
   characters fit in the buffer they are collected in; a longer headword
   overruns it (vendor). Tags are removed; the third pattern was meant as
   "</font>": "\f" is a form feed (vendor). */
/* Not identical to the vendor code (1549 instructions against the
   vendor's 1548): register allocation (s5/s2, s6/s7 swapped) and the
   order of the blocks around the "~" replacement (the n == 1 replace
   against body[i] = chars[k % n]). The same calls in the same order.
   emu.py: 40 seeds for each mode, 0 mismatching, coverage 56 % and 69 %. */
void XHSYDisplay::soundTTS(QString text, unsigned char mode)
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
    s.replace(QRegExp(QString("<image[^>]*>"), TRUE, FALSE), QString(""));
    s.replace(QRegExp(QString("<font[^>]*>"), TRUE, FALSE), QString(""));
    s.replace(QRegExp(QString("<\font>"), TRUE, FALSE), QString(""));
    s.replace(QRegExp(QString("<br>"), TRUE, FALSE), QString(""));
    if (s.length() != 0) {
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
        TTS_PlaySound(param, QTextCodec::codecForName("GBK")->fromUnicode(s).data());
        free(param);
    }
}

/* The headword's word list in the extension dictionary. */
void XHSYDisplay::extendStardy()
{
    if (m_pStudyList) {
        delete m_pStudyList;
        m_pStudyList = 0;
    }
    m_pStudyList = new StudyWordList(s_word, s_index, this, "searchWordList",
                                     WType_TopLevel | WStyle_Dialog, FALSE);
    m_pStudyList->showMaximized();
}

/* Shows entry m_index: the headword, the Chinese-only or bilingual
   explanation, and the footer buttons for its lists. */
/* Not identical to the vendor code (363 instructions against the
   vendor's 372): the vendor's code repeats the detail string's destructor
   at each exit (early returns) but keeps the failure path inline; no
   source form tried gives both. emu.py: 200 seeds, 3 mismatching. In each
   of the 3, two pointers read from random memory happen to alias, and one
   word written through both (the parser's m_parts / m_delEnglish stores) ends
   with a different value. That reading is not proven. */
void XHSYDisplay::display()
{
    QString detail;
    m_seeAddr = 0;
    m_synoAddr = 0;
    m_reveAddr = 0;
    m_seeNum = 0;
    m_synoNum = 0;
    m_reveNum = 0;
    memset(m_pEntry, 0, sizeof(XHEntry));
    if (XH_GetExplFromIndex(m_index, 0, (char *)m_pEntry) == 0) {
        puts(" 根据词条的索引号取词条的解释 失败 ");
    } else {
        m_pParser->m_parts = 1;
        QString head = m_pParser->Parse(m_pEntry);
        head = head.replace(QRegExp(QString("<br>"), TRUE, FALSE), QString(""));
        m_pHead->setText(head);
        m_seeAddr = m_pEntry->seeAddr;
        m_synoAddr = m_pEntry->synoAddr;
        m_reveAddr = m_pEntry->reveAddr;
        m_seeNum = XH_GetSeeNumFromAddr(m_pEntry->seeAddr);
        if (m_synoAddr == -1) {
            m_pSynonymBtn->setDisabled(TRUE);
        } else {
            m_pSynonymBtn->setDisabled(FALSE);
            m_synoNum = XH_GetSynoNumFromAddr(m_synoAddr);
        }
        if (m_reveAddr == -1) {
            m_pAntonymBtn->setDisabled(TRUE);
        } else {
            m_pAntonymBtn->setDisabled(FALSE);
            m_reveNum = XH_GetReveNumFromAddr(m_reveAddr);
        }
        if (m_seeNum == 0)
            m_pSeeAlsoBtn->setDisabled(TRUE);
        else
            m_pSeeAlsoBtn->setDisabled(FALSE);
        m_bExtend = isExtendExist();
        m_pExtendBtn->setEnabled(m_bExtend);
        if (!m_bBilingual) {
            m_pParser->m_delEnglish = 1;
            m_pParser->m_parts = 10;
            m_pBilingualBtn->hide();
            m_pChineseBtn->show();
        } else {
            m_pParser->m_parts = 10;
            m_pParser->m_delEnglish = 0;
            m_pBilingualBtn->show();
            m_pChineseBtn->hide();
        }
        detail = m_pParser->Parse(m_pEntry);
        m_pDetail->setText(detail);
    }
}

/* Shows entry index, chosen in the list window. */
void XHSYDisplay::reDisplay(INT32 index)
{
    m_index = index;
    display();
    m_bReDisplayed = 1;
}

/* The bilingual and Chinese buttons swap the explanation. */
void XHSYDisplay::DoubleExplainClicked(E_ButtonFlag flag, E_ButtonClickState)
{
    stopTTS();
    switch (flag) {
    case BTN_BILINGUAL:
        m_bBilingual = !m_bBilingual;
        m_pChineseBtn->show();
        m_pBilingualBtn->hide();
        display();
        break;
    case BTN_CHINESE:
        m_bBilingual = !m_bBilingual;
        m_pChineseBtn->hide();
        m_pBilingualBtn->show();
        display();
        break;
    default:
        break;
    }
}

/* 16 -> 24 -> 12 -> 16 points, saved in the setup. */
void XHSYDisplay::procZoom()
{
    stopTTS();
    CDictSetup setup;
    if (m_fontSize == 16) {
        m_fontSize = 24;
        setup.SetFontSize(FONTSIZE_LARGE);
    } else if (m_fontSize == 24) {
        m_fontSize = 12;
        setup.SetFontSize(FONTSIZE_SMALL);
    } else {
        m_fontSize = 16;
        setup.SetFontSize(FONTSIZE_MEDIUM);
    }
    QFont font(g_xhFontFamily, m_fontSize, QFont::Normal, FALSE);
    m_pHead->setFont(font);
    QFontMetrics fm(font);
    m_pHead->setGeometry(0, 0, 320, fm.height() + 8);
    m_pDetail->setGeometry(0, fm.height() + 8, 320, 188 - fm.height());
    m_pDetail->setFont(font);
    display();
    repaintTitleBar();
}

void XHSYDisplay::procNext()
{
    if (m_index < m_count - 1) {
        stopTTS();
        m_index++;
        if (m_bReDisplayed == 0)
            m_listIndex = m_index;
        display();
    }
    repaintTitleBar();
}

void XHSYDisplay::procPrev()
{
    if (m_index != 0) {
        stopTTS();
        m_index--;
        if (m_bReDisplayed == 0)
            m_listIndex = m_index;
        display();
    }
    repaintTitleBar();
}

/* Enter searches all dictionaries for the headword. The second pattern
   is the text "0x0a", not a newline (vendor). */
/* Not identical to the vendor code (same length): the order of the
   switch's case blocks. The vendor's are prev, next, F5, Enter, Escape;
   ours puts Escape's return close() first. The case order in the source
   and per-case tails made no difference. emu.py: 40 seeds for each
   handled key (Left, Prior, F9, Right, Next, F10, F5, Enter, Escape, and
   Up, which is not handled) and for WindowActivate/WindowDeactivate, 0
   mismatching. */
bool XHSYDisplay::event(QEvent *e)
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
        switch (ke->key()) {
        case Key_Left:
        case Key_PageUp:
        case Key_F9:
            procPrev();
            break;
        case Key_Right:
        case Key_PageDown:
        case Key_F10:
            procNext();
            break;
        case Key_F5:
            procSound();
            break;
        case Key_Enter: {
            QString word;
            word = m_pHead->visibleText();
            word.replace(QRegExp(QString("\n"), TRUE, FALSE), QString(""));
            word.replace(QRegExp(QString("0x0a"), TRUE, FALSE), QString(""));
            word.replace(QRegExp(QString("([^)]*)"), TRUE, FALSE), QString(""));
            word = m_pParser->StripHeadword(word);
            if (DictQueryClient::Query(word, DICT_SOUCI) != QUERY_OK)
                puts("====xiaohf====Search all failed.====");
            return FALSE;
        }
        case Key_Escape:
            return close();
        }
    }
    return NMQWidget::event(e);
}

void XHSYDisplay::ButtonClicked(WindowDecorationInterface::Button b)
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

/* Is the headword in the extension dictionary (诺亚词霸（汉）, user disk)? */
bool XHSYDisplay::isExtendExist()
{
    char word[110];
    strncpy(word, m_pEntry->word, 110);
    PreProcWordHead(word);
    s_word = QString(word);
    if (CBInit("/mnt/UsrDisk/辞典/诺亚词霸/诺亚词霸（汉）.bin") == 0)
        return FALSE;
    if (CBSearchWordIndexByEnter(word, &s_index) == 1)
        return TRUE;
    puts("=========KSSearchDict::g_CB_ptGlobalVar->inputWord.notfind()");
    return FALSE;
}

void XHSYDisplay::procButtonClicked(E_ButtonFlag flag, E_ButtonClickState)
{
    stopTTS();
    switch (flag) {
    case BTN_EXTEND:
        extendStardy();
        break;
    case BTN_SEEALSO:
        if (m_seeNum == 0)
            break;
        if (m_pReferDlg) {
            delete m_pReferDlg;
            m_pReferDlg = 0;
        }
        m_pReferDlg = new XHSYReferToDialog(-1, this, "AttList",
                                            WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
        m_pReferDlg->displayWidget(m_seeNum, m_seeAddr, REFER_SEEALSO);
        break;
    default:
        break;
    }
}

/* The list window and the word list are not deleted (vendor). */
XHSYDisplay::~XHSYDisplay()
{
    TTS_Uninit();
    if (m_pEntry) {
        free(m_pEntry);
        m_pEntry = 0;
    }
    if (m_pHead) {
        delete m_pHead;
        m_pHead = 0;
    }
    if (m_pDetail) {
        delete m_pDetail;
        m_pDetail = 0;
    }
    if (m_pSeeAlsoBtn) {
        delete m_pSeeAlsoBtn;
        m_pSeeAlsoBtn = 0;
    }
    if (m_pSynonymBtn) {
        delete m_pSynonymBtn;
        m_pSynonymBtn = 0;
    }
    if (m_pAntonymBtn) {
        delete m_pAntonymBtn;
        m_pAntonymBtn = 0;
    }
    if (m_pBilingualBtn) {
        delete m_pBilingualBtn;
        m_pBilingualBtn = 0;
    }
    if (m_pChineseBtn) {
        delete m_pChineseBtn;
        m_pChineseBtn = 0;
    }
    if (m_pFooter) {
        delete m_pFooter;
        m_pFooter = 0;
    }
    if (m_pParser) {
        delete m_pParser;
        m_pParser = 0;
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
}

/* The auto-scroll's callback. */
void XHSYDisplay::playTTS(QString text, bool b)
{
    soundTTS(text, b);
}

/* The headword as the extension dictionary lists it: its double-byte
   characters up to the first tab or single-byte character other than ',',
   with ',' turned into "，" and 0x04 bytes left out. */
/* Identical except for one .rodata address (the "，" literal): the
   strings of this object are in a different order (see notes 32,
   Layout). */
void XHSYDisplay::PreProcWordHead(char *word)
{
    if (word) {
        char tmp[3];
        char buf[110];
        memset(buf, 0, 110);
        tmp[2] = '\0';
        int i = 0;
        while (word[i] != '\0') {
            tmp[0] = word[i];
            tmp[1] = word[i + 1];
            if (tmp[0] == 0x04) {
                i++;
            } else if (tmp[0] == '\t') {
                break;
            } else if (tmp[0] == ',') {
                strcat(buf, "，");
                i++;
            } else if (tmp[0] < 0) {
                strcat(buf, tmp);
                i += 2;
            } else {
                break;
            }
        }
        memset(word, 0, strlen(word) + 1);
        strcpy(word, buf);
    }
}

/* Shows entry index (opened from the word list) and records it in the
   history. */
void XHSYDisplay::displayWidget(unsigned int index)
{
    m_index = index;
    m_listIndex = index;
    m_bReDisplayed = 0;
    m_bBilingual = FALSE;
    CDictSetup setup;
    switch ((unsigned short)setup.GetFontSize()) {
    case FONTSIZE_MEDIUM:
        m_fontSize = 16;
        break;
    case FONTSIZE_SMALL:
        m_fontSize = 12;
        break;
    case FONTSIZE_LARGE:
        m_fontSize = 24;
        break;
    }
    QFont font(g_xhFontFamily, m_fontSize, QFont::Normal, FALSE);
    m_pHead->setFont(font);
    m_pDetail->setFont(font);
    QFontMetrics fm(font);
    m_pHead->setGeometry(0, 0, 320, fm.height() + 8);
    m_pDetail->setGeometry(0, fm.height() + 8, 320, 188 - fm.height());
    display();
    repaintTitleBar();
    QWidget::show();
    if (HR_Init((QPEApplication::qpeDir() + "/Settings/" + "HistoryRecord.bin").ascii()) == 0) {
        HRWord *w = (HRWord *)malloc(sizeof(HRWord));
        memset(w, 0, sizeof(HRWord));
        w->dict = DICT_MODERNCHI;
        w->index = m_index;
        HRAddAWord(w);
        free(w);
        HR_UnInit();
    }
}

QImage XHSYDisplay::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    path += QString("/pics/np1000/dict/");
    if ((state & 1) && (state & 2)) {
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
