/*
 * wordlist.cpp: NETWordList, the word list window (see wordlist.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <string.h>
#include <qtimer.h>
#include <qscrollbar.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "wordlist.h"
#include "display.h"
#include "dictsetup.h"
#include "dictquery.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#define LIST_ROWS noahListRows(m_pList)
#else
#define LIST_ROWS 8             /* the rows of the word list */
#endif

unsigned int g_dwWordMax;

/* The title buttons' widths: ExtraA (settings), ExtraB (history), ExtraC
   (word book). */
static const int s_buttonWidths[3] = { 40, 40, 47 };

void NETWordList::procSelectionChanged(QListBoxItem *)
{
    initTextView();
}

void NETWordList::createListWidget()
{
    m_pList = new NMListBox(this, 0, 0);
    m_pList->setGeometry(0, 30, 145, 183);
    m_pList->setFrameStyle(QFrame::NoFrame);
    m_pList->setCurrentItem(0);
    m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setVScrollBarMode(QScrollView::AlwaysOff);
    connect(m_pList, SIGNAL(clicked ( QListBoxItem *)), this, SLOT(procWordListClicked( QListBoxItem * )));
    m_pScrollBar = new QScrollBar(this, 0);
    m_pScrollBar->setGeometry(145, 30, 15, 183);
    m_pScrollBar->setTracking(TRUE);
    m_pScrollBar->setMinValue(0);
    m_pScrollBar->setMaxValue(g_dwWordMax - 1);
    m_pScrollBar->setValue(0);
    m_pScrollBar->setLineStep(0);   /* the arrows' steps come from nextLine() / prevLine() */
    m_pScrollBar->setPageStep(LIST_ROWS);
    connect(m_pScrollBar, SIGNAL(valueChanged(int)), this, SLOT(procValueChanged(int)));
    connect(m_pScrollBar, SIGNAL(nextLine()), this, SLOT(procNextLine()));
    connect(m_pScrollBar, SIGNAL(prevLine()), this, SLOT(procPrevLine()));
    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(162, 30, 156, 183);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->viewport()->setEnabled(FALSE);
}

/* A tap on a row (or Enter) opens the entry window on it. */
void NETWordList::procWordListClicked(QListBoxItem *item)
{
    if (item == 0)
        return;
    m_bFound = TRUE;
    m_dwCurrItem = m_pList->ID(item);
    m_iHighlightItem = m_pList->currentItem();
    g_NET_dwWordIndex = m_dwCurrItem;
    initTextView();
    showDisplay();
}

/* The scroll bar moved: value becomes the first row's entry. */
void NETWordList::procValueChanged(int value)
{
    if (m_bNoScroll) {
        m_bWordReady = TRUE;
        m_bLineReady = TRUE;
        return;
    }
    qDebug("*******procValueChanged::%d*********\n", value);
    m_pList->clear();
    memset(m_words, 0, sizeof(m_words));
    short n;
    if ((unsigned int)value + LIST_ROWS > g_dwWordMax - 1)
        n = g_dwWordMax - value;
    else
        n = LIST_ROWS;
    NET_GetWordlistByIndex(value, 0, n, sizeof(m_words), (char *)m_words);
    m_pList->clear();
    for (short i = 0; i < n; i++)
        m_pList->insertItem(m_words[i].index, QTextCodec::codecForName("gbk")->toUnicode(m_words[i].word), -1);
    if (m_iHighlightItem > n) {
        if (m_bFound)
            m_pList->setSelected(0, TRUE);
        m_dwCurrItem = value;
    } else if (m_bFound) {
        m_pList->setSelected(m_iHighlightItem, TRUE);
        m_dwCurrItem = value + m_iHighlightItem;
    } else {
        m_dwCurrItem = value;
    }
    initTextView();
    m_bWordReady = TRUE;
    m_bLineReady = TRUE;
}

/* Whether text has a wildcard ('?' or '*'). */
bool NETWordList::adjustWildcard(QString &text)
{
    if (text.find('?') >= 0)
        return TRUE;
    return text.find('*') >= 0;
}

/* The Down key. */
void NETWordList::procNextWord()
{
    m_bFound = TRUE;
    if (m_pInput->hasFocus() && m_dwCurrItem == 0) {
        m_dwCurrItem = 1;
        m_pList->setSelected(m_iHighlightItem + 1, TRUE);
        initTextView();
        m_iHighlightItem = m_pList->currentItem();
    } else {
        setFocusProxy(m_pList);
        m_pInput->clearFocus();
        Global::hideInputMethod();
        if (m_iHighlightItem == -1) {
            m_iHighlightItem = 0;
            m_pList->setSelected(0, TRUE);
            initTextView();
            qDebug("m_iHighlightItem == -1\n");
        } else if (m_dwCurrItem >= g_dwWordMax - 1) {
            qDebug("m_dwCurrItem  >= g_dwWordMax\n");
        } else if (m_iHighlightItem == LIST_ROWS - 1) {
            if (m_bWordReady) {
                m_bWordReady = FALSE;
                m_dwCurrItem++;
                m_pScrollBar->setValue(m_dwCurrItem - (LIST_ROWS - 1));
                qDebug("m_iHighlightItem == NET_PAGE_NUM_MAX\n");
                m_pList->setSelected(m_iHighlightItem, TRUE);
            }
        } else {
            m_dwCurrItem++;
            qDebug("m_iHighlightItem != NET_PAGE_NUM_MAX\n");
            m_pList->setSelected(m_iHighlightItem + 1, TRUE);
            initTextView();
            m_iHighlightItem = m_pList->currentItem();
        }
    }
    m_pInput->clearFocus();
    setFocusProxy(m_pList);
    Global::hideInputMethod();
}

/* Looks text up; the list starts at the found entry. An empty input shows
   the first entry; in an English-Chinese dictionary so does one that does not
   start with a Latin-1 character. */
void NETWordList::getDataAndDsp(const QString &text)
{
    QString start("");
    QString head("");
    QString unused("");
    unsigned int index;
    bool ce = g_engine;
    if (text.isNull() || text.isEmpty()) {
        index = 0;
    } else if (!ce) {
        char c = m_pInput->text().at(0).latin1();
        if (c == 0)
            index = 0;
        else
            index = NET_GetEntryIndexByHeadword(QTextCodec::codecForName("gbk")->fromUnicode(text).data(), 1);
    } else {
        index = NET_GetEntryIndexByHeadword(QTextCodec::codecForName("gbk")->fromUnicode(text).data(), 1);
    }
    displayWordList(index);
    m_dwCurrItem = index;
    m_bNoScroll = TRUE;
    m_pScrollBar->setValue(m_dwCurrItem);
    m_bNoScroll = FALSE;
    QString first = m_pList->text(0);
    if (first.isNull() || first.isEmpty())
        return;
    head = QString(QTextCodec::codecForName("gbk")->fromUnicode(first.upper()));
    start = QString(QTextCodec::codecForName("gbk")->fromUnicode(text.upper()));
    int pos = head.find('-');
    while (pos >= 0) {
        head.remove(pos, 1);
        pos = head.find('-');
    }
    pos = head.find('.');
    while (pos >= 0) {
        head.remove(pos, 1);
        pos = head.find('.');
    }
    pos = head.find('(');
    while (pos >= 0) {
        head.remove(pos, head.find(')') - pos + 1);
        pos = head.find('(');
    }
    head = head.upper();
    pos = start.find('-');
    while (pos >= 0) {
        start.remove(pos, 1);
        pos = start.find('-');
    }
    /* Vendor bug: the first '.' and '(' are searched in head, which has none
       left, so the input keeps its own. */
    pos = head.find('.');
    while (pos >= 0) {
        start.remove(pos, 1);
        pos = start.find('.');
    }
    pos = head.find('(');
    while (pos >= 0) {
        start.remove(pos, start.find(')') - pos + 1);
        pos = start.find('(');
    }
    if (head.startsWith(start)) {
        m_bFound = TRUE;
        m_iHighlightItem = 0;
    } else {
        m_bFound = FALSE;
        m_iHighlightItem = -1;
    }
    m_pList->setSelected(0, m_bFound);
    initTextView();
}

/* The headwords of the 8 entries from index on. */
void NETWordList::displayWordList(unsigned int index)
{
    memset(m_words, 0, sizeof(m_words));
    unsigned short n = NET_GetWordlistByIndex(index, 0, LIST_ROWS, sizeof(m_words), (char *)m_words);
    m_pList->clear();
    for (unsigned short i = 0; i < n; i++)
        m_pList->insertItem(m_words[i].index, QTextCodec::codecForName("gbk")->toUnicode(m_words[i].word), -1);
}

void NETWordList::slot_displayclose()
{
    show();
}

/* An empty local function of the vendor's binary to which nothing refers
   (presumably a debug output that is compiled out); kept with the attribute.
   The name is ours. */
static __attribute__((used)) void debugOutput()
{
}

bool NETWordList::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (isVisible()) {
            m_pInput->setFocus();
            Global::showInputMethod();
        }
    } else if (e->type() == QEvent::WindowDeactivate) {
        if (isVisible())
            Global::hideInputMethod();
    } else {
        if (e->type() == QEvent::Accel) {
            QKeyEvent *ke = (QKeyEvent *)e;
            switch (ke->key()) {
            case Key_Escape:
                close();
                break;
            case Key_Enter:
                if (m_bNoEnter)
                    break;
                Global::hideInputMethod();
                if (m_bFound) {
                    int item = m_pList->currentItem();
                    procWordListClicked(m_pList->item(item));
                } else if (m_pInput->hasFocus()) {
                    showSouXue();
                } else {
                    int item = m_pList->currentItem();
                    procWordListClicked(m_pList->item(item));
                }
                break;
            case Key_Up:
                procPrevWord();
                break;
            case Key_Prior:
            case Key_F9:
                procPrevPage();
                break;
            case Key_Next:
            case Key_F10:
                procNextPage();
                break;
            case Key_Down:
                procNextWord();
                break;
            default:
                break;
            }
        }
    }
    return NMQWidget::event(e);
}

/* The Up key. */
void NETWordList::procPrevWord()
{
    m_bFound = TRUE;
    if (m_dwCurrItem == 0) {
        m_pInput->setFocus();
        m_pList->clearFocus();
        Global::showInputMethod();
        return;
    }
    setFocusProxy(m_pList);
    m_pInput->clearFocus();
    Global::hideInputMethod();
    if (m_iHighlightItem == -1) {
        m_iHighlightItem = 0;
        m_pList->setSelected(0, TRUE);
        initTextView();
    } else if (m_iHighlightItem == 0) {
        if (m_bWordReady) {
            m_bWordReady = FALSE;
            m_dwCurrItem--;
            m_pScrollBar->setValue(m_dwCurrItem);
            m_pList->setSelected(m_iHighlightItem, TRUE);
        }
    } else {
        m_dwCurrItem--;
        m_pList->setSelected(m_iHighlightItem - 1, TRUE);
        initTextView();
        m_iHighlightItem = m_pList->currentItem();
    }
}

/* The current row's entry (the first row's without one) on the right. */
void NETWordList::initTextView()
{
    int row = 0;
    if (m_pList->currentItem() != -1)
        row = m_pList->currentItem();
    int index = m_pList->ID(m_pList->item(row));
    QString lt("&lt;");
    QString gt("&gt;");
    memset(&m_entry, 0, sizeof(m_entry));
    unsigned char ret = NET_GetEntryByIndex(index, (char *)&m_entry);
    if (ret) {
        QString text = QTextCodec::codecForName("gbk")->toUnicode(m_entry.text);
        /* Vendor bug: a replaced '<' moves the '>' found before, so a later
           character is replaced for it (the '>' itself in the next round). */
        int l = text.find('<');
        int g = text.find('>');
        while (l >= 0 || g >= 0) {
            if (l >= 0)
                text.replace(l, 1, lt);
            if (g >= 0)
                text.replace(g, 1, gt);
            l = text.find('<');
            g = text.find('>');
        }
        m_pView->setText((((((QString("<font color=#FF7319><b>")
                              += QTextCodec::codecForName("gbk")->toUnicode(m_entry.headword))
                             += QString("</b>")) += QString("</font>")) += QString("<br>")) += text));
    } else {
        m_pView->setText(QString(""));
    }
}

QImage NETWordList::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path("");
    bool pressed = (state & 1) && (state & 2);
    if (pressed)
        path += loadBtnPic(b, QString("/pics/np1000/dict/setting_clk.png"), QString("/pics/np1000/dict/review_clk.png"),
                           QString("/pics/np1000/dict/newword_clk.png"));
    else
        path += loadBtnPic(b, QString("/pics/np1000/dict/setting.png"), QString("/pics/np1000/dict/review.png"),
                           QString("/pics/np1000/dict/newword.png"));
    if (path.isEmpty())
        return QImage(0);
    return QImage(Dict_qembed_findData(path.latin1()));
}

NETWordList::~NETWordList()
{
    if (m_pUnused) {
        delete m_pUnused;
        m_pUnused = 0;
    }
    if (m_pInput) {
        delete m_pInput;
        m_pInput = 0;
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
    if (m_pDisplay) {
        delete m_pDisplay;
        m_pDisplay = 0;
    }
}

QString NETWordList::GetButtonTip(WindowDecorationInterface::Button b)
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
        tip = tr("生存库");        /* sic (vendor), for 生词库 */
        break;
    default:
        tip = NMQWidget::GetButtonTip(b);
        break;
    }
    return tip;
}

/* Enter for an input that is not found: the offer to search all
   dictionaries. */
void NETWordList::showSouXue()
{
    QString word = m_pInput->text();
    if (word.isEmpty())
        return;
    if (QMessageBox::information(this, tr("本词典未找到该词"), tr("进入诺亚词霸查询?"), QMessageBox::Yes,
                                 QMessageBox::No, 0) == QMessageBox::Yes)
        DictQueryClient::Query(word, DICT_SOUCI);
}

/* The scroll bar's up arrow. */
void NETWordList::procPrevLine()
{
    if (m_dwCurrItem == 0)
        return;
    if (m_bFound) {
        if (m_dwCurrItem != m_iHighlightItem && m_bLineReady) {
            m_bLineReady = FALSE;
            m_dwCurrItem--;
            m_pScrollBar->setValue(m_dwCurrItem - m_iHighlightItem);
            m_pList->setSelected(m_iHighlightItem, TRUE);
        }
    } else if (m_bLineReady) {
        m_bLineReady = FALSE;
        m_dwCurrItem--;
        m_pScrollBar->setValue(m_dwCurrItem);
        m_pList->setSelected(m_iHighlightItem, TRUE);
    }
    m_bLineReady = TRUE;
}

int NETWordList::GetButtonWidth(WindowDecorationInterface::Button b)
{
    return s_buttonWidths[((unsigned int)b - WindowDecorationInterface::ExtraA) % 3];
}

NETWordList::NETWordList(const QString &text, QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f, TRUE), m_bWordReady(TRUE), m_bLineReady(TRUE)
{
    m_pUnused = new char(0x1f);
    m_iHighlightItem = -1;
    m_unused12E9 = FALSE;
    m_unused12EA = FALSE;
    m_pInput = 0;
    m_pList = 0;
    m_pView = 0;
    m_pScrollBar = 0;
    m_pDisplay = 0;
    m_unused12EB = FALSE;
    m_bNoScroll = TRUE;
    m_dwCurrItem = 0;
    m_unused12EE = TRUE;
    m_bNoEnter = FALSE;
    setCaption(g_strCaption);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    createTopBar();
    createListWidget();
    g_dwWordMax = NET_GetEntryCount();
    m_pScrollBar->setMaxValue(g_dwWordMax - 1);
    QString s(text);
    if (s.isEmpty() || s.isNull()) {
        s = "";
        procTextChanged(s);
    } else {
        m_pInput->setText(text);
    }
    m_pInput->setDefInputMethods(usGroup, usDefVal);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    SetCustomButtons(3);
    setFixedSize(320, 214);
}

void NETWordList::doReview()
{
    DictQueryClient::Query(QString(""), DICT_HISTORY);
}

void NETWordList::procNewWord()
{
    Global::execute(QString("newword"));
}

void NETWordList::closeEvent(QCloseEvent *e)
{
    m_iHighlightItem = 0;
    emit signal_close();
    QWidget::closeEvent(e);
}

void NETWordList::showDisplay()
{
    Global::hideInputMethod();
    if (m_pDisplay) {
        delete m_pDisplay;
        m_pDisplay = 0;
    }
    m_pDisplay = new NETDisplay(FALSE, 0, "WordDetail", 0);
    connect(m_pDisplay, SIGNAL(signal_close()), this, SLOT(slot_displayclose()));
    m_pDisplay->move(-1, -1);
    m_pDisplay->show();
    hide();
}

/* The picture of a title button: setting for ExtraA, review for ExtraB,
   newword for ExtraC. */
QString NETWordList::loadBtnPic(WindowDecorationInterface::Button b, QString setting,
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

void NETWordList::procTextChanged(const QString &text)
{
    QString s(text);
    if (!adjustWildcard(s))
        getDataAndDsp(s);
}

void NETWordList::procSetting()
{
    SetupDialog *dlg = new SetupDialog(this, "Settings", TRUE);
    dlg->exec(FALSE);
    delete dlg;
}

void NETWordList::procReview()
{
    QTimer::singleShot(200, this, SLOT(doReview()));
}

/* Page Down: 7 entries, so that the last row becomes the first. */
void NETWordList::procNextPage()
{
    if (m_dwCurrItem < g_dwWordMax - (LIST_ROWS - 1)) {
        m_dwCurrItem += (LIST_ROWS - 1);
        m_pScrollBar->setValue(m_dwCurrItem);
        if (m_iHighlightItem < 0)
            m_iHighlightItem = 0;
        m_pList->setCurrentItem(m_iHighlightItem);
        m_pInput->clearFocus();
        Global::hideInputMethod();
    }
}

void NETWordList::procPrevPage()
{
    if (m_dwCurrItem >= (LIST_ROWS - 1)) {
        m_dwCurrItem -= (LIST_ROWS - 1);
        m_pScrollBar->setValue(m_dwCurrItem);
        if (m_iHighlightItem < 0)
            m_iHighlightItem = 0;
        m_pList->setCurrentItem(m_iHighlightItem);
    } else {
        m_dwCurrItem = 0;
        m_pScrollBar->setValue(0);
        m_pInput->setFocus();
        Global::showInputMethod();
    }
}

void NETWordList::createTopBar()
{
    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(tr("输入"));
    m_pInput->setMaxLength(30);
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(procTextChanged( const QString & )));
    setFocusProxy(m_pInput);
}

int NETWordList::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
    case WindowDecorationInterface::ExtraC:
        return 2;
    default:
        return 0;
    }
}

void NETWordList::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        procSetting();
        break;
    case WindowDecorationInterface::ExtraB:
        procReview();
        break;
    case WindowDecorationInterface::ExtraC:
        procNewWord();
        break;
    default:
        break;
    }
}

/* The scroll bar's down arrow. */
void NETWordList::procNextLine()
{
    if (m_dwCurrItem == g_dwWordMax - 1)
        return;
    if (m_dwCurrItem + LIST_ROWS < g_dwWordMax - 1) {
        if (m_bLineReady) {
            m_bLineReady = FALSE;
            m_dwCurrItem++;
            if (m_bFound)
                m_pScrollBar->setValue(m_dwCurrItem - m_iHighlightItem);
            else
                m_pScrollBar->setValue(m_dwCurrItem);
            m_pList->setSelected(m_iHighlightItem, TRUE);
        }
    } else if (m_iHighlightItem < m_pList->count() - 1) {
        if (m_bLineReady) {
            m_bLineReady = FALSE;
            m_dwCurrItem++;
            if (m_bFound)
                m_pScrollBar->setValue(m_dwCurrItem - m_iHighlightItem);
            else
                m_pScrollBar->setValue(m_dwCurrItem);
            m_pList->setSelected(m_iHighlightItem, TRUE);
        }
    } else if (m_iHighlightItem != 0) {
        if (m_bLineReady) {
            m_bLineReady = FALSE;
            m_iHighlightItem--;
            m_pScrollBar->setValue(m_dwCurrItem - m_iHighlightItem);
            m_pList->setSelected(m_pList->count() - 1, TRUE);
        }
    }
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void NETWordList::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (!m_pList || !noahRowsChanged(m_pList))
        return;
    const int n = LIST_ROWS;
    int row = m_iHighlightItem;
    unsigned int first = m_pList->ID(m_pList->item(0));
    m_pScrollBar->setPageStep(n);
    if (row >= n) {
        first += row - n + 1;
        m_dwCurrItem = first + n - 1;
        m_iHighlightItem = row = n - 1;
    }
    displayWordList(first);
    if (row >= 0)
        m_pList->setSelected(row, TRUE);
}
#endif
