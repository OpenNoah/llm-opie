/*
 * cedisplay.cpp: NTCEDisplay, the Chinese->English entry window (see
 * cedisplay.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include "cedisplay.h"
#include "display.h"
#include "listbox.h"
#include "dictquery.h"
#include "dictengine.h"

/* The last entry of the Chinese->English direction. */
#define NT_CE_LAST_INDEX 226779

/* Never used (vendor; display.cpp has the same one). */
static QString s_unused("");

int NTCEDisplay::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

QImage NTCEDisplay::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    bool pressed = (state & 1) && (state & 2);
    path += QString("/pics/np1000/dict/");
    if (pressed) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_index == NT_CE_LAST_INDEX)
                path += QString("pgdn_gry.png");
            else
                path += QString("pgdn_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (m_index == 0)
                path += QString("pgup_gry.png");
            else
                path += QString("pgup_clk.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize == 24)
                path += QString("zoomout_clk.png");
            else
                path += QString("zoomin_clk.png");
            break;
        case WindowDecorationInterface::ExtraD:
            path += QString("save_clk.png");
            break;
        default:
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_index == NT_CE_LAST_INDEX)
                path += QString("pgdn_gry.png");
            else
                path += QString("pgdn.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (m_index == 0)
                path += QString("pgup_gry.png");
            else
                path += QString("pgup.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize == 24)
                path += QString("zoomout.png");
            else
                path += QString("zoomin.png");
            break;
        case WindowDecorationInterface::ExtraD:
            path += QString("save.png");
            break;
        default:
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

QString NTCEDisplay::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = QObject::tr("Click to show next word.");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = QObject::tr("Click to show previous word.");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = QObject::tr("Click to zoom in/out.");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = QObject::tr("Click to add the headword to wordbook.");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void NTCEDisplay::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        procNext();
        break;
    case WindowDecorationInterface::ExtraB:
        procPrev();
        break;
    case WindowDecorationInterface::ExtraC:
        procZoom();
        break;
    case WindowDecorationInterface::ExtraD:
        procSave();
        break;
    default:
        break;
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

/* Keys repaint the title bar strip (its buttons); Enter opens the
   selected equivalent. */
bool NTCEDisplay::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Enter:
            procPressed(m_pList->item(m_pList->currentItem()));
            break;
        case Key_Left:
            procPrev();
            break;
        case Key_Right:
            procNext();
            break;
        case Key_Prior:
        case Key_F9:
            procPrev();
            break;
        case Key_Next:
        case Key_F10:
            procNext();
            break;
        }
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    }
    return NMQWidget::event(e);
}

void NTCEDisplay::procPrev()
{
    if (m_index != 0) {
        m_index--;
        display();
    }
}

void NTCEDisplay::procNext()
{
    if (m_index < NT_CE_LAST_INDEX) {
        m_index++;
        display();
    }
}

/* 16 -> 24 -> 12 -> 16 points. */
void NTCEDisplay::procZoom()
{
    QFont font;
    switch (m_fontSize) {
    case 16:
        m_fontSize = 24;
        break;
    case 24:
        m_fontSize = 12;
        break;
    case 12:
        m_fontSize = 16;
        break;
    }
    font.setPointSize(m_fontSize);
    m_pHead->setFont(font);
    m_pList->setFont(font);
    NTSetFontSize(m_fontSize);
    display();
    m_pList->setSelected(m_pList->currentItem(), TRUE);
}

/* The size is read twice (vendor). */
void NTCEDisplay::initData()
{
    m_index = g_NT_ptGlobalVar->dwWordIndex;
    m_fontSize = NTGetFontSize();
    m_fontSize = NTGetFontSize();
    QFont font;
    font.setPointSize(m_fontSize);
    m_pHead->setFont(font);
    m_pList->setFont(font);
    display();
}

/* Shows entry m_index: the headword and the equivalents' headwords. */
void NTCEDisplay::display()
{
    unsigned int index = 0;
    memset(m_headword, 0, 0x86);
    if (NTCEGetWordContentByIndex(m_index, m_headword) == 1) {
        char color[7] = "000000";
        char word[128];
        sprintf(color, "%06x", 0xff7319);
        QString text = QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color))
                       .arg(QTextCodec::codecForName("gbk")->toUnicode(m_headword));
        m_pHead->setText(text);
        m_pList->clear();
        memset(word, 0, 0x80);
        for (short i = 1; i <= m_attrCount; i++) {
            if (NTCEGetAttrIndex(m_attrAddr, i, &index)) {
                memset(word, 0, 0x80);
                NTGetWordByIndex(index, word, 0x80);
                m_pList->insertItem(QTextCodec::codecForName("gbk")->toUnicode(word), -1);
            }
        }
        m_row = 0;
        m_count = m_attrCount;
        m_pList->setSelected(0, TRUE);
    }
}

NTCEDisplay::NTCEDisplay(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setCaption(QObject::tr("newtechce"));
    setFixedSize(320, 216);

    m_pHead = new NMQTextView(this, 0);
    m_pHead->setGeometry(0, 0, 320, 35);
    m_pHead->setFixedSize(320, 35);
    m_pHead->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setFrameStyle(QFrame::NoFrame);
    m_pHead->setFocusPolicy(QWidget::NoFocus);
    m_pHead->setTextFormat(Qt::RichText);
    m_pHead->setPageKeyEnabled(FALSE);

    m_pList = new NTListBox(this, 0);
    m_pList->setGeometry(0, 35, 320, 161);
    m_pList->setFrameStyle(QFrame::NoFrame);
    connect(m_pList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procPressed(QListBoxItem *)));

    m_pFooter = new NMWndFooter(this, 0, 0);
    m_pFooter->setAlignment(Qt::AlignLeft);
    m_pFooter->setGeometry(0, 194, 320, 20);
    m_pFooter->setFixedSize(320, 20);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    m_pList->setFocus();
    SetCustomButtons(4);
    clearWFlags(WStyle_Minimize);
    move(-1, -1);
    show();
}

NTCEDisplay::~NTCEDisplay()
{
}

void NTCEDisplay::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);
}

/* Opens the equivalent's English->Chinese entry. */
void NTCEDisplay::procPressed(QListBoxItem *item)
{
    if (item == 0)
        return;
    m_row = m_pList->index(item);
    m_pList->setSelected(m_row, TRUE);
    NTCEGetAttrIndex(m_attrAddr, m_row + 1, &g_NT_ptGlobalVar->dwWordIndex);
    m_pDisplay = new NTDisplay(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pDisplay->showMaximized();
    m_pDisplay->initData();
}

void NTCEDisplay::procSave()
{
    DictQueryClient::AddWordToNewWord(1, m_index, DICT_NEWTECH2);
}

int NTCEDisplay::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}
