/*
 * wordlist.cpp: NTWordList, the word list window (see wordlist.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qtimer.h>
#include <qpalette.h>
#include <qscrollbar.h>
#include <qtextview.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "wordlist.h"
#include "listbox.h"
#include "display.h"
#include "cedisplay.h"
#include "dictdataparser.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "dictengine.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#define LIST_ROWS noahListRows(m_pList)
#else
#define LIST_ROWS 8             /* the rows of the word list */
#endif

/* The number of entries of each direction. */
#define NT_EC_COUNT 283698
#define NT_CE_COUNT 226780

void NTWordList::procTextChanged(const QString &text)
{
    getDataAndDsp(text);
    m_row = 0;
    bool found = TRUE;
    if (m_bNotFound)
        found = IsSubString(text, m_pList->text(0));
    if (found)
        m_pList->setSelected(m_row, TRUE);
    m_pScrollBar->setValue(m_index);
}

/* The title buttons' widths: ExtraA (settings), ExtraB (history), ExtraC
   (word book). */
static const int s_buttonWidths[3] = { 40, 40, 47 };

int NTWordList::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

int NTWordList::GetButtonWidth(WindowDecorationInterface::Button b)
{
    return s_buttonWidths[((unsigned int)b - WindowDecorationInterface::ExtraA) % 3];
}

/* The picture of a title button: setting for ExtraA, review for ExtraB,
   newword for ExtraC. */
QString NTWordList::loadBtnPic(WindowDecorationInterface::Button b, QString setting, QString review,
                               QString newword) const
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

void NTWordList::displayWordContent(unsigned int index)
{
    QString text;
    char *buf;
    if (g_NT_ptGlobalVar->direction == 0) {
        buf = (char *)malloc(0x2d0);
        memset(buf, 0, 0x2d0);
        NTGetWordContentByIndex(index, buf);
        text = ParseFactory::Produce(DICT_NEWTECH)->Parse(buf);
    } else {
        buf = (char *)malloc(0x86);
        memset(buf, 0, 0x86);
        NTCEGetWordContentByIndex(index, buf);
        text = ParseFactory::Produce(DICT_NEWTECH2)->Parse(buf);
    }
    free(buf);
    m_pView->setText(text);
}

void NTWordList::procSelectionChanged()
{
    m_row = m_pList->currentItem();
    displayWordContent(m_index + m_row);
    m_pScrollBar->setValue(m_index + m_row);
}

/* Does the headword start with the input? English->Chinese compares the
   GBK strings as the engine sorts them (headword option 0x100 for the
   comparison); Chinese->English compares the strings. */
int NTWordList::IsSubString(QString input, QString headword)
{
    char in[256];
    char hw[256];
    memset(in, 0, sizeof(in));
    memset(hw, 0, sizeof(hw));
    strcpy(in, QTextCodec::codecForName("gbk")->fromUnicode(input).data());
    strcpy(hw, QTextCodec::codecForName("gbk")->fromUnicode(headword).data());
    if (g_NT_ptGlobalVar->direction == 0) {
        int option = GetSortHeadWordOption();
        SetSortHeadWordOption(0x100);
        PreprocHeadword(in);
        PreprocHeadword(hw);
        bool ret = StartsWith(hw, in);
        SetSortHeadWordOption(option);
        return ret;
    }
    return headword.startsWith(input.stripWhiteSpace());
}

QImage NTWordList::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    bool pressed = (state & 1) && (state & 2);
    path += QString("/pics/np1000/dict/");
    if (pressed)
        path += loadBtnPic(b, QString("setting_clk.png"), QString("review_clk.png"), QString("newword_clk.png"));
    else
        path += loadBtnPic(b, QString("setting.png"), QString("review.png"), QString("newword.png"));
    return QImage(Dict_qembed_findData(path.ascii()));
}

void NTWordList::procPrevPage()
{
    prevPage();
}

void NTWordList::procNextPage()
{
    nextPage();
}

void NTWordList::nextWord()
{
    m_pInput->clearFocus();
    Global::hideInputMethod();
    if (m_bNotFound) {
        m_bNotFound = FALSE;
        m_row = 0;
        m_pList->setSelected(0, TRUE);
    } else {
        if (m_index + m_row >= m_count - 1)
            return;
        if (m_row == (LIST_ROWS - 1)) {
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

/* Looks text up (without surrounding blanks); the list starts at the found
   entry or the nearest one. */
void NTWordList::getDataAndDsp(const QString &text)
{
    unsigned int index = 0;
    int ret;
    if (g_NT_ptGlobalVar->direction == 0)
        ret = NTSearchWordIndexByEnter(QTextCodec::codecForName("gbk")->fromUnicode(text.stripWhiteSpace()).data(),
                                       1, &index);
    else
        ret = NTCESearchWordIndexByEnter(QTextCodec::codecForName("gbk")->fromUnicode(text.stripWhiteSpace()).data(),
                                         1, &index);
    if (ret == 1 || text.isNull() || text.isEmpty())
        m_bNotFound = FALSE;
    else
        m_bNotFound = TRUE;
    displayWordList(index);
    displayWordContent(index);
    m_index = index;
}

void NTWordList::procSliderReleased()
{
    m_index = m_pScrollBar->value();
    if (m_index + m_row >= m_count)
        m_row = 0;
    displayWordList(m_index);
    displayWordContent(m_index + m_row);
    m_pList->setSelected(m_row, TRUE);
}

void NTWordList::procNextLine()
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

void NTWordList::procPrevLine()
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

/* Scrolling within the shown page changes nothing. */
void NTWordList::procValueChanged(int value)
{
    if ((unsigned int)value < m_index + LIST_ROWS && m_index <= (unsigned int)value)
        return;
    if ((unsigned int)(value + m_row) >= m_count)
        m_row = 0;
    m_index = value;
    procSliderReleased();
}

NTWordList::NTWordList(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    if (g_NT_ptGlobalVar->direction == 0) {
        m_count = NT_EC_COUNT;
        setCaption(QObject::tr("newtechec"));
    } else {
        m_count = NT_CE_COUNT;
        setCaption(QObject::tr("newtechce"));
    }
    setFixedSize(320, 216);
    m_bUnused1 = TRUE;
    m_bUnused2 = FALSE;
    m_bNotFound = FALSE;
    g_NT_ptGlobalVar->dwWordIndex = 0;
    m_pDisplay = 0;
    m_pCEDisplay = 0;
    m_row = 0;
    /* never used (vendor) */
    QPalette pal;
    QColorGroup cg;

    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(QObject::tr("Enter"));
    m_pInput->setMaxLength(30);
    /* NTWordList has no slot inputChanged (vendor): Qt only warns */
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(inputChanged( const QString & )));
    setFocusProxy(m_pInput);
    if (g_NT_ptGlobalVar->direction == 0) {
        puts("g_NT_ptGlobalVar");
        m_pInput->setDefInputMethods(0x17, g_NT_ptGlobalVar->wInputMethod);
    } else {
        m_pInput->setDefInputMethods(0x3818, g_NT_ptGlobalVar->wInputMethod);
    }
    m_pInput->setFocus();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(procTextChanged( const QString & )));

    m_pList = new NTListBox(this, 0);
    m_pList->setGeometry(0, 30, 145, 183);
    m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setFixedSize(145, 183);
    m_pList->setFrameStyle(QFrame::NoFrame);
    connect(m_pList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procPressed(QListBoxItem *)));

    m_pScrollBar = new QScrollBar(this, 0);
    m_pScrollBar->setGeometry(145, 30, 15, 183);
    m_pScrollBar->setTracking(TRUE);
    m_pScrollBar->setMinValue(0);
    m_pScrollBar->setMaxValue(m_count - 1);
    m_pScrollBar->setLineStep(1);
    m_pScrollBar->setPageStep(LIST_ROWS);
    connect(m_pScrollBar, SIGNAL(sliderReleased()), this, SLOT(procSliderReleased()));
    connect(m_pScrollBar, SIGNAL(nextLine()), this, SLOT(procNextLine()));
    connect(m_pScrollBar, SIGNAL(prevLine()), this, SLOT(procPrevLine()));
    connect(m_pScrollBar, SIGNAL(nextPage()), this, SLOT(procNextPage()));
    connect(m_pScrollBar, SIGNAL(prevPage()), this, SLOT(procPrevPage()));

    m_pView = new QTextView(this, 0);
    m_pView->setGeometry(160, 30, 160, 183);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setFrameRect(QRect(3, 0, m_pView->width(), m_pView->height()));
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->setDisabled(TRUE);

    getDataAndDsp(g_NT_ptGlobalVar->enter);
    bool found = TRUE;
    if (m_bNotFound)
        found = IsSubString(g_NT_ptGlobalVar->enter, m_pList->text(0));
    if (found)
        m_pList->setSelected(m_row, TRUE);
    m_pScrollBar->setValue(m_index);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    SetCustomButtons(3);
    move(-1, -1);
    show();
}

/* Opens the entry window of the direction for row (and records the entry
   in the history). Each entry window is created once and reused. */
void NTWordList::procSelected(int row)
{
    unsigned int index = m_index;
    index += row;
    g_NT_ptGlobalVar->dwWordIndex = index;
    displayWordContent(index);
    HR_Init((g_NT_ptGlobalVar->opiepath + "/Settings/" + "HistoryRecord.bin").ascii());
    HRWord w;
    if (g_NT_ptGlobalVar->direction == 0)
        w.dict = DICT_NEWTECH;
    else
        w.dict = DICT_NEWTECH2;
    w.index = g_NT_ptGlobalVar->dwWordIndex;
    HRAddAWord(&w);
    HR_UnInit();
    if (g_NT_ptGlobalVar->direction == 0) {
        if (m_pDisplay == 0)
            m_pDisplay = new NTDisplay(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
        m_pDisplay->initData();
        m_pDisplay->showMaximized();
    } else {
        if (m_pCEDisplay == 0)
            m_pCEDisplay = new NTCEDisplay(this, "AttList", WType_TopLevel | WStyle_Dialog, FALSE);
        m_pCEDisplay->initData();
        m_pCEDisplay->showMaximized();
    }
}

void NTWordList::procPressed(QListBoxItem *item)
{
    if (item == 0)
        return;
    m_bNotFound = FALSE;
    m_row = m_pList->index(item);
    m_pList->setSelected(m_row, TRUE);
    procSelected(m_row);
}

bool NTWordList::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Enter:
            m_pInput->clearFocus();
            Global::hideInputMethod();
            /* the conditional expression as compiled (vendor) */
            if (m_bNotFound && (IsSubString(m_pInput->text(), m_pList->text(0)) ? FALSE : TRUE)) {
                if (QMessageBox::information(this, QObject::tr("word not found"), QObject::tr("search all?"),
                                             QMessageBox::Yes, QMessageBox::No) == QMessageBox::Yes) {
                    QString word = m_pInput->text();
                    DictQueryClient::Query(word, DICT_SOUCI);
                }
            } else {
                m_row = m_pList->currentItem();
                procSelected(m_row);
            }
            break;
        case Key_Up:
            prevWord();
            break;
        case Key_Prior:
        case Key_F9:
            prevPage();
            break;
        case Key_Next:
        case Key_F10:
            nextPage();
            break;
        case Key_Down:
            nextWord();
            break;
        }
    } else if (e->type() == QEvent::WindowActivate) {
        m_pInput->setFocus();
        Global::showInputMethod();
    } else if (e->type() == QEvent::WindowDeactivate) {
        if (isVisible())
            Global::hideInputMethod();
    }
    return NMQWidget::event(e);
}

void NTWordList::prevWord()
{
    if (m_index + m_row == 0) {
        m_pInput->setFocus();
        Global::showInputMethod();
        return;
    }
    m_pInput->clearFocus();
    Global::hideInputMethod();
    if (m_bNotFound) {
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

void NTWordList::launchHistory()
{
    DictQueryClient::Query(QString(""), DICT_HISTORY);
}

void NTWordList::launchNewWord()
{
    Global::execute("newword");
}

QString NTWordList::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = QObject::tr("Click to open settings.");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = QObject::tr("Click to open history.");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = QObject::tr("Click to open wordbood.");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void NTWordList::nextPage()
{
    m_bNotFound = FALSE;
    m_pInput->clearFocus();
    if (m_count - 1 - m_index < LIST_ROWS)
        return;
    if (m_count - 1 - m_index - m_row < LIST_ROWS + 1)
        m_row = 0;
    m_index += LIST_ROWS;
    displayWordList(m_index);
    displayWordContent(m_index + m_row);
    m_pScrollBar->setValue(m_index + m_row);
    m_pList->setSelected(m_row, TRUE);
}

void NTWordList::prevPage()
{
    m_bNotFound = FALSE;
    if (m_index >= LIST_ROWS) {
        m_index -= LIST_ROWS;
    } else {
        if (m_index == 0)
            m_row = 0;
        else
            m_index = 0;
    }
    if (m_index + m_row == 0)
        m_pInput->setFocus();
    else
        m_pInput->clearFocus();
    displayWordList(m_index);
    displayWordContent(m_index + m_row);
    m_pScrollBar->setValue(m_index + m_row);
    m_pList->setSelected(m_row, TRUE);
}

NTWordList::~NTWordList()
{
    puts("~NTWordList");
}

void NTWordList::closeEvent(QCloseEvent *e)
{
    puts("closeEvent");
    QWidget::closeEvent(e);
}

/* The settings dialog is modal here and deleted afterwards. */
void NTWordList::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        m_pSetup = new SetupDialog(this, "Settings", TRUE);
        m_pSetup->exec(FALSE);
        if (m_pSetup) {
            delete m_pSetup;
            m_pSetup = 0;
        }
        break;
    case WindowDecorationInterface::ExtraB:
        QTimer::singleShot(0, this, SLOT(launchHistory()));
        break;
    case WindowDecorationInterface::ExtraC:
        QTimer::singleShot(0, this, SLOT(launchNewWord()));
        break;
    default:
        break;
    }
}

void NTWordList::setText(const QString &text)
{
    m_pInput->setText(text);
}

/* The 8 headwords from index on (128 bytes each, GBK). */
void NTWordList::displayWordList(unsigned int index)
{
    char *list = (char *)malloc(LIST_ROWS * 0x80);
    memset(list, 0, LIST_ROWS * 0x80);
    unsigned int n;
    if (g_NT_ptGlobalVar->direction == 0)
        n = NTGetWordListByIndex(index, LIST_ROWS, list, LIST_ROWS * 0x80);
    else
        n = NTCEGetWordListByIndex(index, LIST_ROWS, list, LIST_ROWS * 0x80);
    char *word = (char *)malloc(0x80);
    m_pList->clear();
    for (unsigned short i = 0; i != n; i++) {
        memset(word, 0, 0x80);
        memcpy(word, list + i * 0x80, 0x80);
        m_pList->insertItem(QTextCodec::codecForName("gbk")->toUnicode(word), -1);
    }
    free(list);
    free(word);
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void NTWordList::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (!m_pList || !noahRowsChanged(m_pList))
        return;
    const int n = LIST_ROWS;
    int row = QMAX(m_row, 0);
    const bool selected = m_pList->isSelected(row);
    if (row >= n) {
        m_index += row - n + 1;
        row = n - 1;
    }
    m_pScrollBar->setPageStep(n);
    displayWordList(m_index);
    m_row = row;
    m_pList->setSelected(row, selected);
}
#endif
