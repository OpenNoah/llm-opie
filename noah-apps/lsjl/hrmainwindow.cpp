/*
 * hrmainwindow.cpp: HRMainWindow (see hrmainwindow.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qscrollbar.h>
#include <qmessagebox.h>
#include <qimage.h>
#include <qevent.h>
#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <dictquery.h>
#include <dictdataparser.h>
#include <metaengine.h>
#include "../../noah-libs/libDictQueryServer/dictqueryserver.h"
#include "hrmainwindow.h"
#include "hrglobal.h"
#include "nmcommonwidget.h"

/* Rows of the list. */
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#define ROWS rows()
#define ROWS_MAX NOAH_ROWS_MAX
#else
#define ROWS 10
#define ROWS_MAX ROWS
#endif

HRMainWindow::HRMainWindow(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_list(0), m_view(0), m_scroll(0)
{
    m_first = 0;
    m_row = 0;
    m_total = 0;
    m_ready = TRUE;
    setCaption(QObject::tr("History Record"));
    setFixedSize(320, 214);
    HRGetWordNum(&m_total);
    m_words = (HRWord *)malloc(ROWS_MAX * sizeof(HRWord));
    m_list = new QListBox(this);
    m_list->setGeometry(0, 0, 145, 214);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setVScrollBarMode(QScrollView::AlwaysOff);
    m_list->setFrameStyle(QFrame::NoFrame);
    m_list->setFrameRect(QRect(3, 0, m_list->width(), m_list->height()));
    m_list->setBackgroundColor(QColor(white));
#ifdef NOAH_HOST_PORT
    m_list->installEventFilter(this);
#endif
    connect(m_list, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procPressed(QListBoxItem *)));
    m_scroll = new QScrollBar(this);
    m_scroll->setGeometry(145, 0, 15, 214);
    m_scroll->setTracking(TRUE);
    m_scroll->setMinValue(0);
    if (m_total > ROWS)
        m_scroll->setMaxValue(m_total - 1);
    else
        m_scroll->setMaxValue(0);
    m_scroll->setLineStep(1);
    m_scroll->setPageStep(ROWS);
    connect(m_scroll, SIGNAL(sliderReleased()), this, SLOT(procSliderReleased()));
    connect(m_scroll, SIGNAL(nextLine()), this, SLOT(procNextLine()));
    connect(m_scroll, SIGNAL(prevLine()), this, SLOT(procPrevLine()));
    connect(m_scroll, SIGNAL(nextPage()), this, SLOT(procNextPage()));
    connect(m_scroll, SIGNAL(prevPage()), this, SLOT(procPrevPage()));
    m_view = new NMQTextView(this);
    m_view->setGeometry(160, 0, 160, 214);
    m_view->setTextFormat(RichText);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setVScrollBarMode(QScrollView::AlwaysOff);
    m_view->setFrameStyle(QFrame::NoFrame);
    m_view->setFrameRect(QRect(3, 0, m_view->width(), m_view->height()));
    m_view->setBackgroundColor(QColor(white));
    m_view->setDisabled(TRUE);
    if (m_total != 0) {
        displayWordList();
        displayWordContent();
        m_list->setSelected(m_row, TRUE);
        m_scroll->setValue(m_first);
    }
    connect(DictQueryServer::Instance(DICT_HISTORY), SIGNAL(ReceiveMessage(const QString &)),
            this, SLOT(procReceiveMessage(const QString &)));
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    Global::hideInputMethod();
    setFocusProxy(m_list);
    SetCustomButtons(1);
    clearWFlags(WStyle_Minimize);
}

HRMainWindow::~HRMainWindow()
{
    if (m_list != 0) {
        delete m_list;
        m_list = 0;
    }
    if (m_scroll != 0) {
        delete m_scroll;
        m_scroll = 0;
    }
    if (m_view != 0) {
        delete m_view;
        m_view = 0;
    }
}

void HRMainWindow::closeEvent(QCloseEvent *e)
{
    free(m_words);
    m_words = 0;
    QWidget::closeEvent(e);
}

QImage HRMainWindow::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    QString s;
    bool pressed = (state & QWSButton::MouseOver) == QWSButton::MouseOver && (state & QWSButton::Clicked);
    s.append("/pics/np1000/dict/");
    if (pressed) {
        switch (button) {
        case WindowDecorationInterface::ExtraA:
            s.append("clear_clk.png");
            break;
        }
    } else {
        switch (button) {
        case WindowDecorationInterface::ExtraA:
            s.append("clear.png");
            break;
        }
    }
    return QImage(Dict_qembed_findData(s.ascii()));
}

QString HRMainWindow::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString s = "";
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        s = QObject::tr("delete all");
        break;
    default:
        s = NMTitleButtonsInterface::GetButtonTip(button);
        break;
    }
    return s;
}

bool HRMainWindow::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_F12:
            close();
            break;
        case Key_Escape:
            close();
            break;
        case Key_PageUp:
        case Key_F9:
            if (m_total != 0)
                prevPage();
            break;
        case Key_PageDown:
        case Key_F10:
            if (m_total != 0)
                nextPage();
            break;
        case Key_Up:
            if (m_total != 0)
                prevWord();
            break;
        case Key_Down:
            if (m_total != 0)
                nextWord();
            break;
        case Key_Enter:
            if (m_total != 0) {
                m_row = m_list->currentItem();
                if (m_row != -1)
                    refresh();
            }
            break;
        }
    }
    return NMQWidget::event(e);
}

/* Not connected. */
void HRMainWindow::procSelectionChanged()
{
    m_row = m_list->currentItem();
    m_scroll->setValue(m_first + m_row);
    m_list->setSelected(m_row, TRUE);
    displayWordContent();
}

/* Not connected. */
void HRMainWindow::procValueChanged(int value)
{
    if ((unsigned int)value >= m_first + ROWS || (unsigned int)value < m_first) {
        if (m_row + (unsigned int)value >= m_total)
            m_row = 0;
        m_first = value;
        procSliderReleased();
    }
}

int HRMainWindow::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

void HRMainWindow::procNextLine()
{
    procSliderReleased();
}

void HRMainWindow::procPrevLine()
{
    procSliderReleased();
}

/* The scroll bar's value is the index of the first word shown. */
void HRMainWindow::procSliderReleased()
{
    m_first = m_scroll->value();
    if (m_first + m_row >= m_total)
        m_row = 0;
    displayWordList();
    displayWordContent();
    m_list->setSelected(m_row, TRUE);
    m_ready = TRUE;
}

void HRMainWindow::procPressed(QListBoxItem *item)
{
    if (item != 0) {
        m_row = m_list->index(item);
        refresh();
    }
}

/* Show the marked word and open it in its dictionary. */
void HRMainWindow::refresh()
{
    HRWord word;
    unsigned short size = sizeof(HRWord);
    memset(&word, 0, size);
    memcpy(&word, m_words + m_row, size);
    displayWordContent();
    m_scroll->setValue(m_first + m_row);
    m_list->setSelected(m_row, TRUE);
    DictQueryClient::Query(word.index, (E_NM_DICTNAME)word.dict);
}

void HRMainWindow::prevWord()
{
    if (!m_ready)
        return;
    m_ready = FALSE;
    if (m_row == 0) {
        if (m_first != 0) {
            m_first--;
            displayWordList();
            m_scroll->setValue(m_first + m_row);
            m_list->setSelected(m_row, TRUE);
        } else {
            m_ready = TRUE;
            return;
        }
    } else {
        m_row--;
    }
    displayWordContent();
    m_ready = TRUE;
}

void HRMainWindow::nextWord()
{
    if (m_first + m_row < m_total - 1) {
        if (!m_ready)
            return;
        m_ready = FALSE;
        if (m_row == ROWS - 1) {
            m_first++;
            displayWordList();
            m_scroll->setValue(m_first + m_row);
            m_list->setSelected(m_row, TRUE);
        } else {
            m_row++;
        }
        displayWordContent();
        m_ready = TRUE;
    }
}

int HRMainWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

void HRMainWindow::procNextPage()
{
    nextPage();
}

void HRMainWindow::nextPage()
{
    if (m_total - m_first > ROWS) {
        if (m_total - m_first - m_row <= ROWS + 1)
            m_row = 0;
        m_first += ROWS;
        displayWordList();
        displayWordContent();
        m_scroll->setValue(m_first + m_row);
        m_list->setSelected(m_row, TRUE);
    }
}

void HRMainWindow::procPrevPage()
{
    prevPage();
}

void HRMainWindow::prevPage()
{
    if (m_first >= ROWS)
        m_first -= ROWS;
    else if (m_first == 0)
        m_row = 0;
    else
        m_first = 0;
    displayWordList();
    displayWordContent();
    m_scroll->setValue(m_first + m_row);
    m_list->setSelected(m_row, TRUE);
}

void HRMainWindow::reload()
{
    free(m_words);
    m_words = 0;
    HRGetWordNum(&m_total);
    m_words = (HRWord *)malloc(ROWS_MAX * sizeof(HRWord));
    if (m_total > ROWS)
        m_scroll->setMaxValue(m_total - 1);
    else
        m_scroll->setMaxValue(0);
    if (m_total != 0) {
        displayWordList();
        displayWordContent();
        m_list->setSelected(m_row, TRUE);
        m_scroll->setValue(m_first);
    }
}

/* Read and show ROWS words from m_first on. */
void HRMainWindow::displayWordList()
{
    int unused;
    unsigned short num = 0;
    QString s;
    memset(m_words, 0, ROWS * sizeof(HRWord));
    num = HRGetWordList(m_first, ROWS, m_words, ROWS * sizeof(HRWord));
    m_list->clear();
    for (unsigned short i = 0; i < num; i++) {
        s = getWordFromDicts(i);
        m_list->insertItem(s);
    }
}

/* The headword of the word in this row. */
QString HRMainWindow::getWordFromDicts(unsigned short row) const
{
    unsigned short size = sizeof(HRWord);
    HRWord word;
    ParserBase *parser = 0;
    char buf[256] = { 0 };
    QString s;
    memset(&word, 0, size);
    memcpy(&word, m_words + row, size);
    Meta_GetHeadwordByIndex(word.dict, 0, word.index, sizeof(buf), buf);
    parser = ParseFactory::Produce((E_NM_DICTNAME)word.dict);
#ifdef NOAH_HOST_PORT
    if (parser == 0)
        return "?";
#endif
    s = parser->ParseHeadword(buf);
    return s;
}

/* A dictionary sent a message: it may have added words. */
void HRMainWindow::procReceiveMessage(const QString &)
{
    printf("reloading data...\n");
    HRUnInit();
    if (HRInit() == TRUE)
        reload();
}

void HRMainWindow::displayWordContent()
{
    getContentFromDicts(m_row);
}

/* Show the entry of the word in this row. */
void HRMainWindow::getContentFromDicts(unsigned short row)
{
    HRWord *word = 0;
    unsigned short size = sizeof(HRWord);
    void *entry = 0;
    ParserBase *parser = 0;
    word = (HRWord *)malloc(size);
    if (word != 0) {
        memset(word, 0, size);
        memcpy(word, m_words + row, size);
        entry = Meta_GetEntryByIndex(word->dict, 0, word->index);
        parser = ParseFactory::Produce((E_NM_DICTNAME)word->dict);
#ifdef NOAH_HOST_PORT           /* a word of an unknown dictionary */
        if (parser == 0 || entry == 0) {
            m_view->setText("");
            if (entry != 0)
                Meta_FreeEntry(word->dict, entry);
            free(word);
            return;
        }
#endif
        m_view->setText(parser->Parse((unsigned char *)entry));
        Meta_FreeEntry(word->dict, entry);
        free(word);
        word = 0;
    }
}

void HRMainWindow::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        procDeleteAll();
        break;
    }
}

void HRMainWindow::procDeleteAll()
{
    if (m_total != 0) {
        if (QMessageBox::information(0, "", QObject::tr("delete all?"), 3, 4) == 3) {
            HRDeleteAll((g_HR_ptGlobalBar->opieDir + "/Settings/" + "HistoryRecord.bin").ascii());
            m_list->clear();
            m_view->setText("");
            m_scroll->setMaxValue(0);
            m_first = 0;
            m_row = 0;
            m_total = 0;
        }
    }
}

bool HRMainWindow::eventFilter(QObject *, QEvent *e)
{
#ifdef NOAH_HOST_PORT           /* event() turns the page; the list would then mark another word */
    if (e->type() == QEvent::KeyPress
        && (((QKeyEvent *)e)->key() == Key_PageUp || ((QKeyEvent *)e)->key() == Key_PageDown))
        return TRUE;
#endif
    return FALSE;
}

#ifdef NOAH_HOST_RESIZE
/* The rows that fit, the vendor's 10 at the device's size. */
int HRMainWindow::rows() const
{
    if (m_list == 0 || (width() <= 324 && height() >= 205 && height() <= 245))
        return 10;
    const int h = m_list->count() ? m_list->itemHeight(0) : 0;
    return QMIN(QMAX(m_list->height() / (h > 0 ? h : 21), 1), ROWS_MAX);
}

/* Another size: as many rows as fit, the marked word among them. */
void HRMainWindow::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (m_list == 0 || m_view == 0 || m_words == 0)
        return;
    m_list->setFrameRect(QRect(3, 0, m_list->width(), m_list->height()));
    m_view->setFrameRect(QRect(3, 0, m_view->width(), m_view->height()));
    if (m_total == 0 || (int)m_list->count() == ROWS)
        return;
    const int n = ROWS, word = m_first + QMAX(m_row, 0);
    if (m_first + n > m_total)
        m_first = QMAX(m_total - n, 0);
    if (word - m_first >= n)
        m_first = word - n + 1;
    m_row = word - m_first;
    displayWordList();
    m_list->setSelected(m_row, TRUE);
    m_scroll->setMaxValue(m_total > n ? m_total - 1 : 0);
    m_scroll->setPageStep(n);
}
#endif
