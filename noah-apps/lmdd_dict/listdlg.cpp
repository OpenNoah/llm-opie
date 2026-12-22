/*
 * listdlg.cpp: LmddListDlg (see listdlg.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qlistbox.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qapplication.h>
#include <qpe/qpeapplication.h>
#include "listdlg.h"
#include "display.h"
#include "lmddparser.h"
#include "lmddengine.h"

LmddListDlg::LmddListDlg(LIST_STATE state, tagLmddWord *word, QWidget *parent, const char *name,
                         WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_selected(-1), m_state(state)
{
    setFixedSize(320, 214);
    m_wordIndex = g_LMDD_GlobalVar->dwWordIndex;
    m_pBuf = (tagLmddWord *)malloc(0x93a4);
    memset(m_pBuf, 0, 0x93a4);
    *m_pBuf = *word;
    switch (state) {
    case LIST_CIG:
        setCaption(tr("Etyma"));
        break;
    case LIST_PAIS:
        setCaption(tr("Derive"));
        break;
    case LIST_PIANY:
        setCaption(tr("Phrase"));
        break;
    case LIST_FANY:
        setCaption(tr("Antonym"));
        break;
    case LIST_BIJ:
        setCaption(tr("Compare"));
        break;
    case LIST_SHIY:
        setCaption(tr("Explain"));
        break;
    default:
        break;
    }
    /* libqte's np1500 QWidget field (the Close button's tip) */
    qt_vendor_reserved = TRUE;
    initializeUI();
    initialize();
}

LmddListDlg::~LmddListDlg()
{
    free(m_pBuf);
}

/* The window's size again on every paint (vendor). */
void LmddListDlg::paintEvent(QPaintEvent *e)
{
    setFixedSize(320, 240);
    QWidget::paintEvent(e);
}

/* Back to the entry the list is of. */
void LmddListDlg::closeEvent(QCloseEvent *e)
{
    LmddDisplay *display = (LmddDisplay *)parentWidget();
    g_LMDD_GlobalVar->dwWordIndex = m_wordIndex;
    isListWnd = FALSE;
    display->display();
    display->show();
    QWidget::closeEvent(e);
}

void LmddListDlg::initializeUI()
{
    m_pList = new QListBox(this, "m_list", 0);
    m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setGeometry(0, 0, 320, 214);
    m_pList->setFixedSize(320, 214);
    connect(m_pList, SIGNAL(clicked( QListBoxItem * )), this, SLOT(ItemClicked(QListBoxItem *)));
    connect(m_pList, SIGNAL(returnPressed( QListBoxItem * )), this, SLOT(ItemClicked(QListBoxItem *)));
}

/* The chosen word's entry, or the entry from the chosen explanation on, in
   the entry window (the list hides). */
void LmddListDlg::ItemClicked(QListBoxItem *item)
{
    if (item == 0)
        return;
    int i = m_pList->index(item);
    if (i < 0)
        return;
    switch (m_state) {
    case LIST_CIG:
        m_selected = m_pBuf->cigIndex[i];
        break;
    case LIST_PAIS:
        m_selected = m_pBuf->paisIndex[i];
        break;
    case LIST_PIANY:
        m_selected = m_pBuf->pianyIndex[i];
        break;
    case LIST_FANY:
        m_selected = m_pBuf->fanyIndex[i];
        break;
    case LIST_BIJ:
        m_selected = m_pBuf->bijIndex[i];
        break;
    case LIST_SHIY:
        m_selected = m_pBuf->shiyLine[i];
        break;
    default:
        return;
    }
    LmddDisplay *display = (LmddDisplay *)parentWidget();
    g_isListWndFlag = FALSE;
    if (m_state == LIST_SHIY) {
        g_LMDD_GlobalVar->dwWordIndex = m_wordIndex;
        display->setDispPart(m_selected);
    } else {
        g_LMDD_GlobalVar->dwWordIndex = m_selected;
        display->setDispPart(-1);
    }
    display->display();
    hide();
    display->show();
}

/* Left/F9 and Right/F10 page the list (not Left and Right in the
   explanations list); Enter chooses; Escape closes. */
bool LmddListDlg::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if ((ke->key() == Key_Left && m_state != LIST_SHIY) || ke->key() == Key_F9) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Prior, ke->ascii(), ke->state());
            QApplication::postEvent(m_pList, ev);
            return TRUE;
        }
        if ((ke->key() == Key_Right && m_state != LIST_SHIY) || ke->key() == Key_F10) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Next, ke->ascii(), ke->state());
            QApplication::postEvent(m_pList, ev);
            return TRUE;
        }
        if (ke->key() == Key_Enter) {
            ItemClicked(m_pList->item(m_pList->currentItem()));
            return TRUE;
        }
        if (ke->key() == Key_Escape) {
            close(FALSE);
            return TRUE;
        }
    }
    return NMQWidget::event(e);
}

/* Fills the list: the headwords of the related entries, or the
   explanations (bold, without their \x04, \x06 and \x07 marks). The
   parser is never deleted (vendor).
   Not identical (fdiff 169 lines): the stack-slot offsets of the
   explanation loop's QString temporaries and the loop index's register
   differ; same calls in the same order. emu.py: 20 seeds, 0 mismatching,
   coverage 31 %. */
void LmddListDlg::initialize()
{
    char head[120];
    memset(head, 0, sizeof(head));
    char buf[4000];
    memset(buf, 0, sizeof(buf));
    QString dir = QPEApplication::qpeDir();
    QString path = dir + "/pics/np1000/dict/";
    LmddEntryParser *parser = new LmddEntryParser(path, 16);
    QString s;
    m_selected = -1;
    m_pList->clear();
    if (m_pBuf) {
        switch (m_state) {
        case LIST_CIG: {
            LmddGetCigAttr(m_pBuf);
            int n = m_pBuf->cigCount;
            for (int i = 0; i < n; i++) {
                LmddGetWordByIndex(m_pBuf->cigIndex[i], head, 120);
                m_pList->insertItem(parser->ParseHeadword(head), -1);
                memset(head, 0, 120);
            }
            break;
        }
        case LIST_PAIS: {
            LmddGetPaisAttr(m_pBuf);
            int n = m_pBuf->paisCount;
            for (int i = 0; i < n; i++) {
                LmddGetWordByIndex(m_pBuf->paisIndex[i], head, 120);
                m_pList->insertItem(parser->ParseHeadword(head), -1);
                memset(head, 0, 120);
            }
            break;
        }
        case LIST_PIANY: {
            LmddGetPianyAttr(m_pBuf);
            int n = m_pBuf->pianyCount;
            for (int i = 0; i < n; i++) {
                LmddGetWordByIndex(m_pBuf->pianyIndex[i], head, 120);
                m_pList->insertItem(parser->ParseHeadword(head), -1);
                memset(head, 0, 120);
            }
            break;
        }
        case LIST_FANY: {
            LmddGetFanyAttr(m_pBuf);
            int n = m_pBuf->fanyCount;
            for (int i = 0; i < n; i++) {
                LmddGetWordByIndex(m_pBuf->fanyIndex[i], head, 120);
                m_pList->insertItem(parser->ParseHeadword(head), -1);
                memset(head, 0, 120);
            }
            break;
        }
        case LIST_BIJ: {
            LmddGetBijAttr(m_pBuf);
            int n = m_pBuf->bijCount;
            for (int i = 0; i < n; i++) {
                LmddGetWordByIndex(m_pBuf->bijIndex[i], head, 120);
                m_pList->insertItem(parser->ParseHeadword(head), -1);
                memset(head, 0, 120);
            }
            break;
        }
        case LIST_SHIY: {
            QFont font(this->font());
            font.setWeight(QFont::Bold);
            setFont(font);
            LmddGetShiyAttr(m_pBuf);
            LmddGetShiyContentAll(m_pBuf, buf, 4000);
            int start = 0;
            for (int i = 0; buf[i]; i++) {
                if (buf[i] == '\r') {
                    buf[i] = 0;
                    s = QString(buf + start);
                    s = s.replace(QRegExp(QString("\x04"), TRUE, FALSE), QString(""));
                    s = s.replace(QRegExp(QString("\x06"), TRUE, FALSE), QString(""));
                    s = s.replace(QRegExp(QString("\x07"), TRUE, FALSE), QString(""));
                    m_pList->insertItem(QTextCodec::codecForName("gbk")->toUnicode(s.latin1()), -1);
                    start = i + 1;
                }
            }
            s = QString(buf + start);
            s = s.replace(QRegExp(QString("\x04"), TRUE, FALSE), QString(""));
            s = s.replace(QRegExp(QString("\x06"), TRUE, FALSE), QString(""));
            s = s.replace(QRegExp(QString("\x07"), TRUE, FALSE), QString(""));
            m_pList->insertItem(QTextCodec::codecForName("gbk")->toUnicode(s.latin1()), -1);
            font.setWeight(QFont::Normal);
            setFont(font);
            break;
        }
        default:
            break;
        }
        m_pList->setCurrentItem(0);
    }
}

/* Not called anywhere (so not in the vendor's dynamic symbols; the name is
   ours). */
int LmddListDlg::selected()
{
    return m_selected;
}
