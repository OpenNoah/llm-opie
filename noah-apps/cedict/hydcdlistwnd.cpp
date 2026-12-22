/*
 * hydcdlistwnd.cpp: HYDCDListWnd (see hydcdlistwnd.h), the word list: the
 * input line on top, 8 headwords on the left with a scroll bar over the
 * whole dictionary, the current entry's text on the right. Tapping a
 * headword (or Enter) opens the entry window (HYDCDDetailWnd).
 *
 * Reconstructed from the vendor binary.
 *
 * The definition order below is not the natural one: it makes g++ 4.1
 * emit the functions in the vendor's address order (unit-at-a-time; see
 * notes 19). It also matters for code: initWordList only compiles to the
 * vendor's code when procNotFound is defined before it.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qtimer.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qscrollbar.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "hydcdlistwnd.h"
#include "hydcddetailwnd.h"
#include "hydcdmainwnd.h"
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

extern QString g_imageDir;

unsigned int g_totalNum;

/* TRUE while the selected row is a real match of the input (or was chosen
   by the user); Enter with FALSE offers to search all dictionaries. */
static bool s_bWordFound = TRUE;

int HYDCDListWnd::GetButtonWidth(WindowDecorationInterface::Button b)
{
    static const int widths[] = { 40, 40, 47 };
    return widths[(unsigned int)(b - WindowDecorationInterface::ExtraA) % 3];
}

/* The entry window's clicked(): back to the input line. */
void HYDCDListWnd::captureFocus()
{
    m_pInput->setFocus();
    m_pWordList->clearFocus();
    show();
}

HYDCDListWnd::HYDCDListWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_bKeyBusy(FALSE), m_pDetail(0), m_bSetting(FALSE),
      d(0), m_pParser(0)
{
    d = new HYDCDListWndPrivate;
    d->second = 0;
    d->first = 0;
    d->timer = new QTimer(this);
    connect(d->timer, SIGNAL(timeout()), this, SLOT(procNotFound()));
    m_pParser = new LmceParser(g_imageDir, 12);
    m_row = 0;
    m_index = 0;
    setCaption(tr("CE Dictionary"));
    g_totalNum = Lmce_GetEntryCount();
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);
    QString family("noah");
    QFont font(family, 16);
    setFont(font);

    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(tr("Enter"));
    m_pInput->setMaxLength(30);
    m_pInput->setDefInputMethods(14360, g_HYDCD_inputmethod);
    m_pInput->clear();
    connect(m_pInput, SIGNAL(textChanged( const QString & )), this, SLOT(inputChanged(const QString &)));
    setFocusProxy(m_pInput);

    m_pWordList = new NMListBox(this, 0, 0);
    m_pWordList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pWordList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pWordList->setGeometry(0, 30, 145, 184);
    m_pWordList->setFrameStyle(QFrame::NoFrame);
    connect(m_pWordList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procWordListClicked(QListBoxItem *)));
    d->eater = new HYDCDWordListKeyEater(this);
    m_pWordList->installEventFilter(d->eater);

    m_pScrollBar = new QScrollBar(this, 0);
    m_pScrollBar->setGeometry(145, 30, 15, 184);
    m_pScrollBar->setTracking(TRUE);
    m_pScrollBar->setMinValue(0);
    m_pScrollBar->setMaxValue(g_totalNum - 1);
    m_pScrollBar->setLineStep(0);
    m_pScrollBar->setPageStep(LIST_ROWS);
    connect(m_pScrollBar, SIGNAL(valueChanged(int)), this, SLOT(procValueChanged(int)));
    connect(m_pScrollBar, SIGNAL(nextLine()), this, SLOT(procNextWord()));
    connect(m_pScrollBar, SIGNAL(prevLine()), this, SLOT(procPrevWord()));

    m_pTextView = new NMQTextView(this, 0);
    m_pTextView->setGeometry(160, 30, 160, 184);
    m_pTextView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pTextView->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pTextView->setFrameStyle(QFrame::NoFrame);
    m_pTextView->setTextFormat(Qt::RichText);
    m_pTextView->viewport()->setEnabled(FALSE);
    m_pTextView->setFrameRect(QRect(5, 0, m_pTextView->width(), m_pTextView->height()));

    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    SetCustomButtons(3);
    m_pInput->setFocus();
}

HYDCDListWnd::~HYDCDListWnd()
{
    if (m_pParser)
        delete m_pParser;
    delete d;
}

void HYDCDListWnd::procNotFound()
{
    d->timer->stop();
    QString msg = tr("no word found");
    NMMessageDialog::information(this, msg, 800, 192, 56);
}

/* The scroll bar moved: refill the 8 rows from entry value. */
void HYDCDListWnd::procValueChanged(int value)
{
    if (m_bSetting)
        return;
    short count;
    if (value + LIST_ROWS > g_totalNum - 1)
        count = g_totalNum - value;
    else
        count = LIST_ROWS;
    m_pWordList->clear();
    char word[128];
    memset(word, 0, 128);
    for (short i = 0; i < count; i++) {
        Lmce_GetHeadwordByIndex(value + i, 128, word);
        QString hw = m_pParser->ParseHeadword(word);
        m_pWordList->insertItem(value + i, hw);
        memset(word, 0, 128);
    }
    if (count < m_row) {
        if (s_bWordFound)
            m_pWordList->setSelected(0, TRUE);
        m_index = value;
    } else {
        if (s_bWordFound)
            m_pWordList->setSelected(m_row, TRUE);
        m_index = value + m_row;
    }
    if (m_pScrollBar)
        m_pScrollBar->setValue(value);
    initTextView();
}

/* The entry text of the selected row in the preview. The 5207-byte buffer
   is freed only when the entry is shown (vendor leak otherwise). */
void HYDCDListWnd::initTextView()
{
    char *buf = (char *)malloc(5207);
    int row = m_pWordList->currentItem() == -1 ? 0 : m_pWordList->currentItem();
    unsigned int index = m_pWordList->ID(m_pWordList->item(row));
    if (index == (unsigned int)-1)
        index = 0;
    if (index < g_totalNum) {
        if (Lmce_GetEntryByIndex(index, buf)) {
            m_pParser->m_parts = 11;
            QString text = m_pParser->Parse(buf);
            m_pTextView->setText(text);
            free(buf);
        } else {
            qDebug("*****GetEntryByIndex fail*******\n");
        }
    }
}

bool HYDCDListWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (isVisible() && qApp->activeWindow() == this)
            QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    }
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Next:
            s_bWordFound = TRUE;
            if (g_totalNum - LIST_ROWS < m_index) {
                /* one past the last entry (vendor) */
                m_index = g_totalNum;
                m_row = m_pWordList->count() - 1;
            } else {
                m_index += LIST_ROWS;
            }
            if (m_row == -1) {
                m_row = 0;
                m_pScrollBar->setValue(m_index);
                m_pWordList->setSelected(0, TRUE);
            } else {
                m_pScrollBar->setValue(m_index - m_row);
                m_pWordList->setSelected(m_row, TRUE);
            }
            initTextView();
            break;
        case Key_Prior:
            s_bWordFound = TRUE;
            if (m_index - m_pWordList->currentItem() < LIST_ROWS + 1) {
                if (m_index - m_pWordList->currentItem() == 1) {
                    m_index = 1;
                    m_row = 0;
                    m_pInput->setFocus();
                    m_pWordList->clearFocus();
                } else if (m_index - m_pWordList->currentItem() < LIST_ROWS) {
                    m_index = m_pWordList->currentItem() + 1;
                }
            } else {
                m_index -= LIST_ROWS;
            }
            if (m_row == -1) {
                m_row = 0;
                m_pScrollBar->setValue(m_index);
                m_pWordList->setSelected(0, TRUE);
            } else {
                m_pScrollBar->setValue(m_index - m_row);
                m_pWordList->setSelected(m_row, TRUE);
            }
            initTextView();
            break;
        case Key_Down:
            if (m_bKeyBusy)
                break;
            Global::hideInputMethod();
            s_bWordFound = TRUE;
            m_bKeyBusy = TRUE;
            if (m_pInput->hasFocus() && m_index == 1) {
                m_index++;
                m_pWordList->setSelected(m_row + 1, TRUE);
                m_row = m_pWordList->currentItem();
            } else {
                m_pInput->clearFocus();
                if (m_row == -1) {
                    m_row = 0;
                    m_pWordList->setSelected(0, TRUE);
                }
                if (m_index >= g_totalNum - 1) {
                    QTimer::singleShot(100, this, SLOT(changeflag()));
                    break;
                }
                if (m_row == (LIST_ROWS - 1)) {
                    m_index++;
                    m_pScrollBar->setValue(m_index - m_row);
                    m_pWordList->setSelected(m_row, TRUE);
                } else {
                    m_index++;
                    m_pWordList->setSelected(m_row + 1, TRUE);
                    m_row = m_pWordList->currentItem();
                }
            }
            initTextView();
            QTimer::singleShot(100, this, SLOT(changeflag()));
            break;
        case Key_Up:
            if (m_bKeyBusy)
                break;
            s_bWordFound = TRUE;
            Global::hideInputMethod();
            m_bKeyBusy = TRUE;
            if (m_index == 0) {
                m_pInput->setFocus();
                m_pWordList->clearFocus();
            } else {
                m_pInput->clearFocus();
                if (m_row == -1) {
                    m_row = 0;
                    m_pWordList->setSelected(0, TRUE);
                }
                if (m_row == 0) {
                    m_index--;
                    m_pScrollBar->setValue(m_index - m_row);
                    m_pWordList->setSelected(m_row, TRUE);
                } else {
                    m_index--;
                    m_pWordList->setSelected(m_row - 1, TRUE);
                    m_row = m_pWordList->currentItem();
                }
                initTextView();
            }
            QTimer::singleShot(100, this, SLOT(changeflag()));
            break;
        case Key_Enter:
            if (s_bWordFound) {
                m_pInput->clearFocus();
                m_pWordList->setFocus();
                if (m_pDetail == 0)
                    m_pDetail = new HYDCDDetailWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
                m_index = m_pWordList->ID(m_pWordList->item(m_pWordList->currentItem()));
                m_pDetail->m_index = m_index;
                m_pDetail->m_savedIndex = m_index;
                m_pDetail->initTextView();
                connect(m_pDetail, SIGNAL(clicked()), this, SLOT(captureFocus()));
                m_pDetail->show();
                initTextView();
            } else if (QMessageBox::information(this, tr("no word found"), tr("search all?"),
                                                QMessageBox::Yes, QMessageBox::No, 0) == QMessageBox::Yes) {
                m_pInput->clearFocus();
                QString text = m_pInput->text();
                if (DictQueryClient::Query(text, DICT_SOUCI))
                    puts("====leon====Search all failed.====");
            }
            break;
        }
    }
    return NMQWidget::event(e);
}

void HYDCDListWnd::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);
}

void HYDCDListWnd::inputChanged(const QString &)
{
    m_row = 0;
    m_pWordList->clear();
    initWordList();
    m_bSetting = TRUE;
    m_pScrollBar->setValue(m_index);
    m_bSetting = FALSE;
    initTextView();
}

/* Each tap connects the entry window's clicked() once more (vendor), so
   captureFocus() runs once per earlier tap. */
void HYDCDListWnd::procWordListClicked(QListBoxItem *item)
{
    s_bWordFound = TRUE;
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    if (item == 0 || m_pWordList->index(item) == -1)
        return;
    m_row = m_pWordList->currentItem();
    m_index = m_pWordList->ID(m_pWordList->item(m_row));
    if (m_index >= g_totalNum)
        return;
    m_pWordList->setSelected(m_pWordList->currentItem(), TRUE);
    initTextView();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    if (m_pDetail == 0)
        m_pDetail = new HYDCDDetailWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pDetail->m_index = m_index;
    m_pDetail->m_savedIndex = m_index;
    m_pDetail->initTextView();
    connect(m_pDetail, SIGNAL(clicked()), this, SLOT(captureFocus()));
    m_pDetail->show();
}

void HYDCDListWnd::procNextWord()
{
    Global::hideInputMethod();
    if (m_index < g_totalNum) {
        if (m_index + LIST_ROWS < g_totalNum) {
            m_index++;
            m_pScrollBar->setValue(m_index - m_row);
            m_pWordList->setSelected(m_row, TRUE);
        } else if ((unsigned int)m_row < m_pWordList->count() - 1) {
            m_index++;
            m_pScrollBar->setValue(m_index - m_row);
            m_pWordList->setSelected(m_row, TRUE);
        } else {
            if (m_row == 0)
                return;
            m_row--;
            m_pScrollBar->setValue(m_index - m_row);
            m_pWordList->setSelected(m_pWordList->count() - 1, TRUE);
        }
        initTextView();
    }
}

void HYDCDListWnd::procPrevWord()
{
    Global::hideInputMethod();
    if (m_index != (unsigned int)m_row) {
        m_index--;
        m_pScrollBar->setValue(m_index - m_row);
        m_pWordList->setSelected(m_row, TRUE);
        initTextView();
    }
}

QString HYDCDListWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("Setting");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("History");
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

/* Fills the list from the input: the entry whose headword the input is, or
   the dictionary's start for an empty or Latin-1 input. The first row is
   selected when its headword starts with the input. */
void HYDCDListWnd::initWordList()
{
    char word[128];
    memset(word, 0, 128);
    char headword[128];
    memset(headword, 0, 128);
    if ("" != m_pInput->text()) {
        if (m_pInput->text()[0].latin1() == 0)
            m_index = Lmce_GetEntryIndexByHeadword(
                QTextCodec::codecForName("gbk")->fromUnicode(m_pInput->text().stripWhiteSpace()).data(), 1);
        else
            m_index = 0;
    } else {
        m_index = 0;
    }
    unsigned int index = m_index;
    for (int i = 0; i < LIST_ROWS; i++) {
        if (index >= g_totalNum)
            break;
        if (!Lmce_GetHeadwordByIndex(index, 128, word))
            break;
        QString hw = m_pParser->ParseHeadword(word);
        m_pWordList->insertItem(index, hw);
        memset(word, 0, 128);
        index++;
    }
    memset(headword, 0, 128);
    QTextCodec *codec = QTextCodec::codecForName("gbk");
    Lmce_ConvertString(headword, codec->fromUnicode(m_pWordList->text(0)).data());
    QString first = QTextCodec::codecForName("gbk")->toUnicode(headword);
    if (first.lower().startsWith(m_pInput->text().lower())) {
        s_bWordFound = TRUE;
        m_pWordList->setSelected(0, TRUE);
    } else {
        s_bWordFound = FALSE;
        m_pWordList->setSelected(0, FALSE);
        m_row = -1;
    }
}

QImage HYDCDListWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

void HYDCDListWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    m_pInput->setFocus();
    m_pWordList->clearFocus();
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
        /* never deleted (vendor) */
        (new SetupDialog(this, "Settings", TRUE))->exec(FALSE);
        break;
    case WindowDecorationInterface::ExtraB:
        QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
        DictQueryClient::Query(QString(""), DICT_HISTORY);
        break;
    case WindowDecorationInterface::ExtraC:
        QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
        Global::execute("newword");
        break;
    }
}

void HYDCDListWnd::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    p.drawPixmap(0, 0, QPixmap(Dict_qembed_findData("/pics/np1000/dict/DICT_INPUT_BG.png")));
    p.drawText(2, 18, tr("Enter"));
    p.end();
}

void HYDCDListWnd::setText(const QString &text)
{
    m_pInput->setText(text);
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void HYDCDListWnd::resizeEvent(QResizeEvent *e)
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
    m_bSetting = TRUE;
    m_pScrollBar->setValue(first);
    m_bSetting = FALSE;
    if (row < 0)
        m_row = row;
}
#endif
