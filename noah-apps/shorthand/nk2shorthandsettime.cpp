#include "nk2shorthandsettime.h"

#include <iostream>
#include <qlayout.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <qvbuttongroup.h>

void NK2ShortHandSetTime::DealEnterBtn()
{
    if (m_oldId != m_id) {
        if (m_id == 0)
            m_time = 500;
        else if (m_id == 2)
            m_time = 800;
        else
            m_time = 600;
    }
    accept();
}

NK2ShortHandSetTime::NK2ShortHandSetTime(int time, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    m_oldTime = time;
    setFont(QFont("times", 16));
    setCaption(tr("时间设定"));
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);
    setFixedSize(200, 84);
    initUI();
}

void NK2ShortHandSetTime::DealCancelBtn()
{
    reject();
}

NK2ShortHandSetTime::~NK2ShortHandSetTime()
{
    if (m_pBtnLayout)
        delete m_pBtnLayout;
    m_pBtnLayout = 0;
    if (m_pMainLayout)
        delete m_pMainLayout;
    m_pMainLayout = 0;
    if (m_pFastBtn)
        delete m_pFastBtn;
    m_pFastBtn = 0;
    if (m_pNormalBtn)
        delete m_pNormalBtn;
    m_pNormalBtn = 0;
    if (m_pSlowBtn)
        delete m_pSlowBtn;
    m_pSlowBtn = 0;
    if (m_pEnterBtn)
        delete m_pEnterBtn;
    m_pEnterBtn = 0;
    if (m_pCancelBtn)
        delete m_pCancelBtn;
    m_pCancelBtn = 0;
}

void NK2ShortHandSetTime::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    int key = e->key();
    if (key == Key_Escape)
        close();
    else if (key == Key_Return || key == Key_Enter)
        DealEnterBtn();
    else
        QDialog::keyPressEvent(e);
}

int NK2ShortHandSetTime::getIntervalTime() const
{
    return m_time;
}

void NK2ShortHandSetTime::setIntervalTime(int id)
{
    m_id = id;
}

void NK2ShortHandSetTime::setCheckedRadioBtn(int &time)
{
    if (time == 500) {
        m_pFastBtn->setChecked(TRUE);
        m_id = m_oldId = 0;
    } else if (time == 800) {
        m_pSlowBtn->setChecked(TRUE);
        m_id = m_oldId = 2;
    } else {
        m_pNormalBtn->setChecked(TRUE);
        m_id = m_oldId = 1;
    }
}

void NK2ShortHandSetTime::initUI()
{
    QVButtonGroup *group = new QVButtonGroup(tr("刷新时间"), this, "group");
    group->setBackgroundColor(backgroundColor());
    m_pFastBtn = new QRadioButton(tr("快速"), group, "fast radioBtn");
    m_pFastBtn->setBackgroundColor(backgroundColor());
    m_pFastBtn->setFont(QFont("times", 12, QFont::Bold));
    m_pFastBtn->setFocusPolicy(StrongFocus);
    m_pNormalBtn = new QRadioButton(tr("中等"), group, "Normal radioBtn");
    m_pNormalBtn->setFont(QFont("times", 12, QFont::Bold));
    m_pNormalBtn->setBackgroundColor(backgroundColor());
    m_pNormalBtn->setFocusPolicy(StrongFocus);
    m_pSlowBtn = new QRadioButton(tr("慢速"), group, "slow radioBtn");
    m_pSlowBtn->setFont(QFont("times", 12, QFont::Bold));
    m_pSlowBtn->setBackgroundColor(backgroundColor());
    m_pSlowBtn->setFocusPolicy(StrongFocus);
    m_time = m_oldTime;
    setCheckedRadioBtn(m_oldTime);
    group->setExclusive(TRUE);
    m_pEnterBtn = new QPushButton(tr("确定"), this);
    m_pEnterBtn->setFixedSize(53, 21);
    m_pCancelBtn = new QPushButton(tr("取消"), this);
    m_pCancelBtn->setFixedSize(53, 21);
    connect(m_pEnterBtn, SIGNAL( clicked() ), this, SLOT( DealEnterBtn() ));
    connect(m_pCancelBtn, SIGNAL( clicked() ), this, SLOT( DealCancelBtn() ));
    connect(group, SIGNAL( clicked(int) ), this, SLOT( setIntervalTime(int) ));
    m_pBtnLayout = new QVBoxLayout();
    m_pBtnLayout->addSpacing(10);
    m_pBtnLayout->addWidget(m_pEnterBtn);
    m_pBtnLayout->addSpacing(2);
    m_pBtnLayout->addWidget(m_pCancelBtn);
    m_pBtnLayout->addStretch();
    m_pMainLayout = new QHBoxLayout(this);
    m_pMainLayout->addStretch();
    m_pMainLayout->addWidget(group);
    m_pMainLayout->addSpacing(8);
    m_pMainLayout->addLayout(m_pBtnLayout);
    m_pMainLayout->addStretch();
}
