/*
 * gradelistwnd.cpp: GRADEListWnd (see gradelistwnd.h), the word list of one
 * level: the input line on top, 8 headwords on the left with a scroll bar
 * over the level's entries (0 .. m_max), the current entry's text on the
 * right. Tapping a headword (or Enter) opens the entry window
 * (GRADEDetailWnd). An input with a wildcard (* or ?) switches the list to
 * fuzzy search: the rows are the matches, paged through
 * GRADE_FuzzySearchIndex.
 *
 * Reconstructed from the vendor binary. The definition order is the
 * search result (notes 26) closest to the vendor's address order (41 of
 * 45 functions in order); it is not the address order itself.
 * Unlike newecdic, the vendor asks ParseFactory::Produce for the parser
 * at every use (never deleted).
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
#include "gradelistwnd.h"
#include "gradedetailwnd.h"
#include "dictengine.h"
#include "dictdataparser.h"
#include "dictsetup.h"
#include "dictquery.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#define LIST_ROWS noahListRows(m_pWordList)
#else
#define LIST_ROWS 8             /* the rows of the word list */
#endif

/* TRUE while the selected row is a real match of the input (or was chosen
   by the user); Enter with FALSE offers to search all dictionaries. */
static bool s_bWordFound = TRUE;

int GRADEListWnd::GetButtonWidth(WindowDecorationInterface::Button b)
{
    static const int widths[] = { 40, 40, 47 };
    return widths[(unsigned int)(b - WindowDecorationInterface::ExtraA) % 3];
}

/* The entry window's way back to the input line. */
void GRADEListWnd::captureFocus()
{
    m_pInput->setFocus();
    m_pWordList->clearFocus();
    show();
}

GRADEListWnd::~GRADEListWnd()
{
    if (m_pBuf) {
        free(m_pBuf);
        m_pBuf = 0;
    }
    if (m_pFuzzy) {
        FuzzySearchFinal(m_pFuzzy);
        if (m_pFuzzy) {
            free(m_pFuzzy);
            m_pFuzzy = 0;
        }
    }
}

void GRADEListWnd::fuzzySearchForewardPage()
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
    char word[128];
    for (int i = 0; i < LIST_ROWS; i++) {
        memset(word, 0, 128);
        int index = GRADE_FuzzySearchIndex(g_tGrade.grade, m_pFuzzy, 0, 128, word);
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
            m_pWordList->insertItem(index, ParseFactory::Produce(DICT_GRADE)->ParseHeadword(word), -1);
    }
    m_bSetting = TRUE;
    m_pScrollBar->setMaxValue(d->max);
    m_pScrollBar->setValue(d->value);
    m_bSetting = FALSE;
}

void GRADEListWnd::fuzzySearchBackwardPage()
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
    if (m_pFuzzy->current > m_pFuzzy->first) {
        char word[128];
        for (int i = 0; i < LIST_ROWS; i++) {
            memset(word, 0, 128);
            int index = GRADE_FuzzySearchIndex(g_tGrade.grade, m_pFuzzy, 1, 128, word);
            if (index == -1)
                break;
            if (m_pWordList->count() >= LIST_ROWS) {
                m_pWordList->removeItem(m_pWordList->count() - 1);
                d->value--;
            }
            m_pWordList->insertItem(index, ParseFactory::Produce(DICT_GRADE)->ParseHeadword(word), 0);
        }
        m_bSetting = TRUE;
        m_pScrollBar->setValue(d->value);
        m_bSetting = FALSE;
    }
}

/* The scroll bar moved: refill the 8 rows from entry value. */
void GRADEListWnd::procValueChanged(int value)
{
    if (m_bSetting) {
        m_bTextReady = TRUE;
        return;
    }
    if (m_bFuzzy) {
        m_bTextReady = TRUE;
        fuzzySearchScroll(value);
        return;
    }
    short count;
    char word[128];
    if (value + (unsigned int)LIST_ROWS > m_max) {
        count = m_max - value + 1;
        m_pWordList->clear();
        memset(word, 0, 128);
    } else {
        m_pWordList->clear();
        memset(word, 0, 128);
        count = LIST_ROWS;
    }
    for (short i = 0; i < count; i++) {
        memset(word, 0, 128);
        GRADE_GetHeadwordByIndex(g_tGrade.grade, value + i, 128, word);
        QString hw = ParseFactory::Produce(DICT_GRADE)->ParseHeadword(word);
        m_pWordList->insertItem(value + i, hw, -1);
    }
    if (count < m_row) {
        m_row = 0;
        m_pWordList->setSelected(0, s_bWordFound);
        m_index = value;
    } else {
        m_pWordList->setSelected(m_row, s_bWordFound);
        m_index = value + m_row;
    }
    initTextView();
    m_bTextReady = TRUE;
    if (m_pScrollBar)
        m_pScrollBar->setValue(value);
}

/* Down. */
void GRADEListWnd::procNextWord()
{
    m_bTextReady = TRUE;
    m_b0fb = TRUE;
    if (m_bFuzzy) {
        Global::hideInputMethod();
        if (m_row == -1) {
            m_row = 0;
            m_pWordList->setSelected(0, TRUE);
            initTextView();
            return;
        }
        if (m_row == (LIST_ROWS - 1)) {
            fuzzySearchForewardOne();
        } else {
            if ((unsigned int)m_row >= m_pWordList->count() - 1)
                return;
            m_row++;
            m_pWordList->setSelected(m_row, TRUE);
        }
        initTextView();
        return;
    }
    if (m_pInput->hasFocus() && m_row == -1) {
        m_row = 0;
        m_pWordList->setSelected(0, TRUE);
        initTextView();
    } else {
        if (m_index >= m_max)
            return;
        if (m_row == (LIST_ROWS - 1)) {
            if (m_bTextReady) {
                m_index++;
                m_bTextReady = FALSE;
                initTextView();
                m_pScrollBar->setValue(m_index - m_row);
                m_pWordList->setSelected(m_row, TRUE);
            }
        } else {
            m_index++;
            m_row++;
            m_pWordList->setSelected(m_row, TRUE);
            initTextView();
        }
    }
    m_pInput->clearFocus();
    setFocusProxy(m_pWordList);
    Global::hideInputMethod();
}

void GRADEListWnd::inputChanged(const QString &text)
{
    if (text.length() != 0 && (text.find('*', 0, TRUE) != -1 || text.find('?', 0, TRUE) != -1)) {
        m_bFuzzy = TRUE;
        m_row = -1;
        m_pWordList->clear();
        doFuzzySearch(text);
        return;
    }
    if (m_bFuzzy) {
        m_pWordList->clear();
        m_bSetting = TRUE;
        m_pScrollBar->setMaxValue(m_max);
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

void GRADEListWnd::procWordListClicked(QListBoxItem *item)
{
    s_bWordFound = TRUE;
    Global::hideInputMethod();
    if (m_pWordList->index(item) == -1)
        return;
    m_pWordList->setSelected(m_pWordList->currentItem(), TRUE);
    m_row = m_pWordList->currentItem();
    m_index = m_pWordList->ID(m_pWordList->item(m_row));
    printf("dwSortIndex ===%d \n", m_index);
    initTextView();
    if (m_pDetail == 0)
        m_pDetail = new GRADEDetailWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pDetail->m_index = m_index;
    m_pDetail->initTextView();
    m_pDetail->show();
}

void GRADEListWnd::fuzzySearchBackwardOne()
{
    if (m_pFuzzy == 0)
        return;
    unsigned int current = m_pWordList->ID(m_pWordList->item(0));
    m_pFuzzy->current = current;
    m_pFuzzy->end = FALSE;
    if (m_pFuzzy->current <= m_pFuzzy->first) {
        puts("======fuzzy math first");
        return;
    }
    char word[128];
    memset(word, 0, 128);
    int index = GRADE_FuzzySearchIndex(g_tGrade.grade, m_pFuzzy, 1, 128, word);
    if (index == -1)
        return;
    if (m_pWordList->count() >= LIST_ROWS)
        m_pWordList->removeItem(m_pWordList->count() - 1);
    m_pWordList->insertItem(index, ParseFactory::Produce(DICT_GRADE)->ParseHeadword(word), 0);
    m_pWordList->setSelected(0, TRUE);
    d->value--;
    m_bSetting = TRUE;
    m_pScrollBar->setValue(d->value);
    m_bSetting = FALSE;
}

/* Vendor quirk, kept: the message prints m_index, not the match. */
void GRADEListWnd::fuzzySearchForewardOne()
{
    if (m_pFuzzy == 0) {
        puts("====WARNING:no fuzzy search context");
        return;
    }
    unsigned int current = m_pWordList->ID(m_pWordList->item(LIST_ROWS - 1));
    m_pFuzzy->end = FALSE;
    m_pFuzzy->current = current;
    char word[128];
    memset(word, 0, 128);
    int index = GRADE_FuzzySearchIndex(g_tGrade.grade, m_pFuzzy, 0, 128, word);
    if (m_fuzzyTotal < m_pFuzzy->total)
        m_fuzzyTotal = m_pFuzzy->total;
    m_pScrollBar->setMaxValue(m_fuzzyTotal * 2);
    if (m_pFuzzy->end) {
        puts("====leon:fuzzy search end.");
        return;
    }
    if (index == -1)
        return;
    printf("===leon:find next fuzzy match, index = %d\n", m_index);
    if (m_pWordList->count() >= LIST_ROWS)
        m_pWordList->removeItem(0);
    QString hw = ParseFactory::Produce(DICT_GRADE)->ParseHeadword(word);
    m_pWordList->insertItem(index, hw, -1);
    m_pWordList->setSelected(m_pWordList->count() - 1, TRUE);
    d->value++;
    m_bSetting = TRUE;
    m_pScrollBar->setValue(d->value);
    m_bSetting = FALSE;
}

/* A wildcard input: the first 8 matches; "no word found" after 500 ms
   when there is none. */
void GRADEListWnd::doFuzzySearch(const QString &text)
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
    char word[128];
    for (int i = 0; i < LIST_ROWS; i++) {
        memset(word, 0, 128);
        int index = GRADE_FuzzySearchIndex(g_tGrade.grade, m_pFuzzy, 0, 128, word);
        if (index == -1)
            break;
        QString hw = ParseFactory::Produce(DICT_GRADE)->ParseHeadword(word);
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

QImage GRADEListWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

void GRADEListWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    m_pInput->setFocus();
    m_pWordList->clearFocus();
    Global::hideInputMethod();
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

QString GRADEListWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("Setting");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("History Record");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("New word");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

GRADEListWnd::GRADEListWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pDetail(0), m_pFuzzy(0), m_bFuzzy(FALSE),
      m_bSetting(FALSE), d(0), m_pBuf(0)
{
    m_pBuf = (char *)malloc(766);
    m_bTextReady = TRUE;
    m_b0fb = TRUE;
    d = new GRADEListWndPrivate;
    d->max = 0;
    d->value = 0;
    d->timer = new QTimer(this);
    connect(d->timer, SIGNAL(timeout()), this, SLOT(procNotFound()));
    m_row = 0;
    m_index = 0;
    setCaption(g_tGrade.caption);
    m_max = GRADE_GetEntryCount(g_tGrade.grade) - 1;
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 220);

    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setDefInputMethods(23, g_tGrade.inputMethod);
    m_pInput->setGeometry(0, 0, 248, 30);
    m_pInput->setLabelText(tr("输入"));
    m_pInput->setMaxLength(30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(inputChanged( const QString & )));
    setFocusProxy(m_pInput);

    m_pWordList = new NMListBox(this, 0, 0);
    m_pWordList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pWordList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pWordList->setGeometry(0, 30, 160, 185);
    m_pWordList->setFrameStyle(QFrame::NoFrame);
    connect(m_pWordList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procWordListClicked(QListBoxItem *)));

    m_pScrollBar = new QScrollBar(this, 0);
    m_pScrollBar->setGeometry(145, 30, 15, 183);
    m_pScrollBar->setTracking(TRUE);
    m_pScrollBar->setMinValue(0);
    m_pScrollBar->setMaxValue(m_max);
    m_pScrollBar->setLineStep(0);
    m_pScrollBar->setPageStep(LIST_ROWS);
    connect(m_pScrollBar, SIGNAL(valueChanged(int)), this, SLOT(procValueChanged(int)));
    connect(m_pScrollBar, SIGNAL(nextLine()), this, SLOT(procNextLine()));
    connect(m_pScrollBar, SIGNAL(prevLine()), this, SLOT(procPrevLine()));

    m_pTextView = new NMQTextView(this, 0);
    m_pTextView->setGeometry(160, 30, 160, 185);
    m_pTextView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pTextView->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pTextView->setFrameStyle(QFrame::NoFrame);
    m_pTextView->setTextFormat(Qt::RichText);
    m_pTextView->viewport()->setEnabled(FALSE);
    m_pTextView->setFrameRect(QRect(5, 0, m_pTextView->width(), m_pTextView->height()));

    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    SetCustomButtons(3);
}

/* The entry text of the selected row in the preview. */
void GRADEListWnd::initTextView()
{
    memset(m_pBuf, 0, 766);
    int row = m_pWordList->currentItem() == -1 ? 0 : m_pWordList->currentItem();
    unsigned int index = m_pWordList->ID(m_pWordList->item(row));
    if (GRADE_GetEntryByIndex(g_tGrade.grade, index, m_pBuf)) {
        QString text = ParseFactory::Produce(DICT_GRADE)->Parse(m_pBuf);
        m_pTextView->setText(text);
    }
}

/* Up. Outside fuzzy mode a scroll step waits for the preview of the
   previous one (m_bTextReady). */
void GRADEListWnd::procPrevWord()
{
    /* result unused (vendor) */
    m_pWordList->currentItem();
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
        return;
    }
    if (m_row == -1) {
        m_row = 0;
        m_pWordList->setSelected(0, TRUE);
        initTextView();
    } else if (m_row != 0) {
        m_index--;
        m_row--;
        m_pWordList->setSelected(m_row, TRUE);
        initTextView();
    } else if (m_index == 0) {
        m_pInput->setFocus();
        Global::showInputMethod();
    } else if (m_bTextReady) {
        m_bTextReady = FALSE;
        m_index--;
        m_pScrollBar->setValue(m_index);
        m_pWordList->setSelected(m_row, TRUE);
        initTextView();
    }
}

/* The scroll bar's down arrow. Vendor quirk, kept: in fuzzy mode the row
   is compared with m_max (the level's last entry), not with 7. */
void GRADEListWnd::procNextLine()
{
    if (m_bFuzzy) {
        Global::hideInputMethod();
        if ((unsigned int)m_row == m_max) {
            fuzzySearchForewardOne();
        } else {
            if ((unsigned int)m_row >= m_pWordList->count() - 1)
                return;
            m_row++;
            m_pWordList->setSelected(m_row, TRUE);
        }
        initTextView();
    } else {
        if (m_index == m_max)
            return;
        if (m_index + LIST_ROWS < m_max) {
            m_index++;
            initTextView();
            m_pScrollBar->setValue(m_index - m_row);
            m_pWordList->setSelected(m_row, TRUE);
        } else if ((unsigned int)m_row < m_pWordList->count() - 1) {
            m_index++;
            initTextView();
            m_pScrollBar->setValue(m_index - m_row);
            m_pWordList->setSelected(m_row, TRUE);
        } else if (m_row != 0) {
            m_row--;
            m_pScrollBar->setValue(m_index - m_row);
            m_pWordList->setSelected(m_pWordList->count() - 1, TRUE);
        }
    }
}

/* The scroll bar's up arrow. */
void GRADEListWnd::procPrevLine()
{
    if (!m_bFuzzy) {
        if (m_index == 0)
            return;
        if (m_row <= 0) {
            m_index--;
            initTextView();
            m_pScrollBar->setValue(m_index - m_row);
            m_pWordList->setSelected(m_row, TRUE);
        } else {
            m_index--;
            initTextView();
            m_pScrollBar->setValue(m_index - m_row);
            m_row--;
            m_pWordList->setSelected(m_row, TRUE);
        }
        return;
    }
    m_row = m_pWordList->currentItem();
    if (m_row == 0) {
        fuzzySearchBackwardOne();
    } else {
        if (m_row == -1)
            return;
        m_row--;
        m_pWordList->setSelected(m_row, TRUE);
    }
    initTextView();
}

/* Fills the list from the input: the entry whose headword the input is
   (Latin input), or the level's start (entry 0). The first row is
   selected when its headword starts with the input. */
void GRADEListWnd::initWordList()
{
    char word[128];
    memset(word, 0, 128);
    QString text = m_pInput->text();
    if ("" != m_pInput->text()) {
        if (m_pInput->text()[0].latin1()) {
            m_index = GRADE_GetEntryIndexByHeadword(g_tGrade.grade,
                QTextCodec::codecForName("gbk")->fromUnicode(text).data(), 1);
            if (m_index == (unsigned int)-1)
                m_index = 0;
        } else {
            m_index = 0;
        }
    } else {
        m_index = 0;
    }
    unsigned int index = m_index;
    /* unused (vendor) */
    QTextCodec::codecForName("gbk")->fromUnicode(text);
    QString hw("");
    for (int i = 0; i < LIST_ROWS; i++) {
        memset(word, 0, 128);
        if (GRADE_GetHeadwordByIndex(g_tGrade.grade, index, 128, word) != -1) {
            hw = ParseFactory::Produce(DICT_GRADE)->ParseHeadword(word);
            m_pWordList->insertItem(index, hw, -1);
            if (index++ >= m_max)
                break;
        }
    }
    QString first = ParseFactory::Produce(DICT_GRADE)->StripHeadword(m_pWordList->text(0));
    if (first.lower().startsWith(m_pInput->text().lower())) {
        s_bWordFound = TRUE;
        m_pWordList->setSelected(0, TRUE);
    } else {
        s_bWordFound = FALSE;
        m_row = -1;
        m_pWordList->setSelected(0, FALSE);
    }
}

void GRADEListWnd::fuzzySearchScroll(int value)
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

void GRADEListWnd::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);
}

bool GRADEListWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate && isVisible()) {
        m_pInput->setFocus();
        Global::showInputMethod();
    }
    if (e->type() == QEvent::Accel) {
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
                    Global::hideInputMethod();
                    m_row = m_pWordList->currentItem();
                    if (m_pDetail == 0)
                        m_pDetail = new GRADEDetailWnd(this, "gradedic-WordDetail",
                                                       WType_TopLevel | WStyle_Dialog, FALSE);
                    m_pDetail->m_index = m_pWordList->ID(m_pWordList->item(m_row));
                } else {
                    if (m_pDetail == 0)
                        m_pDetail = new GRADEDetailWnd(this, "WordDetail",
                                                       WType_TopLevel | WStyle_Dialog, FALSE);
                    m_row = m_pWordList->currentItem();
                    m_pDetail->m_index = m_pWordList->ID(m_pWordList->item(m_row));
                }
                m_pDetail->initTextView();
                m_pDetail->show();
            } else if (QMessageBox::information(this, tr("word not found"), tr("enter into UDStech?"),
                                                QMessageBox::Yes, QMessageBox::No, 0) == QMessageBox::Yes) {
                m_pInput->clearFocus();
                Global::hideInputMethod();
                QString text = m_pInput->text();
                if (DictQueryClient::Query(text, DICT_SOUCI))
                    puts("====leon====Search all failed.====");
            }
            break;
        case Key_Up:
            s_bWordFound = TRUE;
            procPrevWord();
            break;
        case Key_Down:
            s_bWordFound = TRUE;
            procNextWord();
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
                m_index = m_pScrollBar->value();
                if (m_index == 0) {
                    m_row = 0;
                    m_pInput->setFocus();
                    m_pWordList->clearFocus();
                    Global::showInputMethod();
                } else if (m_index >= LIST_ROWS) {
                    m_index -= LIST_ROWS;
                } else {
                    m_index = 0;
                    m_row = 0;
                }
                if (m_row == -1)
                    m_row = 0;
                m_pScrollBar->setValue(m_index);
                m_pWordList->setSelected(m_row, TRUE);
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
                m_index = m_pScrollBar->value();
                if (m_max - m_index >= LIST_ROWS)
                    m_index += LIST_ROWS;
                if (m_row == -1)
                    m_row = 0;
                else if (m_max - m_index < (unsigned int)m_row)
                    m_row = m_max - m_index;
                m_pScrollBar->setValue(m_index);
                m_pWordList->setSelected(m_row, TRUE);
                initTextView();
            }
            break;
        }
    }
    return NMQWidget::event(e);
}

void GRADEListWnd::setText(const QString &text)
{
    m_pInput->setText(text);
}

void GRADEListWnd::procNotFound()
{
    d->timer->stop();
    NMMessageDialog::information(this, tr("no word found"), 800, 192, 56);
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void GRADEListWnd::resizeEvent(QResizeEvent *e)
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
            char word[128];
            memset(word, 0, 128);
            m_pFuzzy->end = FALSE;
            m_pFuzzy->current = m_pWordList->ID(m_pWordList->item(m_pWordList->count() - 1));
            int index = GRADE_FuzzySearchIndex(g_tGrade.grade, m_pFuzzy, 0, 128, word);
            if (m_pFuzzy->end || index == -1)
                break;
            m_pWordList->insertItem(index, ParseFactory::Produce(DICT_GRADE)->ParseHeadword(word), -1);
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
