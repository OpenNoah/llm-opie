/*
 * wbwordlistwnd.cpp: WBWordListWnd (see wbwordlistwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qlabel.h>
#include <qscrollbar.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qtextcodec.h>
#include <dictdataparser.h>
#include <metaengine.h>
#include "wbwordlistwnd.h"
#include "wblistbox.h"
#include "wbglobal.h"
#include "nmcommonwidget.h"

/* Rows of the list. */
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#define ROWS noahListRows(m_list)
#else
#define ROWS 8
#endif

/* Keeps the page keys from the list: WBWordListWnd::event handles them. */
class ListPageKeyEater : public QObject
{
public:
    ListPageKeyEater(QObject *parent = 0, const char *name = 0) : QObject(parent, name) {}
    bool eventFilter(QObject *, QEvent *e)
    {
        if (e->type() == QEvent::KeyPress) {
            if (((QKeyEvent *)e)->key() == Key_PageUp || ((QKeyEvent *)e)->key() == Key_PageDown)
                return TRUE;
        }
        return FALSE;
    }
};

struct WBWordListWndPrivate {
    ListPageKeyEater *eater;
    bool noScroll;                  /* procValueChanged does nothing (never set) */
};

void WBWordListWnd::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        procDeleteWord();
        break;
    }
}

WBWordListWnd::~WBWordListWnd()
{
}

void WBWordListWnd::nextWord()
{
    if (m_index < m_total - 1) {
        m_index++;
        if (m_row == ROWS - 1) {
            m_scroll->setValue(m_scroll->value() + 1);
        } else {
            m_row++;
            getContentFromDicts(m_index);
        }
    }
}

WBWordListWnd::WBWordListWnd(QWidget *parent, const char *name)
    : NMQWidget(parent, name, WType_TopLevel | WStyle_Dialog, FALSE), d(0)
{
    d = new WBWordListWndPrivate;
    d->noScroll = FALSE;
    d->eater = new ListPageKeyEater(this);
    m_unused = TRUE;
    qt_vendor_reserved = TRUE;
    m_total = 0;
    m_row = 0;
    m_index = 0;
    m_group = 0;
    m_words = 0;
#ifdef NOAH_HOST_RESIZE
    m_list = 0;
#endif
    setCaption(tr("wordbook"));
    setFixedSize(320, 214);
    QString dir = WB_opiepath + "/data/";
    char path[256];
    strcpy(path, dir.ascii());
    Meta_DictInit(path);
    m_title = new QLabel(this);
    m_title->setGeometry(37, 2, 283, 26);
    m_count = new QLabel(this);
    m_count->setGeometry(296, 2, 24, 26);
    m_list = new WBListBox(this);
    m_list->setFocus();
    m_list->setFrameStyle(QFrame::NoFrame);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setVScrollBarMode(QScrollView::AlwaysOff);
    m_list->setGeometry(0, 30, 144, 184);
    m_list->installEventFilter(d->eater);
    connect(m_list, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procWordListClicked(QListBoxItem *)));
    m_scroll = new QScrollBar(this);
    m_scroll->setGeometry(144, 30, 16, 184);
    m_scroll->setTracking(TRUE);
    m_scroll->setLineStep(1);
    m_scroll->setPageStep(ROWS);
    connect(m_scroll, SIGNAL(valueChanged(int)), this, SLOT(procValueChanged(int)));
    connect(m_scroll, SIGNAL(nextLine()), this, SLOT(procNextWord()));
    connect(m_scroll, SIGNAL(prevLine()), this, SLOT(procPrevWord()));
    m_view = new NMQTextView(this);
    m_view->setGeometry(160, 30, 160, 184);
    m_view->setFixedSize(m_view->width(), m_view->height());
    m_view->setTextFormat(RichText);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setVScrollBarMode(QScrollView::AlwaysOff);
    m_view->setFrameStyle(QFrame::NoFrame);
    m_view->viewport()->setEnabled(FALSE);
    move(-1, -1);
    SetCustomButtons(1);
}

void WBWordListWnd::procWordListClicked(QListBoxItem *item)
{
    if (item != 0 && m_list->index(item) != -1) {
        refresh();
        m_row = m_list->currentItem();
    }
}

void WBWordListWnd::initWordList(char *group)
{
    QString s;
    m_group = group;
    m_title->setText(GBK_CODEC->toUnicode(m_group));
    unsigned short count = 0;
    WBGetTotalNumOfGroup(language, m_group, &m_total);
    if (m_words != 0) {
        free(m_words);
        m_words = 0;
    }
    m_words = (tagWord *)malloc(m_total * sizeof(tagWord));
    memset(m_words, 0, m_total * sizeof(tagWord));
    if (WBReadWordListFromGroup(language, m_group, m_total, &count, m_words, m_total * sizeof(tagWord)) != WB_OK) {
        qDebug("******fail******");
        return;
    }
    m_scroll->setMinValue(0);
    if (m_total >= ROWS)
        m_scroll->setMaxValue(m_total - ROWS);
    else
        m_scroll->setMaxValue(0);
    if (m_total >= ROWS) {
        for (int i = 0; i < ROWS; i++) {
            s = getWordFromDicts(i);
            m_list->insertItem(s);
        }
    } else {
        for (int i = 0; i < m_total; i++) {
            s = getWordFromDicts(i);
            m_list->insertItem(s);
        }
    }
    m_list->setSelected(0, TRUE);
    m_count->setText(QString("%1").arg(m_total));
    getContentFromDicts(m_index);
}

void WBWordListWnd::paintEvent(QPaintEvent *)
{
    QPainter p;
    QFontMetrics fm(p.font());
    p.begin(this);
#ifdef NOAH_HOST_RESIZE
    QPixmap bg(Dict_qembed_findData("/pics/np1000/dict/DICT_INPUT_BG.png"));
    p.drawPixmap(0, 0, bg, 0, 0, 160, bg.height());
    for (int x = 160; x < width() - 160; x += 100)      /* the input field's inside */
        p.drawPixmap(x, 0, bg, 100, 0, 100, bg.height());
    p.drawPixmap(width() - 160, 0, bg, 160, 0, 160, bg.height());
#else
    p.drawPixmap(0, 0, QPixmap(Dict_qembed_findData("/pics/np1000/dict/DICT_INPUT_BG.png")));
#endif
    p.drawText(2, (fm.height() + 30) / 2, tr("group name"));
    p.end();
}

QString WBWordListWnd::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString s = "";
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        s = tr("删除单词");
        break;
    default:
        s = NMTitleButtonsInterface::GetButtonTip(button);
        break;
    }
    return s;
}

/* The scroll bar moved: show the words from value on. */
void WBWordListWnd::procValueChanged(int value)
{
    if (d->noScroll)
        return;
    short n;
    if (value + ROWS > (unsigned int)m_total)
        n = m_total - (value & 0xffff);
    else
        n = ROWS;
    m_list->clear();
    for (short i = 0; i < n; i++)
    {
        QString s = getWordFromDicts((value & 0xffff) + i);
        m_list->insertItem(s);
    }
    if (n < m_row)
        m_index = value;
    else
        m_index = m_row + value;
    getContentFromDicts(m_index);
    m_list->setSelected(m_row, TRUE);
}

/* Accel events. The page keys move the scroll bar, so that procValueChanged
   shows the page. */
bool WBWordListWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            free(m_words);
            m_words = 0;
            close();
            break;
        case Key_PageDown:
        case Key_F10:
            if (m_total > ROWS) {
                if (m_index + ROWS < m_total)
                    m_index = m_index + ROWS;
                else
                    {
                    int last = m_total - ROWS;
                    m_index = m_row + last;
                }
                m_scroll->setValue(m_index - m_row);
            }
            break;
        case Key_PageUp:
        case Key_F9:
            if (m_total > ROWS) {
                if (m_index - m_row >= ROWS)
                    m_index = m_index - ROWS;
                else
                    m_index = m_row;
                m_scroll->setValue(m_index - m_row);
            }
            break;
        case Key_Up:
            prevWord();
            break;
        case Key_Down:
            nextWord();
            break;
        case Key_Enter:
            if (m_list->count() != 0)
                refresh();
            break;
        }
    }
    return NMQWidget::event(e);
}

int WBWordListWnd::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 20;
}

/* The headword of word number index. */
QString WBWordListWnd::getWordFromDicts(unsigned short index) const
{
    char buf[128] = { 0 };
    QString s;
    tagWord word;
    memset(&word, 0, sizeof(word));
    memset(buf, 0, sizeof(buf));
    word = m_words[index];
    Meta_GetHeadwordByIndex(word.wDict, 0, word.dwIndex, sizeof(buf), buf);
#ifdef NOAH_HOST_PORT
    ParserBase *parser = ParseFactory::Produce((E_NM_DICTNAME)word.wDict);
    if (parser == 0)
        return "?";
    s = parser->ParseHeadword(buf);
#else
    s = ParseFactory::Produce((E_NM_DICTNAME)word.wDict)->ParseHeadword(buf);
#endif
    return s;
}

void WBWordListWnd::procNextWord()
{
}

void WBWordListWnd::prevWord()
{
    if (m_index != 0) {
        m_index--;
        if (m_row == 0) {
            m_scroll->setValue(m_scroll->value() - 1);
            m_list->setSelected(0, TRUE);
        } else {
            m_row--;
            getContentFromDicts(m_index);
        }
    }
}

void WBWordListWnd::procPrevWord()
{
}

QImage WBWordListWnd::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    QString s;
    if ((state & QWSButton::MouseOver) && (state & QWSButton::Clicked)) {
        switch (button) {
        case WindowDecorationInterface::ExtraA:
            s += "/pics/np1000/dict/delete_clk.png";
            break;
        }
    } else {
        switch (button) {
        case WindowDecorationInterface::ExtraA:
            s += "/pics/np1000/dict/delete.png";
            break;
        }
    }
    return QImage(Dict_qembed_findData(s.ascii()));
}

/* Show the marked word and open it in its dictionary. */
void WBWordListWnd::refresh()
{
    unsigned short first = m_index - m_row;
    m_index = first + m_list->currentItem();
    qDebug("****refresh2*****%d*******\n", m_index);
    tagWord word;
    memset(&word, 0, sizeof(word));
    word = m_words[m_index];
    getContentFromDicts(m_index);
    DictQueryClient::Query(word.dwIndex, (E_NM_DICTNAME)word.wDict);
}

/* Show the entry of word number index. */
void WBWordListWnd::getContentFromDicts(unsigned short index)
{
    tagWord *word = (tagWord *)malloc(sizeof(tagWord));
    if (word == 0)
        return;
    memset(word, 0, sizeof(tagWord));
    *word = m_words[index];
    ParserBase *parser = ParseFactory::Produce((E_NM_DICTNAME)word->wDict);
    if (parser == 0) {
        free(word);
        return;
    }
    void *entry = Meta_GetEntryByIndex(word->wDict, 0, word->dwIndex);
    if (entry == 0) {
        free(word);
        return;
    }
    if (language == WB_DICT_ENGLISH)
        parser->m_parts = 7;
    else
        parser->m_parts = 11;
    m_view->setText(parser->Parse(entry));
    Meta_FreeEntry(word->wDict, entry);
    free(word);
}

void WBWordListWnd::procDeleteWord()
{
    QString unused;
    tagWord word;
#ifdef NOAH_HOST_PORT
    if (m_words == 0 || m_total == 0)
        return;
#endif
    memset(&word, 0, sizeof(word));
    word = m_words[m_index];
    if (QMessageBox::information(this, tr("删除"), tr("删除此单词?"), 3, 4) == 3) {
        free(m_words);
        m_words = 0;
        if (WBDeleteWordFromGroup(language, m_group, &word) == WB_OK)
            qDebug("delete success");
        unsigned short count = 0;
        QString s;
        m_index = 0;
        m_row = 0;
        WBGetTotalNumOfGroup(language, m_group, &m_total);
        if (m_total == 0) {
            m_list->clear();
            m_view->setText("");
            m_count->setText("0");
#ifdef NOAH_HOST_PORT           /* the vendor goes on with word 0 of none */
            m_scroll->setMaxValue(0);
            return;
#endif
        }
        if (m_words != 0) {
            free(m_words);
            m_words = 0;
        }
        m_words = (tagWord *)malloc(m_total * sizeof(tagWord));
        memset(m_words, 0, m_total * sizeof(tagWord));
        if (WBReadWordListFromGroup(language, m_group, m_total, &count, m_words, m_total * sizeof(tagWord)) != WB_OK) {
            qDebug("******fail******");
            return;
        }
        m_scroll->setMinValue(0);
        if (m_total >= ROWS)
            m_scroll->setMaxValue(m_total - ROWS);
        else
            m_scroll->setMaxValue(0);
        m_scroll->setValue(0);
        m_list->clear();
        if (m_total >= ROWS) {
            for (int i = 0; i < ROWS; i++) {
                s = getWordFromDicts(i);
                m_list->insertItem(s);
            }
        } else {
            for (int i = 0; i < m_total; i++) {
                s = getWordFromDicts(i);
                m_list->insertItem(s);
            }
        }
        m_list->setSelected(0, TRUE);
        m_count->setText(QString("%1").arg(m_total));
        getContentFromDicts(m_index);
    }
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the marked word among
   them. */
void WBWordListWnd::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (m_list == 0 || m_words == 0 || !noahRowsChanged(m_list))
        return;
    const int rows = ROWS;
    const int last = QMAX(m_total - rows, 0);
    int first = QMIN(m_index - m_row, last);
    if (m_index - first >= rows)
        first = m_index - rows + 1;
    m_row = m_index - first;
    d->noScroll = TRUE;
    m_scroll->setMaxValue(last);
    m_scroll->setPageStep(rows);
    m_scroll->setValue(first);
    d->noScroll = FALSE;
    m_list->clear();
    for (int i = first; i < m_total && i < first + rows; i++)
        m_list->insertItem(getWordFromDicts(i));
    m_list->setSelected(m_row, TRUE);
}
#endif
