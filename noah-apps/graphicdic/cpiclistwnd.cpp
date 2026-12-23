/*
 * cpiclistwnd.cpp: CPicListWnd (see cpiclistwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qiconview.h>
#include <qlabel.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qtextcodec.h>
#include <qpe/applnk.h>
#include <qpe/qpeapplication.h>
#include "cpiclistwnd.h"
#include "cshowpicwnd.h"
#include "gdglobal.h"
#include "nmcommondefs.h"
#include "tjengine.h"

#define GROUP_NAME_SIZE 17

CPicListWnd::CPicListWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : CBaseWnd(parent, name, f, hasTaskBar)
{
    m_picDir = QString(GetPicDir());
#ifdef NOAH_HOST_RESIZE
    m_pView = 0;
#endif
    setFixedSize(320, 220);

    m_pView = new QIconView(this);
    m_pView->setGeometry(0, 0, 320, 196);
    m_pView->setVScrollBarMode(QScrollView::AlwaysOn);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setStaticBackground(TRUE);
    m_pView->setArrangement(QIconView::LeftToRight);
    m_pView->setItemTextPos(QIconView::Right);
    m_pView->setResizeMode(QIconView::Fixed);
    m_pView->setSelectionMode(QIconView::Single);
    m_pView->setGridX(320);
    connect(m_pView, SIGNAL(clicked ( QIconViewItem *)), this, SLOT(clickedAtItem ( QIconViewItem *)));
    connect(m_pView, SIGNAL(currentChanged (QIconViewItem *)), this, SLOT(currentChangedAtItem(QIconViewItem *)));

    QPixmap banner(Dict_qembed_findData("/pics/np1000/dict/deco_attrsbanner_bg.png"));
    m_pBanner = new QLabel(this);
    m_pBanner->setGeometry(0, 196, banner.width(), banner.height());
    m_pBanner->setPixmap(banner);
#ifdef NOAH_HOST_RESIZE
    m_pBanner->setScaledContents(TRUE);
#endif
    m_pBanner->setFocusPolicy(QWidget::ClickFocus);

    m_pShowPicWnd = new CShowPicWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pCurItem = 0;
    m_classId = 0;
    move(-1, -1);
    setCaption(tr("DiagramWord"));
    setIcon(AppLnk(QPEApplication::qpeDir() + QString("apps/3Dictionary/graphicdic.desktop")).pixmap());
}

CPicListWnd::~CPicListWnd()
{
    if (m_pView) {
        delete m_pView;
        m_pView = 0;
    }
    if (m_pShowPicWnd) {
        delete m_pShowPicWnd;
        m_pShowPicWnd = 0;
    }
    if (m_pBanner) {
        delete m_pBanner;
        m_pBanner = 0;
    }
}

void CPicListWnd::ShowPicList(int classId)
{
    printf("===========CPicListWnd::ShowPicList=============\n");
    QString text;
    QPixmap pixmap;
    m_classId = classId;
    int num = TJ_GetPicGroupNumFrmClassID(classId);
    if (num <= 0)
        return;
    char *names = (char *)malloc(num * GROUP_NAME_SIZE);
    memset(names, 0, num * GROUP_NAME_SIZE);
    num = TJ_GetNPicGroupNames(classId, 1, num, names);
    m_pView->clear();
    m_pCurItem = 0;
    int i = 0;
    for (char *p = names; i < num; i++, p += GROUP_NAME_SIZE) {
        text = QTextCodec::codecForName("gbk")->toUnicode(p);
        /* Both branches are the same (vendor). */
        if (i < 9)
            new QIconViewItem(m_pView, QString(" %1 ").arg(text), pixmap);
        else
            new QIconViewItem(m_pView, QString(" %1 ").arg(text), pixmap);
    }
    free(names);
#ifdef NOAH_HOST_RESIZE
    if (width() > 324 || height() > 245)
        QTimer::singleShot(0, this, SLOT(Arrange()));
#endif
}

/* Moves the hand to the item. */
void CPicListWnd::currentChangedAtItem(QIconViewItem *item)
{
    printf("========CPicListWnd::currentChangedAtItem==========\n");
    static QPixmap none;
    if (!item)
        return;
    if (m_pCurItem)
        m_pCurItem->setPixmap(none);
    item->setPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_hand.png")));
    m_pCurItem = item;
}

void CPicListWnd::show()
{
    printf("===========CPicListWnd::show==============\n");
    QWidget::show();
}

bool CPicListWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_PageDown:
            printf("=======Key_PageDown====\n");
            break;
        case Key_Escape:
            close();
            break;
        case Key_Enter:
            printf("=======Key_Enter====\n");
            if (m_pView)
                clickedAtItem(m_pView->currentItem());
            break;
        case Key_PageUp:
            printf("=======Key_PageUp====\n");
            break;
        }
    }
    return NMQWidget::event(e);
}

void CPicListWnd::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);
}

/* Shows the picture. */
void CPicListWnd::clickedAtItem(QIconViewItem *item)
{
    printf("============CPicListWnd::clickedAtItem==============\n");
    if (!item)
        return;
    int id = m_pView->index(item) + 1;
    if (m_pShowPicWnd) {
        printf("%s\n", __PRETTY_FUNCTION__);
        printf("%d %d \n", m_classId, id);
        m_pShowPicWnd->show(m_classId, id);
        m_pShowPicWnd->raise();
    }
}

void CPicListWnd::close()
{
    printf("===========CPicListWnd::close=============\n");
    QWidget::close();
}

void CPicListWnd::paintEvent(QPaintEvent *)
{
}

#ifdef NOAH_HOST_RESIZE
/* Another size: one column still. */
void CPicListWnd::Arrange()
{
    m_pView->setGridX(QMAX(320, m_pView->width()));
    m_pView->arrangeItemsInGrid(TRUE);
    m_pView->viewport()->update();
}

void CPicListWnd::resizeEvent(QResizeEvent *e)
{
    CBaseWnd::resizeEvent(e);
    if (m_pView)
        QTimer::singleShot(0, this, SLOT(Arrange()));
}
#endif
