/*
 * zjgsselectjzsx.cpp: ZJGSSelectJzsx (see zjgsselectjzsx.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <stdio.h>
#include <qlabel.h>
#include <qpixmap.h>
#include <qcombobox.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include "zjgsglobal.h"
#include "zjgsmainwidget.h"
#include "zjgsselectjzsx.h"

ZJGSSelectJzsx::ZJGSSelectJzsx(int background, int count, int groups, QWidget *parent, const char *name)
    : NMQWidget(parent, name, WType_TopLevel | WStyle_Dialog)
{
    NOAH_VIEW_SCALED(this)
    setCaption(QTextCodec::codecForName("gb2312")->toUnicode("造句高手"));
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_Minimize);
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
    m_background = background;
    m_count = count;
    m_groups = groups;
    m_pSentenceInfo = 0;
    m_pInfoLable = 0;
    m_pGroup = 0;
    m_pLableGroup = 0;
    m_pOk = 0;
    m_pCancel = 0;
    QPixmap pixmap(so_qembed_findData("gr_view_bk.png"));
    setBackgroundPixmap(pixmap);
    createWidget();
    SetCustomButtons(1);
}

ZJGSSelectJzsx::~ZJGSSelectJzsx()
{
    if (m_pSentenceInfo)
        delete m_pSentenceInfo;
    if (m_pInfoLable)
        delete m_pInfoLable;
    if (m_pGroup)
        delete m_pGroup;
    if (m_pLableGroup)
        delete m_pLableGroup;
    if (m_pOk)
        delete m_pOk;
    if (m_pCancel)
        delete m_pCancel;
}

void ZJGSSelectJzsx::createWidget()
{
    m_pSentenceInfo = new QLabel(tr("句库信息 ："), this);
    if (!m_pSentenceInfo) {
        printf("m_pSentenceInfo construct Failed!~~\n");
        return;
    }
    m_pSentenceInfo->setGeometry(40, 20, 80, 20);
    m_pSentenceInfo->setBackgroundOrigin(ParentOrigin);
    m_pSentenceInfo->setBackgroundPixmap(*backgroundPixmap());

    m_pInfoLable = new QLabel(this);
    if (!m_pInfoLable) {
        printf("m_pInfoLable construct Failed!~~\n");
        return;
    }
    m_pInfoLable->setGeometry(40, 45, 120, 20);
    m_pInfoLable->setBackgroundOrigin(ParentOrigin);
    m_pInfoLable->setBackgroundPixmap(*backgroundPixmap());
    m_pInfoLable->setText(tr("共%1句 共%2组").arg(m_count).arg(m_groups));

    m_pLableGroup = new QLabel(tr("组    别"), this);
    if (!m_pLableGroup) {
        printf("m_pLableGroup construct Failed!~~\n");
        return;
    }
    m_pLableGroup->setGeometry(40, 88, 80, 20);
    m_pLableGroup->setBackgroundOrigin(ParentOrigin);
    m_pLableGroup->setBackgroundPixmap(*backgroundPixmap());

    m_pGroup = new QComboBox(FALSE, this);
    if (!m_pGroup) {
        printf("m_pGroup construct Failed!~~\n");
        return;
    }
    m_pGroup->setGeometry(130, 88, 150, 24);
    m_pGroup->setFocusPolicy(QWidget::StrongFocus);
    m_pGroup->setInsertionPolicy(QComboBox::AtCurrent);
    for (int i = 0; i < m_groups; i++)
        m_pGroup->insertItem(tr("第%1组").arg(i + 1));

    m_pOk = new QPushButton(tr("确定"), this);
    if (!m_pOk) {
        printf("m_pOk construct Failed!~~\n");
        return;
    }
    connect(m_pOk, SIGNAL(clicked()), this, SLOT(OkClick()));
    m_pOk->setGeometry(104, 150, 48, 24);
    m_pOk->setBackgroundOrigin(ParentOrigin);
    m_pOk->setBackgroundPixmap(*backgroundPixmap());

    m_pCancel = new QPushButton(tr("返回"), this);
    if (!m_pCancel) {
        printf("m_pCancel construct Failed!~~\n");
        return;
    }
    connect(m_pCancel, SIGNAL(clicked()), this, SLOT(close()));
    m_pCancel->setGeometry(180, 150, 48, 24);
    m_pCancel->setBackgroundOrigin(ParentOrigin);
    m_pCancel->setBackgroundPixmap(*backgroundPixmap());
}

/* The window opened before is not freed (vendor). */
void ZJGSSelectJzsx::OkClick()
{
    int group = m_pGroup->currentItem();
#ifndef __mips__
    if (group < 0)
        return;         // vendor bug: no group (sentences without <br>) reads strTSentence[-1]
#endif
    m_pMain = new ZJGSMainWidget(m_background, group, m_groups, TRUE, this, "mainwindow");
    m_pMain->showMaximized();
}

void ZJGSSelectJzsx::paintEvent(QPaintEvent *e)
{
    setFixedSize(320, 222);
    QWidget::paintEvent(e);
}

void ZJGSSelectJzsx::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Return || e->key() == Key_Enter)
        OkClick();
    else if (e->key() == Key_Escape)
        close();
    else
        QWidget::keyPressEvent(e);
}
