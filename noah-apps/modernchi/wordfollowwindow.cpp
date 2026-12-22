/*
 * wordfollowwindow.cpp: XHSYWordFollowWindow, the word list window (see
 * wordfollowwindow.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qtimer.h>
#include <qlabel.h>
#include <qregexp.h>
#include <qscrollbar.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "wordfollowwindow.h"
#include "display.h"
#include "xhsyengine.h"
#include "xhparser.h"
#include "dictsetup.h"
#include "dictquery.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#define LIST_ROWS noahListRows(m_pList)
#else
#define LIST_ROWS 8             /* the rows of the word list */
#endif

/* The title buttons' widths: ExtraA (settings), ExtraB (history), ExtraC
   (word book). */
static const int s_buttonWidths[3] = { 40, 40, 47 };

int XHSYWordFollowWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
    return s_buttonWidths[((unsigned int)b - WindowDecorationInterface::ExtraA) % 3];
}

int XHSYWordFollowWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

void XHSYWordFollowWindow::exitProgram()
{
}

/* The entry window was closed: the input line gets the keys. */
void XHSYWordFollowWindow::captureFocus()
{
    m_bKeyNav = FALSE;
    m_pInput->setFocus();
    m_bInInput = FALSE;
}

void XHSYWordFollowWindow::procValueChanged(int value)
{
    m_index = value;
}

/* The list keeps the row the window chose. */
void XHSYWordFollowWindow::procSelectionChanged(QListBoxItem *item)
{
    if (item != 0 && m_bKeyNav != TRUE) {
        m_pList->setCurrentItem(m_row);
    } else {
        m_bKeyNav = FALSE;
        m_pList->setCurrentItem(m_row);
    }
    m_pList->setSelected(m_row, TRUE);
}

XHSYWordFollowWindow::~XHSYWordFollowWindow()
{
    if (m_pDisplay) {
        delete m_pDisplay;
        m_pDisplay = 0;
    }
    if (m_pInput) {
        delete m_pInput;
        m_pInput = 0;
    }
    if (m_pParser) {
        delete m_pParser;
        m_pParser = 0;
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
    if (m_pSetup) {
        delete m_pSetup;
        m_pSetup = 0;
    }
}

void XHSYWordFollowWindow::setDefInputMethods(unsigned short methods, unsigned short current)
{
    m_pInput->setDefInputMethods(methods, current);
}

void XHSYWordFollowWindow::procFunKey(int key)
{
    if (key == Key_Up && m_index == 0) {
        m_pInput->setFocus();
        m_pList->clearFocus();
    }
}

void XHSYWordFollowWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        proSetup();
        break;
    case WindowDecorationInterface::ExtraB:
        QTimer::singleShot(0, this, SLOT(proReview()));
        break;
    case WindowDecorationInterface::ExtraC:
        QTimer::singleShot(0, this, SLOT(proNewWord()));
        break;
    default:
        break;
    }
}

void XHSYWordFollowWindow::closeEvent(QCloseEvent *e)
{
    m_pInput->clear();
    QWidget::closeEvent(e);
}

/* The settings dialog, made once (not modal here). */
void XHSYWordFollowWindow::proSetup()
{
    if (!m_pSetup)
        m_pSetup = new SetupDialog(this, "Settings", TRUE);
    m_pSetup->show();
}

/* The picture of a title button: setting for ExtraA, review for ExtraB,
   newword for ExtraC. */
QString XHSYWordFollowWindow::loadBtnPic(WindowDecorationInterface::Button b, QString setting,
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

void XHSYWordFollowWindow::proNewWord()
{
    Global::execute(QString("newword"));
}

void XHSYWordFollowWindow::proReview()
{
    DictQueryClient::Query(QString(""), DICT_HISTORY);
}

/* Enter in the input line: the entry window for a found input, else the
   offer to search all dictionaries. */
void XHSYWordFollowWindow::procReturnPress()
{
    if (m_bFound == TRUE) {
        Global::hideInputMethod();
        if (!m_pDisplay)
            m_pDisplay = new XHSYDisplay(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
        m_pDisplay->displayWidget(m_index);
        return;
    }
    Global::hideInputMethod();
    if (QMessageBox::information(this, tr("word not found"), tr("search all?"),
                                 QMessageBox::Yes, QMessageBox::No, 0) == QMessageBox::Yes) {
        QString word;
        word = m_pInput->text();
        DictQueryClient::Query(word, DICT_SOUCI);
    }
}

/* The entry's text (the Chinese-only rows) on the right. */
void XHSYWordFollowWindow::displayWordContent(int index)
{
    char *buf = (char *)malloc(0x3270);
    memset(buf, 0, 0x3270);
    if (XH_GetExplFromIndex(index, 0, buf) == 0) {
        free(buf);
    } else {
        m_pParser->m_delEnglish = 1;
        m_pParser->m_parts = 11;
        QString text = m_pParser->Parse(buf);
        m_pView->setText(text);
        free(buf);
    }
}

/* A press on a row opens the entry window on it. */
void XHSYWordFollowWindow::procSelected(QListBoxItem *item)
{
    if (item == 0)
        return;
    int row = m_pList->index(item);
    if (row == -1)
        return;
    m_index += row - m_row;
    if (!m_pDisplay)
        m_pDisplay = new XHSYDisplay(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pDisplay->displayWidget(m_index);
    connect(m_pDisplay, SIGNAL(pressCloseButton()), this, SLOT(captureFocus()));
    m_row = row;
    m_pScrollBar->setValue(m_index);
    m_pList->setCurrentItem(m_row);
    m_pList->setSelected(m_row, TRUE);
    displayWordContent(m_index);
    m_bKeyNav = FALSE;
}

XHSYWordFollowWindow::XHSYWordFollowWindow(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    g_isListWndFlag = TRUE;
    m_pDisplay = 0;
    m_pInput = 0;
    m_pParser = 0;
    m_pList = 0;
    m_pView = 0;
    m_pScrollBar = 0;
    m_pSetup = 0;
    m_count = XH_GetWordCount();

    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(tr("input:"));
    m_pInput->setMaxLength(30);
    m_pInput->clear();
    connect(m_pInput, SIGNAL(textChanged ( const QString & )), this, SLOT(procTextChanged ( const QString & )));

    m_pList = new NMListBox(this, 0, 0);
    m_pList->setGeometry(0, 30, 145, 184);
    m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setFrameStyle(QFrame::NoFrame);
    m_pList->setFrameRect(QRect(3, 0, m_pList->width(), m_pList->height()));
    connect(m_pList, SIGNAL(selectionChanged( QListBoxItem * )), this, SLOT(procSelectionChanged( QListBoxItem * )));
    connect(m_pList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procSelected(QListBoxItem *)));

    m_pScrollBar = new QScrollBar(this, 0);
    m_pScrollBar->setGeometry(145, 30, 15, 184);
    m_pScrollBar->setTracking(TRUE);
    m_pScrollBar->setMinValue(0);
    m_pScrollBar->setMaxValue(m_count - 1);
    m_pScrollBar->setLineStep(0);
    m_pScrollBar->setPageStep(0);
    connect(m_pScrollBar, SIGNAL(sliderMoved(int )), this, SLOT(procSliderMoved(int )));
    connect(m_pScrollBar, SIGNAL(sliderReleased()), this, SLOT(procSliderReleased()));
    connect(m_pScrollBar, SIGNAL(valueChanged(int)), this, SLOT(procValueChanged(int)));
    connect(m_pScrollBar, SIGNAL(nextLine()), this, SLOT(procNextWord()));
    connect(m_pScrollBar, SIGNAL(prevLine()), this, SLOT(procPrevWord()));
    connect(m_pScrollBar, SIGNAL(nextPage()), this, SLOT(procNextPage()));
    connect(m_pScrollBar, SIGNAL(prevPage()), this, SLOT(procPrevPage()));

    m_pView = new QLabel(this, 0, 0);
    m_pView->setGeometry(164, 30, 160, 184);
    m_pView->setTextFormat(Qt::AutoText);
    m_pView->setAlignment(AlignTop);
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pInput->setFocus();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);

    QString imageDir;
    imageDir = QString(getenv("OPIEDIR")) + "/pics/np1000/dict/";
    if (!m_pParser)
        m_pParser = new XHSYParser(imageDir, 16);
    setCaption(tr("现代汉语"));
    SetCustomButtons(3);
    move(-1, -1);
    show();
    setFixedSize(320, 214);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
}

/* The headwords of the 8 entries from index on; m_index becomes the
   entry in the row m_row (or the last row). */
void XHSYWordFollowWindow::displayWordList(int index)
{
    int size = 100;
    char *buf = (char *)malloc(LIST_ROWS * 0x101);
    memset(buf, 0, LIST_ROWS * 0x101);
    unsigned int n = XH_GetNextNFrmIndex(index, LIST_ROWS, buf, &size);
    if (n == 0) {
        free(buf);
        return;
    }
    m_pList->clear();
    for (unsigned short i = 0; i != n; i++) {
        QString word("");
        word = m_pParser->ParseHeadword(buf + i * 0x101 + 2);
        m_pList->insertItem(index + i, word, -1);
    }
    QString head("");
    QString input("");
    input = m_pInput->text();
    /* Meant as "\xa3\xac" (the full-width comma in GBK); the \0 ends the
       string, so the pattern is empty (vendor). */
    input = input.replace(QRegExp(QString("\0xa3ac"), TRUE, FALSE), QString(","));
    head = m_pParser->ParseHeadword(buf + 2);
    free(buf);
    if (head.startsWith(input))
        m_bFound = TRUE;
    else
        m_bFound = FALSE;
    if ((unsigned int)m_row >= m_pList->count())
        m_row = m_pList->count() - 1;
    m_index += m_row;
}

/* Looks text up; the list starts at the found entry (nothing happens
   for an unknown text). */
void XHSYWordFollowWindow::getDataAndDsp(const QString &text)
{
    int index = XH_GetIndexFromWord(QTextCodec::codecForName("gbk")->fromUnicode(text).data(), 0);
    if (index != -1) {
        m_index = index;
        displayWordList(index);
        displayWordContent(m_index);
        m_pScrollBar->setValue(m_index);
    }
}

void XHSYWordFollowWindow::procPrevWord()
{
    m_pInput->clearFocus();
    setFocusProxy(m_pList);
    m_bInInput = FALSE;
    Global::hideInputMethod();
    m_bKeyNav = TRUE;
    procPrevLine();
    m_bInInput = FALSE;
}

void XHSYWordFollowWindow::procSliderMoved(int value)
{
    m_pInput->clearFocus();
    setFocusProxy(m_pList);
    m_bInInput = FALSE;
    Global::hideInputMethod();
    m_index = value;
    if ((unsigned int)value >= m_count)
        return;
    displayWordList(value);
    displayWordContent(m_index);
    if ((unsigned int)m_row <= m_pList->count()) {
        m_pList->setCurrentItem(m_row);
        m_pList->setSelected(m_row, TRUE);
    } else {
        m_row = m_pList->count() - 1;
        m_pList->setCurrentItem(m_row);
        m_pList->setSelected(m_row, TRUE);
    }
}

void XHSYWordFollowWindow::procNextWord()
{
    m_pInput->clearFocus();
    setFocusProxy(m_pList);
    m_bInInput = FALSE;
    Global::hideInputMethod();
    m_bKeyNav = TRUE;
    procNextLine();
    m_bInInput = FALSE;
}

void XHSYWordFollowWindow::displayPrevPage()
{
    int first = 0;
    if (m_index - m_row > LIST_ROWS)
        first = m_index - m_row - LIST_ROWS;
    m_index = first;
    displayWordList(first);
    displayWordContent(m_index);
    m_pScrollBar->setValue(m_index);
    m_pList->setCurrentItem(m_row);
    m_pList->setSelected(m_row, TRUE);
}

void XHSYWordFollowWindow::procPrevPage()
{
    m_pInput->clearFocus();
    setFocusProxy(m_pList);
    m_bInInput = FALSE;
    Global::hideInputMethod();
    m_bKeyNav = TRUE;
    displayPrevPage();
    m_bInInput = FALSE;
}

void XHSYWordFollowWindow::displayNextPage()
{
    if (m_index < m_count) {
        int first = m_index - m_row;
        if (m_count - first > LIST_ROWS) {
            first += LIST_ROWS;
            displayWordList(first);
            if (m_pList->count() > (unsigned int)m_row) {
                m_pList->setSelected(m_row, TRUE);
                m_index = first + m_row;
            } else {
                m_pList->setSelected(m_pList->count() - 1, TRUE);
                m_index = m_pList->count() + first - 1;
                m_row = m_pList->count() - 1;
            }
            displayWordContent(m_index);
            m_pScrollBar->setValue(m_index);
            m_pList->setCurrentItem(m_row);
            m_pList->setSelected(m_row, TRUE);
        }
    }
}

void XHSYWordFollowWindow::procNextPage()
{
    m_pInput->clearFocus();
    setFocusProxy(m_pList);
    m_bInInput = FALSE;
    Global::hideInputMethod();
    m_bKeyNav = TRUE;
    displayNextPage();
    m_bInInput = FALSE;
}

void XHSYWordFollowWindow::prevWord()
{
    if (m_index >= m_count)
        return;
    if (m_bInInput == TRUE && m_bFound == FALSE) {
        m_index -= m_row;
        m_row = 0;
        displayWordList(m_index);
        m_pScrollBar->setValue(m_index);
        m_pList->setCurrentItem(m_row);
        m_pList->setSelected(m_row, TRUE);
        displayWordContent(m_index);
        return;
    } else {
        if (m_index != 0)
            m_index--;
        if (m_row != 0)
            m_row--;
        else
            displayWordList(m_index);
    }
    m_pScrollBar->setValue(m_index);
    m_pList->setCurrentItem(m_row);
    m_pList->setSelected(m_row, TRUE);
    displayWordContent(m_index);
}

/* Not identical to the vendor code (fdiff 16 lines, same length): the vendor
   increments m_index in its register and then subtracts 7 for the new first
   row, gcc folds ours to the old value - 6 (the same value); the setValue
   arguments are loaded in another order. */
void XHSYWordFollowWindow::nextWord()
{
    if (!m_bFound && m_bInInput) {
        m_index -= m_row;
        m_row = 0;
        displayWordList(m_index);
        m_pList->setCurrentItem(m_row);
        m_pList->setSelected(m_row, TRUE);
        m_pScrollBar->setValue(m_index);
    } else {
        if (m_index >= m_count - 1) {
            m_pList->setCurrentItem(m_row);
            m_pList->setSelected(m_row, TRUE);
            return;
        }
        m_index++;
        if (m_row == (LIST_ROWS - 1)) {
            m_index -= (LIST_ROWS - 1);
            displayWordList(m_index);
        } else if (m_index != m_count) {
            m_row++;
        }
        m_pList->setCurrentItem(m_row);
        m_pList->setSelected(m_row, TRUE);
        m_pList->currentItem();
        m_pScrollBar->setValue(m_index);
    }
    displayWordContent(m_index);
}

bool XHSYWordFollowWindow::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (isVisible()) {
            m_pInput->setFocus();
            Global::showInputMethod();
        }
    } else if (e->type() == QEvent::WindowDeactivate && g_isListWndFlag && isVisible()) {
        Global::hideInputMethod();
    }
    if (e->type() != QEvent::Accel)
        return NMQWidget::event(e);

    m_bKeyNav = TRUE;
    int key = ((QKeyEvent *)e)->key();
    if (key == Key_Up) {
        if (m_index == 0) {
            m_pInput->setFocus();
            m_pList->clearFocus();
            m_pList->clearMask();
            m_bInInput = TRUE;
            m_bFound = TRUE;
            Global::showInputMethod();
            return FALSE;
        }
        m_pInput->clearFocus();
        setFocusProxy(m_pList);
        prevWord();
        m_bInInput = FALSE;
        Global::hideInputMethod();
        return FALSE;
    } else if (key == Key_Down) {
        if (m_bInInput) {
            nextWord();
            m_pList->currentItem();
        } else {
            m_pList->currentItem();
            nextWord();
        }
        m_pInput->clearFocus();
        setFocusProxy(m_pList);
        m_bInInput = FALSE;
        Global::hideInputMethod();
        return FALSE;
    } else if (key == Key_Prior || key == Key_F9) {
        if (m_index == 0) {
            m_pInput->setFocus();
            m_pList->clearFocus();
            m_bInInput = TRUE;
            m_bFound = TRUE;
            Global::showInputMethod();
            return FALSE;
        }
        m_pInput->clearFocus();
        setFocusProxy(m_pList);
        displayPrevPage();
        m_bInInput = FALSE;
        Global::hideInputMethod();
        return FALSE;
    } else if (key == Key_Next || key == Key_F10) {
        m_pInput->clearFocus();
        setFocusProxy(m_pList);
        displayNextPage();
        m_bInInput = FALSE;
        Global::hideInputMethod();
        return FALSE;
    } else {
        if (key == Key_Escape)
            return close();
        if (key == Key_Enter) {
            if (!m_bInInput) {
                if (!m_pDisplay)
                    m_pDisplay = new XHSYDisplay(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
                m_pDisplay->displayWidget(m_index);
                connect(m_pDisplay, SIGNAL(pressCloseButton()), this, SLOT(captureFocus()));
            } else {
                procReturnPress();
            }
        }
        return NMQWidget::event(e);
    }
}

void XHSYWordFollowWindow::procSliderReleased()
{
    unsigned int value = m_pScrollBar->value();
    m_pInput->clearFocus();
    setFocusProxy(m_pList);
    m_bInInput = FALSE;
    Global::hideInputMethod();
    if (value >= m_count)
        return;
    displayWordList(value);
    if (m_pList->count() > (unsigned int)m_row) {
        m_pList->setSelected(m_row, TRUE);
    } else {
        m_pList->setSelected(m_pList->count() - 1, TRUE);
        m_row = m_pList->count() - 1;
    }
    displayWordContent(value + m_row);
}

void XHSYWordFollowWindow::procNextLine()
{
    unsigned int first = m_index - m_row;
    if (m_index < (unsigned int)m_row) {
        m_index++;
    } else {
        if (first >= m_count - 1)
            return;
        m_index = first + 1;
    }
    displayWordList(m_index);
    if ((unsigned int)m_row > m_pList->count())
        m_row = m_pList->count() - 1;
    m_pList->setCurrentItem(m_row);
    m_pList->setSelected(m_row, TRUE);
    m_pScrollBar->setValue(m_index);
    displayWordContent(m_index);
}

void XHSYWordFollowWindow::procPrevLine()
{
    if (m_index < m_count && m_index != 0) {
        m_index -= m_row;
        if (m_index != 0) {
            m_index--;
            displayWordList(m_index);
            m_pScrollBar->setValue(m_index);
            m_pList->setCurrentItem(m_row);
            m_pList->setSelected(m_row, TRUE);
            displayWordContent(m_index);
            return;
        }
        m_index = m_row;
    }
}

void XHSYWordFollowWindow::procTextChanged(const QString &text)
{
    getDataAndDsp(text);
    if ((unsigned int)m_row <= m_index)
        displayWordContent(m_index - m_row);
    if (m_bFound != TRUE) {
        m_pList->clearFocus();
        m_bInInput = TRUE;
        return;
    }
    if (m_index >= (unsigned int)m_row)
        m_index -= m_row;
    m_bInInput = FALSE;
    m_row = 0;
    m_pList->setCurrentItem(0);
    m_pList->setSelected(m_row, TRUE);
}

/* The window takes the start window's text over (resetCommonText). */
void XHSYWordFollowWindow::showEvent(QShowEvent *)
{
    m_bInInput = TRUE;
    m_row = 0;
    m_index = 0;
    m_pInput->resetCommonText();
    m_pInput->setFocus();
    procTextChanged(m_pInput->text());
}

QString XHSYWordFollowWindow::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("dictionary setup");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("review");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("new word library");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

QImage XHSYWordFollowWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    path += QString("/pics/np1000/dict/");
    if ((state & 1) && (state & 2))
        path += loadBtnPic(b, QString("setting_clk.png"), QString("review_clk.png"), QString("newword_clk.png"));
    else
        path += loadBtnPic(b, QString("setting.png"), QString("review.png"), QString("newword.png"));
    return QImage(Dict_qembed_findData(path.ascii()));
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void XHSYWordFollowWindow::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (!m_pList || !noahRowsChanged(m_pList))
        return;
    const int n = LIST_ROWS;
    int row = QMAX(m_row, 0);
    const bool selected = m_pList->isSelected(row);
    unsigned int first = m_index - row;
    if (row >= n) {
        first += row - n + 1;
        row = n - 1;
    }
    m_row = row;
    displayWordList(first);
    m_row = row;
    m_index = first + row;
    m_pList->setCurrentItem(row);
    m_pList->setSelected(row, selected);
}
#endif
