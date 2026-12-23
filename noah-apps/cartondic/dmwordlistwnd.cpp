/*
 * dmwordlistwnd.cpp: DMWordListWnd (see dmwordlistwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "dmwordlistwnd.h"
#include "dmexplainwnd.h"
#include "dmglobal.h"
#include "dmplaywnd.h"
#include "dictquery.h"
#include "nmcommondefs.h"
#include "nmdengine.h"
#include "nmfollowlist.h"
#include "nminputwidget.h"
#include "nmlistbox.h"

/* Rows of the list. */
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#define LIST_ROWS noahListRows(m_pList)
#else
#define LIST_ROWS 8
#endif
/* Size of a word in NMD_GetDataNextByIndex's buffer. */
#define WORD_SIZE 100

DMWordListWnd::DMWordListWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pExplain(0), m_pPlay(0)
{
    m_picDir = QString(GetPicDir());
    SetCustomButtons(3);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    m_pLayout = new QGridLayout(this, 2, 1);
    m_pInput = new NMInputWidget(this);
    m_pInput->setLabelText(QObject::tr("Input"));
    m_pInput->setGeometry(0, 0, 274, 30);
    connect(m_pInput, SIGNAL(textChanged ( const QString & )),
            this, SLOT(ChangeInputText ( const QString & )));
    connect(m_pInput, SIGNAL(pressFunKey(int )), this, SLOT(procFunKey(int )));
    m_pFollow = new NMFollowList(this, 320, 150);
    m_pFollow->setGeometry(0, 30, 320, 166);
    m_pFollow->setWaitingTextVisble(TRUE);
    m_pFollow->setWaitingTextVisble(FALSE);
    m_pList = new NMListBox(m_pFollow);
    m_pList->setFixedHeight(186);
    m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setFocusPolicy(NoFocus);
    m_pList->setFrameStyle(QFrame::NoFrame);
    connect(m_pList, SIGNAL(selectionChanged ( QListBoxItem * )),
            this, SLOT(ChangeListItem( QListBoxItem * )));
    connect(m_pList, SIGNAL(pressed ( QListBoxItem * )), this, SLOT(handlePressed(QListBoxItem *)));
    m_pPlay = new DMPlayWnd(m_pFollow);
    m_pPlay->setFixedSize(160, 150);
    m_pFollow->setWidget(m_pList, FOLLOWLIST_LEFT);
    m_pFollow->setWidget(m_pPlay, FOLLOWLIST_RIGHT);
    connect(m_pFollow->scrollBar(), SIGNAL(prevLine()), this, SLOT(procPrevLineOnScrollbar()));
    connect(m_pFollow->scrollBar(), SIGNAL(nextLine()), this, SLOT(procNextLineOnScrollbar()));
    m_pTimer = new QTimer(this);
    connect(m_pTimer, SIGNAL(timeout()), this, SLOT(animate()));
    m_pSetup = 0;
    m_bDeactivated = FALSE;
    qt_vendor_reserved = TRUE;
    setFocusProxy(m_pInput);
    clearWFlags(WStyle_Minimize);
    setFixedSize(320, 216);
    move(-1, -1);
    setCaption(QObject::tr("CartoonWord"));
    setIcon(AppLnk(QPEApplication::qpeDir() + QString("apps/3Dictionary/cartondic.desktop")).pixmap());
}

DMWordListWnd::~DMWordListWnd()
{
    m_pTimer->stop();
    if (m_pTimer) {
        delete m_pTimer;
        m_pTimer = 0;
    }
    if (m_pSetup) {
        delete m_pSetup;
        m_pSetup = 0;
    }
    if (m_pLayout) {
        delete m_pLayout;
        m_pLayout = 0;
    }
    if (m_pInput) {
        delete m_pInput;
        m_pInput = 0;
    }
    if (m_pList) {
        delete m_pList;
        m_pList = 0;
    }
    if (m_pPlay) {
        delete m_pPlay;
        m_pPlay = 0;
    }
    if (m_pFollow) {
        delete m_pFollow;
        m_pFollow = 0;
    }
}

void DMWordListWnd::init(QString text, unsigned short inputMethod)
{
    printf("===========DMWordListWnd::show=============\n");
    QString str1, str2, str3, str4, str5;       /* not used (vendor) */
    ReadDictSetup();
    m_pInput->setDefInputMethods(19, inputMethod);
    m_pInput->setFocusPolicy(ClickFocus);
    setFocusProxy(m_pInput);
    unsigned int count = NMD_GetWordCount();
    m_count = count;
    if (count)
        m_pFollow->initScrollBar(count - 1, LIST_ROWS);
    connect(m_pFollow, SIGNAL(scrollBarValueChanged(int)),
            this, SLOT(handleScrollBarValueChanged(int)));
    m_bSelectFirst = TRUE;
    if (text.isNull() || text.isEmpty())
        ChangeInputText("a");
    else
        m_pInput->setText(text);
}

bool DMWordListWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (m_bDeactivated) {
            ReadDictSetup();
            animate();
            m_bDeactivated = FALSE;
        }
        update();
    } else if (e->type() == QEvent::WindowDeactivate) {
        Global::hideInputMethod();
        m_bDeactivated = TRUE;
    } else if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Enter: {
            printf("=====Key_Enter=====\n");
            QListBoxItem *item = m_pList->GetSelectedItem();
            if (item) {
                ShowExplainWnd(item);
            } else {
                QString input = m_pInput->text();
                QString first = m_pList->item(0)->text();
                if (input.compare(first) == 0 || input.length() == 0)
                    ShowExplainWnd(m_pList->item(0));
                else
                    searchAll();
            }
            break;
        }
        case Key_Up:
            if (m_dwCurIndex == 0)
                break;
            m_dwCurIndex--;
            if (m_pList->isSelected(0)) {
                ListPreviewItem(m_pList->item(0));
            } else {
                for (int i = m_pList->count() - 1; i > 0; i--) {
                    if (m_pList->isSelected(i)) {
                        m_pList->setSelected(i - 1, TRUE);
                        break;
                    }
                }
            }
            Global::hideInputMethod();
            break;
        case Key_PageUp:
        case Key_F9: {
            int dwCurItemID;
            if (m_dwCurIndex <= LIST_ROWS) {
                m_dwCurIndex = 0;
                dwCurItemID = 0;
            } else {
                m_dwCurIndex -= LIST_ROWS;
                dwCurItemID = m_pList->currentItem();
                if (dwCurItemID < 0)
                    dwCurItemID = 0;
            }
            printf("=====Key_PageUp===dwCurItemID==%d==\n", dwCurItemID);
            ShowPageData(m_dwCurIndex);
            m_pList->setSelected(dwCurItemID, TRUE);
            Global::hideInputMethod();
            printf("=====Key_PageUp===m_dwCurIndex==%d==\n", m_dwCurIndex);
            break;
        }
        case Key_Down:
            if (m_dwCurIndex >= m_count - 1) {
                m_pList->setSelected(m_pList->count() - 1, TRUE);
            } else {
                m_dwCurIndex++;
                if (m_pList->isSelected(m_pList->count() - 1)) {
                    ListNextItem(m_pList->item(m_pList->count() - 1));
                } else {
                    bool found = FALSE;
                    for (unsigned int i = 0; i < m_pList->count() - 1; i++) {
                        if (m_pList->isSelected(i)) {
                            if (i != m_pList->count() - 1)
                                m_pList->setSelected(i + 1, TRUE);
                            found = TRUE;
                            break;
                        }
                    }
                    if (!found) {
                        m_pList->setSelected(0, TRUE);
                        ChangeListItem(m_pList->GetSelectedItem());
                    }
                }
            }
            Global::hideInputMethod();
            break;
        case Key_PageDown:
        case Key_F10: {
            int dwCurItemID;
            if (m_dwCurIndex + LIST_ROWS > m_count) {
                m_dwCurIndex = m_count - 1;
                dwCurItemID = m_pList->count() - 1;
            } else {
                m_dwCurIndex += LIST_ROWS;
                dwCurItemID = m_pList->currentItem();
                if (dwCurItemID < 0)
                    dwCurItemID = 0;
            }
            printf("=====Key_PageUp===dwCurItemID==%d==\n", dwCurItemID);
            ShowPageData(m_dwCurIndex);
            m_pList->setSelected(dwCurItemID, TRUE);
            Global::hideInputMethod();
            printf("=====Key_PageDown===m_dwCurIndex==%d==\n", m_dwCurIndex);
            break;
        }
        default:
            break;
        }
    }
    return NMQWidget::event(e);
}

void DMWordListWnd::closeEvent(QCloseEvent *e)
{
    m_pTimer->stop();
    m_pPlay->Stop();
    close(FALSE);
    QWidget::closeEvent(e);
}

/* The word is in no line of the list: offers the search in all dictionaries. */
void DMWordListWnd::searchAll()
{
    printf("==========DMWordListWnd::searchAll===========\n");
    if (QMessageBox::information(0, QObject::tr("word not found"), QObject::tr("search all?"),
                                 QMessageBox::Yes, QMessageBox::No) == QMessageBox::Yes) {
        m_pInput->clearFocus();
        QString text = m_pInput->text();
        if (DictQueryClient::Query(text, DICT_SOUCI) != QUERY_OK)
            printf("=======Search all failed.====\n");
    }
}

void DMWordListWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    printf("DMWordListWnd:button %d clicked\n", b);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        OnBtnSetClick();
        break;
    case WindowDecorationInterface::ExtraB:
        OnBtnReviewClick();
        break;
    case WindowDecorationInterface::ExtraC:
        OnBtnNewWordClick();
        break;
    default:
        break;
    }
}

void DMWordListWnd::OnBtnNewWordClick()
{
    printf("==========DMWordListWnd::OnBtnNewWordClick==========\n");
    Global::execute("newword");
}

void DMWordListWnd::OnBtnReviewClick()
{
    printf("==========DMWordListWnd::OnBtnReviewClick==========\n");
    DictQueryClient::Query("", DICT_HISTORY);
}

void DMWordListWnd::OnBtnSetClick()
{
    printf("==========DMWordListWnd::OnBtnSetClick==========\n");
    if (!m_pSetup) {
        m_pSetup = new SetupDialog(this, "Settings", TRUE);
    }
    m_pSetup->exec(FALSE);
}

void DMWordListWnd::ReadDictSetup()
{
    CDictSetup *setup = new CDictSetup;
    m_options = *setup->GetOptions();       /* never freed (vendor) */
    delete setup;
}

/* Shows the first word not less than the input. */
void DMWordListWnd::ChangeInputText(const QString &text)
{
    printf("==========DMWordListWnd::ChangeInputText=55========\n");
    if (text.isNull() || text.isEmpty())
        return;
    m_inputText = QTextCodec::codecForName("gbk")->fromUnicode(text);
    printf("===555555555555=word===%s=========\n", text.ascii());
    int index = NMD_GetIndexByWordHead(text.ascii(), 0);
    printf("===555555555555====%d=========\n", index);
    if (index == -1)
        index = 0;
    if (index >= m_count)
        index = m_count - 1;
    m_dwCurIndex = index;
    showAScreenWords(index);
    if (m_pFollow)
        m_pFollow->setScrollBarValue(index);
    if (m_pList->count() != 0) {
        if (m_pList->text(0).lower().startsWith(text.lower()))
            m_pList->setSelected(-1, TRUE);     /* selects nothing (vendor) */
    }
}

/* Whether text has a letter or a '-'. Unused (vendor). */
bool DMWordListWnd::CheckStrRight(QString text)
{
    QRegExp re("[A-Za-z-]");
    int len = 0;
    return re.match(text.ascii(), 0, &len) >= 0;
}

/* Down on the last row: the list moves up by a word. Vendor quirk: at the
   end of the dictionary m_dwCurIndex is left one too high. */
void DMWordListWnd::ListNextItem(QListBoxItem *item)
{
    printf("==DMWordListWnd::ListNextItem=======\n");
    QString word;
    int index = m_pList->ID(item) + 1;
    printf("=====DMWordListWnd::ListNextItem==index=%d==\n", index);
    m_dwCurIndex = index;
    NMDData data;
    memset(&data, 0, sizeof(data));
    if (NMD_GetDataByIndex(index, 1, &data) != -1) {
        word = QTextCodec::codecForName("gbk")->toUnicode(data.word);
        if (m_pList->count() >= LIST_ROWS)
            m_pList->removeItem(0);
        m_pList->insertItem(index, word, m_pList->count());
        m_pList->setSelected(m_pList->count() - 1, TRUE);
    }
}

/* Up on the first row: the list moves down by a word. */
void DMWordListWnd::ListPreviewItem(QListBoxItem *item)
{
    printf("==DMWordListWnd::ListPreviewItem=======\n");
    QString word;
    int index = m_pList->ID(item) - 1;
    m_dwCurIndex = index;
    NMDData data;
    memset(&data, 0, sizeof(data));
    if (NMD_GetDataByIndex(index, 1, &data) != -1) {
        if (m_pList->count() >= LIST_ROWS)
            m_pList->removeItem(m_pList->count() - 1);
        word = QTextCodec::codecForName("gbk")->toUnicode(data.word);
        m_pList->insertItem(index, word, 0);
        m_pList->setSelected(0, TRUE);
    }
}

void DMWordListWnd::ShowPageData(INT32 index)
{
    printf("==DMWordListWnd::ShowPageData======\n");
    if (index < 0 || index > m_count - 1)
        return;
    showAScreenWords(index);
    if (m_pFollow)
        m_pFollow->setScrollBarValue(index);
}

void DMWordListWnd::handleScrollBarValueChanged(int value)
{
    if (value == 1)
        value = 0;
    printf("==DMWordListWnd::handleScrollBarValueChanged==%d=\n", value);
    showAScreenWords(value);
    if (m_pFollow->scrollBar()->draggingSlider()) {
        m_pList->setSelected(0, TRUE);
        Global::hideInputMethod();
    }
}

/* Fills the list with the words from index on. The first row is selected if
   it starts with the input (always for an input of one byte) or if
   m_bSelectFirst is set. */
void DMWordListWnd::showAScreenWords(int index)
{
    printf("==DMWordListWnd::showAScreenWords=%d=========\n", index);
    QString word;
    char *buf = (char *)malloc(LIST_ROWS * WORD_SIZE);
    memset(buf, 0, LIST_ROWS * WORD_SIZE);
    int nfact = NMD_GetDataNextByIndex(index, LIST_ROWS, buf);
    printf("==nfact=====%d=========\n", nfact);
    m_pList->clear();
    for (int i = 0; i < nfact && i < LIST_ROWS; i++) {
        word = QTextCodec::codecForName("gbk")->toUnicode(buf + i * WORD_SIZE);
        m_pList->insertItem(index + i, word);
        if (i == 0) {
            if (strncmp(buf, m_inputText.ascii(), m_inputText.length()) == 0 || m_inputText.length() == 1) {
                m_pList->setSelected(0, TRUE);
            } else {
                if (m_bSelectFirst)
                    m_pList->setSelected(0, TRUE);
                else
                    m_pList->setSelected(0, FALSE);
                m_bSelectFirst = FALSE;
            }
        }
    }
    free(buf);
    setFocusProxy(m_pInput);
}

QImage DMWordListWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    path += QString("/pics/np1000/dict/");
    bool clicked = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        path += QString(clicked ? "setting_clk.png" : "setting.png");
        break;
    case WindowDecorationInterface::ExtraB:
        path += QString(clicked ? "review_clk.png" : "review.png");
        break;
    case WindowDecorationInterface::ExtraC:
        path += QString(clicked ? "newword_clk.png" : "newword.png");
        break;
    default:
        break;
    }
    return QImage(Dict_qembed_findData(path.latin1()));
}

int DMWordListWnd::GetButtonWidth(WindowDecorationInterface::Button b)
{
    static const int widths[3] = { 40, 40, 47 };
    return widths[(unsigned int)(b - WindowDecorationInterface::ExtraA) % 3];
}

int DMWordListWnd::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

QString DMWordListWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraB:
        return QObject::tr("Click to open history.");
    case WindowDecorationInterface::ExtraC:
        return QObject::tr("Click to open wordbood.");     /* sic */
    case WindowDecorationInterface::ExtraA:
        return QObject::tr("Click to open settings.");
    default:
        return QString();
    }
}

/* Plays the cartoon of the selected word, with the music if the settings
   have it on. */
void DMWordListWnd::animate()
{
    printf("=========DMWordListWnd::animate=======\n");
    if (m_options.flashSound == 0)
        m_pPlay->SetBGMusic(TRUE);
    else
        m_pPlay->SetBGMusic(FALSE);
    m_pPlay->Play(m_dwCurIndex);
}

void DMWordListWnd::handlePressed(QListBoxItem *item)
{
    printf("=====DMWordListWnd::handlePressed=====\n");
    if (item)
        ShowExplainWnd(item);
}

void DMWordListWnd::ShowExplainWnd(QListBoxItem *item)
{
    printf("=====DMWordListWnd::ShowExplainWnd=====\n");
    m_pTimer->stop();
    if (!item)
        return;
    m_pPlay->Stop();
    Global::hideInputMethod();
    int index = m_pList->ID(item);
    if (!m_pExplain)
        m_pExplain = new DMExplainWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pExplain->show();
    m_pExplain->raise();
    m_pExplain->init(index);
}

void DMWordListWnd::ChangeListItem(QListBoxItem *item)
{
    printf("==DMWordListWnd::ChangeListItem=======\n");
    m_pPlay->Stop();
    if (!item)
        return;
    m_dwCurIndex = m_pList->ID(item);
    printf("===DMWordListWnd::ChangeListItem=index==%d====\n", m_dwCurIndex);
    m_pTimer->stop();
    m_pTimer->start(10, TRUE);
}

void DMWordListWnd::procFunKey(int)
{
    printf("=====DMWordListWnd::procFunKey=====\n");
}

void DMWordListWnd::procPrevLineOnScrollbar()
{
    printf("===========DMWordListWnd::procPrevLineOnScrollbar===========\n");
    m_bSelectFirst = TRUE;
}

void DMWordListWnd::procNextLineOnScrollbar()
{
    printf("===========DMWordListWnd::procNextLineOnScrollbar===========\n");
    m_bSelectFirst = TRUE;
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void DMWordListWnd::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (!m_pList || !noahRowsChanged(m_pList))
        return;
    const int n = LIST_ROWS;
    int row = m_pList->currentItem(), top = 0;
    const bool selected = row >= 0 && m_pList->isSelected(row);
    if (row >= n) {
        top = row - n + 1;
        row = n - 1;
    }
    top = m_pList->ID(m_pList->item(top));
    m_pFollow->scrollBar()->setSteps(1, n);
    showAScreenWords(top);
    if (selected)
        m_pList->setSelected(row, TRUE);
}
#endif
