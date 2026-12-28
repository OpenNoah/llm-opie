#include <qfontmetrics.h>
#include <qlayout.h>
#include <qtextcodec.h>
#include "avtglobal.h"
#include "mainwnd.h"
#include "pkgselector.h"

MainWnd::MainWnd(QWidget *parent, const char *name)
    : NMQMainWindow(parent, name)
{
    initUI();
}

MainWnd::~MainWnd()
{
}

void MainWnd::initUI()
{
    setCaption(tr("视频学习"));
    QVBoxLayout *layout = new QVBoxLayout(this);
    m_iconView = new QIconView(this);
    layout->addWidget(m_iconView);
    initIconView();
    for (int i = 0; i < SUBJECTS; i++)
        new QIconViewItem(m_iconView, QTextCodec::codecForName("GBK")->toUnicode(GetSubjectName_CN(i)),
                          avtLoadPixmap("folder"));
}

void MainWnd::initIconView()
{
    setFocusProxy(m_iconView);
    m_iconView->setFrameStyle(QFrame::NoFrame);
    m_iconView->setShowToolTips(false);
    m_iconView->setUpdatesEnabled(true);
    m_iconView->setItemsMovable(false);
    m_iconView->setAutoArrange(true);
    m_iconView->setSelectionMode(QIconView::NoSelection);
    m_iconView->setMargin(0);
    m_iconView->setSpacing(8);
    m_iconView->setSorting(true);
    m_iconView->setWordWrapIconText(true);
    QFontMetrics fm(m_iconView->font());
    int w = fm.width(QTextCodec::codecForName("GBK")->toUnicode("国")) * 5;
    m_iconView->setMaxItemWidth(w);
    connect(m_iconView, SIGNAL(clicked(QIconViewItem *)), this, SLOT(procIconViewItemClicked(QIconViewItem *)));
    connect(m_iconView, SIGNAL(returnPressed(QIconViewItem *)), this, SLOT(procIconViewItemClicked(QIconViewItem *)));
}

void MainWnd::procIconViewItemClicked(QIconViewItem *item)
{
    int subject = m_iconView->index(item);
    PKGSelector selector(subject, this, "pkgselector");
    selector.exec();
}
