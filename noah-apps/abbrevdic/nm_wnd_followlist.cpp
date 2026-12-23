/*
 * nm_wnd_followlist.cpp: NM_WND_FollowList (see nm_wnd_followlist.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qlabel.h>
#include <qtimer.h>
#include <qimage.h>
#include <qtextcodec.h>
#include <qscrollbar.h>
#include <qmessagebox.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "nm_wnd_followlist.h"
#include "nm_wnd_mainentry.h"
#include "wndcontroller.h"
#include "nmfollowlist.h"
#include "nmlistbox.h"
#include "nminputwidget.h"
#include "nmmessagedialog.h"
#include "engengparser.h"
#include "abbrevengine.h"
#include "dictsetup.h"
#include "dictquery.h"

/* Rows of the list. */
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#define LIST_ROWS (d->list ? noahListRows(d->list) : 8)
#else
#define LIST_ROWS 8
#endif

/* Keeps PageUp and PageDown from the list box. */
class FollowListKeyEater : public QObject
{
public:
    FollowListKeyEater(QObject *parent) : QObject(parent, 0) {}
protected:
    bool eventFilter(QObject *, QEvent *e)
    {
        if (e->type() == QEvent::KeyPress) {
            if (((QKeyEvent *)e)->key() == Key_PageUp || ((QKeyEvent *)e)->key() == Key_PageDown)
                return TRUE;
        }
        return FALSE;
    }
};

struct FollowListPrivate {
    NMInputWidget *input;       /* +0x00 */
    NMFollowList *follow;       /* +0x04 the list and the preview with the scroll bar */
    QLabel *preview;            /* +0x08 */
    NMListBox *list;            /* +0x0c */
    EngEngParser *parser;       /* +0x10 */
    bool b014;                  /* +0x14 set to TRUE, then FALSE; never read */
    bool inputChanging;         /* +0x15 in procInputChanged() */
    T_WndFlag flag;             /* +0x18 */
    bool scrolling;             /* +0x1c never read */
    int scrollValue;            /* +0x20 never read */
    int i024;                   /* +0x24 not used */
    bool scrollReady;           /* +0x28 never read */
    bool built;                 /* +0x29 never read */
    bool ignoreScroll;          /* +0x2a the scroll bar is being set by the program */
    FuzzySearchContext *fuzzy;  /* +0x2c the pattern search, 0: none */
    bool fuzzyMode;             /* +0x30 the input has a wildcard */
    unsigned int fuzzyTotal;    /* +0x34 matches found so far */
    FollowListKeyEater *keyEater;       /* +0x38 */
    int fuzzyPos;               /* +0x3c scroll position of the first row */
    int fuzzyMax;               /* +0x40 scroll range: twice the matches found */
    QTimer *timer;              /* +0x44 nothing found: tell after 500 ms */

    FollowListPrivate()
        : input(0), follow(0), preview(0), list(0), parser(0), b014(TRUE), inputChanging(FALSE),
          flag(WND_FOLLOWLIST), scrolling(FALSE), scrollValue(0), scrollReady(FALSE), built(FALSE),
          ignoreScroll(FALSE), fuzzy(0), fuzzyMode(FALSE) {}
    ~FollowListPrivate()
    {
        if (input) {
            delete input;
            input = 0;
        }
        if (preview) {
            delete preview;
            preview = 0;
        }
        if (list) {
            delete list;
            list = 0;
        }
        if (follow) {
            delete follow;
            follow = 0;
        }
        if (parser) {
            delete parser;
            parser = 0;
        }
        if (fuzzy) {
            FuzzySearchFinal(fuzzy);
            free(fuzzy);
            fuzzy = 0;
        }
    }
};

/* The title-bar buttons: normal, pressed. */
static char s_buttonPics[3][2][50] = {
    { "setting.png", "setting_clk.png" },
    { "review.png", "review_clk.png" },
    { "newword.png", "newword_clk.png" }
};
static const int s_buttonWidths[3] = { 40, 40, 47 };

void NM_WND_FollowList::procScrollBarValueChanged(int value)
{
    if (d->ignoreScroll)
        return;
    d->scrolling = TRUE;
    int cur = d->list->currentItem();
    if (!d->fuzzyMode)
        showFollowWords(value - 1);
    else
        fuzzySearchScroll(value);
    if (!d->inputChanging) {
        if (cur == -1) {
            showPreview();
        } else {
            if (cur >= d->list->count())
                cur = 0;
            d->list->setSelected(cur, TRUE);
        }
        d->scrolling = FALSE;
    }
    d->scrollValue = value;
}

/* The scroll range is twice the matches known, so there is always room to
   scroll on; its lower half always steps a page forward. */
void NM_WND_FollowList::fuzzySearchScroll(int value)
{
    if (!d->list)
        return;
    if (value >= d->fuzzyMax / 2)
        fuzzySearchForewardPage();
    else if (value == d->fuzzyPos + 1)
        fuzzySearchForewardOne();
    else if (value == d->fuzzyPos - 1)
        fuzzySearchBackwardOne();
    else if (value > d->fuzzyPos)
        fuzzySearchForewardPage();
    else if (value < d->fuzzyPos)
        fuzzySearchBackwardPage();
    showPreview();
}

bool NM_WND_FollowList::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (isVisible()) {
            d->list->clearFocus();
            d->input->setFocus();
            Global::showInputMethod();
        }
    } else if (e->type() == QEvent::Close) {
        g_usDefaultInputMethod = d->input->getCurrentInputMethod();
        d->input->setFocus();
    } else if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Enter:
            Global::hideInputMethod();
            if (d->list->currentItem() != -1 && d->list->isSelected(d->list->currentItem())) {
                QListBoxItem *item = d->list->item(d->list->currentItem());
                if (item) {
                    m_pParam->m_index = d->list->ID(item);
                    showDetail();
                }
            } else if (d->input->hasFocus() && !d->fuzzyMode) {
                searchAll();
            }
            return FALSE;
        case Key_Up: {
            int cur = d->list->currentItem();
            bool select = TRUE;
            if (d->list->hasFocus()) {
                select = FALSE;
                if (d->list->count() && cur == 0) {
                    if (d->list->ID(d->list->item(0)) == 0) {
                        d->list->clearFocus();
                        d->input->setFocus();
                        Global::showInputMethod();
                    }
                    if (!d->list->isSelected(0))
                        select = TRUE;
                }
                if (d->list->count() && cur == -1)
                    select = TRUE;
            } else {
                if (cur == -1) {
                    select = TRUE;
                } else if (cur == 0) {
                    if (d->list->isSelected(0))
                        select = FALSE;
                } else if (cur > 0) {
                    d->list->setSelected(cur - 1, TRUE);
                    select = FALSE;
                }
            }
            if (d->list->isSelected(0))
                ListPrevItem();
            if (d->list->count() && select)
                d->list->setSelected(0, TRUE);
            return FALSE;
        }
        case Key_Down: {
            int cur = d->list->currentItem();
            bool select = FALSE;
            if (d->input->hasFocus()) {
                d->input->clearFocus();
                d->list->setFocus();
                Global::hideInputMethod();
                if (cur == -1 && d->list->count())
                    d->list->setSelected(0, TRUE);
                else if (cur == 0 && !d->list->isSelected(0))
                    d->list->setSelected(0, TRUE);
                else
                    d->list->setSelected(cur + 1, TRUE);
            } else if (cur <= 0) {
                if (!d->list->isSelected(0))
                    select = TRUE;
            }
            if (cur == LIST_ROWS - 1)
                ListNextItem();
            if (d->list->count() && select)
                d->list->setSelected(0, TRUE);
            return FALSE;
        }
        case Key_PageUp:
        case Key_F9: {
            if (d->input->hasFocus()) {
                d->input->clearFocus();
                d->list->setFocus();
            }
            int cur = d->list->currentItem();
            if (!d->fuzzyMode) {
                int index = d->list->ID(d->list->item(0)) - LIST_ROWS;
                if (index < 0)
                    index = 0;
                showFollowWords(index);
            } else {
                fuzzySearchBackwardPage();
            }
            if (cur < d->list->count())
                d->list->setSelected(cur, TRUE);
            else
                d->list->setSelected(d->list->count() - 1, TRUE);
            return FALSE;
        }
        case Key_PageDown:
        case Key_F10: {
            if (d->input->hasFocus()) {
                d->input->clearFocus();
                d->list->setFocus();
                Global::hideInputMethod();
            }
            int cur = d->list->currentItem();
            if (!d->fuzzyMode) {
                int count = ABBREV_GetWordCount();
                int index = d->list->ID(d->list->item(0));
                if (index + LIST_ROWS <= count - 1)
                    index += LIST_ROWS;
                showFollowWords(index);
            } else {
                fuzzySearchForewardPage();
            }
            if (cur < d->list->count())
                d->list->setSelected(cur, TRUE);
            else
                d->list->setSelected(d->list->count() - 1, TRUE);
            return FALSE;
        }
        default:
            break;
        }
    }
    return AbstractWnd::event(e);
}

void NM_WND_FollowList::fuzzySearchBackwardPage()
{
    if (!d->fuzzy)
        return;
    if (!d->list->count())
        return;
    unsigned int index = d->list->ID(d->list->item(0));
    d->fuzzy->current = index;
    d->fuzzy->end = 0;
    if (index > d->fuzzy->first) {
        for (int i = 0; i < LIST_ROWS; i++) {
            char word[255];
            memset(word, 0, 255);
            int found = ABBREV_FuzzySearchIndex(d->fuzzy, 1, 255, word);
            if (found == -1)
                break;
            if (d->list->count() > LIST_ROWS - 1) {
                d->list->removeItem(d->list->count() - 1);
                d->fuzzyPos--;
            }
            d->list->insertItem(found, d->parser->ParseHeadword(word), 0);
        }
        d->ignoreScroll = TRUE;
        d->follow->setScrollBarValue(d->fuzzyPos);
        d->ignoreScroll = FALSE;
    }
}

void NM_WND_FollowList::procListboxClicked(QListBoxItem *item)
{
    if (!item)
        return;
    QListBoxItem *selected = d->list->GetSelectedItem();
    if (selected) {
        m_pParam->m_index = d->list->ID(selected);
        showDetail();
    }
}

void NM_WND_FollowList::showDetail()
{
    addToHistory();
    g_usDefaultInputMethod = d->input->getCurrentInputMethod();
    m_pParam->m_bRestored = FALSE;
    m_pParam->m_bFromList = TRUE;
    WndController::Instance(FALSE)->SetActiveWndAndBackupSelf(WND_DETAIL, m_pParam);
}

void NM_WND_FollowList::addToHistory()
{
    if (HR_Init((QPEApplication::qpeDir() + "/Settings/" + "HistoryRecord.bin").ascii()) == 0) {
        HRWord word;
        word.dict = DICT_ABBREV;
        word.index = m_pParam->m_index;
        HRAddAWord(&word);
        HR_UnInit();
    }
}

NM_WND_FollowList::NM_WND_FollowList(QWidget *parent, const char *name, WFlags f)
    : AbstractWnd(parent, name, f, TRUE), d(0)
{
    char path[128] = "";
    strcpy(path, getenv("OPIEDIR"));
    strcat(path, "/data/breviary.bin");
    ABBREV_EngineInit(path);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    InitConstructData();
    SetCustomButtons(3);
    qt_vendor_reserved = TRUE;
}

int NM_WND_FollowList::InitConstructData()
{
    d = new FollowListPrivate;
    d->keyEater = new FollowListKeyEater(this);
    d->timer = new QTimer(this);
    connect(d->timer, SIGNAL(timeout()), this, SLOT(procNotFound()));
    setCaption(tr("English dictionary"));
    d->input = new NMInputWidget(this, 0, 0);
    d->input->setGeometry(0, 0, width(), 30);
    d->input->setLabelText(tr("Input"));
    d->input->setDefInputMethods(23, g_usDefaultInputMethod);
    connect(d->input, SIGNAL(textChanged(const QString &)), this, SLOT(procInputChanged(const QString &)));
    d->follow = new NMFollowList(this, 320, 168, 0, 0);
    d->follow->setGeometry(0, 30, width(), height() - 31);
    d->follow->setWaitingTextVisble(TRUE);
    d->follow->setWaitingTextVisble(FALSE);
    int count = ABBREV_GetWordCount();
    if (d->follow && count) {
        d->follow->initScrollBar(count, LIST_ROWS);
        d->scrollReady = TRUE;
        d->ignoreScroll = FALSE;
    }
    connect(d->follow, SIGNAL(scrollBarValueChanged(int)), this, SLOT(procScrollBarValueChanged(int)));

    d->list = new NMListBox(d->follow, 0, 0);
    d->list->installEventFilter(d->keyEater);
    d->list->setFrameStyle(QFrame::NoFrame);
    d->list->setFixedHeight(186);
    d->list->setHScrollBarMode(QScrollView::AlwaysOff);
    d->list->setVScrollBarMode(QScrollView::AlwaysOff);
    connect(d->list, SIGNAL(selectionChanged(QListBoxItem *)), this, SLOT(procListHighlightChanged(QListBoxItem *)));
    connect(d->list, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procListboxClicked(QListBoxItem *)));

    d->preview = new QLabel(d->follow, 0, 0);
    d->preview->setFixedHeight(186);
    d->preview->setAlignment(Qt::AlignTop);
    d->preview->setTextFormat(Qt::AutoText);
    d->preview->setFrameRect(QRect(3, 0, d->preview->width(), d->preview->height()));
    d->follow->setWidget(d->list, FOLLOWLIST_LEFT);
    d->follow->setWidget(d->preview, FOLLOWLIST_RIGHT);

    QString path = QPEApplication::qpeDir();
    path += QString("/pics/np1000/dict/");
    d->parser = new EngEngParser(path, 16);
    d->b014 = FALSE;
    procInputChanged(QString(""));
    d->built = TRUE;
    return 1;
}

/* Not identical to the vendor's (19 lines): the same calls and tests, but gcc
   puts the search behind the return here, in line there. */
int NM_WND_FollowList::InitActivateData()
{
    d->input->setFocus();
    d->input->setDefInputMethods(23, g_usDefaultInputMethod);
    d->input->resetCommonText();
    if (m_pParam->m_bRestored)
        return 1;
    procInputChanged(d->input->text());
    return 1;
}

void NM_WND_FollowList::procInputChanged(const QString &text)
{
    d->inputChanging = TRUE;
    updateSearchMode();
    if (!d->fuzzyMode)
        doNormalSearch(text);
    else
        doFuzzySearch(text);
    showPreview();
    d->inputChanging = FALSE;
}

/* The list from the entry nearest to text on; its first word is selected
   only if it starts with the input (both without '-', '.' and the like). */
void NM_WND_FollowList::doNormalSearch(const QString &text)
{
    unsigned int index = (unsigned int)-1;
    char input[128];
    char head[128];
    memset(input, 0, 128);
    memset(head, 0, 128);
    if (ABBREV_GetIndexByHeadword(text.ascii(), 1, &index) == 0) {
        if (index == 0)
            showFollowWords(0);
        if (index == 0)
            d->ignoreScroll = TRUE;
        /* fills the list through procScrollBarValueChanged() */
        d->follow->setScrollBarValue(index + 1);
        if (d->list->count()) {
            QString first = d->list->text(0);
            strcpy(input, QTextCodec::codecForName("gbk")->fromUnicode(d->input->text()).data());
            strcpy(head, QTextCodec::codecForName("gbk")->fromUnicode(first).data());
            AbbPreprocHeadword(head);
            AbbPreprocHeadword(input);
            if (StartsWith(head, input)) {
                d->list->setSelected(0, TRUE);
            } else {
                d->list->clearSelection();
                d->list->setCurrentItem(-1);
                d->list->clearFocus();
                d->list->setSelected(0, FALSE);
            }
        }
        if (index == 0)
            d->ignoreScroll = FALSE;
        d->scrolling = FALSE;
    }
}

void NM_WND_FollowList::ListNextItem()
{
    QListBoxItem *item = d->list->item(LIST_ROWS - 1);
    /* the number of entries, as a constant (vendor) */
    if ((unsigned int)(d->list->ID(item) + 1) < 7491) {
        if (!d->fuzzyMode) {
            int index = d->list->ID(item) + 1;
            char word[255];
            memset(word, 0, 255);
            if (ABBREV_GetHeadwordByIndex(index, 255, word) == 0) {
                if (d->list->count() > LIST_ROWS - 1)
                    d->list->removeItem(0);
                d->list->insertItem(index, d->parser->ParseHeadword(word), d->list->count());
                d->list->setSelected(d->list->count() - 1, TRUE);
                d->ignoreScroll = TRUE;
                d->follow->setScrollBarValue(d->follow->getScrollBarValue() + 1);
                d->ignoreScroll = FALSE;
            }
        } else {
            fuzzySearchForewardOne();
        }
    }
}

void NM_WND_FollowList::fuzzySearchForewardOne()
{
    if (!d->fuzzy)
        return;
    if (d->list->count() <= LIST_ROWS - 1)
        return;
    unsigned int index = d->list->ID(d->list->item(LIST_ROWS - 1));
    d->fuzzy->end = 0;
    d->fuzzy->current = index;
    char word[255];
    memset(word, 0, 255);
    int found = ABBREV_FuzzySearchIndex(d->fuzzy, 0, 255, word);
    if (d->fuzzy->total > d->fuzzyTotal) {
        d->fuzzyTotal = d->fuzzy->total;
        d->fuzzyMax = d->fuzzyTotal * 2;
    }
    if (d->follow && d->follow->scrollBar()) {
        d->ignoreScroll = TRUE;
        d->follow->scrollBar()->setMaxValue(d->fuzzyMax);
        d->ignoreScroll = FALSE;
    }
    if (!d->fuzzy->end && found != -1) {
        if (d->list->count() > LIST_ROWS - 1)
            d->list->removeItem(0);
        d->list->insertItem(found, d->parser->ParseHeadword(word));
        d->ignoreScroll = TRUE;
        d->fuzzyPos++;
        d->follow->setScrollBarValue(d->fuzzyPos);
        d->ignoreScroll = FALSE;
    }
}

void NM_WND_FollowList::ListPrevItem()
{
    QListBoxItem *item = d->list->item(0);
    int first = d->list->ID(item);      /* not used (vendor) */
    if (!d->fuzzyMode) {
        int index = d->list->ID(item) - 1;
        char word[255];
        memset(word, 0, 255);
        if (ABBREV_GetHeadwordByIndex(index, 255, word) == 0) {
            if (d->list->count() > LIST_ROWS - 1)
                d->list->removeItem(d->list->count() - 1);
            d->list->insertItem(index, d->parser->ParseHeadword(word), 0);
            d->list->setSelected(0, TRUE);
            d->ignoreScroll = TRUE;
            d->follow->setScrollBarValue(d->follow->getScrollBarValue() - 1);
            d->ignoreScroll = FALSE;
        }
    } else {
        fuzzySearchBackwardOne();
    }
}

void NM_WND_FollowList::fuzzySearchBackwardOne()
{
    if (!d->fuzzy)
        return;
    unsigned int index = d->list->ID(d->list->item(0));
    d->fuzzy->current = index;
    d->fuzzy->end = 0;
    if (index > d->fuzzy->first) {
        char word[255];
        memset(word, 0, 255);
        int found = ABBREV_FuzzySearchIndex(d->fuzzy, 1, 255, word);
        if (found != -1) {
            if (d->list->count() > LIST_ROWS - 1)
                d->list->removeItem(d->list->count() - 1);
            d->list->insertItem(found, d->parser->ParseHeadword(word), 0);
            d->ignoreScroll = TRUE;
            d->fuzzyPos--;
            d->follow->setScrollBarValue(d->fuzzyPos);
            d->ignoreScroll = FALSE;
        }
    }
}

void NM_WND_FollowList::fuzzySearchForewardPage()
{
    if (d->list->count() <= LIST_ROWS - 1)
        return;
    if (!d->fuzzy)
        return;
    unsigned int index = d->list->ID(d->list->item(LIST_ROWS - 1));
    d->fuzzy->end = 0;
    d->fuzzy->current = index;
    for (int i = 0; i < LIST_ROWS; i++) {
        char word[255];
        memset(word, 0, 255);
        int found = ABBREV_FuzzySearchIndex(d->fuzzy, 0, 255, word);
        if (d->fuzzy->total > d->fuzzyTotal) {
            d->fuzzyTotal = d->fuzzy->total;
            d->fuzzyMax = d->fuzzyTotal * 2;
        }
        if (d->follow && d->follow->scrollBar()) {
            d->ignoreScroll = TRUE;
            d->follow->scrollBar()->setMaxValue(d->fuzzyMax);
            d->ignoreScroll = FALSE;
        }
        if (d->fuzzy->end)
            break;
        if (i == 0) {
            d->list->clear();
            d->fuzzyPos += LIST_ROWS;
        }
        if (found != -1)
            d->list->insertItem(found, d->parser->ParseHeadword(word));
    }
    d->ignoreScroll = TRUE;
    d->follow->setScrollBarValue(d->fuzzyPos);
    d->ignoreScroll = FALSE;
}

void NM_WND_FollowList::doFuzzySearch(const QString &text)
{
    d->timer->stop();
    if (d->fuzzy) {
        FuzzySearchFinal(d->fuzzy);
        free(d->fuzzy);
        d->fuzzy = 0;
    }
    d->fuzzy = (FuzzySearchContext *)malloc(sizeof(FuzzySearchContext));
    memset(d->fuzzy, 0, sizeof(FuzzySearchContext));
    FuzzySearchInit(text.ascii(), d->fuzzy);
    d->fuzzy->current = (unsigned int)-1;
    d->list->clear();
    for (int i = 0; i < LIST_ROWS; i++) {
        char word[255];
        memset(word, 0, 255);
        int found = ABBREV_FuzzySearchIndex(d->fuzzy, 0, 255, word);
        if (found == -1)
            break;
        d->list->insertItem(found, d->parser->ParseHeadword(word));
    }
    d->fuzzyTotal = d->fuzzy->total;
    d->fuzzyMax = d->fuzzyTotal * 2;
    d->fuzzyPos = 1;
    d->ignoreScroll = TRUE;
    d->follow->initScrollBar(d->fuzzyMax, LIST_ROWS);
    d->ignoreScroll = FALSE;
    d->scrollValue = 1;
    if (!d->list->count()) {
        d->preview->setText(QString(""));
        d->timer->start(500, TRUE);
    }
}

/* Pattern search or not; back to the whole list when the wildcard is gone. */
void NM_WND_FollowList::updateSearchMode()
{
    QString text = d->input->text();
    if (text.find('*') != -1 || text.find('?') != -1) {
        d->fuzzyMode = TRUE;
    } else {
        if (d->fuzzyMode) {
            int count = ABBREV_GetWordCount();
            if (count) {
                d->list->clear();
                d->ignoreScroll = TRUE;
                d->follow->initScrollBar(count, LIST_ROWS);
                d->scrollReady = TRUE;
                d->ignoreScroll = FALSE;
            }
        }
        d->fuzzyMode = FALSE;
    }
}

void NM_WND_FollowList::procNotFound()
{
    d->timer->stop();
    NMMessageDialog::information(this, tr("no word found"), 800, 192, 56);
}

void NM_WND_FollowList::searchAll()
{
    Global::hideInputMethod();
    if (QMessageBox::information(this, tr("word not found"), tr("search all?"),
                                 QMessageBox::Yes, QMessageBox::No) == QMessageBox::Yes) {
        d->input->clearFocus();
        QString text = d->input->text();
        DictQueryClient::Query(text, DICT_SOUCI);
    }
}

QImage NM_WND_FollowList::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path("/pics/np1000/dict/");
    bool pressed = (state & 1) && (state & 2);
    path += QString(pressed ? s_buttonPics[b - WindowDecorationInterface::ExtraA][1]
                            : s_buttonPics[b - WindowDecorationInterface::ExtraA][0]);
    return QImage(Dict_qembed_findData(path.latin1()));
}

/* The eight words from index on. */
void NM_WND_FollowList::showFollowWords(int index)
{
    d->ignoreScroll = TRUE;
    d->follow->setScrollBarValue(index + 1);
    d->ignoreScroll = FALSE;
    char input[128];
    char head[128];
    memset(input, 0, 128);
    memset(head, 0, 128);
    if (!d->fuzzyMode) {
        AbbWord words[LIST_ROWS];
        memset(words, 0, sizeof(words));
        if (ABBREV_GetWordListByIndex(index, 0, LIST_ROWS, LIST_ROWS, words) == 0) {
            d->list->clear();
            /* a debug print of the second word (vendor) */
            int len = strlen(words[1].word);
            for (int i = 0; i < len; i++)
                printf("%02x", (unsigned char)words[1].word[i]);
            for (int i = 0; i < LIST_ROWS; i++) {
                if (words[i].word[0] == 0)
                    break;
                d->list->insertItem(words[i].index, d->parser->ParseHeadword(words[i].word));
                if (i == 0) {
                    strcpy(input, QTextCodec::codecForName("gbk")->fromUnicode(d->input->text()).data());
                    strcpy(head, words[0].word);
                    AbbPreprocHeadword(head);
                    AbbPreprocHeadword(input);
                    if (StartsWith(head, input))
                        d->list->setSelected(0, TRUE);
                }
            }
        }
    }
}

void NM_WND_FollowList::procListHighlightChanged(QListBoxItem *)
{
    showPreview();
}

/* The entry of the selected word, else of the first one. */
void NM_WND_FollowList::showPreview()
{
    if (!d->list->count()) {
        d->preview->setText(QString(""));
    } else {
        int row = d->list->currentItem() == -1 ? 0 : d->list->currentItem();
        int index = d->list->ID(d->list->item(row));
        if (index == -1)
            return;
        AbbEntry entry;
        memset(&entry, 0, sizeof(entry));
        if (ABBREV_GetEntryByIndex(index, &entry) == 0)
            d->preview->setText(d->parser->Parse(&entry));
    }
}

void NM_WND_FollowList::launchHistory()
{
    DictQueryClient::Query(QString(""), DICT_HISTORY);
}

void NM_WND_FollowList::launchWordbook()
{
    Global::execute(QString("newword"));
}

NM_WND_FollowList::~NM_WND_FollowList()
{
    FreeConstructData();
}

int NM_WND_FollowList::FreeConstructData()
{
    if (d->fuzzy) {
        FuzzySearchFinal(d->fuzzy);
        free(d->fuzzy);
        d->fuzzy = 0;
    }
    if (d) {
        delete d;
        d = 0;
    }
    return 1;
}

void NM_WND_FollowList::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraB:
        Global::hideInputMethod();
        QTimer::singleShot(0, this, SLOT(launchHistory()));
        break;
    case WindowDecorationInterface::ExtraC:
        Global::hideInputMethod();
        QTimer::singleShot(0, this, SLOT(launchWordbook()));
        break;
    case WindowDecorationInterface::ExtraA: {
        SetupDialog *dlg = new SetupDialog(this, "Settings", TRUE);
        dlg->exec(FALSE);       /* never deleted (vendor) */
        break;
    }
    default:
        break;
    }
}

QString NM_WND_FollowList::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraB:
        return tr("Click to open history.");
    case WindowDecorationInterface::ExtraC:
        return tr("Click to open wordbood.");   /* sic */
    case WindowDecorationInterface::ExtraA:
        return tr("Click to open settings.");
    default:
        return QString();
    }
}

int NM_WND_FollowList::FreeActivateData()
{
    g_usDefaultInputMethod = d->input->getCurrentInputMethod();
    return 1;
}

int NM_WND_FollowList::GetButtonWidth(WindowDecorationInterface::Button b)
{
    return s_buttonWidths[(unsigned int)(b - WindowDecorationInterface::ExtraA) % 3];
}

T_WndFlag NM_WND_FollowList::Flag() const
{
    return d->flag;
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void NM_WND_FollowList::resizeEvent(QResizeEvent *e)
{
    AbstractWnd::resizeEvent(e);
    if (!d || !d->list || !noahRowsChanged(d->list))
        return;
    const int n = LIST_ROWS;
    int row = d->list->currentItem();
    const bool selected = row >= 0 && d->list->isSelected(row);
    int top = 0;
    if (row >= n) {
        top = row - n + 1;
        row = n - 1;
    }
    const int index = d->list->ID(d->list->item(top));
    d->ignoreScroll = TRUE;
    d->follow->scrollBar()->setSteps(1, n);
    d->ignoreScroll = FALSE;
    if (!d->fuzzyMode) {
        showFollowWords(index);
    } else if (d->fuzzy) {
        d->fuzzyPos += top;
        d->fuzzy->current = index - 1;
        d->fuzzy->end = 0;
        d->list->clear();
        for (int i = 0; i < n; i++) {
            char word[255];
            memset(word, 0, 255);
            int found = ABBREV_FuzzySearchIndex(d->fuzzy, 0, 255, word);
            if (found == -1)
                break;
            d->list->insertItem(found, d->parser->ParseHeadword(word));
        }
        d->fuzzyTotal = d->fuzzy->total;
        d->fuzzyMax = d->fuzzyTotal * 2;
        d->ignoreScroll = TRUE;
        d->follow->scrollBar()->setMaxValue(d->fuzzyMax);
        d->follow->setScrollBarValue(d->fuzzyPos);
        d->ignoreScroll = FALSE;
    }
    if (selected)
        d->list->setSelected(row, TRUE);
    else
        d->list->clearSelection();
    showPreview();
}
#endif
