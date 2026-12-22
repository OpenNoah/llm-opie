/*
 * wordlist.cpp: OXWordList, the word list window (see wordlist.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qpalette.h>
#include <qscrollbar.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "wordlist.h"
#include "display.h"
#include "parser.h"
#include "dictquery.h"
#include "dictengine.h"

/* Looks text up (without surrounding blanks); the list starts at the found
   entry or the nearest one. */
void OXWordList::getDataAndDsp(const QString &text)
{
    unsigned int index = 0;
    int ret = OXSearchWordIndexByEnter(QTextCodec::codecForName("gbk")->fromUnicode(text.stripWhiteSpace()).data(),
                                       1, &index);
    if (ret == 1 || text.isNull() || text.isEmpty())
        m_bNotFound = FALSE;
    else
        m_bNotFound = TRUE;
    displayWordList(index);
    displayWordContent(index);
    m_index = index;
}

void OXWordList::procSliderReleased()
{
    m_index = m_pScrollBar->value();
    if (m_index + m_row >= m_count)
        m_row = 0;
    displayWordList(m_index);
    displayWordContent(m_index + m_row);
    m_pList->setSelected(m_row, TRUE);
}

void OXWordList::procNextLine()
{
    m_pInput->clearFocus();
    Global::hideInputMethod();
    if (m_bNotFound) {
        m_bNotFound = FALSE;
        m_row = 0;
        m_pList->setSelected(0, TRUE);
    } else {
        if (m_index >= m_count - 1)
            return;
        m_index++;
        if (m_index + m_row > m_count - 1)
            m_row--;
        displayWordList(m_index);
    }
    m_pScrollBar->setValue(m_index + m_row);
    m_pList->setSelected(m_row, TRUE);
    displayWordContent(m_index + m_row);
}

void OXWordList::procPrevLine()
{
    if (m_index + m_row == 0) {
        m_pInput->setFocus();
        Global::showInputMethod();
    } else {
        m_pInput->clearFocus();
        Global::hideInputMethod();
    }
    if (m_bNotFound) {
        m_bNotFound = FALSE;
        m_row = 0;
        m_pList->setSelected(0, TRUE);
    } else {
        if (m_index == 0)
            return;
        m_index--;
        displayWordList(m_index);
    }
    m_pScrollBar->setValue(m_index + m_row);
    m_pList->setSelected(m_row, TRUE);
    displayWordContent(m_index + m_row);
}

/* Opens the entry window for row; it is created once and reused. */
void OXWordList::procSelected(int row)
{
    unsigned int index = m_index;
    index += row;
    g_OX_ptGlobalVar->dwWordIndex = index;
    displayWordContent(index);
    if (m_pDisplay == 0)
        m_pDisplay = new OXDisplay(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pDisplay->initData();
    m_pDisplay->showMaximized();
}

void OXWordList::procSelectionChanged()
{
    m_row = m_pList->currentItem();
    displayWordContent(m_index + m_row);
    m_pScrollBar->setValue(m_index + m_row);
}

void OXWordList::prevWord()
{
    m_pInput->clearFocus();
    Global::hideInputMethod();
    if (m_bFuzzy) {
        if (m_row == 0) {
            fuzzySearchBackwardOne();
        } else {
            m_row--;
            m_pList->setSelected(m_row, TRUE);
        }
    } else if (m_bNotFound) {
        m_bNotFound = FALSE;
        m_row = 0;
        m_pList->setSelected(0, TRUE);
    } else {
        if (m_row == 0) {
            if (m_index == 0)
                return;
            m_index--;
            displayWordList(m_index);
        } else {
            m_row--;
        }
    }
    m_pScrollBar->setValue(m_index + m_row);
    m_pList->setSelected(m_row, TRUE);
    displayWordContent(m_index + m_row);
}

void OXWordList::nextWord()
{
    m_pInput->clearFocus();
    Global::hideInputMethod();
    if (m_bFuzzy) {
        if (m_row == 7) {
            fuzzySearchForewardOne();
        } else {
            m_row++;
            m_pList->setSelected(m_row, TRUE);
        }
    } else if (m_bNotFound) {
        m_bNotFound = FALSE;
        m_row = 0;
        m_pList->setSelected(0, TRUE);
    } else {
        if (m_index + m_row >= m_count - 1)
            return;
        if (m_row == 7) {
            m_index++;
            displayWordList(m_index);
        } else {
            m_row++;
        }
    }
    m_pScrollBar->setValue(m_index + m_row);
    m_pList->setSelected(m_row, TRUE);
    displayWordContent(m_index + m_row);
}

void OXWordList::nextPage()
{
    m_bNotFound = FALSE;
    m_pInput->clearFocus();
    Global::hideInputMethod();
    if (m_count - 1 - m_index < 8)
        return;
    if (m_count - 1 - m_index - m_row < 9)
        m_row = 0;
    m_index += 8;
    displayWordList(m_index);
    displayWordContent(m_index + m_row);
    m_pScrollBar->setValue(m_index + m_row);
    m_pList->setSelected(m_row, TRUE);
}

void OXWordList::fuzzySearchForewardPage()
{
    if (m_pList->count() < 8)
        return;
    if (m_pFuzzy == 0) {
        printf("%s, no search context\n", __PRETTY_FUNCTION__);
        return;
    }
    unsigned int current = m_index;
    m_pFuzzy->end = FALSE;
    m_pFuzzy->current = current;
    char word[128];
    for (int i = 0; i < 8; i++) {
        memset(word, 0, sizeof(word));
        int index = OXFuzzySearchIndex(m_pFuzzy, 0, sizeof(word), word);
        m_index = index;
        if (m_fuzzyTotal < m_pFuzzy->total) {
            m_fuzzyTotal = m_pFuzzy->total;
            m_fuzzyMax = m_fuzzyTotal * 2;
        }
        if (m_pFuzzy->end) {
            puts("====leon:fuzzy search end.");
            break;
        }
        if (i == 0) {
            m_pList->clear();
            m_fuzzyValue += 8;
        }
        if (index != -1)
            m_pList->insertItem(index, m_pParser->ParseHeadword(word), -1);
    }
    m_bSetting = TRUE;
    m_pScrollBar->setMaxValue(m_fuzzyMax);
    m_pScrollBar->setValue(m_fuzzyValue);
    m_bSetting = FALSE;
}

void OXWordList::prevPage()
{
    m_bNotFound = FALSE;
    if (m_index >= 8) {
        m_index -= 8;
    } else {
        if (m_index == 0)
            m_row = 0;
        else
            m_index = 0;
    }
    if (m_index + m_row == 0) {
        m_pInput->setFocus();
        Global::showInputMethod();
    } else {
        m_pInput->clearFocus();
        Global::hideInputMethod();
    }
    displayWordList(m_index);
    displayWordContent(m_index + m_row);
    m_pScrollBar->setValue(m_index + m_row);
    m_pList->setSelected(m_row, TRUE);
}

OXWordList::~OXWordList()
{
    puts("~OXWordList");
    if (m_pUnused) {
        delete m_pUnused;
        m_pUnused = 0;
    }
    Global::setInputMethods(0x19);
}

void OXWordList::displayWordContent(unsigned int index)
{
    QString text;
    char *buf = (char *)malloc(0x538c);
    memset(buf, 0, 0x538c);
    OXGetWordContentByIndex(index, buf);
    m_pParser->m_parts = 7;
    text = m_pParser->Parse(buf);
    m_pView->setText(text);
    free(buf);
}

/* The 8 headwords from index on (128 bytes each, GBK).
   Not identical to the vendor code (15 lines, register allocation only):
   the vendor keeps the row counter i in one register (s2) for the offset,
   the entry index and the loop test; ours copies it to a second one
   (andi s0 / move s2,s0) and uses another register for the parser
   result. Same instructions otherwise; the other source forms tried
   (unsigned or ushort n, a named QString, i declared outside, i + index,
   &list[i * 128], ...) were further off. Equivalent under differential
   emulation (emu.py, 300 seeds, 0 mismatching; notes 30). */
void OXWordList::displayWordList(unsigned int index)
{
    char *list = (char *)malloc(0x400);
    memset(list, 0, 0x400);
    int n = OXGetWordListByIndex(index, 8, list, 0x400);
    char *word = (char *)malloc(0x80);
    m_pList->clear();
    for (unsigned short i = 0; i != n; i++) {
        memset(word, 0, 0x80);
        memcpy(word, list + i * 0x80, 0x80);
        m_pList->insertItem(index + i, m_pParser->ParseHeadword(word), -1);
    }
    free(list);
    free(word);
}

void OXWordList::fuzzySearchForewardOne()
{
    if (m_pFuzzy == 0) {
        puts("====WARNING:no fuzzy search context");
        return;
    }
    unsigned int current = m_index;
    m_pFuzzy->end = FALSE;
    m_pFuzzy->current = current;
    char word[128];
    memset(word, 0, sizeof(word));
    int index = OXFuzzySearchIndex(m_pFuzzy, 0, sizeof(word), word);
    m_index = index;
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
    if (m_pList->count() >= 8)
        m_pList->removeItem(0);
    m_pList->insertItem(index, m_pParser->ParseHeadword(word), -1);
    m_pList->setSelected(m_pList->count() - 1, TRUE);
    m_bSetting = TRUE;
    m_fuzzyValue++;
    m_pScrollBar->setValue(m_fuzzyValue);
    m_bSetting = FALSE;
}

void OXWordList::fuzzySearchBackwardOne()
{
    if (m_pFuzzy == 0)
        return;
    unsigned int current = m_index;
    m_pFuzzy->current = current;
    m_pFuzzy->end = FALSE;
    if (current <= m_pFuzzy->first) {
        puts("======fuzzy math first");
        return;
    }
    char word[128];
    memset(word, 0, sizeof(word));
    int index = OXFuzzySearchIndex(m_pFuzzy, 1, sizeof(word), word);
    m_index = index;
    if (index == -1)
        return;
    if (m_pList->count() >= 8)
        m_pList->removeItem(m_pList->count() - 1);
    m_pList->insertItem(index, m_pParser->ParseHeadword(word), -1);
    m_pList->setSelected(0, TRUE);
    m_bSetting = TRUE;
    m_fuzzyValue--;
    m_pScrollBar->setValue(m_fuzzyValue);
    m_bSetting = FALSE;
}

/* Never called (vendor). */
void OXWordList::fuzzySearchScroll(unsigned int value)
{
    if (m_pList == 0)
        return;
    if (value < m_fuzzyMax / 2) {
        if (value > m_fuzzyValue)
            fuzzySearchForewardPage();
        else
            fuzzySearchBackwardPage();
    } else {
        fuzzySearchForewardPage();
    }
}

void OXWordList::procPrevPage()
{
    prevPage();
}

/* The 8 matches before the list (from m_index on, the first row's entry
   once the list is full: m_index is the last match found). */
void OXWordList::fuzzySearchBackwardPage()
{
    if (m_pFuzzy == 0) {
        printf("%s, no search context\n", __PRETTY_FUNCTION__);
        return;
    }
    if (m_pList->count() == 0) {
        puts("no current item found");
        return;
    }
    unsigned int current = m_index;
    m_pFuzzy->current = current;
    m_pFuzzy->end = FALSE;
    if (current > m_pFuzzy->first) {
        char word[128];
        for (int i = 0; i < 8; i++) {
            memset(word, 0, sizeof(word));
            int index = OXFuzzySearchIndex(m_pFuzzy, 1, sizeof(word), word);
            m_index = index;
            if (index == -1)
                break;
            if (m_pList->count() >= 8) {
                m_pList->removeItem(m_pList->count() - 1);
                m_fuzzyValue--;
            }
            m_pList->insertItem(index, m_pParser->ParseHeadword(word), -1);
        }
        m_bSetting = TRUE;
        m_pScrollBar->setValue(m_fuzzyValue);
        m_bSetting = FALSE;
    }
}

/* The first 8 matches of text. m_index is the first match only while the
   first one is looked for, then 0 (vendor). */
void OXWordList::doFuzzySearch(const QString &text)
{
    if (m_pFuzzy) {
        FuzzySearchFinal(m_pFuzzy);
        free(m_pFuzzy);
        m_pFuzzy = 0;
    }
    m_pFuzzy = (FuzzySearchContext *)malloc(sizeof(FuzzySearchContext));
    memset(m_pFuzzy, 0, sizeof(FuzzySearchContext));
    FuzzySearchInit(text.ascii(), m_pFuzzy);
    m_pList->clear();
    char word[128];
    for (int i = 0; i < 8; i++) {
        memset(word, 0, sizeof(word));
        int index = OXFuzzySearchIndex(m_pFuzzy, 0, sizeof(word), word);
        if (i == 0)
            m_index = index;
        else
            m_index = 0;
        printf("index ===========%d\n", index);
        if (index == -1)
            break;
        QString hw = m_pParser->ParseHeadword(word);
        m_pList->insertItem(index, hw, -1);
    }
    m_fuzzyTotal = m_pFuzzy->total;
    m_fuzzyMax = m_fuzzyTotal * 2;
    m_fuzzyValue = 1;
    m_bSetting = TRUE;
    m_pScrollBar->setMaxValue(m_fuzzyMax);
    m_bSetting = FALSE;
    if (m_pList->count() == 0)
        m_pView->setText(QString(""));
    else
        displayWordContent(m_index);
}

void OXWordList::procNextPage()
{
    nextPage();
}

void OXWordList::procPressed(QListBoxItem *item)
{
    if (item == 0)
        return;
    m_bNotFound = FALSE;
    m_row = m_pList->index(item);
    m_pList->setSelected(m_row, TRUE);
    procSelected(m_row);
}

/* Does the headword start with the input? The headword is compared in the
   engine's form (OXConvertString), over strlen(input) truncated to short.
   The result type is int (a BOOL; the return type is not in the mangled
   name): the callers normalise it (sltu) where it is kept, as the vendor's
   do. */
int OXWordList::IsSubString(QString input, QString headword)
{
    char in[256];
    char conv[256];
    char hw[256];
    memset(in, 0, sizeof(in));
    memset(conv, 0, sizeof(conv));
    memset(hw, 0, sizeof(hw));
    strcpy(in, QTextCodec::codecForName("gbk")->fromUnicode(input).data());
    strcpy(hw, QTextCodec::codecForName("gbk")->fromUnicode(headword).data());
    OXConvertString(conv, hw);
    short len = strlen(in);
    return strncmp(in, conv, len) == 0;
}

/* Scrolling within the shown page changes nothing. */
void OXWordList::procValueChanged(int value)
{
    if ((unsigned int)value < m_index + 8 && m_index <= (unsigned int)value)
        return;
    if ((unsigned int)(value + m_row) >= m_count)
        m_row = 0;
    m_index = value;
    procSliderReleased();
}

void OXWordList::closeEvent(QCloseEvent *e)
{
    Global::setInputMethods(0x19);
    puts("closeEvent");
    QWidget::closeEvent(e);
}

bool OXWordList::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Enter:
            {
            bool found = TRUE;
            if (m_bNotFound)
                found = IsSubString(m_pInput->text(), m_pList->text(0));
            if (!found) {
                m_pInput->clearFocus();
                Global::hideInputMethod();
                if (QMessageBox::information(this, QObject::tr("word not found"), QObject::tr("search all?"),
                                             QMessageBox::Yes, QMessageBox::No) == QMessageBox::Yes) {
                    QString word = m_pInput->text();
                    DictQueryClient::Query(word, DICT_SOUCI);
                }
            } else {
                m_row = m_pList->currentItem();
                procSelected(m_row);
            }
            }
            break;
        case Key_Up:
            prevWord();
            break;
        case Key_Down:
            nextWord();
            break;
        }
    } else if (e->type() == QEvent::WindowActivate) {
        QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    }
    return NMQWidget::event(e);
}

/* A '*' or '?' in the input starts a fuzzy search; otherwise the input is
   looked up. */
void OXWordList::procTextChanged(const QString &text)
{
    if (!text.isEmpty() && (text.find('*') != -1 || text.find('?') != -1)) {
        m_bFuzzy = TRUE;
        puts("set fuzzysearch flag ===true");
        if (m_bFuzzy) {
            m_row = -1;
            puts("begin do fuzzysearch ");
            doFuzzySearch(text);
            return;
        }
    } else {
        if (m_bFuzzy) {
            if (m_pFuzzy) {
                FuzzySearchFinal(m_pFuzzy);
                free(m_pFuzzy);
                m_pFuzzy = 0;
            }
            m_pList->clear();
            m_bSetting = TRUE;
            m_pScrollBar->setMaxValue(m_count - 1);
            m_bSetting = FALSE;
        }
        m_bFuzzy = FALSE;
    }
    getDataAndDsp(text);
    m_row = 0;
    if (!m_bNotFound || IsSubString(text, m_pList->text(0)))
        m_pList->setSelected(m_row, TRUE);
    m_pScrollBar->setValue(m_index);
}

OXWordList::OXWordList(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    m_fuzzyMax = 0;
    m_fuzzyValue = 0;
    m_count = g_OX_ptGlobalVar->dwWordCount;
    m_pUnused = 0;
    m_pFuzzy = 0;
    m_bFuzzy = FALSE;
    m_bSetting = FALSE;
    setCaption(QObject::tr("oxford"));
    setFixedSize(320, 214);
    QString family("noah");
    QFont font(family, 16, QFont::Normal, FALSE);
    setFont(font);
    m_bUnused1 = TRUE;
    m_bUnused2 = FALSE;
    m_bNotFound = FALSE;
    g_OX_ptGlobalVar->dwWordIndex = 0;
    m_pDisplay = 0;
    m_row = 0;
    /* never used (vendor) */
    QPalette pal;
    QColorGroup cg;

    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(tr("输入"));
    m_pInput->setMaxLength(30);
    m_pInput->setDefInputMethods(0x15, 1);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(procTextChanged( const QString & )));
    setFocusProxy(m_pInput);
    m_pParser = new OXParser(QString(" "), 12);

    m_pList = new NMListBox(this, 0, 0);
    m_pList->setGeometry(0, 30, 145, 184);
    m_pList->setFrameStyle(QFrame::NoFrame);
    m_pList->setCurrentItem(0);
    m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setFrameRect(QRect(3, 0, m_pList->width(), m_pList->height()));
    connect(m_pList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procPressed(QListBoxItem *)));

    m_pScrollBar = new QScrollBar(this, 0);
    m_pScrollBar->setGeometry(145, 30, 15, 184);
    m_pScrollBar->setTracking(TRUE);
    m_pScrollBar->setMinValue(0);
    m_pScrollBar->setMaxValue(m_count - 1);
    m_pScrollBar->setLineStep(1);
    m_pScrollBar->setPageStep(8);
    connect(m_pScrollBar, SIGNAL(sliderReleased()), this, SLOT(procSliderReleased()));
    connect(m_pScrollBar, SIGNAL(nextLine()), this, SLOT(procNextLine()));
    connect(m_pScrollBar, SIGNAL(prevLine()), this, SLOT(procPrevLine()));
    connect(m_pScrollBar, SIGNAL(nextPage()), this, SLOT(procNextPage()));
    connect(m_pScrollBar, SIGNAL(prevPage()), this, SLOT(procPrevPage()));

    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(160, 30, 160, 184);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setFrameRect(QRect(3, 0, m_pView->width(), m_pView->height()));
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->viewport()->setEnabled(FALSE);

    getDataAndDsp(g_OX_ptGlobalVar->enter);
    bool found = TRUE;
    if (m_bNotFound)
        found = IsSubString(g_OX_ptGlobalVar->enter, m_pList->text(0));
    if (found)
        m_pList->setSelected(m_row, TRUE);
    m_pScrollBar->setValue(m_index);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    m_pInput->setFocus();
    SetCustomButtons(3);
    move(-1, -1);
    show();
}
