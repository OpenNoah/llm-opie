/*
 * wordlist.cpp: NKBWordList, the word list window (see wordlist.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <string.h>
#include <qtimer.h>
#include <qscrollbar.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "wordlist.h"
#include "display.h"
#include "dictdataparser.h"
#include "dictsetup.h"
#include "dictquery.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#define LIST_ROWS noahListRows(m_pList)
#else
#define LIST_ROWS 8             /* the rows of the word list */
#endif

extern bool g_bInitEngine;

/* The title buttons' widths: ExtraA (settings), ExtraB (history), ExtraC
   (word book). */
static const int s_buttonWidths[3] = { 40, 40, 47 };

void NKBWordList::slot_displayclose()
{
}

int NKBWordList::GetButtonWidth(WindowDecorationInterface::Button b)
{
    return s_buttonWidths[((unsigned int)b - WindowDecorationInterface::ExtraA) % 3];
}

int NKBWordList::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
    case WindowDecorationInterface::ExtraC:
        return 2;
    default:
        return 0;
    }
}

QString NKBWordList::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("词典设置");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("回顾");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("生词库");
        break;
    default:
        tip = NMQWidget::GetButtonTip(b);
        break;
    }
    return tip;
}

/* Enter for an input that is not found: the offer to search all
   dictionaries. */
void NKBWordList::showSouXue()
{
    QString word = m_pInput->text();
    if (word.isEmpty())
        return;
    QMessageBox box(tr("本词典未找到该词"), tr("进入诺亚词霸查询?"), QMessageBox::Information,
                    QMessageBox::Yes | QMessageBox::Default, QMessageBox::No | QMessageBox::Escape, 0,
                    0, 0, TRUE, WStyle_DialogBorder);
    box.setButtonText(QMessageBox::Yes, tr("是"));
    box.setButtonText(QMessageBox::No, tr("否"));
    if (box.exec() == QMessageBox::Yes)
        DictQueryClient::Query(word, DICT_SOUCI);
}

void NKBWordList::setDefInputMethods(unsigned short methods, unsigned short current)
{
    m_pInput->setDefInputMethods(methods, current);
}

void NKBWordList::createListWidget()
{
    m_pList = new NMListBox(this, 0, 0);
    m_pList->setGeometry(0, 30, 145, 184);
    m_pList->setFrameStyle(QFrame::NoFrame);
    m_pList->setCurrentItem(0);
    m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setFrameRect(QRect(2, 0, m_pList->width(), m_pList->height()));
    connect(m_pList, SIGNAL(selectionChanged( QListBoxItem * )), this, SLOT(procSelectionChanged( QListBoxItem * )));
    connect(m_pList, SIGNAL(clicked ( QListBoxItem *)), this, SLOT(procClicked( QListBoxItem * )));
    m_pScrollBar = new QScrollBar(this, 0);
    m_pScrollBar->setGeometry(145, 30, 15, 184);
    m_pScrollBar->setTracking(TRUE);
    m_pScrollBar->setMinValue(0);
    m_pScrollBar->setMaxValue(m_dwWordCount - 1);
    m_pScrollBar->setValue(0);
    m_pScrollBar->setLineStep(1);
    m_pScrollBar->setPageStep(LIST_ROWS);
    connect(m_pScrollBar, SIGNAL(valueChanged(int)), this, SLOT(procScrollValueChanged(int)));
    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(162, 30, 156, 184);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->viewport()->setEnabled(FALSE);
}

NKBWordList::~NKBWordList()
{
    if (m_pUnused) {
        delete m_pUnused;
        m_pUnused = 0;
    }
    if (m_pInput) {
        delete m_pInput;
        m_pInput = 0;
    }
    if (m_pList) {
        delete m_pList;
        m_pList = 0;
    }
    if (m_pView) {
        delete m_pView;
        m_pView = 0;
    }
    if (m_pScrollBar) {
        delete m_pScrollBar;
        m_pScrollBar = 0;
    }
    if (g_pDisplay) {
        delete g_pDisplay;
        g_pDisplay = 0;
    }
}

void NKBWordList::closeEvent(QCloseEvent *e)
{
    m_iHighlightItem = 0;
    emit signal_close();
    QWidget::closeEvent(e);
}

void NKBWordList::createTopBar()
{
    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(tr("输入"));
    m_pInput->setMaxLength(30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(procTextChanged( const QString & )));
    setFocusProxy(m_pInput);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
}

/* Whether text has a wildcard ('?' or '*'). */
bool NKBWordList::adjustWildcard(QString &text)
{
    if (text.find('?') >= 0)
        return TRUE;
    return text.find('*') >= 0;
}

void NKBWordList::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        procSetting();
        break;
    case WindowDecorationInterface::ExtraB:
        procReview();
        break;
    case WindowDecorationInterface::ExtraC:
        procNewWord();
        break;
    default:
        break;
    }
}

/* The entry shown goes to the history record. */
void NKBWordList::AddToReview()
{
    if (HR_Init((QPEApplication::qpeDir() + "/Settings/" + "HistoryRecord.bin").ascii()) == 0) {
        HRWord w;
        w.dict = DICT_NEWSTANDARD;
        w.index = g_NKB_dwWordIndex;
        HRAddAWord(&w);
        HR_UnInit();
    }
}

NKBWordList::NKBWordList(const QString &text, QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f, TRUE)
{
    m_pUnused = new char(0x1f);
    m_iHighlightItem = -1;
    m_unusedFF3 = FALSE;
    m_unusedFF4 = FALSE;
    m_unusedFFC = FALSE;
    m_bNotFound = FALSE;
    g_pDisplay = 0;
    m_bFuzzyEnd = TRUE;
    m_pInput = 0;
    m_pList = 0;
    m_pView = 0;
    m_pScrollBar = 0;
    m_unusedFF5 = FALSE;
    m_dwCurrItem = 0;
    setCaption(tr("新课标"));
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);
    createTopBar();
    createListWidget();
    m_dwWordCount = Nkb_GetEntryCount();
    m_pScrollBar->setMaxValue(m_dwWordCount - 1);
    QString s(text);
    if (s.isEmpty() || s.isNull()) {
        s = "a";
        procTextChanged(s);
    } else {
        m_pInput->setText(text);
    }
    SetCustomButtons(3);
}

/* A tap on a row (or Enter) opens the entry window on it. */
void NKBWordList::procClicked(QListBoxItem *item)
{
    if (item == 0)
        return;
    if (!m_bFound)
        m_bNotFound = TRUE;
    else
        m_bNotFound = FALSE;
    m_dwCurrItem = m_pList->ID(item);
    m_iHighlightItem = m_pList->currentItem();
    g_NKB_dwWordIndex = m_dwCurrItem;
    showDisplay();
}

/* The picture of a title button: setting for ExtraA, review for ExtraB,
   newword for ExtraC. */
QString NKBWordList::loadBtnPic(WindowDecorationInterface::Button b, QString setting,
                                QString review, QString newword) const
{
    QString pic;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        pic = setting;
        break;
    case WindowDecorationInterface::ExtraB:
        pic = review;
        break;
    case WindowDecorationInterface::ExtraC:
        pic = newword;
        break;
    default:
        break;
    }
    return pic;
}

void NKBWordList::procSetting()
{
    SetupDialog *dlg = new SetupDialog(this, "Settings", TRUE);
    dlg->exec(FALSE);
    delete dlg;
}

bool NKBWordList::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close();
            break;
        case Key_Enter:
            Global::hideInputMethod();
            if (m_bFound || m_bNotFound) {
                int item = m_pList->currentItem();
                procClicked(m_pList->item(item));
            } else if (m_pInput->hasFocus())
                showSouXue();
            break;
        case Key_Up:
            if (m_iHighlightItem == 0) {
                if (m_dwCurrItem != 0) {
                    m_pInput->clearFocus();
                    Global::hideInputMethod();
                    m_dwCurrItem--;
                    m_pScrollBar->setValue(m_dwCurrItem);
                    m_pList->setCurrentItem(m_iHighlightItem);
                } else {
                    m_pInput->setFocus();
                    Global::showInputMethod();
                }
            } else if (m_iHighlightItem > 0) {
                m_pInput->clearFocus();
                Global::hideInputMethod();
                m_iHighlightItem--;
                m_pList->setCurrentItem(m_iHighlightItem);
            } else {
                m_pInput->clearFocus();
                Global::hideInputMethod();
                if (m_dwCurrItem != 0) {
                    m_dwCurrItem--;
                    m_iHighlightItem = 0;
                    m_pList->setCurrentItem(0);
                }
                m_pScrollBar->setValue(m_dwCurrItem);
            }
            m_bFound = TRUE;
            break;
        case Key_Down:
            Global::hideInputMethod();
            if (m_iHighlightItem == (LIST_ROWS - 1)) {
                if (m_dwCurrItem < m_dwWordCount - LIST_ROWS)
                    m_dwCurrItem++;
                m_pScrollBar->setValue(m_dwCurrItem);
                m_pList->setCurrentItem(m_iHighlightItem);
            } else {
                if (m_dwCurrItem < m_dwWordCount - 1)
                    m_iHighlightItem++;
                else
                    m_iHighlightItem = 0;
                m_pList->setCurrentItem(m_iHighlightItem);
                printf("m_dwCurrItem=%ld,m_dwWordCount=%d,m_iHighlightItem=%d\n", (long)m_dwCurrItem,
                       m_dwWordCount, m_iHighlightItem);
            }
            m_bFound = TRUE;
            m_pInput->clearFocus();
            break;
        case Key_Prior:
        case Key_F9:
            if (m_dwCurrItem >= LIST_ROWS) {
                m_dwCurrItem -= LIST_ROWS;
                m_pScrollBar->setValue(m_dwCurrItem);
                if (m_iHighlightItem < 0)
                    m_iHighlightItem = 0;
                m_pList->setCurrentItem(m_iHighlightItem);
            } else {
                m_dwCurrItem = 0;
                m_pScrollBar->setValue(0);
                m_pInput->setFocus();
                Global::showInputMethod();
            }
            break;
        case Key_Next:
        case Key_F10:
            if (m_dwCurrItem < m_dwWordCount - LIST_ROWS) {
                m_dwCurrItem += LIST_ROWS;
                m_pScrollBar->setValue(m_dwCurrItem);
                if (m_iHighlightItem < 0)
                    m_iHighlightItem = 0;
                m_pList->setCurrentItem(m_iHighlightItem);
                m_pInput->clearFocus();
                Global::hideInputMethod();
            }
            break;
        default:
            break;
        }
    } else if (e->type() == QEvent::WindowDeactivate) {
        if (isVisible())
            Global::hideInputMethod();
    } else if (e->type() == QEvent::WindowActivate) {
        if (isVisible()) {
            setFocusProxy(m_pInput);
            Global::showInputMethod();
        }
    }
    return NMQWidget::event(e);
}

void NKBWordList::procReview()
{
    g_bInitEngine = FALSE;
    g_pDispParent = this;
    QTimer::singleShot(200, this, SLOT(doReview()));
}

QImage NKBWordList::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path("");
    bool pressed = (state & 1) && (state & 2);
    if (pressed)
        path += loadBtnPic(b, QString("/pics/np1000/dict/setting_clk.png"), QString("/pics/np1000/dict/review_clk.png"),
                           QString("/pics/np1000/dict/newword_clk.png"));
    else
        path += loadBtnPic(b, QString("/pics/np1000/dict/setting.png"), QString("/pics/np1000/dict/review.png"),
                           QString("/pics/np1000/dict/newword.png"));
    if (path.isEmpty())
        return QImage(0);
    return QImage(Dict_qembed_findData(path.latin1()));
}

/* The entry's text on the right. */
void NKBWordList::displayWordContent(unsigned int index)
{
    memset(&m_entry, 0, sizeof(m_entry));
    int ret = Nkb_GetEntryByIndex(index, &m_entry);
    char *p = m_entry.phonetic;
    QString phonetic(p);
    QString s("");
    if (p && *p != 0) {
        s += QString("<font color=#DE4200>");
        phonetic = ParserBase::ParseInlinePhonetic(phonetic, QChar(0x03), TRUE);
        (s += phonetic) += QString("</font><br>");
    }
    if (ret != 0)
        m_pView->setText((((QString("<font color=#FF7319><b>")
                            += QTextCodec::codecForName("gbk")->toUnicode(m_entry.word))
                           += QString("</b></font><br>")) += s)
                         += QTextCodec::codecForName("gbk")->toUnicode(m_entry.expl));
    else
        m_pView->setText(QString(""));
}

/* Looks text up; the list starts at the found entry. An input that does not
   start with a Latin-1 character shows the first entry. */
void NKBWordList::getDataAndDsp(const QString &text)
{
    unsigned int index;
    char c = m_pInput->text().at(0).latin1();
    if (c == 0)
        index = 0;
    else
        index = Nkb_GetEntryIndexByHeadword(QTextCodec::codecForName("gbk")->fromUnicode(text).data(), 1);
    displayWordList(index);
    displayWordContent(index);
    m_dwCurrItem = index;
    m_pScrollBar->setValue(index);
    QString head(QTextCodec::codecForName("gbk")->fromUnicode(m_pList->firstItem()->text()));
    int pos = head.find('-');
    if (pos >= 0)
        head.remove(pos, 1);
    pos = head.find('.');
    if (pos >= 0)
        head.remove(pos, 1);
    pos = head.find('(');
    if (pos >= 0)
        head.remove(pos, head.find(')') - pos + 1);
    head = head.upper();
    QString start = text.upper();
    if (head.startsWith(start)) {
        m_bFound = TRUE;
        m_iHighlightItem = 0;
        m_pList->setCurrentItem(0);
    } else {
        m_bFound = FALSE;
        m_iHighlightItem = -1;
        m_pList->setCurrentItem(-1);
        m_pList->clearSelection();
        printf("NKBWordList::getDataAndDsp m_dwCurrItem=%ld \n", (long)m_dwCurrItem);
    }
}

/* The headwords of the 8 entries from index on. */
void NKBWordList::displayWordList(unsigned int index)
{
    memset(m_words, 0, sizeof(m_words));
    unsigned short n = Nkb_GetWordlistByIndex(index, 0, LIST_ROWS, sizeof(m_words), m_words);
    m_pList->clear();
    for (unsigned short i = 0; i < n; i++)
        m_pList->insertItem(m_words[i].index, QTextCodec::codecForName("gbk")->toUnicode(m_words[i].word), -1);
}

void NKBWordList::procScrollValueChanged(int value)
{
    if (value < 0)
        m_dwCurrItem = 0;
    else if ((unsigned int)value >= m_dwWordCount)
        m_dwCurrItem = m_dwWordCount;
    else
        m_dwCurrItem = value;
    if (!m_bFound)
        displayWordContent(m_dwCurrItem);
    displayWordList(m_dwCurrItem);
    if (m_iHighlightItem == -1)
        m_iHighlightItem = 0;
    if (m_dwCurrItem < m_dwWordCount - LIST_ROWS) {
        m_pList->setSelected(m_iHighlightItem, TRUE);
    } else {
        m_iHighlightItem = 0;
        m_pList->setSelected(0, TRUE);
    }
}

/* The first 8 matches of the wildcard search in m_fuzzy, from the entry
   index on. Only FuzzyGetDataAndDsp() calls it. */
void NKBWordList::FuzzyDisplayWordList(unsigned int index)
{
    char word[0xff] = "";
    if (!m_fuzzy.active)
        return;
    m_fuzzy.current = index;
    memset(m_words, 0, sizeof(m_words));
    m_bFuzzyEnd = FALSE;
    unsigned int n = 0;
    for (int i = 0; i < LIST_ROWS; i++) {
        memset(word, 0, sizeof(word));
        int ret = Nkb_FuzzySearchIndex(&m_fuzzy, 0, sizeof(word), word);
        if (ret == -1) {
            m_bFuzzyEnd = TRUE;
            break;
        }
        m_words[i].index = ret;
        memcpy(m_words[i].word, word, sizeof(word));
        n++;
    }
    unsigned int max = LIST_ROWS;
    if (m_bFuzzyEnd) {
        Nkb_FuzzySearchFinal(&m_fuzzy);
        max = n;
    }
    m_pList->clear();
    m_pScrollBar->setMaxValue(max);
    for (unsigned short j = 0; j < n; j++)
        m_pList->insertItem(m_words[j].index, QTextCodec::codecForName("gbk")->toUnicode(m_words[j].word), -1);
    if (n != 0)
        displayWordContent(m_words[0].index);
    else
        m_pView->setText(QString(""));
}

/* Wildcard search (vendor: no caller; procTextChanged() ignores an input
   with a wildcard). */
void NKBWordList::FuzzyGetDataAndDsp(const QString &text)
{
    memset(&m_fuzzy, 0, sizeof(m_fuzzy));
    if (Nkb_FuzzySearchInit(text.latin1(), &m_fuzzy) == 0)
        FuzzyDisplayWordList(m_fuzzy.current);
}

void NKBWordList::procSelectionChanged(QListBoxItem *item)
{
    if (item == 0)
        return;
    displayWordContent(m_pList->ID(item));
}

void NKBWordList::procTextChanged(const QString &text)
{
    m_bNotFound = FALSE;
    if (text.isNull() || text.isEmpty()) {
        procTextChanged(QString("a"));
        return;
    }
    QString s(text);
    if (!adjustWildcard(s))
        getDataAndDsp(s);
}

void NKBWordList::showDisplay()
{
    Global::hideInputMethod();
    if (g_pDisplay) {
        delete g_pDisplay;
        g_pDisplay = 0;
    }
    g_pDisplay = new NKBDisplay(FALSE, 0, "WordDetail", 0);
    connect(g_pDisplay, SIGNAL(signal_close()), this, SLOT(slot_displayclose()));
    g_pDisplay->show();
    AddToReview();
}

void NKBWordList::doReview()
{
    DictQueryClient::Query(QString(""), DICT_HISTORY);
}

void NKBWordList::procNewWord()
{
    Global::execute(QString("newword"));
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void NKBWordList::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (!m_pList || !noahRowsChanged(m_pList))
        return;
    const int n = LIST_ROWS;
    int row = m_iHighlightItem;
    unsigned int first = m_pList->ID(m_pList->item(0));
    m_pScrollBar->setPageStep(n);
    if (row >= n) {
        first += row - n + 1;
        m_dwCurrItem = first;
        m_iHighlightItem = row = n - 1;
    }
    displayWordList(first);
    if (row >= 0)
        m_pList->setSelected(row, TRUE);
}
#endif
