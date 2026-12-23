/*
 * cwordlistwnd.cpp: CWordListWnd (see cwordlistwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qdatastream.h>
#include <qlayout.h>
#include <qregexp.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/qpeapplication.h>
#include "cwordlistwnd.h"
#include "cexplainwnd.h"
#include "cinputwnd.h"
#include "mulglobal.h"
#include "mulparser.h"
#include "nmcommondefs.h"
#include "nmfollowlist.h"
#include "nmgui.h"
#include "nminputwidget.h"
#include "nmlistbox.h"

/* Rows of the list. */
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#define LIST_ROWS noahListRows(m_pList)
#else
#define LIST_ROWS 8
#endif
/* Size of a word in Mul_GetDataNextByIndex's buffer. */
#define WORD_SIZE 100

CWordListWnd::CWordListWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : CBaseWnd(parent, name, f, hasTaskBar)
{
    m_picDir = QString(GetPicDir());
    m_bInput = FALSE;
    SetCustomButtons(3);
    m_pLayout = new QGridLayout(this, 2, 1);
    m_pInput = new NMInputWidget(this);
    m_pInput->setLabelText(QObject::tr("Input"));
    m_pInput->setGeometry(0, 0, 248, 30);
    m_pInput->setFocusPolicy(ClickFocus);
    connect(m_pInput, SIGNAL(textChanged ( const QString & )),
            this, SLOT(ChangeInputText ( const QString & )));
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    m_pFollow = new NMFollowList(this, 320, 168);
    m_pFollow->setGeometry(0, 30, 320, 187);
    m_pFollow->setWaitingTextVisble(TRUE);
    m_pFollow->setWaitingTextVisble(FALSE);
    m_pList = new NMListBox(m_pFollow);
    m_pList->setFixedHeight(188);
    m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setFrameStyle(QFrame::NoFrame);
    connect(m_pList, SIGNAL(selectionChanged ( QListBoxItem * )),
            this, SLOT(ChangeListItem( QListBoxItem * )));
    connect(m_pList, SIGNAL(pressed ( QListBoxItem * )), this, SLOT(handlePressed(QListBoxItem *)));
    m_pView = new NMQTextView(m_pFollow);
    m_pView->setFixedHeight(188);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->viewport()->setEnabled(FALSE);
    m_pView->setFrameRect(QRect(5, 0, m_pView->width(), m_pView->height()));
    m_pView->setFocusPolicy(NoFocus);
    m_pFollow->setWidget(m_pList, FOLLOWLIST_LEFT);
    m_pFollow->setWidget(m_pView, FOLLOWLIST_RIGHT);
    m_pParser = new MulLangParser(m_picDir, 16);
    m_pExplain = 0;
    m_pSetup = 0;
    m_pInputWnd = 0;
    m_bScrolling = FALSE;
    setFocusProxy(m_pInput);
    setFixedSize(320, 216);
    move(-1, -1);
}

CWordListWnd::~CWordListWnd()
{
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
    if (m_pView) {
        delete m_pView;
        m_pView = 0;
    }
    if (m_pFollow) {
        delete m_pFollow;
        m_pFollow = 0;
    }
    if (m_pExplain) {
        delete m_pExplain;
        m_pExplain = 0;
    }
    if (m_pSetup) {
        delete m_pSetup;
        m_pSetup = 0;
    }
    if (m_pParser) {
        delete m_pParser;
        m_pParser = 0;
    }
}

/* Fills the list with the words from index on. The first row is selected if
   the word starts with the input.
   Not identical to the vendor's code (215 lines): the block that converts a
   Korean headword is placed at the end, and the vendor reads each character
   once; as in ChangeInputText, "QChar c; c = word.at(j);", but with that gcc
   moves the addresses of the temporaries out of the loop here. */
void CWordListWnd::showAScreenWords(int index)
{
    int bufLen = LIST_ROWS;         /* in words */
    QString word;
    QString gbkWord;
    char *buf = (char *)malloc(bufLen * WORD_SIZE);
    if (!buf)
        return;
    memset(buf, 0, bufLen * WORD_SIZE);
    int nfact = Mul_GetDataNextByIndex(index, LIST_ROWS, buf, &bufLen);
    m_pList->clear();
    for (int i = 0; i < nfact && i < bufLen; i++) {
        if (m_language == MUL_CHI_JPN) {
            word = QTextCodec::codecForName("gbk")->toUnicode(buf + i * WORD_SIZE);
            word = word.replace(QRegExp("\x08"), "");
        } else {
            word = m_pParser->ParseHeadword(buf + i * WORD_SIZE);
            word = word.replace(QRegExp("<[^>]*>"), "");
        }
        m_pList->insertItem(index + i, word);
        if (i == 0) {
            if (m_language == MUL_KOR_CHI) {
                MulKorWord korWord;
                memset(&korWord, 0, sizeof(korWord));
                korWord.len = word.length();
                for (int j = 0; j < word.length(); j++) {
                    korWord.text[j] = (word.at(j).row() << 8) | word.at(j).cell();
                }
                if (Mul_StartsWith((const char *)&korWord, (const char *)&m_korText))
                    m_pList->setSelected(0, TRUE);
                else
                    m_pList->setSelected(0, FALSE);
            } else if (m_language == MUL_CHI_KOR) {
                word = word.replace(QRegExp("\\x3014"), "");
                word = word.replace(QRegExp("\\x3015"), "");
                gbkWord = QTextCodec::codecForName("gbk")->fromUnicode(word);
                if (Mul_StartsWith(gbkWord.ascii(), m_inputText.ascii()))
                    m_pList->setSelected(0, TRUE);
                else
                    m_pList->setSelected(0, FALSE);
            } else {
                if (Mul_StartsWith(buf, m_inputText.ascii()))
                    m_pList->setSelected(0, TRUE);
                else
                    m_pList->setSelected(0, FALSE);
            }
        }
    }
    free(buf);
}

void CWordListWnd::show(INT32 language, QString text, QString caption, UINT16 inputMethod)
{
    m_fontSize = 16;
    m_dwCurIndex = 0;
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    QByteArray data;
    QDataStream stream(data, IO_WriteOnly);
    m_language = language;
    m_pInput->setDefInputMethods(usGroup, inputMethod);
    stream << (short)usGroup;
    QCopChannel::send("QPE/IME", "setInputMethods(unsigned short)", data);
    m_caption = caption;
    setCaption(m_caption);
    m_pView->setText("");
    m_count = Mul_GetWordCount();
    if (m_count)
        m_pFollow->initScrollBar(m_count, LIST_ROWS);
    disconnect(m_pFollow, 0, 0, 0);
    connect(m_pFollow, SIGNAL(scrollBarValueChanged(int)),
            this, SLOT(handleScrollBarValueChanged(int)));
    if (text.isNull() || text.isEmpty()) {
        switch (m_language) {
        case MUL_CHI_JPN:
        case MUL_CHI_KOR:
        case MUL_CHI_RUS:
        case MUL_CHI_FRE:
        case MUL_CHI_GER:
            ChangeInputText(QTextCodec::codecForName("gbk")->toUnicode("阿"));
            break;
        case MUL_FRE_CHI:
            ChangeInputText(QTextCodec::codecForName("gbk")->toUnicode("A"));
            break;
        default:
            ChangeInputText(QTextCodec::codecForName("gbk")->toUnicode("a"));
            break;
        }
    } else {
        m_pInput->setText(text);
    }
    setFocusProxy(m_pInput);
    QWidget::show();
}

void CWordListWnd::close()
{
    QWidget::close();
}

/* Does nothing (vendor). */
void CWordListWnd::procFunKey(int)
{
}

void CWordListWnd::closeEvent(QCloseEvent *e)
{
    disconnect(m_pInput, 0, 0, 0);
    m_pInput->clear();
    connect(m_pInput, SIGNAL(textChanged ( const QString & )),
            this, SLOT(ChangeInputText( const QString & )));
    if (m_pInputWnd)
        m_pInputWnd->AfreshWindow();
    QWidget::closeEvent(e);
}

/* Unused (vendor). */
void CWordListWnd::setCommonText(QString &text)
{
    m_pInput->setText(text);
}

void CWordListWnd::ReadDictSetup()
{
    CDictSetup *setup = new CDictSetup;
    m_options = *setup->GetOptions();       /* never freed (vendor) */
    delete setup;
}

void CWordListWnd::OnBtnSetClick()
{
    if (!m_pSetup)
        m_pSetup = new SetupDialog(this, "Settings", TRUE);
    m_pSetup->exec(FALSE);
}

/* Opens the entry window (a new one each time). */
void CWordListWnd::ShowExplainWnd(QListBoxItem *item)
{
    if (!item)
        return;
    int index = m_pList->ID(item);
    if (index == -1)
        return;
    if (m_pExplain) {
        delete m_pExplain;
        m_pExplain = 0;
    }
    m_pExplain = new CExplainWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pExplain->show(index, m_language);
}

/* Esc closes, Enter opens the entry of the selected (or first) word. The
   other keys move in the list and are not passed on. Vendor quirk: Up from the
   second row moves two words, since the first row is selected when it is
   tested.
   Not identical to the vendor's code (24 lines): the test for an empty list
   after Down is placed with the branches the other way round, and one "not
   selected" is written as a branch. */
bool CWordListWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        int cur;
        int index;
        bool first;
        QListBoxItem *item;
        switch (ke->key()) {
        case Key_Escape:
            close();
            break;
        case Key_Enter:
            item = m_pList->GetSelectedItem();
            if (item)
                ShowExplainWnd(item);
            else
                ShowExplainWnd(m_pList->item(0));
            break;
        case Key_Up:
            first = TRUE;
            cur = m_pList->currentItem();
            if (m_pList->hasFocus()) {
                first = FALSE;
                if (m_pList->count() != 0 && cur == 0) {
                    if (m_pList->ID(m_pList->item(0)) == 0) {
                        m_pList->clearFocus();
                        m_pInput->setFocus();
                        Global::showInputMethod();
                    }
                    if (!m_pList->isSelected(0))
                        first = TRUE;
                    else
                        first = FALSE;
                }
                if (m_pList->count() != 0 && cur == -1)
                    first = TRUE;
            } else if (cur == -1) {
                first = TRUE;
            } else if (cur == 0) {
                first = m_pList->isSelected(0) == FALSE;
                Global::showInputMethod();
            } else if (cur > 0) {
                m_pList->setSelected(cur - 1, TRUE);
                first = FALSE;
            }
#ifdef NOAH_HOST_PORT
            /* not after a move to the first row, nor on the first word */
            if (m_pList->isSelected(0) && cur <= 0 && m_pList->ID(m_pList->item(0)) > 0)
#else
            if (m_pList->isSelected(0))
#endif
                ListPreviewItem(m_pList->item(0));
            if (m_pList->count() != 0 && first)
                m_pList->setSelected(0, TRUE);
            return FALSE;
        case Key_Down:
            Global::hideInputMethod();
            cur = m_pList->currentItem();
            if (m_pInput->hasFocus()) {
                m_pInput->clearFocus();
                m_pList->setFocus();
                if ((cur == -1 && m_pList->count() != 0) || (cur == 0 && !m_pList->isSelected(0))) {
                    m_pList->setSelected(0, TRUE);
                    first = FALSE;
                } else {
                    m_pList->setSelected(cur + 1, TRUE);
                    goto next;
                }
            } else if (cur <= 0) {
                if (m_pList->isSelected(0))
                    first = FALSE;
                else
                    first = TRUE;
            } else {
            next:
                if (cur == LIST_ROWS - 1)
                    ListNextItem(m_pList->item(LIST_ROWS - 1));
                first = FALSE;
            }
            if (m_pList->count() != 0 && first)
                m_pList->setSelected(0, TRUE);
            return FALSE;
        case Key_PageUp:
        case Key_F9:
            if (m_pInput->hasFocus()) {
                m_pInput->clearFocus();
                m_pList->setFocus();
            }
            cur = m_pList->currentItem();
            index = m_pList->ID(m_pList->item(0)) - LIST_ROWS;
            if (index < 0)
                index = 0;
            showFollowWords(index);
            if (cur < m_pList->count())
                m_pList->setSelected(cur, TRUE);
            else
                m_pList->setSelected(m_pList->count() - 1, TRUE);
            return FALSE;
        case Key_PageDown:
        case Key_F10:
            if (m_pInput->hasFocus()) {
                m_pInput->clearFocus();
                m_pList->setFocus();
                Global::hideInputMethod();
            }
            cur = m_pList->currentItem();
            index = m_pList->ID(m_pList->item(0));
            if (index + LIST_ROWS <= m_count - 1)
                index += LIST_ROWS;
            showFollowWords(index);
            if (cur < m_pList->count())
                m_pList->setSelected(cur, TRUE);
            else
                m_pList->setSelected(m_pList->count() - 1, TRUE);
            return FALSE;
        default:
            break;
        }
    } else if (e->type() == QEvent::WindowActivate) {
        m_pInput->setFocus();
        Global::showInputMethod();
    }
    return NMQWidget::event(e);
}

void CWordListWnd::paintEvent(QPaintEvent *)
{
}

/* Shows the words from index on and moves the scroll bar there. */
void CWordListWnd::showFollowWords(int index)
{
    if (m_pFollow) {
        m_bScrolling = TRUE;
        m_pFollow->setScrollBarValue(index + 1);
        m_bScrolling = FALSE;
    }
    if (index >= 0)
        showAScreenWords(index);
}

/* Shows the first word not less than the input. */
void CWordListWnd::ChangeInputText(const QString &text)
{
    QTextCodec::codecForName("gbk")->fromUnicode(text);     /* not used (vendor) */
    m_bInput = TRUE;
    QString gbkText;
    QString korText;
    unsigned int index;
    if (text.isNull() && text.isEmpty()) {
        index = 0;
    } else {
        gbkText = QTextCodec::codecForName("gbk")->fromUnicode(text.stripWhiteSpace());
        m_inputText = gbkText;
        if (m_language == MUL_KOR_CHI) {
            memset(&m_korText, 0, sizeof(m_korText));
            korText = text.stripWhiteSpace();
            m_korText.len = korText.length();
            for (int i = 0; i < korText.length(); i++) {
                QChar c;
                c = korText.at(i);
                m_korText.text[i] = (c.row() << 8) | c.cell();
            }
            index = Mul_GetIndexByWordHead((const char *)&m_korText, 0);
        } else {
            index = Mul_GetIndexByWordHead(gbkText.ascii(), 0);
        }
        if (index == -1)
            index = 0;
    }
    unsigned int start = index;
    if (m_language == MUL_KOR_CHI && text.length() == 0) {
        start = 0;
        index = 0;
    }
    m_dwCurIndex = start;
    showFollowWords(index);
    ChangeListItem(m_pList->GetSelectedItem());
    m_bInput = FALSE;
}

void CWordListWnd::handleScrollBarValueChanged(int value)
{
    if (m_bScrolling)
        return;
    Global::hideInputMethod();
    int cur = m_pList->currentItem();
    m_dwCurIndex = value;
    showFollowWords(value - 1);
    if (m_bInput)
        return;
    if (cur == -1) {
        ChangeListItem(m_pList->GetSelectedItem());
    } else {
        if (cur >= m_pList->count())
            cur = 0;
        m_pList->setSelected(cur, TRUE);
    }
}

/* Down on the last row: the list moves up by a word. Vendor quirks, here and
   in ListPreviewItem: malloc is not checked, and the scroll bar goes back by
   one in both directions. */
void CWordListWnd::ListNextItem(QListBoxItem *item)
{
    QString word;
    int bufLen = 1;
    int index = m_pList->ID(item) + 1;
    if (index > m_count - 1)
        return;
    m_dwCurIndex = index;
    char *buf = (char *)malloc(bufLen * WORD_SIZE);
    memset(buf, 0, bufLen * WORD_SIZE);
    short nfact = Mul_GetDataNextByIndex(index, 1, buf, &bufLen);
    if (nfact > 0) {
        if (m_language == MUL_CHI_JPN) {
            word = QTextCodec::codecForName("gbk")->toUnicode(buf);
            word = word.replace(QRegExp("\x08"), "");
        } else {
            word = m_pParser->ParseHeadword(buf);
            word = word.replace(QRegExp("<[^>]*>"), "");
        }
        if (m_pList->count() >= LIST_ROWS)
            m_pList->removeItem(0);
        m_pList->insertItem(index, word, m_pList->count());
        m_pList->setSelected(m_pList->count() - 1, TRUE);
    }
    m_bScrolling = TRUE;
#ifdef NOAH_HOST_PORT
    m_pFollow->setScrollBarValue(m_pList->ID(m_pList->item(0)) + 1);
#else
    m_pFollow->setScrollBarValue(m_pFollow->getScrollBarValue() - 1);
#endif
    m_bScrolling = FALSE;
    free(buf);
}

/* Up on the first row: the list moves down by a word. */
void CWordListWnd::ListPreviewItem(QListBoxItem *item)
{
    QString word;
    int bufLen = 1;
    int index = m_pList->ID(item) - 1;
    m_dwCurIndex = index;
    char *buf = (char *)malloc(bufLen * WORD_SIZE);
    memset(buf, 0, bufLen * WORD_SIZE);
    if (Mul_GetDataNextByIndex(index, 1, buf, &bufLen) != 0) {
        if (m_pList->count() >= LIST_ROWS)
            m_pList->removeItem(m_pList->count() - 1);
        if (m_language == MUL_CHI_JPN) {
            word = QTextCodec::codecForName("gbk")->toUnicode(buf);
            word = word.replace(QRegExp("\x08"), "");
        } else {
            word = m_pParser->ParseHeadword(buf);
            word = word.replace(QRegExp("<[^>]*>"), "");
        }
        m_pList->insertItem(index, word, 0);
        m_pList->setSelected(0, TRUE);
        m_bScrolling = TRUE;
        m_pFollow->setScrollBarValue(m_pFollow->getScrollBarValue() - 1);
        m_bScrolling = FALSE;
    }
    free(buf);
}

/* Shows the text of the current word (of the first one, without a current
   row). */
void CWordListWnd::ChangeListItem(QListBoxItem *)
{
    if (m_pList->count() == 0) {
        m_pView->setText("");
        return;
    }
    int cur = 0;
    if (m_pList->currentItem() != -1)
        cur = m_pList->currentItem();
    int index = m_pList->ID(m_pList->item(cur));
    if (index == -1)
        return;
    MulEntry *entry = (MulEntry *)malloc(sizeof(MulEntry));
    if (!entry)
        return;
    memset(entry, 0, sizeof(MulEntry));
    if (Mul_GetDataByIndex(index, 0, entry) != -1)
        m_pView->setText(m_pParser->Parse(entry));
    free(entry);
}

void CWordListWnd::handlePressed(QListBoxItem *item)
{
    if (item)
        ShowExplainWnd(item);
}

/* Unused (vendor). */
void CWordListWnd::ShowPageData(INT32 index)
{
    if (index == -1)
        return;
    m_dwCurIndex = index;
    if (m_pFollow)
        m_pFollow->setScrollBarValue(index);
}

void CWordListWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        OnBtnSetClick();
        break;
    default:
        break;
    }
}

/* The buttons are grey (vendor). */
void CWordListWnd::OnBtnNewWordClick()
{
}

void CWordListWnd::OnBtnReviewClick()
{
}

QImage CWordListWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    path += QString("/pics/np1000/dict/");
    bool clicked = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        path += QString(clicked ? "setting_clk.png" : "setting.png");
        break;
    case WindowDecorationInterface::ExtraB:
        path += QString("review_gry.png");
        break;
    case WindowDecorationInterface::ExtraC:
        path += QString("newword_gry.png");
        break;
    default:
        break;
    }
    return QImage(Dict_qembed_findData(path.latin1()));
}

int CWordListWnd::GetButtonWidth(WindowDecorationInterface::Button b)
{
    static const int widths[3] = { 40, 40, 47 };
    return widths[(unsigned int)(b - WindowDecorationInterface::ExtraA) % 3];
}

QString CWordListWnd::GetButtonTip(WindowDecorationInterface::Button b)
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

int CWordListWnd::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void CWordListWnd::resizeEvent(QResizeEvent *e)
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
