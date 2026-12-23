/*
 * cdclassifywnd.cpp: CDClassifyWnd (see cdclassifywnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qevent.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qapplication.h>
#include "cdclassifywnd.h"
#include "listbox.h"
#include "cddetailwnd.h"
#include "nmcommonwidget.h"

void CDClassifyWnd::pressKeyOk()
{
    m_pList->setSelected(m_pList->currentItem(), TRUE);
    m_index = m_pList->currentItem();
#ifdef NOAH_HOST_PORT
    if (m_index < 0 || m_index >= (int)m_count)     /* an empty list */
        return;
#endif
    if (m_pInvty->item[m_index].node == 1) {
        CDClassifyWnd *w = new CDClassifyWnd(m_pInvty->item[m_index].addr, this, "Catalog",
                                             WType_TopLevel | WStyle_Dialog, FALSE);
        w->setCaption(caption() + QString("-") + m_pList->text(m_pList->currentItem()));
        w->show();
    } else {
        CDDetailWnd *w = new CDDetailWnd(m_pInvty->item[m_index].addr, this, "WordDetail",
                                         WType_TopLevel | WStyle_Dialog, FALSE);
        w->setCaption(caption() + QString("-") + m_pList->text(m_pList->currentItem()));
        w->show();
    }
}

void CDClassifyWnd::procClassifyListClicked(QListBoxItem *)
{
    m_pList->setSelected(m_pList->currentItem(), TRUE);
    m_index = m_pList->currentItem();
#ifdef NOAH_HOST_PORT
    if (m_index < 0 || m_index >= (int)m_count)     /* an empty list */
        return;
#endif
    if (m_pInvty->item[m_index].node == 1) {
        CDClassifyWnd *w = new CDClassifyWnd(m_pInvty->item[m_index].addr, this, "Catalog",
                                             WType_TopLevel | WStyle_Dialog, FALSE);
        w->setCaption(caption() + QString("-") + m_pList->text(m_pList->currentItem()));
        w->show();
    } else {
        CDDetailWnd *w = new CDDetailWnd(m_pInvty->item[m_index].addr, this, "WordDetail",
                                         WType_TopLevel | WStyle_Dialog, FALSE);
        w->setCaption(caption() + QString("-") + m_pList->text(m_pList->currentItem()));
        w->show();
    }
}

void CDClassifyWnd::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    p.drawPixmap(0, 196, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_attrsbanner_bg.png")));
    p.end();
}

void CDClassifyWnd::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Left:
    case Key_F9: {
        QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Prior, e->ascii(), e->state());
        QApplication::postEvent(m_pList, ev);
        break;
    }
    case Key_Right:
    case Key_F10: {
        QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Next, e->ascii(), e->state());
        QApplication::postEvent(m_pList, ev);
        break;
    }
    case Key_Escape:
        close(FALSE);
        break;
    }
}

CDClassifyWnd::CDClassifyWnd(unsigned int addr, QWidget *parent, const char *name, WFlags f,
                             bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_addr(addr)
{
    m_pInvty = 0;
    m_unused2 = 0;
    m_index = -1;
    m_count = 0;
    setBackgroundColor(Qt::white);
    setFixedSize(320, 240);
    clearWFlags(WStyle_Minimize);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    m_pList = new ListBox(this, 0);
    m_pList->setGeometry(0, 0, 320, 216);
    connect(m_pList, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procClassifyListClicked(QListBoxItem *)));
    connect(m_pList, SIGNAL(releasedKeyOk()), this, SLOT(pressKeyOk()));
    connect(m_pList, SIGNAL(releasedKeyReture()), this, SLOT(close()));
    initList();
    showMaximized();
}

CDClassifyWnd::~CDClassifyWnd()
{
    if (m_pInvty) {
        free(m_pInvty);
        m_pInvty = 0;
    }
}

/* Residual, 8 lines: the registers of m_pInvty and of its count are swapped
   (v0/v1); the instructions are the same. */
void CDClassifyWnd::initList()
{
    if (m_pInvty) {
        free(m_pInvty);
        m_pInvty = 0;
    }
    m_pInvty = (ClsfyInvty *)malloc(sizeof(ClsfyInvty));
    memset(m_pInvty, 0, sizeof(ClsfyInvty));
    ClsfyGetInvtyByIndex(m_addr, m_pInvty);
    m_count = m_pInvty->count;
    for (unsigned int i = 0; i < m_count; i++)
        m_pList->insertItem(QTextCodec::codecForName("gbk")->toUnicode(m_pInvty->item[i].text));
    m_pList->setSelected(0, TRUE);
}

void CDClassifyWnd::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);
}
