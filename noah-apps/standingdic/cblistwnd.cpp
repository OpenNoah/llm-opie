/*
 * cblistwnd.cpp: CBListWnd (see cblistwnd.h), the word list of one list:
 * the input line on top, 8 headwords on the left with a scroll bar over
 * the list's entries (1 .. m_count), the current entry's text on the
 * right. Tapping a headword (or Enter) opens the entry window
 * (CBDetailWnd); Enter when the input matches no headword offers to search
 * 诺亚词霸. No fuzzy search (unlike gradedic).
 *
 * Reconstructed from the vendor binary. The vendor asks
 * ParseFactory::Produce for the parser at every use (never deleted).
 * The definition order is the search result (notes 27) closest to the
 * vendor's address order: GetButtonImage and GetButtonTip are the only
 * functions the vendor places elsewhere (no order found reproduces it).
 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <qregexp.h>
#include <qscrollbar.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "cblistwnd.h"
#include "cbdetailwnd.h"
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

void CBListWnd::ButtonClicked(WindowDecorationInterface::Button b)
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
        (new SetupDialog(this, "Settings", TRUE))->show();
        break;
    }
}

/* The entry text of m_index in the preview. */
void CBListWnd::initTextView()
{
    char *buf = (char *)malloc(0x480);
    if (buf) {
        if (STD_GetEntryByIndex(m_index, buf) == 0) {
            free(buf);
            return;
        }
        m_pTextView->setText(ParseFactory::Produce(g_CBDict)->Parse(buf));
        free(buf);
    }
}

CBListWnd::~CBListWnd()
{
}

CBListWnd::CBListWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_row(0), m_index(1), m_bFound(FALSE)
{
    setCaption(CAPTIONNAME);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);
    m_count = STD_GetEntryCount();

    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setFocus();
    m_pInput->setDefInputMethods(23, CHANGBEI_g_inputmethod);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(tr("input"));
    m_pInput->setMaxLength(30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(inputChanged( const QString & )));
    setFocusProxy(m_pInput);

    m_pWordList = new NMListBox(this, 0, 0);
    m_pWordList->setFrameStyle(QFrame::NoFrame);
    m_pWordList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pWordList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pWordList->setGeometry(0, 30, 160, 183);
    connect(m_pWordList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procWordListClicked(QListBoxItem *)));

    m_pScrollBar = new QScrollBar(this, 0);
    m_pScrollBar->setGeometry(145, 30, 15, 183);
    m_pScrollBar->setTracking(TRUE);
    m_pScrollBar->setMinValue(1);
    m_pScrollBar->setMaxValue(m_count);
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
    move(-1, -1);
}

/* The scroll bar moved: refill the 8 rows from entry value. Vendor quirk,
   kept: inside the loop only the first 80 bytes of the 128-byte buffer
   are cleared. */
void CBListWnd::procValueChanged(int value)
{
    short count;
    char word[128];
    if (value + (unsigned int)LIST_ROWS > m_count) {
        count = m_count - value + 1;
        m_pWordList->clear();
        memset(word, 0, 128);
    } else {
        m_pWordList->clear();
        memset(word, 0, 128);
        count = LIST_ROWS;
    }
    for (short i = 0; i < count; i++) {
        STD_GetHeadwordByIndex(value + i, 128, word);
        m_pWordList->insertItem(value + i, ParseFactory::Produce(DICT_CB_HEADWORD)->ParseHeadword(word), -1);
        memset(word, 0, 80);
    }
    if (count < m_row) {
        m_pWordList->setSelected(0, TRUE);
        m_index = value;
    } else {
        m_pWordList->setSelected(m_row, TRUE);
        m_index = value + m_row;
    }
    initTextView();
    if (m_pScrollBar)
        m_pScrollBar->setValue(value);
}

/* A tap on a headword: select it and open its entry. The entry window is
   never deleted (vendor). */
void CBListWnd::procWordListClicked(QListBoxItem *item)
{
    if (item && m_pWordList->index(item) != -1) {
        Global::hideInputMethod();
        m_pWordList->setSelected(m_pWordList->currentItem(), TRUE);
        m_index = m_index - m_row + m_pWordList->currentItem();
        m_row = m_pWordList->currentItem();
        initTextView();
        CBDetailWnd *w = new CBDetailWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
        w->m_index = m_index;
        w->initTextView();
        w->show();
        m_row = m_pWordList->currentItem();
    }
}

/* The scroll bar's down arrow: one entry down, keeping the row while the
   list can scroll. */
void CBListWnd::procNextWord()
{
    if (m_index == m_count)
        return;
    if (m_index + LIST_ROWS < m_count) {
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

/* The scroll bar's up arrow: one entry up, keeping the row. */
void CBListWnd::procPrevWord()
{
    if (m_index != 1 && m_index - m_row > 1) {
        m_index--;
        initTextView();
        m_pScrollBar->setValue(m_index - m_row);
        m_pWordList->setSelected(m_row, TRUE);
    }
}

int CBListWnd::GetButtonWidth(WindowDecorationInterface::Button b)
{
    static const int widths[] = { 40, 40, 47 };
    return widths[(unsigned int)(b - WindowDecorationInterface::ExtraA) % 3];
}

/* Never called (vendor): the 8 rows from headword m_index - 6, the last
   row selected. */
void CBListWnd::scrollDownOne()
{
    char word[128];
    memset(word, 0, 128);
    unsigned int index = m_index;
    if (index < m_count) {
        m_pWordList->clear();
        for (int i = 0; i < 8; i++) {
            STD_GetHeadwordByIndex(index - 6, 128, word);
            m_pWordList->insertItem(index, ParseFactory::Produce(DICT_CB_HEADWORD)->ParseHeadword(word), -1);
            index++;
            memset(word, 0, 128);
        }
        m_index++;
        m_pWordList->setSelected(m_pWordList->count() - 1, TRUE);
    }
}

/* Accel keys. Up/Down move the selection (Up from the first entry goes
   back to the input line), Prior/Next (and F9/F10) page by 8 entries,
   Enter opens the entry (or offers 诺亚词霸, procEnterFound). */
bool CBListWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (isVisible()) {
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
            if (!m_bFound) {
                procEnterFound();
            } else {
                m_bFound = TRUE;
                m_pWordList->setSelected(m_pWordList->currentItem(), TRUE);
                m_index = m_index - m_row + m_pWordList->currentItem();
                m_row = m_pWordList->currentItem();
                initTextView();
                CBDetailWnd *w = new CBDetailWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
                w->m_index = m_index;
                w->initTextView();
                w->show();
                m_row = m_pWordList->currentItem();
            }
            break;
        case Key_Up:
            if (!m_bFound) {
                m_bFound = TRUE;
                m_row = 0;
                m_pWordList->setSelected(0, TRUE);
                initTextView();
            } else if (m_index == 1) {
                m_pInput->setFocus();
                m_pWordList->clearFocus();
                Global::showInputMethod();
            } else {
                setFocusProxy(m_pWordList);
                m_pInput->clearFocus();
                Global::hideInputMethod();
                if (m_row == 0) {
                    m_index--;
                    m_pScrollBar->setValue(m_index);
                    initTextView();
                } else {
                    m_index--;
                    m_pWordList->setSelected(m_row - 1, TRUE);
                    initTextView();
                    m_row = m_pWordList->currentItem();
                }
            }
            break;
        case Key_Down:
            if (!m_bFound) {
                m_bFound = TRUE;
                m_row = 0;
                m_pWordList->setSelected(0, TRUE);
                initTextView();
            } else if (m_pInput->hasFocus() && m_index == 1) {
                m_index++;
                m_pWordList->setSelected(m_row + 1, TRUE);
                initTextView();
                m_row = m_pWordList->currentItem();
            } else {
                if (m_index >= m_count)
                    break;
                if (m_row == (LIST_ROWS - 1)) {
                    m_index++;
                    initTextView();
                    m_pScrollBar->setValue(m_index - (LIST_ROWS - 1));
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
            break;
        case Key_Prior:
        case Key_F9:
            Global::hideInputMethod();
            if (m_index - m_pWordList->currentItem() > LIST_ROWS) {
                m_index -= LIST_ROWS;
            } else if (m_index - m_pWordList->currentItem() == 1) {
                m_index = 1;
                m_row = 0;
                m_pInput->setFocus();
                m_pWordList->clearFocus();
                Global::showInputMethod();
            } else if (m_index - m_pWordList->currentItem() < LIST_ROWS) {
                m_index = m_pWordList->currentItem() + 1;
            }
            m_pScrollBar->setValue(m_index - m_row);
            m_bFound = TRUE;
            m_pWordList->setSelected(m_row, TRUE);
            initTextView();
            break;
        case Key_Next:
        case Key_F10:
            Global::hideInputMethod();
            if (m_index > m_count - LIST_ROWS) {
                m_index = m_count;
                m_row = m_pWordList->count() - 1;
            } else {
                m_index += LIST_ROWS;
            }
            m_pScrollBar->setValue(m_index - m_row);
            m_bFound = TRUE;
            m_pWordList->setSelected(m_row, TRUE);
            initTextView();
            break;
        }
    }
    return NMQWidget::event(e);
}

/* Never called (vendor): the 8 rows one entry up (headwords from
   m_index - 1), the first row selected. */
void CBListWnd::scrollUpOne()
{
    char word[128];
    memset(word, 0, 128);
    unsigned int index = m_index;
    if (index > 1) {
        m_pWordList->clear();
        for (int i = 0; i < 8; i++) {
            if (index - 1 > m_count)
                break;
            STD_GetHeadwordByIndex(index - 1, 128, word);
            m_pWordList->insertItem(index, ParseFactory::Produce(DICT_CB_HEADWORD)->ParseHeadword(word), -1);
            index++;
            memset(word, 0, 128);
        }
        m_index--;
        m_pWordList->setSelected(0, TRUE);
    }
}

/* Enter when the first row does not start with the input: offer 诺亚词霸. */
void CBListWnd::procEnterFound()
{
    if (QMessageBox::information(this, tr("本词典未找到该词"), tr("进入诺亚词霸查询?"),
                                 QMessageBox::Yes, QMessageBox::No, 0) == QMessageBox::Yes) {
        QString text = m_pInput->text();
        if (DictQueryClient::Query(text, DICT_SOUCI))
            puts("====leon====Search all failed.====");
    }
}

QString CBListWnd::GetButtonTip(WindowDecorationInterface::Button b)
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

void CBListWnd::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);
}

/* Fills the list from the input: the first 8 entries for an empty input,
   else from the entry whose headword the input is (Latin input; with "-"
   in front for the suffix list, g_flag). m_bFound tells whether the first
   headword, without "-", starts with the input. */
void CBListWnd::initWordList()
{
    char word[128];
    memset(word, 0, 128);
    QString hw("");
    m_row = 0;
    if ("" != m_pInput->text()) {
        if (g_flag) {
            char head[128];
            memset(head, 0, 128);
            strcat(head, "-");
            strcat(head, m_pInput->text().latin1());
            m_index = STD_GetEntryIndexByHeadword(head, 1);
            unsigned int index = m_index;
            for (int i = 0; i < LIST_ROWS; i++) {
                if (STD_GetHeadwordByIndex(index, 128, word) == 0)
                    return;
                if (i == 0) {
                    hw = QTextCodec::codecForName("gbk")->toUnicode(word);
                    hw = hw.stripWhiteSpace().lower();
                    hw = hw.replace(QRegExp("-"), "");
                    m_bFound = hw.startsWith(m_pInput->text().lower().replace(QRegExp("-"), ""));
                }
                m_pWordList->insertItem(index, ParseFactory::Produce(DICT_CB_HEADWORD)->ParseHeadword(word), -1);
                memset(word, 0, 128);
                if (m_count + 1U <= index)
                    break;
                index++;
            }
        } else {
            QString text = m_pInput->text();
            if (text[0].latin1())
                m_index = STD_GetEntryIndexByHeadword(text.latin1(), 1);
            else
                m_index = 1;
            unsigned int index = m_index;
            for (int i = 0; i < LIST_ROWS; i++) {
                if (STD_GetHeadwordByIndex(index, 128, word) == 0)
                    return;
                if (i == 0) {
                    hw = QTextCodec::codecForName("gbk")->toUnicode(word);
                    hw = hw.stripWhiteSpace().lower();
                    hw = hw.replace(QRegExp("-"), "");
                    m_bFound = hw.startsWith(m_pInput->text().lower().replace(QRegExp("-"), ""));
                }
                m_pWordList->insertItem(index, ParseFactory::Produce(DICT_CB_HEADWORD)->ParseHeadword(word), -1);
                memset(word, 0, 128);
                if (index >= m_count)
                    break;
                index++;
            }
        }
    } else {
        m_index = 1;
        for (unsigned int index = 1; ; index++) {
            STD_GetHeadwordByIndex(index, 128, word);
            m_pWordList->insertItem(index, ParseFactory::Produce(DICT_CB_HEADWORD)->ParseHeadword(word), -1);
            memset(word, 0, 128);
            if (index == LIST_ROWS)
                break;
        }
        m_bFound = TRUE;
    }
    m_pWordList->setCurrentItem(m_row);
    m_pWordList->setSelected(m_row, m_bFound);
}

QImage CBListWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

void CBListWnd::inputChanged(const QString &)
{
    m_row = 0;
    m_pWordList->clear();
    initWordList();
    m_pScrollBar->setValue(m_index);
    m_pWordList->setCurrentItem(m_row);
    m_pWordList->setSelected(m_row, m_bFound);
    initTextView();
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void CBListWnd::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (!m_pWordList || !noahRowsChanged(m_pWordList))
        return;
    const int n = LIST_ROWS;
    m_pScrollBar->setPageStep(n);
    const int row = m_row;
    int first = m_pWordList->ID(m_pWordList->item(0));
    if (row >= n) {
        first += row - n + 1;
        m_row = n - 1;
    } else if (row < 0) {
        m_row = 0;
    }
    procValueChanged(first);
    m_pScrollBar->setValue(first);
    if (row < 0)
        m_row = row;
}
#endif
