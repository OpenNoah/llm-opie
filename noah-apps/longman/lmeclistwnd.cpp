/*
 * lmeclistwnd.cpp: LmecListWnd (see lmeclistwnd.h), the word list: the input
 * line on top, 8 headwords on the left with a scroll bar over the whole
 * dictionary (entries 0 .. totalNum), the current entry's text on the
 * right. Tapping a headword (or Enter) opens the entry window
 * (LmecDetailWnd). An input with a wildcard (* or ?) switches the list to
 * fuzzy search: the rows are the matches, paged through
 * Lmec_FuzzySearchIndex.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qtimer.h>
#include <qscrollbar.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "lmeclistwnd.h"
#include "lmecdetailwnd.h"
#include "lmecmainwnd.h"
#include "lmecengine.h"
#include "longmanentryparser.h"
#include "dictsetup.h"
#include "dictquery.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#define LIST_ROWS noahListRows(m_pWordList)
#else
#define LIST_ROWS 8             /* the rows of the word list */
#endif

/* The last entry here; LmecDetailWnd sets the number of entries. */
unsigned int totalNum;
bool isEntryByList = TRUE;

/* TRUE while the selected row is a real match of the input (or was chosen
   by the user); Enter with FALSE offers to search all dictionaries. */
static bool s_bWordFound = TRUE;

LmecListWnd::LmecListWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pDetail(0), m_pFuzzy(0), m_bFuzzy(FALSE),
      m_bSetting(FALSE), d(0), m_pParser(0), m_bListReady(TRUE), m_bTextReady(TRUE)
{
    g_isListWndFlag = TRUE;
    m_pParser = new LongmanEntryParser("/opt/QtPalmtop/pics/np1000/dict/", 16);
    d = new LmecListWndPrivate;
    d->max = 0;
    d->value = 0;
    d->timer = new QTimer(this);
    connect(d->timer, SIGNAL(timeout()), this, SLOT(procNotFound()));
    m_row = 0;
    m_top = 0;
    m_index = 0;
    setCaption(tr("longman"));
    totalNum = Lmec_GetEntryCount() - 1;
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);

    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setDefInputMethods(23, Lmec_g_inputmethod);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(tr("输入"));
    m_pInput->setMaxLength(30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(inputChanged( const QString & )));
    setFocusProxy(m_pInput);

    m_pWordList = new NMListBox(this, 0, 0);
    m_pWordList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pWordList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pWordList->setGeometry(0, 30, 160, 183);
    m_pWordList->setFrameStyle(QFrame::NoFrame);
    connect(m_pWordList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procWordListClicked(QListBoxItem *)));

    m_pScrollBar = new QScrollBar(this, 0);
    m_pScrollBar->setGeometry(145, 30, 15, 183);
    m_pScrollBar->setTracking(TRUE);
    m_pScrollBar->setMinValue(0);
    m_pScrollBar->setMaxValue(totalNum);
    m_pScrollBar->setLineStep(0);
    m_pScrollBar->setPageStep(LIST_ROWS);
    connect(m_pScrollBar, SIGNAL(valueChanged(int)), this, SLOT(procValueChanged(int)));
    connect(m_pScrollBar, SIGNAL(nextLine()), this, SLOT(procNextLine()));
    connect(m_pScrollBar, SIGNAL(prevLine()), this, SLOT(procPrevLine()));

    m_pTextView = new NMQTextView(this, 0);
    m_pTextView->setGeometry(160, 30, 160, 183);
    m_pTextView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pTextView->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pTextView->setFrameStyle(QFrame::NoFrame);
    m_pTextView->setTextFormat(Qt::RichText);
    m_pTextView->viewport()->setEnabled(FALSE);
    m_pTextView->setFrameRect(QRect(5, 0, m_pTextView->width(), m_pTextView->height()));

    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    SetCustomButtons(3);
}

QImage LmecListWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    if ((state & 1) && (state & 2)) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            path += QString("/pics/np1000/dict/setting_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            path += QString("/pics/np1000/dict/review_clk.png");
            break;
        case WindowDecorationInterface::ExtraC:
            path += QString("/pics/np1000/dict/newword_clk.png");
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            path += QString("/pics/np1000/dict/setting.png");
            break;
        case WindowDecorationInterface::ExtraB:
            path += QString("/pics/np1000/dict/review.png");
            break;
        case WindowDecorationInterface::ExtraC:
            path += QString("/pics/np1000/dict/newword.png");
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

QString LmecListWnd::GetButtonTip(WindowDecorationInterface::Button b)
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
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

/* The fuzzy context is not freed when a plain input follows (vendor;
   newecdic does), only by the next search or the destructor. */
void LmecListWnd::inputChanged(const QString &text)
{
    if (text.length() != 0 && (text.find('*', 0, TRUE) != -1 || text.find('?', 0, TRUE) != -1)) {
        m_bFuzzy = TRUE;
        m_row = -1;
        s_bWordFound = FALSE;
        m_pWordList->clear();
        doFuzzySearch(text);
        initTextView();
        return;
    }
    if (m_bFuzzy) {
        m_pWordList->clear();
        m_bSetting = TRUE;
        m_pScrollBar->setMaxValue(totalNum);
        m_bSetting = FALSE;
    }
    m_bFuzzy = FALSE;
    m_row = 0;
    m_pWordList->clear();
    initWordList();
    m_bSetting = TRUE;
    m_pScrollBar->setValue(m_index);
    m_bSetting = FALSE;
    initTextView();
}

/* Fills the list from the input: from the entry whose headword the input is
   (or the next one), or from the dictionary's start. The first row is
   selected when its headword starts with the input (compared as the engine
   compares headwords). */
void LmecListWnd::initWordList()
{
    char word[255];
    memset(word, 0, 255);
    QString text = m_pInput->text();
    if ("" != m_pInput->text()) {
        if (m_pInput->text()[0].latin1()) {
            m_top = Lmec_GetEntryIndexByHeadword(
                QTextCodec::codecForName("gbk")->fromUnicode(text).data(), 1);
            if (m_top == 0xffffffff)
                m_index = 0;
            else
                m_index = Lmec_GetVersionIndexBySortIndex(m_top);
        } else {
            m_top = 0;
        }
    } else {
        m_index = 0;
    }
    unsigned int index = m_index;
    QTextCodec::codecForName("gbk")->fromUnicode(text).data();  /* never used (vendor) */
    QString hw("");
    for (int i = 0; i < LIST_ROWS; i++) {
        memset(word, 0, 255);
        if (Lmec_GetHeadwordByIndex(index, 255, word)) {
            hw = m_pParser->ParseHeadword(word);
            m_pWordList->insertItem(index, hw, -1);
            if (index >= totalNum)
                break;
            index++;
        }
    }
    QString first = m_pWordList->text(0);
    char head[255];
    memset(head, 0, 255);
    memset(head, 0, 255);
    char input[255];
    memset(input, 0, 255);
    memset(input, 0, 255);
    strcpy(head, QTextCodec::codecForName("gbk")->fromUnicode(first).data());
    strcpy(input, QTextCodec::codecForName("gbk")->fromUnicode(m_pInput->text()).data());
    int option = GetSortHeadWordOption();
    SetSortHeadWordOption(0x40);
    PreprocHeadword(head);
    PreprocHeadword(input);
    s_bWordFound = FALSE;
    int found = StartsWith(head, input);
    s_bWordFound = found;
    SetSortHeadWordOption(option);
    m_pWordList->setSelected(0, s_bWordFound);
    if (!s_bWordFound)
        m_row = -1;
}

bool LmecListWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (g_isListWndFlag && isVisible()) {
            m_pInput->setFocus();
            Global::showInputMethod();
        }
    } else if (e->type() == QEvent::WindowDeactivate) {
        if (isVisible()) {
            m_pWordList->setFocus();
            m_pInput->clearFocus();
            Global::hideInputMethod();
        }
    } else if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Enter:
            Global::hideInputMethod();
            if (s_bWordFound) {
                if (m_bFuzzy) {
                    if (m_row == -1)
                        break;
                    m_row = m_pWordList->currentItem();
                    unsigned int index = Lmec_GetVersionIndexBySortIndex(m_pWordList->ID(m_pWordList->item(m_row)));
                    if (m_pDetail) {
                        delete m_pDetail;
                        m_pDetail = 0;
                    }
                    m_pDetail = new LmecDetailWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
                    m_pDetail->m_index = index;
                    m_pDetail->m_savedIndex = index;
                    isEntryByDesktop = TRUE;
                    m_pDetail->initTextView();
                    m_pDetail->show();
                } else {
                    if (m_pDetail) {
                        delete m_pDetail;
                        m_pDetail = 0;
                    }
                    m_pDetail = new LmecDetailWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
                    m_pDetail->m_index = m_index - m_row + m_pWordList->currentItem();
                    m_pDetail->m_savedIndex = m_index - m_row + m_pWordList->currentItem();
                    isEntryByDesktop = TRUE;
                    m_pDetail->initTextView();
                    m_pDetail->show();
                }
            } else {
                if (QMessageBox::information(this, tr("word not found"), tr("enter into UDStech?"),
                                             QMessageBox::Yes, QMessageBox::No, 0) == QMessageBox::Yes) {
                    m_pInput->clearFocus();
                    QString text = m_pInput->text();
                    DictQueryClient::Query(text, DICT_SOUCI);
                }
            }
            break;
        case Key_Up:
            procPrevWord();
            break;
        case Key_Down:
            procNextWord();
            break;
        case Key_Prior:
        case Key_F9:
            procPrevPage();
            break;
        case Key_Next:
        case Key_F10:
            procNextPage();
            break;
        }
    }
    return NMQWidget::event(e);
}

/* A wildcard input: the first 8 matches; "no word found" after 500 ms
   when there is none. */
void LmecListWnd::doFuzzySearch(const QString &text)
{
    d->timer->stop();
    if (m_pFuzzy) {
        FuzzySearchFinal(m_pFuzzy);
        if (m_pFuzzy) {
            free(m_pFuzzy);
            m_pFuzzy = 0;
        }
    }
    m_pFuzzy = (FuzzySearchContext *)malloc(sizeof(FuzzySearchContext));
    memset(m_pFuzzy, 0, sizeof(FuzzySearchContext));
    FuzzySearchInit(text.ascii(), m_pFuzzy);
    char word[255];
    for (int i = 0; i < LIST_ROWS; i++) {
        memset(word, 0, 255);
        int index = Lmec_FuzzySearchIndex(m_pFuzzy, 0, 255, word);
        if (index == -1)
            break;
        QString hw = m_pParser->ParseHeadword(word);
        m_pWordList->insertItem(index, hw, -1);
    }
    m_fuzzyTotal = m_pFuzzy->total;
    d->max = m_fuzzyTotal * 2;
    d->value = 1;
    m_bSetting = TRUE;
    m_pScrollBar->setMaxValue(d->max);
    m_bSetting = FALSE;
    if (m_pWordList->count() == 0) {
        m_pTextView->setText(QString(""));
        d->timer->start(500, TRUE);
    }
}

void LmecListWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    m_pInput->setFocus();
    m_pWordList->clearFocus();
    switch (b) {
    case WindowDecorationInterface::ExtraB:
        DictQueryClient::Query(QString(""), DICT_HISTORY);
        break;
    case WindowDecorationInterface::ExtraC:
        Global::execute("newword");
        break;
    case WindowDecorationInterface::ExtraA:
        /* never deleted (vendor) */
        (new SetupDialog(this, "Settings", TRUE))->exec(FALSE);
        break;
    }
}

/* The scroll bar moved: refill the 8 rows from entry value. */
void LmecListWnd::procValueChanged(int value)
{
    if (m_bSetting) {
        m_bListReady = TRUE;
        m_bTextReady = TRUE;
        return;
    }
    if (m_bFuzzy) {
        m_bListReady = TRUE;
        m_bTextReady = TRUE;
        fuzzySearchScroll(value);
        return;
    }
    short count = LIST_ROWS;
    if (value + (unsigned int)LIST_ROWS > totalNum)
        count = totalNum - value + 1;
    m_pWordList->clear();
    char word[255];
    memset(word, 0, 255);
    for (short i = 0; i < count; i++) {
        memset(word, 0, 255);
        if (Lmec_GetHeadwordByIndex(value + i, 255, word)) {
            QString hw = m_pParser->ParseHeadword(word);
            m_pWordList->insertItem(value + i, hw, -1);
        }
    }
    if (count < m_row) {
        if (s_bWordFound)
            m_pWordList->setSelected(0, TRUE);
        m_index = value;
    } else if (s_bWordFound) {
        m_pWordList->setSelected(m_row, TRUE);
        m_index = value + m_row;
    } else {
        m_index = value;
    }
    initTextView();
    m_bListReady = TRUE;
}

/* In fuzzy mode the row's ID is a place in the sort order. */
void LmecListWnd::procWordListClicked(QListBoxItem *item)
{
    s_bWordFound = TRUE;
    if (item == 0)
        return;
    if (m_pWordList->index(item) == -1)
        return;
    m_pWordList->setSelected(m_pWordList->currentItem(), TRUE);
    m_row = m_pWordList->currentItem();
    m_index = m_pWordList->ID(m_pWordList->item(m_row));
    if (m_bFuzzy)
        m_index = Lmec_GetVersionIndexBySortIndex(m_index);
    initTextView();
    if (m_pDetail) {
        delete m_pDetail;
        m_pDetail = 0;
    }
    m_pDetail = new LmecDetailWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pDetail->m_index = m_index;
    m_pDetail->m_savedIndex = m_index;
    isEntryByDesktop = TRUE;
    m_pDetail->initTextView();
    m_pDetail->show();
}

/* The Down key. */
void LmecListWnd::procNextWord()
{
    s_bWordFound = TRUE;
    if (m_bFuzzy) {
        Global::hideInputMethod();
        if (m_row == -1) {
            m_row = 0;
            m_pWordList->setSelected(0, TRUE);
            initTextView();
        } else {
            if (m_row == LIST_ROWS - 1) {
                fuzzySearchForewardOne();
            } else {
                m_row++;
                m_pWordList->setSelected(m_row, TRUE);
            }
            initTextView();
        }
    } else if (m_pInput->hasFocus() && m_index == 0) {
        m_index++;
        m_pWordList->setSelected(m_row + 1, TRUE);
        initTextView();
        m_row = m_pWordList->currentItem();
    } else {
        setFocusProxy(m_pWordList);
        m_pInput->clearFocus();
        Global::hideInputMethod();
        if (m_row == -1) {
            m_row = 0;
            m_pWordList->setSelected(0, TRUE);
            initTextView();
        } else if (m_index < totalNum) {
            if (m_row == LIST_ROWS - 1) {
                if (m_bListReady) {
                    m_index++;
                    m_bListReady = FALSE;
                    initTextView();
                    m_pScrollBar->setValue(m_index - (LIST_ROWS - 1));
                    m_pWordList->setSelected(m_row, TRUE);
                }
            } else {
                m_index++;
                m_pWordList->setSelected(m_row + 1, TRUE);
                initTextView();
                m_row = m_pWordList->currentItem();
            }
        }
    }
    m_pInput->clearFocus();
    setFocusProxy(m_pWordList);
    Global::hideInputMethod();
}

/* The Up key; from the first entry back to the input line. */
void LmecListWnd::procPrevWord()
{
    s_bWordFound = TRUE;
    if (m_bFuzzy) {
        if (m_row == -1) {
            m_row = m_pWordList->count() - 1;
            m_pWordList->setSelected(m_row, TRUE);
            initTextView();
            return;
        }
        if (m_row == 0) {
            fuzzySearchBackwardOne();
        } else {
            m_row--;
            m_pWordList->setSelected(m_row, TRUE);
        }
        initTextView();
    } else if (m_index == 0) {
        m_pInput->setFocus();
        m_pWordList->clearFocus();
        Global::showInputMethod();
    } else {
        setFocusProxy(m_pWordList);
        m_pInput->clearFocus();
        Global::hideInputMethod();
        if (m_row == -1) {
            m_row = 0;
            m_pWordList->setSelected(0, TRUE);
            initTextView();
            return;
        }
        if (m_row == 0) {
            if (m_bListReady) {
                m_index--;
                m_bListReady = FALSE;
                initTextView();
                m_pScrollBar->setValue(m_index);
                m_pWordList->setSelected(m_row, TRUE);
            }
        } else {
            m_index--;
            m_pWordList->setSelected(m_row - 1, TRUE);
            initTextView();
            m_row = m_pWordList->currentItem();
        }
    }
}

void LmecListWnd::procNextPage()
{
    s_bWordFound = TRUE;
    Global::hideInputMethod();
    if (m_bFuzzy) {
        fuzzySearchForewardPage();
        if ((unsigned int)m_row >= m_pWordList->count() && m_pWordList->count() < LIST_ROWS)
            m_row = m_pWordList->count() - 1;
        if (m_row == -1)
            m_row = 0;
        m_pWordList->setSelected(m_row, TRUE);
        initTextView();
    } else {
        m_top = m_pScrollBar->value();
        if (totalNum - m_top >= LIST_ROWS)
            m_top += LIST_ROWS;
        if (m_row == -1)
            m_row = 0;
        else if ((unsigned int)m_row > totalNum - m_top)
            m_row = totalNum - m_top;
        m_pScrollBar->setValue(m_top);
        m_pWordList->setSelected(m_row, TRUE);
        initTextView();
    }
}

void LmecListWnd::procPrevPage()
{
    s_bWordFound = TRUE;
    Global::hideInputMethod();
    if (m_bFuzzy) {
        fuzzySearchBackwardPage();
        if (m_row == -1)
            m_row = 0;
        m_pWordList->setSelected(m_row, TRUE);
        initTextView();
    } else {
        m_top = m_pScrollBar->value();
        if (m_top == 0) {
            m_row = 0;
            m_pInput->setFocus();
            m_pWordList->clearFocus();
            Global::showInputMethod();
        } else if (m_top >= LIST_ROWS) {
            m_top -= LIST_ROWS;
        } else {
            m_top = 0;
            m_row = 0;
        }
        if (m_row == -1)
            m_row = 0;
        m_pScrollBar->setValue(m_top);
        m_pWordList->setSelected(m_row, TRUE);
        initTextView();
    }
}

/* The scroll bar's down arrow. Outside fuzzy mode a step waits for the
   preview of the previous one (m_bTextReady). */
void LmecListWnd::procNextLine()
{
    if (m_bFuzzy) {
        Global::hideInputMethod();
        if (m_row == LIST_ROWS - 1) {
            fuzzySearchForewardOne();
        } else {
            if ((unsigned int)m_row < m_pWordList->count() - 1)
                m_row++;
            else
                m_row = m_pWordList->count() - 1;
            m_pWordList->setSelected(m_row, TRUE);
        }
        initTextView();
        return;
    }
    if (m_index == totalNum)
        return;
    if (m_index + LIST_ROWS < totalNum) {
        if (!m_bTextReady)
            return;
        m_bTextReady = FALSE;
        m_index++;
        if (s_bWordFound)
            m_pScrollBar->setValue(m_index - m_row);
        else
            m_pScrollBar->setValue(m_index);
        m_pWordList->setSelected(m_row, TRUE);
    } else if ((unsigned int)m_row < m_pWordList->count() - 1) {
        if (!m_bTextReady)
            return;
        m_bTextReady = FALSE;
        m_index++;
        if (s_bWordFound)
            m_pScrollBar->setValue(m_index - m_row);
        else
            m_pScrollBar->setValue(m_index);
        m_pWordList->setSelected(m_row, TRUE);
    } else if (m_row != 0 && m_bTextReady) {
        m_row--;
        m_bTextReady = FALSE;
        m_pScrollBar->setValue(m_index - m_row);
        m_pWordList->setSelected(m_pWordList->count() - 1, TRUE);
    }
}

void LmecListWnd::procPrevLine()
{
    if (m_bFuzzy) {
        if (m_row == 0) {
            fuzzySearchBackwardOne();
        } else {
            m_row--;
            m_pWordList->setSelected(m_row, TRUE);
        }
        initTextView();
        return;
    }
    if (m_index == 0)
        return;
    if (!s_bWordFound) {
        if (m_bTextReady) {
            m_index--;
            m_bTextReady = FALSE;
            m_pScrollBar->setValue(m_index);
            m_pWordList->setSelected(m_row, TRUE);
        }
    } else if (m_index != (unsigned int)m_row && m_bTextReady) {
        m_index--;
        m_bTextReady = FALSE;
        m_pScrollBar->setValue(m_index - m_row);
        m_pWordList->setSelected(m_row, TRUE);
    }
    m_bTextReady = TRUE;
}

/* The entry text of the selected row in the preview. */
void LmecListWnd::initTextView()
{
    LmecEntry *entry = (LmecEntry *)malloc(sizeof(LmecEntry));
    memset(entry, 0, sizeof(LmecEntry));
    int row = m_pWordList->currentItem() == -1 ? 0 : m_pWordList->currentItem();
    unsigned int id = m_pWordList->ID(m_pWordList->item(row));
    unsigned int index;
    if (m_bFuzzy)
        index = Lmec_GetVersionIndexBySortIndex(id);
    else
        index = id;
    if (Lmec_GetEntryByIndex(index, entry)) {
        m_pParser->m_parts = 31;
        QString text = m_pParser->Parse(entry);
        m_pTextView->setText(text);
    }
    if (entry)
        free(entry);
    m_bTextReady = TRUE;
}

void LmecListWnd::procNotFound()
{
    d->timer->stop();
    NMMessageDialog::information(this, tr("no word found"), 800, 192, 56);
}

void LmecListWnd::fuzzySearchForewardOne()
{
    if (m_pFuzzy == 0)
        return;
    unsigned int current = m_pWordList->ID(m_pWordList->item(LIST_ROWS - 1));
    m_pFuzzy->end = FALSE;
    m_pFuzzy->current = current;
    char word[255];
    memset(word, 0, 255);
    int index = Lmec_FuzzySearchIndex(m_pFuzzy, 0, 255, word);
    if (m_fuzzyTotal < m_pFuzzy->total)
        m_fuzzyTotal = m_pFuzzy->total;
    m_pScrollBar->setMaxValue(m_fuzzyTotal * 2);
    if (m_pFuzzy->end)
        return;
    if (index == -1)
        return;
    if (m_pWordList->count() >= LIST_ROWS)
        m_pWordList->removeItem(0);
    QString hw = m_pParser->ParseHeadword(word);
    m_pWordList->insertItem(index, hw, -1);
    m_pWordList->setSelected(m_pWordList->count() - 1, TRUE);
    d->value++;
    m_bSetting = TRUE;
    m_pScrollBar->setValue(d->value);
    m_bSetting = FALSE;
}

void LmecListWnd::fuzzySearchBackwardOne()
{
    if (m_pFuzzy == 0)
        return;
    unsigned int current = m_pWordList->ID(m_pWordList->item(0));
    m_pFuzzy->current = current;
    m_pFuzzy->end = FALSE;
    if (m_pFuzzy->current <= m_pFuzzy->first)
        return;
    char word[255];
    memset(word, 0, 255);
    int index = Lmec_FuzzySearchIndex(m_pFuzzy, 1, 255, word);
    if (index == -1)
        return;
    if (m_pWordList->count() >= LIST_ROWS)
        m_pWordList->removeItem(m_pWordList->count() - 1);
    m_pWordList->insertItem(index, m_pParser->ParseHeadword(word), 0);
    m_pWordList->setSelected(0, TRUE);
    d->value--;
    m_bSetting = TRUE;
    m_pScrollBar->setValue(d->value);
    m_bSetting = FALSE;
}

void LmecListWnd::fuzzySearchScroll(int value)
{
    if (m_pWordList == 0)
        return;
    if (value < d->max / 2) {
        if (value > d->value)
            fuzzySearchForewardPage();
        else
            fuzzySearchBackwardPage();
    } else {
        fuzzySearchForewardPage();
    }
}

void LmecListWnd::fuzzySearchForewardPage()
{
    if (m_pWordList->count() < LIST_ROWS)
        return;
    if (m_pFuzzy == 0)
        return;
    unsigned int current = m_pWordList->ID(m_pWordList->item(LIST_ROWS - 1));
    m_pFuzzy->end = FALSE;
    m_pFuzzy->current = current;
    char word[255];
    for (int i = 0; i < LIST_ROWS; i++) {
        memset(word, 0, 255);
        int index = Lmec_FuzzySearchIndex(m_pFuzzy, 0, 255, word);
        if (m_fuzzyTotal < m_pFuzzy->total) {
            m_fuzzyTotal = m_pFuzzy->total;
            d->max = m_fuzzyTotal * 2;
        }
        if (m_pFuzzy->end)
            break;
        if (i == 0) {
            m_pWordList->clear();
            d->value += LIST_ROWS;
        }
        if (index != -1)
            m_pWordList->insertItem(index, m_pParser->ParseHeadword(word), -1);
    }
    m_bSetting = TRUE;
    m_pScrollBar->setMaxValue(d->max);
    m_pScrollBar->setValue(d->value);
    m_bSetting = FALSE;
}

void LmecListWnd::fuzzySearchBackwardPage()
{
    if (m_pFuzzy == 0)
        return;
    if (m_pWordList->count() == 0)
        return;
    unsigned int current = m_pWordList->ID(m_pWordList->item(0));
    m_pFuzzy->current = current;
    m_pFuzzy->end = FALSE;
    if (m_pFuzzy->current <= m_pFuzzy->first)
        return;
    char word[255];
    for (int i = 0; i < LIST_ROWS; i++) {
        memset(word, 0, 255);
        int index = Lmec_FuzzySearchIndex(m_pFuzzy, 1, 255, word);
        if (index == -1)
            break;
        if (m_pWordList->count() >= LIST_ROWS) {
            m_pWordList->removeItem(m_pWordList->count() - 1);
            d->value--;
        }
        m_pWordList->insertItem(index, m_pParser->ParseHeadword(word), 0);
    }
    m_bSetting = TRUE;
    m_pScrollBar->setValue(d->value);
    m_bSetting = FALSE;
}

LmecListWnd::~LmecListWnd()
{
    if (m_pParser) {
        delete m_pParser;
        m_pParser = 0;
    }
    if (d) {
        delete d;
        d = 0;
    }
    if (m_pFuzzy) {
        FuzzySearchFinal(m_pFuzzy);
        if (m_pFuzzy) {
            free(m_pFuzzy);
            m_pFuzzy = 0;
        }
    }
}

void LmecListWnd::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);
}

/* The entry window's clicked(): back to the input line. */
void LmecListWnd::captureFocus()
{
    m_pInput->setFocus();
    m_pWordList->clearFocus();
    show();
}

void LmecListWnd::setText(const QString &text)
{
    m_pInput->setText(text);
}

int LmecListWnd::GetButtonWidth(WindowDecorationInterface::Button b)
{
    static const int widths[] = { 40, 40, 47 };
    return widths[(unsigned int)(b - WindowDecorationInterface::ExtraA) % 3];
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void LmecListWnd::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (m_pTextView)
        m_pTextView->setFrameRect(QRect(5, 0, m_pTextView->width(), m_pTextView->height()));
    if (!m_pWordList || !noahRowsChanged(m_pWordList))
        return;
    const int n = LIST_ROWS;
    m_pScrollBar->setPageStep(n);
    if (m_bFuzzy) {
        for (; m_row >= n; m_row--)
            m_pWordList->removeItem(0);
        while ((int)m_pWordList->count() > n)
            m_pWordList->removeItem(m_pWordList->count() - 1);
        while (m_pFuzzy && (int)m_pWordList->count() < n) {
            char word[255];
            memset(word, 0, 255);
            m_pFuzzy->end = FALSE;
            m_pFuzzy->current = m_pWordList->ID(m_pWordList->item(m_pWordList->count() - 1));
            int index = Lmec_FuzzySearchIndex(m_pFuzzy, 0, 255, word);
            if (m_pFuzzy->end || index == -1)
                break;
            m_pWordList->insertItem(index, m_pParser->ParseHeadword(word), -1);
        }
        if (m_row >= 0)
            m_pWordList->setSelected(m_row, TRUE);
        return;
    }
    const int row = m_row;
    int first = m_pWordList->ID(m_pWordList->item(0));
    if (row >= n) {
        first += row - n + 1;
        m_row = n - 1;
    } else if (row < 0) {
        m_row = 0;
    }
    procValueChanged(first);
    m_bSetting = TRUE;
    m_pScrollBar->setValue(first);
    m_bSetting = FALSE;
    if (row < 0)
        m_row = row;
}
#endif
