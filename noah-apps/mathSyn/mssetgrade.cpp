#include "mssetgrade.h"
#include "msbutton.h"
#include <qscrollview.h>
#include <qlayout.h>
#include <qfont.h>

MSSetGrade::MSSetGrade(QWidget *parent, const char *name)
    : NMQDialog(parent, name)
{
    setMaximumSize(QSize(320, 240));
    setFont(QFont("times", 12));
    m_iBtnHeight = 0;
    m_pView = new QScrollView(this, "mainView");
    m_pView->setMaximumSize(320, 240);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setVScrollBarMode(QScrollView::Auto);
    m_pGrade7upBtn = new MSButton(m_pView->viewport(), "grade7upBtn");
    m_pGrade7downBtn = new MSButton(m_pView->viewport(), "grade7downBtn");
    m_pGrade8upBtn = new MSButton(m_pView->viewport(), "grade8upBtn");
    m_pGrade8downBtn = new MSButton(m_pView->viewport(), "grade8downBtn");
    m_pGrade9upBtn = new MSButton(m_pView->viewport(), "grade9upBtn");
    m_pGrade9downBtn = new MSButton(m_pView->viewport(), "grade9downBtn");
    m_iBtnHeight = m_pGrade7upBtn->height();
    m_pGrade7upBtn->move(50, 12);
    m_pGrade7downBtn->move(50, m_iBtnHeight + 24);
    m_pGrade8upBtn->move(50, m_iBtnHeight * 2 + 36);
    m_pGrade8downBtn->move(50, m_iBtnHeight * 3 + 48);
    m_pGrade9upBtn->move(50, m_iBtnHeight * 4 + 60);
    m_pGrade9downBtn->move(50, m_iBtnHeight * 5 + 72);
    m_pGrade7upBtn->setFixedWidth(200);
    m_pGrade7downBtn->setFixedWidth(200);
    m_pGrade8upBtn->setFixedWidth(200);
    m_pGrade8downBtn->setFixedWidth(200);
    m_pGrade9upBtn->setFixedWidth(200);
    m_pGrade9downBtn->setFixedWidth(200);
    m_pView->resizeContents(320, m_iBtnHeight * 6 + 84);
    m_pView->viewport()->setBackgroundColor(white);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_pView);
    languageChange();
    connectSlots();
}

MSSetGrade::~MSSetGrade()
{
}

void MSSetGrade::languageChange()
{
    setCaption(tr("数学同步"));
    m_pGrade7upBtn->setText(tr("数学七年级上"));
    m_pGrade7downBtn->setText(tr("数学七年级下"));
    m_pGrade8upBtn->setText(tr("数学八年级上"));
    m_pGrade8downBtn->setText(tr("数学八年级下"));
    m_pGrade9upBtn->setText(tr("数学九年级上"));
    m_pGrade9downBtn->setText(tr("数学九年级下"));
}

void MSSetGrade::connectSlots()
{
    connect(m_pGrade7upBtn, SIGNAL(clicked()), this, SLOT(grade7upBtnClicked()));
    connect(m_pGrade7downBtn, SIGNAL(clicked()), this, SLOT(grade7downBtnClicked()));
    connect(m_pGrade8upBtn, SIGNAL(clicked()), this, SLOT(grade8upBtnClicked()));
    connect(m_pGrade8downBtn, SIGNAL(clicked()), this, SLOT(grade8downBtnClicked()));
    connect(m_pGrade9upBtn, SIGNAL(clicked()), this, SLOT(grade9upBtnClicked()));
    connect(m_pGrade9downBtn, SIGNAL(clicked()), this, SLOT(grade9downBtnClicked()));
}

void MSSetGrade::grade7upBtnClicked()
{
    close();
}

void MSSetGrade::grade7downBtnClicked()
{
    close();
}

void MSSetGrade::grade8upBtnClicked()
{
    close();
}

void MSSetGrade::grade8downBtnClicked()
{
    close();
}

void MSSetGrade::grade9upBtnClicked()
{
    close();
}

void MSSetGrade::grade9downBtnClicked()
{
    close();
}
