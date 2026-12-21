/*
 * hydcdpropertywnd.cpp: HYDCDPropertyWnd (see hydcdpropertywnd.h), the
 * "see also" list of an entry. Its parent is the HYDCDDetailWnd that opened
 * it: choosing a headword shows that entry there.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qlistbox.h>
#include <qpe/qpeapplication.h>
#include "hydcdpropertywnd.h"
#include "hydcddetailwnd.h"
#include "dictengine.h"
#include "dictdataparser.h"

extern QString g_imageDir;
extern unsigned int g_totalNum;

HYDCDPropertyWnd::HYDCDPropertyWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    clearWFlags(WStyle_Minimize);
    m_fontSize = 16;
    m_index = 1;
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);
    QString family("noah");
    QFont font(family, 16);
    setFont(font);
    m_pParser = new LmceParser(g_imageDir, 12);
    if (g_AttrIndex == 1 || g_AttrIndex == -1) {
        g_bListWnd = TRUE;
        m_pList = new QListBox(this, 0, 0);
        m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
        m_pList->setGeometry(0, 0, 320, 214);
        m_pList->setFixedSize(320, 214);
        connect(m_pList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procWordListClicked(QListBoxItem *)));
    }
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    showMaximized();
}

HYDCDPropertyWnd::~HYDCDPropertyWnd()
{
}

/* The "see also" entries of the parent's entry: m_pSeeAlso is a count byte
   followed by 4-byte entry indexes (from Lmce_GetSeealsoAttr). The indexes
   are read with plain word loads at odd addresses (vendor): the kernel's
   unaligned-access fix-up makes this work on the device. */
void HYDCDPropertyWnd::initWordList()
{
    m_pSeeAlso = (unsigned char *)malloc(257);
    printf("see index=======%d\n", m_index);
    if (g_AttrIndex == 1) {
        memset(m_pSeeAlso, 0, 257);
        Lmce_GetSeealsoAttr(g_dwOffset, 0, (char *)m_pSeeAlso);
    } else {
        memset(m_pSeeAlso, 0, 257);
        Lmce_GetSeealsoAttr(g_dwOffset, m_index, (char *)m_pSeeAlso);
    }
    char word[128];
    memset(word, 0, 128);
    int count = m_pSeeAlso[0];
    unsigned int *entry = (unsigned int *)(m_pSeeAlso + 1);
    for (int i = 0; i < count; i++) {
        if (*entry < g_totalNum)
            Lmce_GetHeadwordByIndex(*entry, 128, word);
        entry++;
        m_pList->insertItem(m_pParser->ParseHeadword(word));
        memset(word, 0, 128);
    }
}

bool HYDCDPropertyWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Left) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_PageUp, ke->ascii(), ke->state());
            QApplication::postEvent(m_pList, ev);
            return TRUE;
        } else if (ke->key() == Key_Right) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_PageDown, ke->ascii(), ke->state());
            QApplication::postEvent(m_pList, ev);
            return TRUE;
        } else if (ke->key() == Key_Enter) {
            hide();
            HYDCDDetailWnd *detail = (HYDCDDetailWnd *)parentWidget();
            unsigned int *entry = (unsigned int *)(m_pSeeAlso + 1);
            int n = m_pList->currentItem() + 1;
            /* Unlike procWordListClicked, skipped (-1) entries are not
               stepped over here (vendor). */
            for (int i = 0; i < n; i++)
                detail->m_index = *entry++;
            detail->initTextView();
            detail->showMaximized();
            return TRUE;
        } else if (ke->key() == Key_Escape) {
            close(FALSE);
            return TRUE;
        }
    }
    return NMQWidget::event(e);
}

void HYDCDPropertyWnd::closeEvent(QCloseEvent *e)
{
    HYDCDDetailWnd *detail = (HYDCDDetailWnd *)parentWidget();
    g_bListWnd = FALSE;
    g_bEntryByList = FALSE;
    detail->m_index = detail->m_savedIndex;
    detail->initTextView();
    detail->recorverCoordinate();
    detail->show();
    free(m_pSeeAlso);
    m_pSeeAlso = 0;
    qDebug("222");
    QWidget::closeEvent(e);
}

void HYDCDPropertyWnd::procWordListClicked(QListBoxItem *item)
{
    if (item == 0 || m_pList->index(item) == -1)
        return;
    hide();
    HYDCDDetailWnd *detail = (HYDCDDetailWnd *)parentWidget();
    unsigned int *entry = (unsigned int *)(m_pSeeAlso + 1);
    int n = m_pList->currentItem() + 1;
    for (int i = 0; i < n; i++) {
        if (*entry == 0xffffffff)
            i--;
        else
            detail->m_index = *entry;
        entry++;
    }
    /* prints the entry after the chosen one (vendor) */
    qDebug("*****%d******\n", *entry);
    detail->initTextView();
    detail->show();
}
