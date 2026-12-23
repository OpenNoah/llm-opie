/*
 * lmecpropertywnd.cpp: LmecPropertyWnd (see lmecpropertywnd.h), opened from
 * LmecDetailWnd's footer or from a picture in its text (iFlag: 3
 * derivatives, 4 phrases, 5 compare, 6 synonyms, 7 see also). Its parent is
 * the LmecDetailWnd that opened it: choosing an entry shows it there.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qlistbox.h>
#include <qtextcodec.h>
#include <qapplication.h>
#include "lmecpropertywnd.h"
#include "lmecdetailwnd.h"
#include "lmecengine.h"

/* Keys: Left/F9 and Right/F10 page the list, Enter shows the current
   entry in the parent window, Esc closes. */
bool LmecPropertyWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Left || ke->key() == Key_F9) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_PageUp, ke->ascii(), ke->state());
            QApplication::postEvent(m_pList, ev);
            return TRUE;
        } else if (ke->key() == Key_Right || ke->key() == Key_F10) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_PageDown, ke->ascii(), ke->state());
            QApplication::postEvent(m_pList, ev);
            return TRUE;
        } else if (ke->key() == Key_Enter) {
            LmecDetailWnd *detail = (LmecDetailWnd *)parentWidget();
            int row = m_pList->currentItem();
            detail->m_index = m_pAttr->entry[row];
            detail->initTextView();
            g_isListWndFlag = FALSE;
            hide();
            detail->show();
            return TRUE;
        } else if (ke->key() == Key_Escape) {
            close(FALSE);
            return TRUE;
        }
    }
    return NMQWidget::event(e);
}

LmecPropertyWnd::LmecPropertyWnd(unsigned int offset, QWidget *parent, const char *name, WFlags f,
                                 bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_bAll(TRUE), m_pAttr(0), m_offset(offset)
{
    clearWFlags(WStyle_Minimize);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);
    m_group = 0;
    m_pList = new QListBox(this, 0, 0);
    m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setGeometry(0, 0, 320, 214);
    m_pList->setFixedSize(320, 214);
    connect(m_pList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procWordListClicked(QListBoxItem *)));
}

/* Back to the entry the list was opened from. */
void LmecPropertyWnd::closeEvent(QCloseEvent *e)
{
    LmecDetailWnd *detail = (LmecDetailWnd *)parentWidget();
    detail->m_index = detail->m_savedIndex;
    isListWnd = FALSE;
    isEntryByList = FALSE;
    detail->initTextView();
    detail->show();
    isEntryByList = TRUE;
    free(m_pAttr);
    m_pAttr = 0;
    QWidget::closeEvent(e);
}

void LmecPropertyWnd::procWordListClicked(QListBoxItem *item)
{
    if (item == 0)
        return;
    int row = m_pList->index(item);
    if (row == -1)
        return;
    g_isListWndFlag = FALSE;
    LmecDetailWnd *detail = (LmecDetailWnd *)parentWidget();
    detail->m_index = m_pAttr->entry[row];
    detail->initTextView();
    hide();
    detail->show();
}

LmecPropertyWnd::~LmecPropertyWnd()
{
}

void LmecPropertyWnd::initWordList()
{
    if (m_pAttr) {
        free(m_pAttr);
        m_pAttr = 0;
    }
#ifdef NOAH_HOST_PORT
    /* the file has up to 255 words, LmecAttr room for 64 */
    m_pAttr = (LmecAttr *)calloc(1, sizeof(LmecAttr) + 256 * sizeof(int));
#else
    m_pAttr = (LmecAttr *)malloc(sizeof(LmecAttr));
#endif
    if (iFlag == 2 || iFlag == 3 || iFlag == 4) {
        memset(m_pAttr, 0, sizeof(LmecAttr));
        Lmec_GetDERIVEWordAddrByIndex(iFlag, m_offset, (unsigned char *)m_pAttr);
    }
    if (iFlag == 5 || iFlag == 6 || iFlag == 7) {
        memset(m_pAttr, 0, sizeof(LmecAttr));
        Lmec_GetSubAttrContentAddrByIndex(iFlag, m_offset, m_group, (unsigned char *)m_pAttr, m_bAll);
    }
    char word[255];
    memset(word, 0, 255);
    unsigned char count = m_pAttr->count;
    for (unsigned char i = 0; i < count; i++) {
        memset(word, 0, 255);
        Lmec_GetHeadwordByIndex(m_pAttr->entry[i], 255, word);
        m_pList->insertItem(QTextCodec::codecForName("gbk")->toUnicode(word), -1);
    }
}
