/*
 * udmainwindow.cpp: UDMainWindow (see udmainwindow.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qlistbox.h>
#include <qscrollbar.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qapplication.h>
#include <qwsmanager_qws.h>
#include <qpe/global.h>
#include "udmainwindow.h"
#include "udadd.h"
#include "uddisplay.h"
#include "udglobal.h"
#include "usrengine.h"
#include "nmgui.h"
#include "nmcommonwidget.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#define LIST_ROWS noahListRows(m_pList)
#else
#define LIST_ROWS 8             /* the rows of the word list */
#define NOAH_ROWS_MAX 8
#endif

short g_UD_DICT_WORD_NUM;
short g_UD_dwWordIndex;

int UDMainWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

int UDMainWindow::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

void UDMainWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        proDel();
        break;
    case WindowDecorationInterface::ExtraB:
        proEdit();
        break;
    case WindowDecorationInterface::ExtraC:
        proAdd();
        break;
    }
}

void UDMainWindow::proDel()
{
    if (m_bSelected) {
        if (g_UD_DICT_WORD_NUM > 0) {
            QMessageBox *box = new QMessageBox(tr("information"), tr("are you sure to del the word?"),
                                               QMessageBox::Warning,
                                               QMessageBox::Yes | QMessageBox::Default,
                                               QMessageBox::No | QMessageBox::Escape, 0, 0, 0, TRUE);
            if (box->exec() == QMessageBox::Yes) {
                unsigned short index;
                g_UD_dwWordIndex = m_top + m_row;
                if (Usr_DelWord(g_UD_dwWordIndex, &index) == 0) {
                    g_UD_DICT_WORD_NUM = Usr_GetWordCount();
                    Refersh();
                } else {
                    printf("========Usr_DelWord failed\n");
                }
            }
            delete box;
        } else {
            QMessageBox::information(this, tr("information"), tr("no word is deleted"));
        }
    }
}

/* After a change: the list from the first word on. */
void UDMainWindow::Refersh()
{
    if (g_UD_DICT_WORD_NUM > 0) {
        if (g_UD_DICT_WORD_NUM > LIST_ROWS)
            m_pScrollBar->setMaxValue(g_UD_DICT_WORD_NUM - 1);
        else
            m_pScrollBar->setMaxValue(0);
        m_top = 0;
        if (m_pScrollBar->value() != 0)
            m_pScrollBar->setValue(m_top);
        else
            displayWordList(m_top);
        m_bSelected = TRUE;
        m_row = 0;
        m_pList->setSelected(0, TRUE);
    } else {
        m_row = -1;
        m_top = 0;
        m_bSelected = FALSE;
        m_pList->clear();
        m_pView->setText(0);
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void UDMainWindow::procTextChanged(const QString &text)
{
    getDataAndDsp(text);
}

/* Looks text up; the list starts at the found word or the nearest one. */
void UDMainWindow::getDataAndDsp(const QString &text)
{
    int index = 0;
    QString s;
    int ret = Usr_GetIndexByHeadword(QTextCodec::codecForName("gbk")->fromUnicode(text).data(), &index);
    if (ret == 5)
        return;
    if (index >= g_UD_DICT_WORD_NUM)
        index = g_UD_DICT_WORD_NUM - 1;
    displayWordList(index);
    displayWordContent(index);
    m_top = index;
    m_bUserScroll = FALSE;
    if (m_pScrollBar->value() != m_top)
        m_pScrollBar->setValue(m_top);
    else
        procValueChanged(m_top);
    m_bUserScroll = TRUE;
    s = m_pList->firstItem()->text().lower();
    if (s.startsWith(text.lower())) {
        m_bSelected = TRUE;
        m_row = 0;
        m_pList->setCurrentItem(0);
    } else {
        m_bSelected = FALSE;
        m_row = -1;
        m_pList->setCurrentItem(-1);
    }
}

void UDMainWindow::showEvent(QShowEvent *)
{
    if (g_UD_DICT_WORD_NUM > 0) {
        displayWordList(0);
        displayWordContent(0);
        m_bSelected = TRUE;
        m_row = 0;
        m_pList->setCurrentItem(0);
        m_pInput->setFocus();
    }
}

bool UDMainWindow::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            m_pInput->clear();
            m_bSelected = FALSE;
            m_row = 0;
            m_pInput->setFocus();
            close(FALSE);
            break;
        case Key_Next:
        case Key_F10:
            if (m_top < g_UD_DICT_WORD_NUM - LIST_ROWS)
                m_top += LIST_ROWS;
            m_bUserScroll = FALSE;
            m_pScrollBar->setValue(m_top);
            m_bUserScroll = TRUE;
            if (m_bSelected) {
                if (m_row > (int)m_pList->count() - 1)
                    m_row = m_pList->count() - 1;
                m_pList->setCurrentItem(m_row);
            } else {
                m_bSelected = TRUE;
                m_row = 0;
                m_pList->setCurrentItem(0);
            }
            m_pInput->clearFocus();
            Global::hideInputMethod();
            break;
        case Key_Prior:
        case Key_F9:
            if (m_top >= LIST_ROWS) {
                m_top -= LIST_ROWS;
                m_bUserScroll = FALSE;
                m_pScrollBar->setValue(m_top);
                m_bUserScroll = TRUE;
                if (m_bSelected) {
                    m_pList->setCurrentItem(m_row);
                } else {
                    m_bSelected = TRUE;
                    m_row = 0;
                    m_pList->setCurrentItem(0);
                }
            } else {
                m_top = 0;
                m_bUserScroll = FALSE;
                m_pScrollBar->setValue(m_top);
                m_bUserScroll = TRUE;
                if (m_bSelected) {
                    m_pList->setCurrentItem(m_row);
                } else {
                    m_bSelected = TRUE;
                    m_row = 0;
                    m_pList->setCurrentItem(0);
                }
                m_pInput->setFocus();
            }
            break;
        case Key_Down:
            if (m_row >= (int)m_pList->count() - 1) {
                if (m_top < g_UD_DICT_WORD_NUM - LIST_ROWS)
                    m_top++;
                m_bUserScroll = FALSE;
                m_pScrollBar->setValue(m_top);
                m_bUserScroll = TRUE;
                m_pList->setCurrentItem(m_row);
            } else {
                if (!m_bSelected)
                    m_bSelected = TRUE;
                m_row++;
                m_pList->setCurrentItem(m_row);
            }
            m_pInput->clearFocus();
            Global::hideInputMethod();
            break;
        case Key_Up:
            if (m_bSelected) {
                if (m_row > 0) {
                    m_row--;
                    m_pList->setCurrentItem(m_row);
                } else if (m_top > 0) {
                    m_top--;
                    m_bUserScroll = FALSE;
                    if (g_UD_DICT_WORD_NUM < LIST_ROWS + 1)
                        procValueChanged(m_top);
                    else
                        m_pScrollBar->setValue(m_top);
                    m_bUserScroll = TRUE;
                    m_pList->setCurrentItem(m_row);
                } else {
                    m_pInput->setFocus();
                }
            } else {
                if (m_pList->count() != 0) {
                    m_bSelected = TRUE;
                    m_row = 0;
                    m_pList->setCurrentItem(0);
                }
            }
            break;
        case Key_Enter:
            if (m_bSelected) {
                g_UD_dwWordIndex = m_top + m_row;
                if (m_pDisplay == 0)
                    m_pDisplay = new UDDisplay(0, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
                m_pDisplay->show();
                m_pDisplay->display();
            }
            break;
        }
    }
    return NMQWidget::event(e);
}

void UDMainWindow::procValueChanged(int value)
{
    if (value > g_UD_DICT_WORD_NUM - 1)
        return;
    m_top = value;
    displayWordList(m_top);
    if (m_bUserScroll) {
        m_pInput->clearFocus();
        Global::hideInputMethod();
        if (m_bSelected) {
            if (m_row > m_pList->count() - 1)
                m_row = m_pList->count() - 1;
            m_pList->setSelected(m_row, TRUE);
        } else {
            displayWordContent(m_top);
        }
    }
}

/* The 8 words from index on. */
void UDMainWindow::displayWordList(unsigned int index)
{
    UsrListWord list[NOAH_ROWS_MAX];
    unsigned short n = Usr_GetDataNextByIndex(index, LIST_ROWS, list);
    m_pList->clear();
    for (unsigned short i = 0; i != n; i++)
        m_pList->insertItem(QTextCodec::codecForName("gbk")->toUnicode(list[i].word), -1);
}

void UDMainWindow::procSelectionChanged(QListBoxItem *)
{
    displayWordContent(m_top + m_row);
}

/* Opens the entry window; it is created once and reused. */
void UDMainWindow::procPressed(QListBoxItem *item)
{
    if (item) {
        m_row = item->listBox()->currentItem();
        displayWordContent(m_top + m_row);
        g_UD_dwWordIndex = m_top + m_row;
        m_bSelected = TRUE;
        if (m_pDisplay == 0)
            m_pDisplay = new UDDisplay(0, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
        Global::hideInputMethod();
        m_pDisplay->show();
        m_pDisplay->display();
    }
}

/* The entry on the right, see UDDisplay::display. */
void UDMainWindow::displayWordContent(unsigned int index)
{
    QString text;
    UsrWord *word = (UsrWord *)malloc(sizeof(UsrWord));
    memset(word, 0, sizeof(UsrWord));
    m_pView->setText(0);
    if (Usr_GetContent(index, word) == 0) {
        text = QString("<font color=#840000>");
        text += udRich(QTextCodec::codecForName("gbk")->toUnicode(word->word));
        text += QString("</font>");
        text += QString("<br>");
        if (word->phonetics[0] != 0) {
            text += QString("<font color=#840000>");
            text += proChangePhonetic(word->phonetics);
            text += QString("</font>");
            text += QString("<br>");
        }
        if (word->text[0] != 0) {
            text += udRich(QTextCodec::codecForName("gbk")->toUnicode(word->text));
            text += QString("<br>");
        }
        m_pView->setText(text);
    } else {
        printf("======Usr_GetContent failed=\n");
    }
    free(word);
}

void UDMainWindow::proEdit()
{
    if (m_bSelected) {
        if (g_UD_DICT_WORD_NUM > 0) {
            if (m_pAdd == 0) {
                m_pAdd = new UDAdd(0, "EditWord", 0, TRUE);
                connect(m_pAdd, SIGNAL(setRefershMsg()), this, SLOT(Refersh()));
                m_pAdd->hide();
            }
#ifdef NOAH_HOST_PORT
            if (m_pAdd->isVisible()) {      /* still open with another word */
                m_pAdd->raise();
                m_pAdd->setActiveWindow();
                return;
            }
#endif
            m_pAdd->m_edit = 1;
            g_UD_dwWordIndex = m_top + m_row;
            m_pAdd->setDefInputMethods(29, m_pInput->getCurrentInputMethod());
            m_pAdd->showMaximized();
        } else {
            QMessageBox::information(this, tr("information"), tr("no word is editted"));
        }
    }
}

/* The stored phonetics as text; empty if one of the bytes is not a sign. */
QString UDMainWindow::proChangePhonetic(const char *phonetics)
{
    QString r;
    int len = strlen(phonetics);
    for (int i = 0; i < len; i++) {
        if (phonetics[i] < 33 || phonetics[i] > 78)
            return QString::null;
        r += QTextCodec::codecForName("gbk")->toUnicode(s_phonetics[phonetics[i] - 33][1]);
    }
    return r;
}

QImage UDMainWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    path += QString("/pics/np1000/dict/");
    if ((state & 1) && (state & 2)) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (g_UD_DICT_WORD_NUM > 0)
                path += QString("delete_clk.png");
            else
                path += QString("delete_gry.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (g_UD_DICT_WORD_NUM > 0)
                path += QString("edit_clk.png");
            else
                path += QString("edit_gry.png");
            break;
        case WindowDecorationInterface::ExtraC:
            path += QString("add_clk.png");
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (g_UD_DICT_WORD_NUM > 0)
                path += QString("delete.png");
            else
                path += QString("delete_gry.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (g_UD_DICT_WORD_NUM > 0)
                path += QString("edit.png");
            else
                path += QString("edit_gry.png");
            break;
        case WindowDecorationInterface::ExtraC:
            path += QString("add.png");
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

QString UDMainWindow::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("del word");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("edit word");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("add word");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

UDMainWindow::UDMainWindow(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pDisplay(0), m_pAdd(0), m_pInput(0), m_pList(0),
      m_pView(0), m_pScrollBar(0)
{
    g_UD_DICT_WORD_NUM = Usr_GetWordCount();
    m_pInput = new NMInputWidget(this, 0, 0);
    m_pInput->setGeometry(0, 0, 320, 30);
    m_pInput->setLabelText(tr("input"));
    m_pInput->setMaxLength(30);
    m_pInput->setDefInputMethods(29, 1);
    connect(m_pInput, SIGNAL(textChanged ( const QString & )), this, SLOT(procTextChanged ( const QString & )));
    m_pList = new QListBox(this, 0, 0);
    m_pList->setGeometry(0, 30, 145, 184);
    m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setFrameStyle(QFrame::NoFrame);
    m_pList->setFocusPolicy(QWidget::NoFocus);
    m_pList->setFrameRect(QRect(3, 0, m_pList->width(), m_pList->height()));
    m_pList->setCurrentItem(-1);
    connect(m_pList, SIGNAL(selectionChanged( QListBoxItem * )), this, SLOT(procSelectionChanged( QListBoxItem * )));
    connect(m_pList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procPressed(QListBoxItem *)));
    m_pScrollBar = new QScrollBar(this, 0);
    m_pScrollBar->setGeometry(145, 30, 15, 184);
    m_pScrollBar->setTracking(TRUE);
    m_pScrollBar->setMinValue(0);
    if (g_UD_DICT_WORD_NUM > LIST_ROWS)
        m_pScrollBar->setMaxValue(g_UD_DICT_WORD_NUM - 1);
    else
        m_pScrollBar->setMaxValue(0);
    m_pScrollBar->setValue(0);
    m_pScrollBar->setLineStep(1);
    m_pScrollBar->setPageStep(LIST_ROWS);
    connect(m_pScrollBar, SIGNAL(valueChanged(int)), this, SLOT(procValueChanged(int)));
    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(160, 30, 160, 184);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->viewport()->setEnabled(FALSE);
    m_top = 0;
    m_row = -1;
    m_bSelected = FALSE;
    m_bUserScroll = TRUE;
    setFixedSize(320, 240);
    setCaption(tr("User dictionary"));
    SetCustomButtons(3);
    showMaximized();
}

/* The file name for button b. Nobody calls this and setDefInputMethods, so
   their names are not in the binary; the name is that of the same function in
   ancientchi. */
QString UDMainWindow::loadBtnPic(WindowDecorationInterface::Button b, QString del, QString edit,
                                 QString add) const
{
    QString pic;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        pic = del;
        break;
    case WindowDecorationInterface::ExtraB:
        pic = edit;
        break;
    case WindowDecorationInterface::ExtraC:
        pic = add;
        break;
    }
    return pic;
}

#define UD_DELETE(p) if (p) { delete p; p = 0; }

UDMainWindow::~UDMainWindow()
{
    Usr_EngineUninit();
    UD_DELETE(m_pInput);
    UD_DELETE(m_pList);
    UD_DELETE(m_pView);
    UD_DELETE(m_pScrollBar);
    UD_DELETE(m_pDisplay);
    UD_DELETE(m_pAdd);
}

void UDMainWindow::setDefInputMethods(unsigned short methods, unsigned short current)
{
    m_pInput->setDefInputMethods(methods, current);
}

/* For main(): the same as proAdd. */
void UDMainWindow::createAddWnd()
{
    if (m_pAdd == 0) {
        m_pAdd = new UDAdd(0, "EditWord", 0, TRUE);
        connect(m_pAdd, SIGNAL(setRefershMsg()), this, SLOT(Refersh()));
        m_pAdd->hide();
    }
#ifdef NOAH_HOST_PORT
    if (m_pAdd->isVisible()) {              /* still open with another word */
        m_pAdd->raise();
        m_pAdd->setActiveWindow();
        return;
    }
#endif
    m_pAdd->setDefInputMethods(29, m_pInput->getCurrentInputMethod());
    m_pAdd->m_edit = 0;
    m_pAdd->showMaximized();
}

void UDMainWindow::proAdd()
{
    if (m_pAdd == 0) {
        m_pAdd = new UDAdd(0, "EditWord", 0, TRUE);
        connect(m_pAdd, SIGNAL(setRefershMsg()), this, SLOT(Refersh()));
        m_pAdd->hide();
    }
#ifdef NOAH_HOST_PORT
    if (m_pAdd->isVisible()) {              /* still open with another word */
        m_pAdd->raise();
        m_pAdd->setActiveWindow();
        return;
    }
#endif
    m_pAdd->setDefInputMethods(29, m_pInput->getCurrentInputMethod());
    m_pAdd->m_edit = 0;
    m_pAdd->showMaximized();
}

void UDMainWindow::paintEvent(QPaintEvent *)
{
    m_pInput->setFocus();
}

#ifdef NOAH_HOST_RESIZE
/* Another size: the list gets as many rows as fit, the selected word among
   them. */
void UDMainWindow::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (!m_pList || !m_pScrollBar || !noahRowsChanged(m_pList))
        return;
    const int n = LIST_ROWS;
    if (g_UD_DICT_WORD_NUM <= n) {          /* all of them fit */
        if (m_row >= 0)
            m_row += m_top;
        m_top = 0;
    } else if (m_row >= n) {
        m_top += m_row - n + 1;
        m_row = n - 1;
    }
    m_bUserScroll = FALSE;
    m_pScrollBar->setPageStep(n);
    m_pScrollBar->setMaxValue(g_UD_DICT_WORD_NUM > n ? g_UD_DICT_WORD_NUM - 1 : 0);
    m_pScrollBar->setValue(m_top);
    displayWordList(m_top);
    if (m_bSelected)
        m_pList->setCurrentItem(m_row);
    m_bUserScroll = TRUE;
}
#endif
