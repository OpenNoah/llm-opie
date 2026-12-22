/*
 * wordlist.cpp: GCWordList, the word list window (see wordlist.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qtimer.h>
#include <qscrollbar.h>
#include <qtextview.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "wordlist.h"
#include "display.h"
#include "dictdataparser.h"
#include "dictsetup.h"
#include "dictquery.h"
#include "dictengine.h"
#include "dictdataparser.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#define LIST_ROWS noahListRows(m_pList)
#else
#define LIST_ROWS 8             /* the rows of the word list */
#endif

/* The title buttons' widths: ExtraA (settings), ExtraB (history), ExtraC
   (word book). */
static const int s_buttonWidths[3] = { 40, 40, 47 };

int GCWordList::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

GCWordList::~GCWordList()
{
    if (m_pUnused) {
        delete m_pUnused;
        m_pUnused = 0;
    }
}

/* Looks text up; the list starts at the found entry or the nearest one. */
void GCWordList::getDataAndDsp(const QString &text)
{
    unsigned int index = 0;
    int ret = GCSearchWordIndexByEnter(QTextCodec::codecForName("gbk")->fromUnicode(text).data(), 1, &index);
    if (ret == 1 || text.isNull() || text.isEmpty())
        m_bNotFound = FALSE;
    else
        m_bNotFound = TRUE;
    displayWordList(index);
    displayWordContent(index);
    m_index = index;
}

/* As GCAttrDisplay::delSomechar, for a 51-byte headword. */
void GCWordList::delSomechar(char *s)
{
    int i = 0;
    int j = 0;
    if (s == 0)
        return;
    char src[51] = { 0 };
    char dst[51];
    memset(dst, 0, 51);
    if (*s == '\0')
        return;
    memcpy(src, s, 51);
    for (i = 0; src[i] != '\0'; i++) {
        if (src[i] == '\b') {
            dst[j++] = (char)0xff;
            dst[j++] = src[++i];
            dst[j++] = src[++i];
            i++;
            while (src[i] != '\b') {
                dst[j] = (char)0xff;
                dst[j + 1] = src[i];
                dst[j + 2] = src[i + 1];
                j += 3;
                i += 2;
            }
        } else {
            dst[j++] = src[i];
        }
    }
    memset(s, 0, 51);
    memcpy(s, dst, 51);
}

void GCWordList::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);
}

int GCWordList::GetButtonWidth(WindowDecorationInterface::Button b)
{
    return s_buttonWidths[((unsigned int)b - WindowDecorationInterface::ExtraA) % 3];
}

GCWordList::GCWordList(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pUnused(0)
{
    setFixedSize(320, 214);
    setCaption(QObject::tr("ancientchi"));
    m_bUnused1 = TRUE;
    m_bUnused2 = FALSE;
    m_bNotFound = FALSE;
    m_pDisplay = 0;

    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setDefInputMethods(0x3910, g_GC_wInputMethod);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(QObject::tr("Enter"));
    m_pInput->setMaxLength(30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(procTextChanged( const QString & )));
    setFocusProxy(m_pInput);

    m_pList = new NMListBox(this, 0, 0);
    m_pList->setGeometry(0, 30, 145, 183);
    m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setFrameStyle(QFrame::NoFrame);
    connect(m_pList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procPressed(QListBoxItem *)));

    m_pScrollBar = new QScrollBar(this, 0);
    m_pScrollBar->setGeometry(145, 30, 15, 183);
    m_pScrollBar->setTracking(TRUE);
    m_pScrollBar->setMinValue(0);
    m_pScrollBar->setMaxValue(GC_LAST_INDEX);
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
    m_pView->setEnabled(FALSE);
    m_pView->setFrameStyle(QFrame::NoFrame);

    getDataAndDsp(g_GC_Enter);
    m_row = 0;
    if (!m_bNotFound)
        m_pList->setSelected(0, TRUE);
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

void GCWordList::displayWordContent(unsigned int index)
{
    char *buf = (char *)malloc(0x4e8);
    memset(buf, 0, 0x4e8);
    GCGetWordContentByIndex(index, buf);
    m_pView->setText(ParseFactory::Produce(DICT_ANCIENTCHI)->Parse(buf));
    free(buf);
}

QString GCWordList::GetButtonTip(WindowDecorationInterface::Button b)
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
        tip = QObject::tr("Click to open wordbood");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void GCWordList::launchHistory()
{
    DictQueryClient::Query(QString(""), DICT_HISTORY);
}

void GCWordList::procSelectionChanged()
{
    m_row = m_pList->currentItem();
    displayWordContent(m_index + m_row);
    m_pScrollBar->setValue(m_index + m_row);
}

void GCWordList::launchNewWord()
{
    Global::execute("newword");
}

/* Opens the entry window for row (and records the entry in the history).
   The entry window is created once and reused. */
void GCWordList::procSelected(int row)
{
    g_GC_dwWordIndex = row + m_index;
    displayWordContent(g_GC_dwWordIndex);
    HR_Init((g_GC_opiepath + "/Settings/" + "HistoryRecord.bin").ascii());
    HRWord w;
    w.dict = DICT_ANCIENTCHI;
    w.index = g_GC_dwWordIndex;
    HRAddAWord(&w);
    HR_UnInit();
    g_GC_wInputMethod = m_pInput->getCurrentInputMethod();
    if (m_pDisplay == 0)
        m_pDisplay = new GCDisplay(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pDisplay->initData();
    m_pDisplay->show();
}

void GCWordList::procPressed(QListBoxItem *item)
{
    qDebug("Rainleaf***********procPressed()\n");
    if (item == 0)
        return;
    m_bNotFound = FALSE;
    m_row = m_pList->index(item);
    m_pList->setSelected(m_row, TRUE);
    g_GC_dwWordIndex = m_index + m_row;
    procSelected(m_row);
}

/* The 8 headwords from index on. The parser is never deleted (vendor). */
void GCWordList::displayWordList(unsigned int index)
{
    QString dir = g_GC_opiepath + "/pics/np1000/dict/";
    GCParser *parser = new GCParser(dir, 16);
    char *list = (char *)malloc(LIST_ROWS * 51);
    memset(list, 0, LIST_ROWS * 51);
    int n = GCGetWordListByIndex(index, LIST_ROWS, list, LIST_ROWS * 51);
    char *word = (char *)malloc(51);
    m_pList->clear();
    /* the loop's types and != test as compiled (vendor) */
    for (unsigned short i = 0; i != n; i++) {
        memset(word, 0, 51);
        memcpy(word, list + (unsigned int)i * 51, 51);
        delSomechar(word);
        QString hw = parser->ParseHeadword(word);
        m_pList->insertItem(index + i, hw, -1);
    }
    free(list);
    free(word);
}

void GCWordList::procSliderReleased()
{
    m_index = m_pScrollBar->value();
    if (m_index + m_row > GC_LAST_INDEX)
        m_row = 0;
    displayWordList(m_index);
    displayWordContent(m_index + m_row);
    m_pList->setSelected(m_row, TRUE);
}

void GCWordList::procPrevPage()
{
    prevPage();
}

void GCWordList::procNextLine()
{
    m_pInput->clearFocus();
    Global::hideInputMethod();
    if (m_bNotFound) {
        m_bNotFound = FALSE;
        m_row = 0;
        m_pList->setSelected(0, TRUE);
    } else {
        if (m_index >= GC_LAST_INDEX)
            return;
        m_index++;
        if (m_index + m_row > GC_LAST_INDEX)
            m_row--;
        displayWordList(m_index);
    }
    m_pScrollBar->setValue(m_index + m_row);
    m_pList->setSelected(m_row, TRUE);
    displayWordContent(m_index + m_row);
}

void GCWordList::procNextPage()
{
    nextPage();
}

void GCWordList::procPrevLine()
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

void GCWordList::prevWord()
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
        if (m_row > 0)
            m_row--;
        m_pList->setSelected(m_row, TRUE);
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

bool GCWordList::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Enter:
            if (!m_bNotFound) {
                m_row = m_pList->currentItem();
                procSelected(m_row);
            } else {
                m_pInput->clearFocus();
                Global::hideInputMethod();
                if (QMessageBox::information(this, QObject::tr("word not found"), QObject::tr("search all?"),
                                             QMessageBox::Yes, QMessageBox::No) == QMessageBox::Yes) {
                    QString word(QTextCodec::codecForName("gbk")->fromUnicode(m_pInput->text()).data());
                    DictQueryClient::Query(word, DICT_SOUCI);
                }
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
    }
    return NMQWidget::event(e);
}

void GCWordList::nextWord()
{
    m_pInput->clearFocus();
    Global::hideInputMethod();
    if (m_bNotFound) {
        m_bNotFound = FALSE;
        m_row = 0;
        m_pList->setSelected(0, TRUE);
    } else {
        if (m_index + m_row >= GC_LAST_INDEX)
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

void GCWordList::nextPage()
{
    m_bNotFound = FALSE;
    m_pInput->clearFocus();
    Global::hideInputMethod();
    if (GC_LAST_INDEX - m_index < LIST_ROWS)
        return;
    if (GC_LAST_INDEX - m_index - m_row < LIST_ROWS + 1)
        m_row = 0;
    m_index += LIST_ROWS;
    displayWordList(m_index);
    displayWordContent(m_index + m_row);
    m_pScrollBar->setValue(m_index + m_row);
    m_pList->setSelected(m_row, TRUE);
}

void GCWordList::prevPage()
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

/* Scrolling within the shown page changes nothing. */
void GCWordList::procValueChanged(int value)
{
    if ((unsigned int)value < m_index + LIST_ROWS && m_index <= (unsigned int)value)
        return;
    if ((unsigned int)(value + m_row) > GC_LAST_INDEX)
        m_row = 0;
    m_index = value;
    procSliderReleased();
}

void GCWordList::ButtonClicked(WindowDecorationInterface::Button b)
{
    m_pInput->setFocus();
    switch (b) {
    case WindowDecorationInterface::ExtraB:
        Global::hideInputMethod();
        QTimer::singleShot(0, this, SLOT(launchHistory()));
        break;
    case WindowDecorationInterface::ExtraC:
        Global::hideInputMethod();
        QTimer::singleShot(0, this, SLOT(launchNewWord()));
        break;
    case WindowDecorationInterface::ExtraA:
        Global::hideInputMethod();
        /* never deleted (vendor) */
        m_pSetup = new SetupDialog(this, "Settings", TRUE);
        m_pSetup->show();
        break;
    default:
        break;
    }
}

/* The picture of a title button: setting for ExtraA, review for ExtraB,
   newword for ExtraC. */
QString GCWordList::loadBtnPic(WindowDecorationInterface::Button b, QString setting, QString review,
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

void GCWordList::procTextChanged(const QString &text)
{
    getDataAndDsp(text);
    m_row = 0;
    if (!m_bNotFound)
        m_pList->setSelected(0, TRUE);
    m_pScrollBar->setValue(m_index);
}

QImage GCWordList::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    bool pressed = (state & 1) && (state & 2);
    path += QString("/pics/np1000/dict/");
    if (pressed)
        path += loadBtnPic(b, QString("setting_clk.png"), QString("review_clk.png"), QString("newword_clk.png"));
    else
        path += loadBtnPic(b, QString("setting.png"), QString("review.png"), QString("newword.png"));
    return QImage(Dict_qembed_findData(path.latin1()));
}

void GCWordList::setText(const QString &text)
{
    m_pInput->setText(text);
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void GCWordList::resizeEvent(QResizeEvent *e)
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
