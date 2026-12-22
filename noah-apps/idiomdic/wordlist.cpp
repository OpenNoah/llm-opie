/*
 * wordlist.cpp: IdiomWordList, the word list window (see wordlist.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qtimer.h>
#include <qlabel.h>
#include <qscrollbar.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "wordlist.h"
#include "display.h"
#include "idiomengine.h"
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

int IdiomWordList::GetButtonWidth(WindowDecorationInterface::Button b)
{
    return s_buttonWidths[((unsigned int)b - WindowDecorationInterface::ExtraA) % 3];
}

int IdiomWordList::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

void IdiomWordList::exitProgram()
{
}

/* The entry window was closed: the input line gets the keys. */
void IdiomWordList::captureFocus()
{
    m_bKeyNav = FALSE;
    m_pInput->setFocus();
    m_bInInput = FALSE;
}

void IdiomWordList::procValueChanged(int value)
{
    m_index = value;
}

QImage IdiomWordList::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

void IdiomWordList::procFunKey(int key)
{
    if (key == Key_Up && m_index == 0) {
        m_pInput->setFocus();
        m_pList->clearFocus();
    }
}

/* The argument is not used: the input methods are the start window's
   (vendor). */
void IdiomWordList::setInputMethods(unsigned short)
{
    m_pInput->setDefInputMethods(0x3818, currentMethod);
}

void IdiomWordList::closeEvent(QCloseEvent *e)
{
    m_pInput->clear();
    QWidget::closeEvent(e);
}

void IdiomWordList::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        Global::hideInputMethod();
        if (!m_pSetup)
            m_pSetup = new SetupDialog(this, "Settings", TRUE);
        m_pSetup->show();
        break;
    case WindowDecorationInterface::ExtraB:
        Global::hideInputMethod();
        QTimer::singleShot(0, this, SLOT(proReview()));
        break;
    case WindowDecorationInterface::ExtraC:
        Global::hideInputMethod();
        QTimer::singleShot(0, this, SLOT(proNewWord()));
        break;
    default:
        break;
    }
}

void IdiomWordList::initListBox()
{
    m_pList = new NMListBox(this, 0, 0);
    m_pList->setGeometry(0, 30, 145, 183);
    m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setFrameStyle(QFrame::NoFrame);
    m_pList->setFrameRect(QRect(3, 0, m_pList->width(), m_pList->height()));
    connect(m_pList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procSelected(QListBoxItem * )));
    connect(m_pList, SIGNAL(selectionChanged(QListBoxItem * )), this, SLOT(procSelectionChanged(QListBoxItem * )));
}

void IdiomWordList::initScrollBar()
{
    m_pScrollBar = new QScrollBar(this, 0);
    m_pScrollBar->setGeometry(145, 30, 15, 183);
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
}

void IdiomWordList::initTextView()
{
    m_pView = new QLabel(this, 0, 0);
    m_pView->setGeometry(164, 30, 160, 183);
    m_pView->setTextFormat(Qt::AutoText);
    m_pView->setAlignment(AlignTop);
    m_pView->setFrameStyle(QFrame::NoFrame);
    move(-1, -1);
    QWidget::show();
}

/* The picture of a title button: setting for ExtraA, review for ExtraB,
   newword for ExtraC. */
QString IdiomWordList::loadBtnPic(WindowDecorationInterface::Button b, QString setting,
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

void IdiomWordList::initLineEdit()
{
    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setLabelText(tr("Input"));
    m_pInput->setGeometry(0, 0, 274, 30);
    m_pInput->getCurrentInputMethod();
    m_pInput->setDefInputMethods(0x3818, currentMethod);
    m_pInput->setMaxLength(30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(procTextChanged( const QString & )));
}

/* The entry's text on the right. */
void IdiomWordList::displayWordContent(unsigned int index)
{
    if (m_pContent) {
        free(m_pContent);
        m_pContent = 0;
    }
    m_pContent = (char *)malloc(0x620);
    memset(m_pContent, 0, 0x620);
    if (IdiomGetWordContentByIndex(index, m_pContent) != 0) {
        m_pParser->m_parts = 11;
        QString text = m_pParser->Parse(m_pContent);
        m_pView->setText(text);
    }
}

/* Enter in the input line: the entry window for a found input, else the
   offer to search all dictionaries. */
void IdiomWordList::procReturnPress()
{
    if (m_bFound == TRUE) {
        if (!m_pDisplay)
            m_pDisplay = new IdiomDisplay(m_pInput->text(), this, "WordDetail",
                                          WType_TopLevel | WStyle_Dialog, FALSE);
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

void IdiomWordList::proReview()
{
    DictQueryClient::Query(QString(""), DICT_HISTORY);
}

IdiomWordList::~IdiomWordList()
{
    if (m_pParser) {
        delete m_pParser;
        m_pParser = 0;
    }
    if (m_pInput) {
        delete m_pInput;
        m_pInput = 0;
    }
    if (m_pDisplay) {
        delete m_pDisplay;
        m_pDisplay = 0;
    }
    if (m_pList) {
        delete m_pList;
        m_pList = 0;
    }
    if (m_pScrollBar) {
        delete m_pScrollBar;
        m_pScrollBar = 0;
    }
    if (m_pView) {
        delete m_pView;
        m_pView = 0;
    }
    if (m_pSetup) {
        delete m_pSetup;
        m_pSetup = 0;
    }
    if (m_pContent) {
        free(m_pContent);
        m_pContent = 0;
    }
}

/* A press on a row opens the entry window on it. */
void IdiomWordList::procSelected(QListBoxItem *item)
{
    if (item == 0)
        return;
    int row = m_pList->index(item);
    if (row == -1)
        return;
    m_index += row - m_row;
    if (!m_pDisplay)
        m_pDisplay = new IdiomDisplay(m_pInput->text(), this, "WordDetail",
                                      WType_TopLevel | WStyle_Dialog, FALSE);
    m_pDisplay->displayWidget(m_index);
    connect(m_pDisplay, SIGNAL(pressCloseButton()), this, SLOT(captureFocus()));
    m_row = row;
    m_pScrollBar->setValue(m_index);
    m_pList->setCurrentItem(m_row);
    m_pList->setSelected(m_row, TRUE);
    displayWordContent(m_index);
    m_bKeyNav = FALSE;
}

/* The headwords of the 8 entries from index on (32 bytes each); m_index
   becomes the entry in the row m_row (or the last row). */
void IdiomWordList::displayWordList(unsigned int index)
{
    char *buf = (char *)malloc(LIST_ROWS * 0x20);
    memset(buf, 0, LIST_ROWS * 0x20);
    unsigned int n = IdiomGetWordListByIndex(index, LIST_ROWS, buf, LIST_ROWS * 0x20);
    if (n == 0) {
        free(buf);
        return;
    }
    IDIOMParser *parser = new IDIOMParser(QString("wordlist"), 16);
    char *word = (char *)malloc(0x20);
    m_pList->clear();
    unsigned short i = 0;
    do {
        memset(word, 0, 0x20);
        memcpy(word, buf + i * 0x20, 0x20);
        m_pList->insertItem(index + i, parser->ParseHeadword(word), -1);
        i++;
    } while (i != n);
    QString head(0);
    QString input(0);
    input = m_pInput->text();
    memset(word, 0, 0x20);
    memcpy(word, buf, 0x20);
    head = QTextCodec::codecForName("gbk")->toUnicode(word);
    if (head.startsWith(input))
        m_bFound = TRUE;
    else
        m_bFound = FALSE;
    if ((unsigned int)m_row >= m_pList->count())
        m_row = m_pList->count() - 1;
    m_index += m_row;
    free(buf);
    if (word)
        free(word);
    delete parser;
}

/* Looks text up; the list starts at the found entry (an empty text: the
   first entry). */
void IdiomWordList::getDataAndDsp(const QString &text)
{
    unsigned int index;
    if (text.isNull() || text.isEmpty())
        index = 0;
    else
        IdiomSearchWordIndexByEnter(QTextCodec::codecForName("gbk")->fromUnicode(text).data(), &index);
    m_index = index;
    displayWordList(index);
    displayWordContent(m_index);
    m_pScrollBar->setValue(m_index);
}

void IdiomWordList::procPrevWord()
{
    m_pInput->clearFocus();
    setFocusProxy(m_pList);
    m_bInInput = FALSE;
    Global::hideInputMethod();
    m_bKeyNav = TRUE;
    procPrevLine();
    m_bInInput = FALSE;
}

void IdiomWordList::procSliderMoved(int value)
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

void IdiomWordList::procSliderReleased()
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
        m_pList->setCurrentItem(m_row);
        m_pList->setSelected(m_row, TRUE);
    } else {
        m_pList->setCurrentItem(m_pList->count() - 1);
        m_pList->setSelected(m_pList->count() - 1, TRUE);
        m_row = m_pList->count() - 1;
    }
    displayWordContent(value + m_row);
}

/* Not identical to the vendor code (fdiff 8 lines, same length): the vendor
   increments m_index in its register and then subtracts 7 for the new first
   row, gcc folds ours to the old value - 6 (the same value). */
void IdiomWordList::nextWord()
{
    if (m_index >= m_count)
        return;
    if (!m_bFound && m_bInInput) {
        m_index -= m_row;
        m_row = 0;
        displayWordList(m_index);
        m_pList->setCurrentItem(m_row);
        m_pList->setSelected(m_row, TRUE);
        m_pScrollBar->setValue(m_index);
        displayWordContent(m_index);
        return;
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
    }
    m_pScrollBar->setValue(m_index);
    displayWordContent(m_index);
}

void IdiomWordList::prevWord()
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

void IdiomWordList::displayNextPage()
{
    if (m_index < m_count) {
        int first = m_index - m_row;
        if (m_count - first > LIST_ROWS) {
            first += LIST_ROWS;
            displayWordList(first);
            if (m_pList->count() > (unsigned int)m_row) {
                m_pList->setCurrentItem(m_row);
                m_pList->setSelected(m_row, TRUE);
                m_index = first + m_row;
            } else {
                m_pList->setCurrentItem(m_pList->count() - 1);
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

void IdiomWordList::procNextPage()
{
    m_pInput->clearFocus();
    setFocusProxy(m_pList);
    m_bInInput = FALSE;
    Global::hideInputMethod();
    m_bKeyNav = TRUE;
    displayNextPage();
    m_bInInput = FALSE;
}

void IdiomWordList::procPrevPage()
{
    m_pInput->clearFocus();
    setFocusProxy(m_pList);
    m_bInInput = FALSE;
    Global::hideInputMethod();
    m_bKeyNav = TRUE;
    displayPrevPage();
    m_bInInput = FALSE;
}

void IdiomWordList::displayPrevPage()
{
    m_index = (m_index - m_row > LIST_ROWS) ? m_index - m_row - LIST_ROWS : 0;
    displayWordList(m_index);
    displayWordContent(m_index);
    m_pScrollBar->setValue(m_index);
    m_pList->setCurrentItem(m_row);
    m_pList->setSelected(m_row, TRUE);
}

bool IdiomWordList::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate && isVisible()) {
        m_pInput->setFocus();
        Global::showInputMethod();
    }
    if (e->type() != QEvent::Accel)
        return NMQWidget::event(e);

    m_bKeyNav = TRUE;
    QKeyEvent *ke = (QKeyEvent *)e;
    if (ke->key() == Key_Up) {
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
    } else if (ke->key() == Key_Down) {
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
    } else if (ke->key() == Key_Prior || ke->key() == Key_F9) {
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
    } else if (ke->key() == Key_Next || ke->key() == Key_F10) {
        m_pInput->clearFocus();
        setFocusProxy(m_pList);
        displayNextPage();
        m_bInInput = FALSE;
        Global::hideInputMethod();
        return FALSE;
    } else {
        if (ke->key() == Key_Escape)
            return close();
        if (ke->key() == Key_Enter) {
            if (!m_bInInput) {
                if (!m_pDisplay)
                    m_pDisplay = new IdiomDisplay(m_pInput->text(), this, "WordDetail",
                                                  WType_TopLevel | WStyle_Dialog, FALSE);
                m_pDisplay->displayWidget(m_index);
                connect(m_pDisplay, SIGNAL(pressCloseButton()), this, SLOT(captureFocus()));
            } else {
                procReturnPress();
            }
        }
        return NMQWidget::event(e);
    }
}

void IdiomWordList::procNextWord()
{
    m_pInput->clearFocus();
    setFocusProxy(m_pList);
    m_bInInput = FALSE;
    Global::hideInputMethod();
    m_bKeyNav = TRUE;
    procNextLine();
    m_bInInput = FALSE;
}

void IdiomWordList::procNextLine()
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

void IdiomWordList::procPrevLine()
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

void IdiomWordList::procTextChanged(const QString &text)
{
    getDataAndDsp(text);
    if ((unsigned int)m_row <= m_index)
        displayWordContent(m_index - m_row);
    if (m_bFound != TRUE) {
        m_bInInput = TRUE;
        m_pList->clearFocus();
        return;
    }
    if (m_index >= (unsigned int)m_row)
        m_index -= m_row;
    m_bInInput = FALSE;
    m_row = 0;
    m_pList->setCurrentItem(0);
    m_pList->setSelected(m_row, TRUE);
}

/* The input line takes the text handed over by show(). */
void IdiomWordList::displayWidget()
{
    m_pInput->setText(m_text);
    procTextChanged(m_pInput->text());
}

void IdiomWordList::show(QString text)
{
    m_bInInput = TRUE;
    m_row = 0;
    m_index = 0;
    m_text = text;
    displayWidget();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    QWidget::show();
}

QString IdiomWordList::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("DictSet");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("Histroyrecord");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("Newword");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

IdiomWordList::IdiomWordList(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pParser(0), m_pInput(0), m_pDisplay(0),
      m_pList(0), m_pScrollBar(0), m_pView(0), m_pSetup(0), m_pContent(0)
{
    m_opieDir = getenv("OPIEDIR");
    QString imageDir = QString(m_opieDir) + "/pics/np1000/dict/";
    if (!m_pParser)
        m_pParser = new IDIOMParser(imageDir, 16);
    m_count = IdiomGetWordCount();
    SetCustomButtons(3);
    initLineEdit();
    initListBox();
    initScrollBar();
    initTextView();
    setCaption(tr("成语大辞典"));
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 215);
    move(-1, -1);
}

void IdiomWordList::proNewWord()
{
    Global::hideInputMethod();
    Global::execute(QString("newword"));
}

/* The list keeps the row the window chose. */
void IdiomWordList::procSelectionChanged(QListBoxItem *item)
{
    if (item != 0 && m_bKeyNav != TRUE) {
        m_pList->setCurrentItem(m_row);
    } else {
        m_bKeyNav = FALSE;
        m_pList->setCurrentItem(m_row);
    }
    m_pList->setSelected(m_row, TRUE);
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void IdiomWordList::resizeEvent(QResizeEvent *e)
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
