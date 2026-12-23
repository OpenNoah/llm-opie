/*
 * neclistwnd.cpp: NECListWnd (see neclistwnd.h), the word list: the input
 * line on top, 8 headwords on the left with a scroll bar over the whole
 * dictionary, the current entry's text on the right. Tapping a headword
 * (or Enter) opens the entry window (NECDetailWnd). An input with a
 * wildcard (* or ?) switches the list to fuzzy search: the rows are the
 * matches, paged through NEC_FuzzySearchIndex.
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
#include "neclistwnd.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#include "necdetailwnd.h"
#include "necmainwnd.h"
#include "dictengine.h"
#include "dictdataparser.h"
#include "dictsetup.h"
#include "dictquery.h"

/* TRUE while the selected row is a real match of the input (or was chosen
   by the user); Enter with FALSE looks in the second dictionary, then
   offers to search all dictionaries. */
static bool s_bWordFound = TRUE;

/* The rows of the word list. */
#ifdef NOAH_HOST_RESIZE
#define NEC_ROWS (rows())
#else
#define NEC_ROWS 8
#endif

int NECListWnd::GetButtonWidth(WindowDecorationInterface::Button b)
{
    static const int widths[] = { 40, 40, 47 };
    return widths[(unsigned int)(b - WindowDecorationInterface::ExtraA) % 3];
}

/* The entry window's clicked(): back to the input line. */
void NECListWnd::captureFocus()
{
    m_pInput->setFocus();
    m_pWordList->clearFocus();
    show();
}

NECListWnd::~NECListWnd()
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

void NECListWnd::closeEvent(QCloseEvent *e)
{
    NEC_DictFinal_Add();
    QWidget::closeEvent(e);
}

void NECListWnd::setText(const QString &text)
{
    m_pInput->setText(text);
}

/* Enter without a match: the second dictionary (NecBu.bin), else offer
   诺亚词霸. */
void NECListWnd::procEnterFound()
{
    int index = -1;
    if (m_bAddDict)
        index = NEC_GetEntryIndexByHeadword_Add(
            QTextCodec::codecForName("gbk")->fromUnicode(m_pInput->text()).data(), 0);
    if (index == -1) {
        if (QMessageBox::information(this, tr("本词典未找到该词"), tr("进入诺亚词霸查询?"),
                                     QMessageBox::Yes, QMessageBox::No, 0) == QMessageBox::Yes) {
            QString text = m_pInput->text();
            if (DictQueryClient::Query(text, DICT_SOUCI))
                puts("====leon====Search all failed.====");
        }
    } else {
        g_isAddEngineFlag = TRUE;
        m_pWordList->setFocus();
        m_pInput->clearFocus();
        Global::hideInputMethod();
        if (m_pDetail)
            delete m_pDetail;
        m_pDetail = new NECDetailWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
        m_pDetail->m_index = index + 1;
        m_pDetail->m_savedIndex = index + 1;
        m_pDetail->initTextView();
        m_pDetail->show();
    }
}

void NECListWnd::fuzzySearchForewardOne()
{
    if (m_pFuzzy == 0) {
        puts("====WARNING:no fuzzy search context");
        return;
    }
    unsigned int current = m_pWordList->ID(m_pWordList->item(NEC_ROWS - 1));
    m_pFuzzy->end = FALSE;
    m_pFuzzy->current = current;
    char word[255];
    memset(word, 0, 255);
    int index = NEC_FuzzySearchIndex(m_pFuzzy, 0, 255, word);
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
    if (m_pWordList->count() >= NEC_ROWS)
        m_pWordList->removeItem(0);
    m_pWordList->insertItem(index, m_pParser->ParseHeadword(word), -1);
    m_pWordList->setSelected(m_pWordList->count() - 1, TRUE);
    d->value++;
    m_bSetting = TRUE;
    m_pScrollBar->setValue(d->value);
    m_bSetting = FALSE;
}

void NECListWnd::fuzzySearchBackwardOne()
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
    int index = NEC_FuzzySearchIndex(m_pFuzzy, 1, 255, word);
    if (index == -1)
        return;
    if (m_pWordList->count() >= NEC_ROWS)
        m_pWordList->removeItem(m_pWordList->count() - 1);
    m_pWordList->insertItem(index, m_pParser->ParseHeadword(word), 0);
    m_pWordList->setSelected(0, TRUE);
    d->value--;
    m_bSetting = TRUE;
    m_pScrollBar->setValue(d->value);
    m_bSetting = FALSE;
}

void NECListWnd::fuzzySearchForewardPage()
{
    if (m_pWordList->count() < NEC_ROWS)
        return;
    if (m_pFuzzy == 0) {
        printf("%s, no search context\n", __PRETTY_FUNCTION__);
        return;
    }
    unsigned int current = m_pWordList->ID(m_pWordList->item(NEC_ROWS - 1));
    m_pFuzzy->end = FALSE;
    m_pFuzzy->current = current;
    char word[255];
    for (int i = 0; i < NEC_ROWS; i++) {
        memset(word, 0, 255);
        int index = NEC_FuzzySearchIndex(m_pFuzzy, 0, 255, word);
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
            d->value += NEC_ROWS;
        }
        if (index != -1)
            m_pWordList->insertItem(index, m_pParser->ParseHeadword(word), -1);
    }
    m_bSetting = TRUE;
    m_pScrollBar->setMaxValue(d->max);
    m_pScrollBar->setValue(d->value);
    m_bSetting = FALSE;
}

void NECListWnd::fuzzySearchBackwardPage()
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
    for (int i = 0; i < NEC_ROWS; i++) {
        memset(word, 0, 255);
        int index = NEC_FuzzySearchIndex(m_pFuzzy, 1, 255, word);
        if (index == -1)
            break;
        if (m_pWordList->count() >= NEC_ROWS) {
            m_pWordList->removeItem(m_pWordList->count() - 1);
            d->value--;
        }
        m_pWordList->insertItem(index, m_pParser->ParseHeadword(word), 0);
    }
    m_bSetting = TRUE;
    m_pScrollBar->setValue(d->value);
    m_bSetting = FALSE;
}

void NECListWnd::fuzzySearchScroll(int value)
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

void NECListWnd::procNotFound()
{
    d->timer->stop();
    NMMessageDialog::information(this, tr("no word found"), 800, 192, 56);
}

/* Fills the list from the input: the entry whose headword the input is
   (Latin input), or the dictionary's start (entry 1). The first row is
   selected when its headword starts with the input. */
void NECListWnd::initWordList()
{
    char word[80];
    memset(word, 0, 80);
    if ("" != m_pInput->text()) {
        if (m_pInput->text()[0].latin1())
            m_index = NEC_GetEntryIndexByHeadword(
                QTextCodec::codecForName("gbk")->fromUnicode(m_pInput->text()).data(), 1);
        else
            m_index = 1;
    } else {
        m_index = 1;
    }
    unsigned int index = m_index;
    for (int i = 0; i < NEC_ROWS; i++) {
        if (NEC_GetHeadwordByIndex(index, 80, word)) {
            QString hw = m_pParser->ParseHeadword(word);
            m_pWordList->insertItem(index, hw, -1);
            memset(word, 0, 80);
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

/* The scroll bar moved: refill the 8 rows from entry value. */
void NECListWnd::procValueChanged(int value)
{
    if (m_bSetting)
        return;
    if (m_bFuzzy) {
        fuzzySearchScroll(value);
        return;
    }
    short count;
    char word[80];
    if (value + (unsigned int)NEC_ROWS > m_count) {
        count = m_count - value + 1;
        m_pWordList->clear();
        memset(word, 0, 80);
    } else {
        m_pWordList->clear();
        memset(word, 0, 80);
        count = NEC_ROWS;
    }
    for (short i = 0; i < count; i++) {
        NEC_GetHeadwordByIndex(value + i, 80, word);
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

void NECListWnd::ButtonClicked(WindowDecorationInterface::Button b)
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
        /* never deleted (vendor) */
        (new SetupDialog(this, "Settings", TRUE))->exec(FALSE);
        break;
    }
}

QImage NECListWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

QString NECListWnd::GetButtonTip(WindowDecorationInterface::Button b)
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

/* The entry text of the selected row in the preview. */
void NECListWnd::initTextView()
{
    char *buf = (char *)malloc(3853);
    int row = m_pWordList->currentItem() == -1 ? 0 : m_pWordList->currentItem();
    if (NEC_GetEntryByIndex(m_pWordList->ID(m_pWordList->item(row)), buf)) {
        QString text = m_pParser->Parse(buf);
        m_pTextView->setText(text);
        free(buf);
    } else {
        free(buf);
        qDebug("*****GetEntryIndexByHeadword fail*******\n");
    }
    m_bTextReady = TRUE;
}

bool NECListWnd::event(QEvent *e)
{
#ifdef NOAH_HOST_RESIZE
    if (e->type() == QEvent::Resize) {
        const bool r = NMQWidget::event(e);     /* NoahPage places the views */
        fitRows();
        return r;
    }
#endif
    if (e->type() == QEvent::WindowActivate) {
        if (g_isListWndFlag && isVisible()) {
            m_pInput->setFocus();
            Global::showInputMethod();
        }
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
                    if (m_pDetail)
                        delete m_pDetail;
                    m_pDetail = new NECDetailWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
                    m_pDetail->m_index = m_pWordList->ID(m_pWordList->item(m_row));
                    m_pDetail->m_savedIndex = m_pWordList->ID(m_pWordList->item(m_row));
                    m_pDetail->initTextView();
                    m_pDetail->show();
                } else {
                    if (m_pDetail)
                        delete m_pDetail;
                    m_pDetail = new NECDetailWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
                    m_pDetail->m_index = m_index - m_row + m_pWordList->currentItem();
                    m_pDetail->m_savedIndex = m_index - m_row + m_pWordList->currentItem();
                    m_pDetail->initTextView();
                    m_pDetail->show();
                }
                initTextView();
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
            } else if (m_index == 1) {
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
                if (m_row == NEC_ROWS - 1) {
                    fuzzySearchForewardOne();
                } else {
                    m_row++;
                    m_pWordList->setSelected(m_row, TRUE);
                }
                initTextView();
            } else {
                if (m_pInput->hasFocus() && m_index == 1) {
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
                    if (m_row == NEC_ROWS - 1) {
                        m_index++;
                        initTextView();
                        m_pScrollBar->setValue(m_index - (NEC_ROWS - 1));
                        m_pWordList->setSelected(m_row, TRUE);
                    } else {
                        m_index++;
                        m_pWordList->setSelected(m_row + 1, TRUE);
                        initTextView();
                        m_row = m_pWordList->currentItem();
                    }
                }
                m_pInput->clearFocus();
                setFocusProxy(m_pWordList);
                Global::hideInputMethod();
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
                if (m_index - m_pWordList->currentItem() < NEC_ROWS + 1) {
                    if (m_index - m_pWordList->currentItem() == 1) {
                        m_index = 1;
                        m_row = 0;
                        m_pInput->setFocus();
                        m_pWordList->clearFocus();
                        Global::showInputMethod();
                    } else if (m_index - m_pWordList->currentItem() < NEC_ROWS) {
                        m_index = m_pWordList->currentItem() + 1;
                    }
                } else {
                    m_index -= NEC_ROWS;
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
                if ((unsigned int)m_row >= m_pWordList->count() && m_pWordList->count() < NEC_ROWS)
                    m_row = m_pWordList->count() - 1;
                if (m_row == -1)
                    m_row = 0;
                m_pWordList->setSelected(m_row, TRUE);
                initTextView();
            } else {
                if (m_index <= m_count - NEC_ROWS) {
                    m_index += NEC_ROWS;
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
        }
    }
    return NMQWidget::event(e);
}

void NECListWnd::inputChanged(const QString &text)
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

void NECListWnd::procWordListClicked(QListBoxItem *item)
{
    s_bWordFound = TRUE;
    Global::hideInputMethod();
    if (item == 0 || m_pWordList->index(item) == -1)
        return;
    m_pWordList->setSelected(m_pWordList->currentItem(), TRUE);
    m_row = m_pWordList->currentItem();
    m_index = m_pWordList->ID(m_pWordList->item(m_row));
    initTextView();
    if (m_pDetail)
        delete m_pDetail;
    m_pDetail = new NECDetailWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pDetail->m_index = m_index;
    m_pDetail->m_savedIndex = m_index;
    m_pDetail->initTextView();
    m_pDetail->show();
}

void NECListWnd::procNextWord()
{
    if (m_bFuzzy) {
        if (m_row == NEC_ROWS - 1) {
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
    if (m_index + NEC_ROWS < m_count) {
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

/* The scroll bar's up arrow. Outside fuzzy mode a step waits for the
   preview of the previous one (m_bTextReady). */
void NECListWnd::procPrevWord()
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
    if (m_index == 1)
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
        m_index--;
        m_pScrollBar->setValue(m_index - m_row);
        m_pWordList->setSelected(m_row, TRUE);
    }
}

/* A wildcard input: the first 8 matches; "no word found" after 500 ms
   when there is none. */
void NECListWnd::doFuzzySearch(const QString &text)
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
    for (int i = 0; i < NEC_ROWS; i++) {
        memset(word, 0, 255);
        int index = NEC_FuzzySearchIndex(m_pFuzzy, 0, 255, word);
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

NECListWnd::NECListWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pDetail(0), m_pFuzzy(0), m_bFuzzy(FALSE),
      m_bSetting(FALSE), d(0), m_pParser(0)
{
    d = new NECListWndPrivate;
    d->max = 0;
    d->value = 0;
    d->timer = new QTimer(this);
    connect(d->timer, SIGNAL(timeout()), this, SLOT(procNotFound()));
    g_isListWndFlag = TRUE;
    m_pParser = ParseFactory::Produce(DICT_NEC);
    m_bTextReady = TRUE;
    m_index = 1;
    m_row = 0;
    m_bAddDict = NEC_DictInit_Add((NEC_opiepath + "/data/" + "NecBu.bin").ascii());
    setCaption(tr("Newec"));
    m_count = NEC_GetEntryCount();
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);

    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setFocus();
    m_pInput->setDefInputMethods(23, NEC_g_inputmethod);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(tr("输入"));
    m_pInput->setMaxLength(60);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(inputChanged( const QString & )));
    setFocusProxy(m_pInput);

    m_pWordList = new NMListBox(this, 0, 0);
    m_pWordList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pWordList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pWordList->setGeometry(0, 30, 160, 183);
    m_pWordList->setFrameStyle(QFrame::NoFrame);
    connect(m_pWordList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procWordListClicked(QListBoxItem *)));
    d->eater = new NECWordListKeyEater(this);
    m_pWordList->installEventFilter(d->eater);

    m_pScrollBar = new QScrollBar(this, 0);
    m_pScrollBar->setGeometry(145, 30, 15, 183);
    m_pScrollBar->setTracking(TRUE);
    m_pScrollBar->setMinValue(1);
    m_pScrollBar->setMaxValue(m_count);
    m_pScrollBar->setLineStep(0);
    m_pScrollBar->setPageStep(8);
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
#ifdef NOAH_HOST_RESIZE
    NoahPage *page = new NoahPage(this);
    page->add(m_pInput, 0, 0, NoahPage::End, 30);
    page->add(m_pWordList, 0, 30, NoahPage::Mid, NoahPage::End - 1);
    page->add(m_pScrollBar, NoahPage::Mid - 15, 30, NoahPage::Mid, NoahPage::End - 1);
    page->add(m_pTextView, NoahPage::Mid, 30, NoahPage::End, NoahPage::End - 1);
#endif
}

#ifdef NOAH_HOST_RESIZE
/* The rows that fit the word list, 8 at the vendor's 183 pixels. */
int NECListWnd::rows() const
{
    static int h = 21;
    if (m_pWordList->count() && m_pWordList->itemHeight(0) > 0)
        h = m_pWordList->itemHeight(0);
    return QMAX((m_pWordList->height() - 15) / h, 1);
}

/* The window's size changed (after NoahPage placed the views): the list
   gets as many rows as fit, with the selected word among them. */
void NECListWnd::fitRows()
{
    m_pTextView->setFrameRect(QRect(5, 0, m_pTextView->width(), m_pTextView->height()));
    const int n = rows();
    int count = m_pWordList->count();
    m_pScrollBar->setPageStep(n);
    if (count == 0 || count == n)
        return;
    if (m_bFuzzy) {
        if (m_row >= n) {
            for (; m_row >= n; m_row--)
                m_pWordList->removeItem(0);
            m_pWordList->setSelected(m_row, TRUE);
        }
        while ((int)m_pWordList->count() > n)
            m_pWordList->removeItem(m_pWordList->count() - 1);
        while (m_pFuzzy && (int)m_pWordList->count() < n) {
            char word[255];
            memset(word, 0, 255);
            m_pFuzzy->end = FALSE;
            m_pFuzzy->current = m_pWordList->ID(m_pWordList->item(m_pWordList->count() - 1));
            int index = NEC_FuzzySearchIndex(m_pFuzzy, 0, 255, word);
            if (m_pFuzzy->end || index == -1)
                break;
            m_pWordList->insertItem(index, m_pParser->ParseHeadword(word), -1);
        }
        return;
    }
    int first = m_pWordList->ID(m_pWordList->item(0));
    int start = first;
    if (m_row >= n)
        start = first + m_row - n + 1;
    else if (first + n > (int)m_count + 1)
        start = QMAX((int)m_count + 1 - n, 1);
    if (m_row != -1)
        m_row -= start - first;
    procValueChanged(start);
    m_bSetting = TRUE;
    m_pScrollBar->setValue(start);
    m_bSetting = FALSE;
}
#endif
