/*
 * wmmainwidget.cpp: WMMainWidget (see wmmainwidget.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <qiconview.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qevent.h>
#include "wmmainwidget.h"
#include "wmwordrecite.h"
#include "wmreviewlist.h"
#include "wmhistorylist.h"
#include "wmglobal.h"
#include "nmcommonwidget.h"

QString g_picPath = QString(getenv("OPIEDIR")) + "/pics/static/desktop/";

WMMainWidget::WMMainWidget(QWidget *parent, const char *name)
    : NMQWidget(parent, name)
{
    initUI();
}

void WMMainWidget::initUI()
{
    setName("recite_wmwidget");
    setCaption(tr("智能背单词"));
    clearWFlags(WStyle_ContextHelp);
    m_iconView = new QIconView(this);
    m_iconView->installEventFilter(this);
    QIconViewItem *item = new QIconViewItem(m_iconView, tr("背单词"), QPixmap(g_picPath + "recite_2.png"));
    new QIconViewItem(m_iconView, tr("复习队列"), QPixmap(g_picPath + "reviewlist_1.png"));
    new QIconViewItem(m_iconView, tr("历史队列"), QPixmap(g_picPath + "historylist_1.png"));
    new QIconViewItem(m_iconView, tr("生词学习"), QPixmap(g_picPath + "newwords_1.png"));
    m_iconView->setSelected(item, TRUE);
    m_iconView->setCurrentItem(item);
    m_layout = new QHBoxLayout(this, 0, 0);
    m_layout->addWidget(m_iconView);
    connect(m_iconView, SIGNAL(clicked(QIconViewItem *)), this, SLOT(slotSelectItem(QIconViewItem *)));
    connect(m_iconView, SIGNAL(returnPressed( QIconViewItem *)), this, SLOT(slotSelectItem(QIconViewItem *)));
    showMaximized();
    setFixedSize(320, 240);
}

void WMMainWidget::slotSelectItem(QIconViewItem *item)
{
    if (item == 0)
        return;
    QString text = item->text();
    if (tr("复习队列") == text) {
        WM_PRINT("复习队列!");
        if (GetReviewCount() == 0) {
            NMMessageDialog::information(0, QObject::tr("Review list is empty!"), 800, 192, 56);
        } else {
            g_WM_ptGlobalVar->mode = WM_LIST;
            WMReviewList w(this);
            w.setName("recite-wmreview");
            w.showMaximized();
            w.exec(FALSE);
        }
    } else if (tr("历史队列") == text) {
        WM_PRINT("历史队列!");
        if (GetHistoryCount() == 0) {
            NMMessageDialog::information(0, QObject::tr("History list is empty!"), 800, 192, 56);
        } else {
            g_WM_ptGlobalVar->mode = WM_LIST;
            WMHistoryList w(this);
            w.setName("recite-wmhistory");
            w.showMaximized();
            w.exec(FALSE);
        }
    } else if (tr("生词学习") == text) {
        unsigned short num = 0;
        WM_PRINT("生词库!");
        WBGetWordNum(WB_DICT_ENGLISH, &num);
        if (num == 0) {
            NMMessageDialog::information(0, QObject::tr("New word is empty!"), 800, 192, 56);
        } else {
            g_WM_ptGlobalVar->mode = WM_WORDLIB;
            WMWordRecite w(this);
            w.setName("recite-wmwordlib");
            w.showMaximized();
            w.exec(FALSE);
        }
    } else if (tr("背单词") == text) {
        WM_PRINT("背单词!");
        g_WM_ptGlobalVar->mode = WM_STUDY;
        WMWordRecite w(this);
        w.setName("recite-wmstudy");
        w.showMaximized();
        w.exec(FALSE);
    }
}

WMMainWidget::~WMMainWidget()
{
    delete m_iconView;
    m_iconView = 0;
}

bool WMMainWidget::eventFilter(QObject *o, QEvent *e)
{
    if (o == m_iconView && e->type() == QEvent::KeyPress && ((QKeyEvent *)e)->key() == Key_Escape) {
        close();
        return TRUE;
    }
    return NMQWidget::eventFilter(o, e);
}
