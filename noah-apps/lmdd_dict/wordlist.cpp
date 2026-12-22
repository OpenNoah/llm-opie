/*
 * wordlist.cpp: LmddWordList (see wordlist.h), the word list: the input
 * line on top, 8 headwords on the left with a scroll bar over the whole
 * dictionary, the current entry's text on the right. Tapping a headword
 * (or Enter) opens the entry window (LmddDisplay) and records the entry in
 * the history. An input with a wildcard (* or ?) switches the list to
 * fuzzy search: the rows are the matches, paged through
 * LmddFuzzySearchIndex.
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
#include "wordlist.h"
#include "display.h"
#include "dictengine.h"
#include "lmddengine.h"
#include "dictdataparser.h"
#include "dictsetup.h"
#include "dictquery.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#define LIST_ROWS noahListRows(m_pWordList)
#else
#define LIST_ROWS 8             /* the rows of the word list */
#endif

bool g_isListWndFlag;

/* TRUE while the selected row is a real match of the input (or was chosen
   by the user); Enter with FALSE offers to search all dictionaries. */
static bool s_bWordFound = TRUE;

int LmddWordList::GetButtonWidth(WindowDecorationInterface::Button b)
{
    static const int widths[] = { 40, 40, 47 };
    return widths[(unsigned int)(b - WindowDecorationInterface::ExtraA) % 3];
}

void LmddWordList::procNextWord()
{
    if (m_bFuzzy) {
        if (m_row == (LIST_ROWS - 1)) {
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
    if (m_index == m_count)
        return;
    if (m_index + LIST_ROWS < m_count) {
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
        m_pWordList->setSelected(m_pWordList->count() - 1, TRUE);
    }
}

/* The entry window's pressCloseButton(): back to the input line. */
void LmddWordList::captureFocus()
{
    m_pInput->setFocus();
    m_pWordList->clearFocus();
    show();
}

/* Enter without a match: offer 诺亚词霸. */
void LmddWordList::procEnterFound()
{
    if (QMessageBox::information(this, tr("本词典未找到该词"), tr("进入诺亚词霸查询?"),
                                 QMessageBox::Yes, QMessageBox::No, 0) == QMessageBox::Yes) {
        QString text = m_pInput->text();
        if (DictQueryClient::Query(text, DICT_SOUCI))
            puts("====leon====Search all failed.====");
    }
}

LmddWordList::LmddWordList(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pDisplay(0), m_pSetup(0), m_pFuzzy(0),
      m_bFuzzy(FALSE), m_bSetting(FALSE), d(0), m_pParser(0)
{
    d = new LmddWordListPrivate;
    d->max = 0;
    d->value = 0;
    d->timer = new QTimer(this);
    connect(d->timer, SIGNAL(timeout()), this, SLOT(procNotFound()));
    g_isListWndFlag = TRUE;
    m_pParser = ParseFactory::Produce(DICT_LMDD);
    m_bTextReady = TRUE;
    m_row = 0;
    m_index = 0;
    setCaption(QObject::tr("LONGMANDD"));
    m_count = LmddGetEntryCount() - 1;
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);

    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setFocus();
    m_pInput->setDefInputMethods(23, g_LMDD_GlobalVar->wInputMethod);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(tr("Enter"));
    m_pInput->setMaxLength(30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(inputChanged( const QString & )));
    setFocusProxy(m_pInput);

    m_pWordList = new NMListBox(this, 0, 0);
    m_pWordList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pWordList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pWordList->setGeometry(0, 30, 160, 183);
    m_pWordList->setFrameStyle(QFrame::NoFrame);
    connect(m_pWordList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procWordListClicked(QListBoxItem *)));
    d->eater = new LmddWordListKeyEater(this);
    m_pWordList->installEventFilter(d->eater);

    m_pScrollBar = new QScrollBar(this, 0);
    m_pScrollBar->setGeometry(145, 30, 15, 183);
    m_pScrollBar->setTracking(TRUE);
    m_pScrollBar->setMinValue(0);
    m_pScrollBar->setMaxValue(m_count - 1);
    m_pScrollBar->setLineStep(0);
    m_pScrollBar->setPageStep(LIST_ROWS);
    connect(m_pScrollBar, SIGNAL(valueChanged(int)), this, SLOT(procValueChanged(int)));
    connect(m_pScrollBar, SIGNAL(nextLine()), this, SLOT(procNextWord()));
    connect(m_pScrollBar, SIGNAL(prevLine()), this, SLOT(procPrevWord()));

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

QString LmddWordList::GetButtonTip(WindowDecorationInterface::Button b)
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

void LmddWordList::procNotFound()
{
    d->timer->stop();
    NMMessageDialog::information(this, tr("查无此词"), 800, 192, 56);
}

/* The scroll bar moved: refill the 8 rows from entry value. The word
   buffer is 120 bytes but the loop clears only 80 of it (vendor). */
void LmddWordList::procValueChanged(int value)
{
    if (m_bSetting)
        return;
    if (m_bFuzzy) {
        fuzzySearchScroll(value);
        return;
    }
    short count;
    char word[120];
    if (value + (unsigned int)LIST_ROWS > m_count) {
        count = m_count - value + 1;
        m_pWordList->clear();
        memset(word, 0, 120);
    } else {
        m_pWordList->clear();
        memset(word, 0, 120);
        count = LIST_ROWS;
    }
    for (short i = 0; i < count; i++) {
        LmddGetWordByIndex(value + i, word, 120);
        QString hw = m_pParser->ParseHeadword(word);
        m_pWordList->insertItem(value + i, hw, -1);
        memset(word, 0, 80);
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
}

void LmddWordList::fuzzySearchForewardPage()
{
    if (m_pWordList->count() < LIST_ROWS)
        return;
    if (m_pFuzzy == 0) {
        printf("%s, no search context\n", __PRETTY_FUNCTION__);
        return;
    }
    unsigned int current = m_pWordList->ID(m_pWordList->item(LIST_ROWS - 1));
    m_pFuzzy->end = FALSE;
    m_pFuzzy->current = current;
    char word[255];
    for (int i = 0; i < LIST_ROWS; i++) {
        memset(word, 0, 255);
        int index = LmddFuzzySearchIndex(m_pFuzzy, 0, 255, word);
        if (m_fuzzyTotal < m_pFuzzy->total) {
            m_fuzzyTotal = m_pFuzzy->total;
            d->max = m_fuzzyTotal * 2;
        }
        if (m_pFuzzy->end) {
            puts("====leon:fuzzy search end.");
            break;
        }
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

void LmddWordList::fuzzySearchScroll(int value)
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

/* Not identical (fdiff 9 lines): one register in the last branch of Down
   (m_index + 1 in v0, the vendor's in v1), so one instruction less. */
bool LmddWordList::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (g_isListWndFlag && isVisible()) {
            m_pInput->setFocus();
            Global::showInputMethod();
        }
    } else if (e->type() == QEvent::WindowDeactivate) {
        if (isVisible())
            Global::hideInputMethod();
    } else if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Enter:
            Global::hideInputMethod();
            if (s_bWordFound) {
                m_pWordList->setFocus();
                if (m_bFuzzy) {
                    if (m_row == -1)
                        return TRUE;
                    procWordListEnter(m_pWordList->ID(m_pWordList->item(m_row)));
                } else {
                    procWordListEnter(m_pWordList->ID(m_pWordList->item(m_row)));
                }
            } else {
                procEnterFound();
            }
            break;
        case Key_Up:
            s_bWordFound = TRUE;
            if (m_bFuzzy) {
                if (m_row == -1) {
                    m_row = m_pWordList->count() - 1;
                    m_pWordList->setSelected(m_row, TRUE);
                    initTextView();
                    break;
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
                    break;
                }
                if (m_row == 0) {
                    m_index--;
                    initTextView();
                    m_pScrollBar->setValue(m_index);
                    m_pWordList->setSelected(m_row, TRUE);
                } else {
                    m_index--;
                    m_pWordList->setSelected(m_row - 1, TRUE);
                    initTextView();
                    m_row = m_pWordList->currentItem();
                }
            }
            break;
        case Key_Prior:
        case Key_F9:
            s_bWordFound = TRUE;
            Global::hideInputMethod();
            if (m_bFuzzy) {
                fuzzySearchBackwardPage();
                if (m_row == -1)
                    m_row = 0;
                m_pWordList->setSelected(m_row, TRUE);
                initTextView();
            } else {
                if (m_index - m_pWordList->currentItem() < LIST_ROWS + 1) {
                    if (m_index - m_pWordList->currentItem() == 0) {
                        m_index = 0;
                        m_row = 0;
                        m_pInput->setFocus();
                        m_pWordList->clearFocus();
                        Global::showInputMethod();
                    } else if (m_index - m_pWordList->currentItem() < LIST_ROWS + 1) {
                        m_index = m_pWordList->currentItem();
                    }
                } else {
                    m_index -= LIST_ROWS;
                }
                if (m_row == -1) {
                    m_row = 0;
                    m_pScrollBar->setValue(m_index);
                    m_pWordList->setSelected(0, TRUE);
                } else {
                    m_pScrollBar->setValue(m_index - m_row);
                    m_pWordList->setSelected(m_row, TRUE);
                }
                initTextView();
            }
            break;
        case Key_Next:
        case Key_F10:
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
                if (m_index <= m_count - LIST_ROWS) {
                    m_index += LIST_ROWS;
                } else {
                    m_index = m_count;
                    m_row = m_pWordList->count() - 1;
                }
                if (m_row == -1) {
                    m_row = 0;
                    m_pScrollBar->setValue(m_index);
                    m_pWordList->setSelected(0, TRUE);
                } else {
                    m_pScrollBar->setValue(m_index - m_row);
                    m_pWordList->setSelected(m_row, TRUE);
                }
                initTextView();
            }
            break;
        case Key_Down:
            s_bWordFound = TRUE;
            if (m_bFuzzy) {
                Global::hideInputMethod();
                if (m_row == -1) {
                    m_row = 0;
                    m_pWordList->setSelected(0, TRUE);
                    initTextView();
                    break;
                }
                if (m_row == (LIST_ROWS - 1)) {
                    fuzzySearchForewardOne();
                } else {
                    m_row++;
                    m_pWordList->setSelected(m_row, TRUE);
                }
                initTextView();
            } else {
                if (m_index == 0) {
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
                        break;
                    }
                    if (m_index >= m_count)
                        break;
                    if (m_row != LIST_ROWS - 1) {
                        m_index++;
                        m_row++;
                        m_pWordList->setSelected(m_row, TRUE);
                        initTextView();
                    } else {
                        m_index++;
                        initTextView();
                        m_pScrollBar->setValue(m_index - (LIST_ROWS - 1));
                        m_pWordList->setSelected(m_row, TRUE);
                    }
                }
                m_pInput->clearFocus();
                setFocusProxy(m_pWordList);
                Global::hideInputMethod();
            }
            break;
        }
    }
    return NMQWidget::event(e);
}

/* A wildcard input: the first 8 matches; "no word found" after 500 ms
   when there is none. */
void LmddWordList::doFuzzySearch(const QString &text)
{
    d->timer->stop();
    if (m_pFuzzy) {
        FuzzySearchFinal(m_pFuzzy);
        free(m_pFuzzy);
        m_pFuzzy = 0;
    }
    m_pFuzzy = (FuzzySearchContext *)malloc(sizeof(FuzzySearchContext));
    memset(m_pFuzzy, 0, sizeof(FuzzySearchContext));
    FuzzySearchInit(text.ascii(), m_pFuzzy);
    m_pWordList->clear();
    char word[255];
    for (int i = 0; i < LIST_ROWS; i++) {
        memset(word, 0, 255);
        int index = LmddFuzzySearchIndex(m_pFuzzy, 0, 255, word);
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

LmddWordList::~LmddWordList()
{
    if (m_pParser)
        delete m_pParser;
    delete d;
    if (m_pFuzzy) {
        FuzzySearchFinal(m_pFuzzy);
        free(m_pFuzzy);
        m_pFuzzy = 0;
    }
}

void LmddWordList::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);
}

void LmddWordList::ButtonClicked(WindowDecorationInterface::Button b)
{
    m_pInput->setFocus();
    m_pWordList->clearFocus();
    switch (b) {
    case WindowDecorationInterface::ExtraB:
        Global::hideInputMethod();
        DictQueryClient::Query(QString(""), DICT_HISTORY);
        break;
    case WindowDecorationInterface::ExtraC:
        Global::hideInputMethod();
        Global::execute("newword");
        break;
    case WindowDecorationInterface::ExtraA:
        Global::hideInputMethod();
        if (m_pSetup) {
            delete m_pSetup;
            m_pSetup = 0;
        }
        m_pSetup = new SetupDialog(this, "Settings", TRUE);
        m_pSetup->exec(FALSE);
        break;
    }
}

/* The entry text of the selected row in the preview (the parser set to
   parts 0x17). */
void LmddWordList::initTextView()
{
    char *buf = (char *)malloc(0x93a4);
    memset(buf, 0, 0x93a4);
    int row = m_pWordList->currentItem() == -1 ? 0 : m_pWordList->currentItem();
    if (LmddGetWordContentByIndex(m_pWordList->ID(m_pWordList->item(row)), (tagLmddWord *)buf, 0x93a4)) {
        m_pParser->m_parts = 0x17;
        QString text = m_pParser->Parse(buf);
        m_pTextView->setText(text);
        if (buf)
            free(buf);
    } else {
        if (buf)
            free(buf);
        qDebug("*****GetEntryIndexByHeadword fail*******\n");
    }
    m_bTextReady = TRUE;
}

/* The scroll bar's up arrow. Outside fuzzy mode a step waits for the
   preview of the previous one (m_bTextReady). */
void LmddWordList::procPrevWord()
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
            m_bTextReady = FALSE;
            m_index--;
            m_pScrollBar->setValue(m_index);
            m_pWordList->setSelected(m_row, TRUE);
        }
    } else if (m_index != (unsigned int)m_row && m_bTextReady) {
        m_bTextReady = FALSE;
        if (m_index != 0)
            m_index--;
        m_pScrollBar->setValue(m_index - m_row);
        m_pWordList->setSelected(m_row, TRUE);
    }
}

void LmddWordList::fuzzySearchBackwardPage()
{
    if (m_pFuzzy == 0) {
        printf("%s, no search context\n", __PRETTY_FUNCTION__);
        return;
    }
    if (m_pWordList->count() == 0) {
        puts("no current item found");
        return;
    }
    unsigned int current = m_pWordList->ID(m_pWordList->item(0));
    m_pFuzzy->current = current;
    m_pFuzzy->end = FALSE;
    if (current <= m_pFuzzy->first)
        return;
    char word[255];
    for (int i = 0; i < LIST_ROWS; i++) {
        memset(word, 0, 255);
        int index = LmddFuzzySearchIndex(m_pFuzzy, 1, 255, word);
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

QImage LmddWordList::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    bool pressed = (state & 1) && (state & 2);
    path += QString("/pics/np1000/dict/");
    if (pressed) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            path += QString("setting_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            path += QString("review_clk.png");
            break;
        case WindowDecorationInterface::ExtraC:
            path += QString("newword_clk.png");
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            path += QString("setting.png");
            break;
        case WindowDecorationInterface::ExtraB:
            path += QString("review.png");
            break;
        case WindowDecorationInterface::ExtraC:
            path += QString("newword.png");
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

/* Opens the entry window on entry index and records it in the history.
   The window is made once; its pressCloseButton() is connected again on
   every call (vendor). */
void LmddWordList::procWordListEnter(int index)
{
    if (index == -1 || (unsigned int)index > m_count)
        return;
    g_LMDD_GlobalVar->dwWordIndex = index;
    HR_Init((g_LMDD_GlobalVar->opiepath + "/Settings/" + "HistoryRecord.bin").ascii());
    HRWord w;
    w.dict = DICT_LMDD;
    w.index = g_LMDD_GlobalVar->dwWordIndex;
    HRAddAWord(&w);
    HR_UnInit();
    if (m_pDisplay == 0)
        m_pDisplay = new LmddDisplay(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pDisplay->initData();
    m_pDisplay->showMaximized();
    connect(m_pDisplay, SIGNAL(pressCloseButton()), this, SLOT(captureFocus()));
}

void LmddWordList::procWordListClicked(QListBoxItem *item)
{
    s_bWordFound = TRUE;
    Global::hideInputMethod();
    if (item == 0 || m_pWordList->index(item) == -1)
        return;
    m_pWordList->setSelected(m_pWordList->currentItem(), TRUE);
    m_row = m_pWordList->currentItem();
    m_index = m_pWordList->ID(m_pWordList->item(m_row));
    initTextView();
    qDebug("*****dwIndex==%d*****\n", m_index);
    procWordListEnter(m_index);
}

/* Fills the list from the input: the entry the input leads to (Latin
   input), or the dictionary's start (entry 0). The first row is selected
   when its headword starts with the input. */
void LmddWordList::initWordList()
{
    char word[120];
    memset(word, 0, 120);
    if ("" != m_pInput->text()) {
        if (m_pInput->text()[0].latin1())
            m_index = LmddSearchWordIndexByEnter(
                QTextCodec::codecForName("gbk")->fromUnicode(m_pInput->text()).data(), 1);
        else
            m_index = 0;
    } else {
        m_index = 0;
    }
    unsigned int index = m_index;
    for (int i = 0; i < LIST_ROWS; i++) {
        if (LmddGetWordByIndex(index, word, 120)) {
            qDebug("*********%s**%d*********\n", word, index);
            QString hw = m_pParser->ParseHeadword(word);
            m_pWordList->insertItem(index, hw, -1);
            memset(word, 0, 120);
            if (index >= m_count)
                break;
            index++;
        }
    }
    QString first = m_pParser->StripHeadword(m_pWordList->text(0));
    if (first.lower().startsWith(m_pInput->text().lower())) {
        s_bWordFound = TRUE;
        m_pWordList->setSelected(0, TRUE);
    } else {
        s_bWordFound = FALSE;
        m_pWordList->setSelected(0, FALSE);
        m_row = -1;
    }
}

void LmddWordList::inputChanged(const QString &text)
{
    if (text.length() != 0 && (text.find('*', 0, TRUE) != -1 || text.find('?', 0, TRUE) != -1)) {
        m_bFuzzy = TRUE;
        m_row = -1;
        doFuzzySearch(text);
        initTextView();
        return;
    }
    if (m_bFuzzy) {
        if (m_pFuzzy) {
            FuzzySearchFinal(m_pFuzzy);
            free(m_pFuzzy);
            m_pFuzzy = 0;
        }
        m_pWordList->clear();
        m_bSetting = TRUE;
        m_pScrollBar->setMaxValue(m_count);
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

void LmddWordList::fuzzySearchForewardOne()
{
    if (m_pFuzzy == 0) {
        puts("====WARNING:no fuzzy search context");
        return;
    }
    unsigned int current = m_pWordList->ID(m_pWordList->item(LIST_ROWS - 1));
    m_pFuzzy->end = FALSE;
    m_pFuzzy->current = current;
    char word[255];
    memset(word, 0, 255);
    int index = LmddFuzzySearchIndex(m_pFuzzy, 0, 255, word);
    if (m_fuzzyTotal < m_pFuzzy->total)
        m_fuzzyTotal = m_pFuzzy->total;
    m_pScrollBar->setMaxValue(m_fuzzyTotal * 2);
    if (m_pFuzzy->end) {
        puts("====leon:fuzzy search end.");
        return;
    }
    if (index == -1)
        return;
    printf("===leon:find next fuzzy match, index = %d\n", index);
    if (m_pWordList->count() >= LIST_ROWS)
        m_pWordList->removeItem(0);
    m_pWordList->insertItem(index, m_pParser->ParseHeadword(word), -1);
    m_pWordList->setSelected(m_pWordList->count() - 1, TRUE);
    d->value++;
    m_bSetting = TRUE;
    m_pScrollBar->setValue(d->value);
    m_bSetting = FALSE;
}

void LmddWordList::setText(const QString &text)
{
    m_pInput->setText(text);
}

void LmddWordList::fuzzySearchBackwardOne()
{
    if (m_pFuzzy == 0)
        return;
    unsigned int current = m_pWordList->ID(m_pWordList->item(0));
    m_pFuzzy->current = current;
    m_pFuzzy->end = FALSE;
    if (current <= m_pFuzzy->first) {
        puts("======fuzzy math first");
        return;
    }
    char word[255];
    memset(word, 0, 255);
    int index = LmddFuzzySearchIndex(m_pFuzzy, 1, 255, word);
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

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void LmddWordList::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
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
            int index = LmddFuzzySearchIndex(m_pFuzzy, 0, 255, word);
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
