#include "msportbylabel.h"
#include "msheadlabel.h"
#include "nk2pushbutton.h"
#include "msfavorites.h"
#include "mscollectsubjectlist.h"
#include "mshelpmsgbox.h"
#include "msglobal.h"
#include "mathsyncdriver.h"
#include "msuserinfodoc.h"
#include <qtextview.h>
#include <qapplication.h>
#include <qlayout.h>
#include <qpainter.h>
#include <iostream>

void MyButton::drawContents(QPainter *p)
{
    if (p) {
        QSize sz = size();
        if (parentWidget()) {
            QPixmap pm(sz);
            pm.fill(parentWidget(), x(), y());
            p->drawPixmap(QPoint(0, 0), pm);
        }
        p->setRasterOp(OrROP);
        p->drawPixmap(0, 0, m_background);
    }
}

MSPortByLabel::MSPortByLabel(QWidget *parent, const char *name)
    : NMQDialog(parent, name)
{
    m_pFavorites = 0;
    setBackgroundPixmap(getLocalImg("background"));
    qApp->installEventFilter(this);
    SetCustomButtons(2);
    if (parent)
        setFont(parent->font());
    if (!name)
        setName("MSPortByLabel");
    m_pForgottenBtn = new MyButton(this, "m_pForgottenBtn");
    m_pDifficultBtn = new MyButton(this, "m_pDifficultBtn");
    m_pInadvertenceBtn = new MyButton(this, "m_pInadvertenceBtn");
    m_pClassicaBtn = new MyButton(this, "m_pClassicaBtn");
    m_pIllConsideredBtn = new MyButton(this, "m_pIllConsideredBtn");
    m_pOtherBtn = new MyButton(this, "m_pOtherBtn");
    QHBoxLayout *layout1 = new QHBoxLayout;
    layout1->addSpacing(5);
    layout1->addWidget(m_pForgottenBtn);
    layout1->addSpacing(10);
    layout1->addWidget(m_pDifficultBtn);
    layout1->addSpacing(5);
    QHBoxLayout *layout2 = new QHBoxLayout;
    layout2->addSpacing(5);
    layout2->addWidget(m_pInadvertenceBtn);
    layout2->addSpacing(10);
    layout2->addWidget(m_pClassicaBtn);
    layout2->addSpacing(5);
    QHBoxLayout *layout3 = new QHBoxLayout;
    layout3->addSpacing(5);
    layout3->addWidget(m_pIllConsideredBtn);
    layout3->addSpacing(10);
    layout3->addWidget(m_pOtherBtn);
    layout3->addSpacing(5);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addSpacing(20);
    layout->addLayout(layout1);
    layout->addSpacing(20);
    layout->addLayout(layout2);
    layout->addSpacing(20);
    layout->addLayout(layout3);
    layout->addStretch();
    languageChange();
    connectSlots();
    init();
}

void MSPortByLabel::m_pForgottenBtnClicked()
{
    MSCollectSubjectList::s_iErrorType = 1;
    errorReasonClick();
}

void MSPortByLabel::m_pDifficultBtnClicked()
{
    MSCollectSubjectList::s_iErrorType = 2;
    errorReasonClick();
}

void MSPortByLabel::m_pInadvertenceBtnClicked()
{
    MSCollectSubjectList::s_iErrorType = 3;
    errorReasonClick();
}

void MSPortByLabel::m_pClassicaBtnClicked()
{
    MSCollectSubjectList::s_iErrorType = 4;
    errorReasonClick();
}

void MSPortByLabel::m_pIllConsideredBtnClicked()
{
    MSCollectSubjectList::s_iErrorType = 5;
    errorReasonClick();
}

void MSPortByLabel::init()
{
    if (!m_pFavorites)
        m_pFavorites = new MSFavorites;
    if ( !m_pFavorites->ReadDataFromFile() ) {
        m_pForgottenBtn->m_pReasonBtn->setEnabled(false);
        m_pDifficultBtn->m_pReasonBtn->setEnabled(false);
        m_pInadvertenceBtn->m_pReasonBtn->setEnabled(false);
        m_pClassicaBtn->m_pReasonBtn->setEnabled(false);
        m_pIllConsideredBtn->m_pReasonBtn->setEnabled(false);
        m_pOtherBtn->m_pReasonBtn->setEnabled(false);
        return;
    }
    if ( m_pFavorites->m_items.count() == 0 ) {
        m_pForgottenBtn->m_pReasonBtn->setEnabled(false);
        m_pDifficultBtn->m_pReasonBtn->setEnabled(false);
        m_pInadvertenceBtn->m_pReasonBtn->setEnabled(false);
        m_pClassicaBtn->m_pReasonBtn->setEnabled(false);
        m_pIllConsideredBtn->m_pReasonBtn->setEnabled(false);
        m_pOtherBtn->m_pReasonBtn->setEnabled(false);
        return;
    }
    for (int i = 1; i < 7; i++) {
        m_pFavorites->getValidSubList(i);
        int count = MSFavorites::accordCount;
        switch (i) {
        case 0:
            break;
        case 1:
            if (count <= 0) {
                m_pForgottenBtn->m_pReasonBtn->setText(tr("知识遗忘"));
                m_pForgottenBtn->m_pReasonBtn->setEnabled(false);
            } else {
                m_pForgottenBtn->m_pReasonBtn->setText(tr("知识遗忘\t\t" + QString::number(count)));
            }
            break;
        case 2:
            if (count <= 0) {
                m_pDifficultBtn->m_pReasonBtn->setText(tr("疑难待解"));
                m_pDifficultBtn->m_pReasonBtn->setEnabled(false);
            } else {
                m_pDifficultBtn->m_pReasonBtn->setText(tr("疑难待解\t\t") + QString::number(count));
                update();
            }
            break;
        case 3:
            if (count <= 0) {
                m_pInadvertenceBtn->m_pReasonBtn->setText(tr("粗心大意"));
                m_pInadvertenceBtn->m_pReasonBtn->setEnabled(false);
            } else {
                m_pInadvertenceBtn->m_pReasonBtn->setText(tr("粗心大意\t\t" + QString::number(count)));
            }
            break;
        case 4:
            if (count <= 0) {
                m_pClassicaBtn->m_pReasonBtn->setText(tr("经典好题"));
                m_pClassicaBtn->m_pReasonBtn->setEnabled(false);
            } else {
                m_pClassicaBtn->m_pReasonBtn->setText(tr("经典好题\t\t" + QString::number(count)));
            }
            break;
        case 5:
            if (count <= 0) {
                m_pIllConsideredBtn->m_pReasonBtn->setText(tr("考虑不周"));
                m_pIllConsideredBtn->m_pReasonBtn->setEnabled(false);
            } else {
                m_pIllConsideredBtn->m_pReasonBtn->setText(tr("考虑不周\t\t" + QString::number(count)));
            }
            break;
        case 6:
            if (count <= 0) {
                m_pOtherBtn->m_pReasonBtn->setText(tr("其它原因"));
                m_pOtherBtn->m_pReasonBtn->setEnabled(false);
            } else {
                m_pOtherBtn->m_pReasonBtn->setText(tr("其它原因\t\t" + QString::number(count)));
            }
            break;
        }
    }
}

MyButton::~MyButton()
{
}

void MSPortByLabel::m_pForgottenHelpBtnClicked()
{
    MSHelpMsgBox *dlg = new MSHelpMsgBox(this);
    dlg->setPromptContent(1);
    dlg->m_pView->setText(dlg->m_strText);
    dlg->exec(true);
    delete dlg;
}

void MSPortByLabel::errorReasonClick()
{
    if (!m_pFavorites)
        m_pFavorites = new MSFavorites;
    m_pFavorites->getValidSubList(MSCollectSubjectList::s_iErrorType);
    MSCollectSubjectList *dlg = new MSCollectSubjectList(this);
    connect(dlg, SIGNAL(usableFalse()), this, SLOT(setBtnIsUsable()));
    dlg->getListSubNum(m_pFavorites, MSFavorites::accordCount);
    dlg->setListContent(1);
    dlg->exec(true);
    if (dlg)
        delete dlg;
    init();
}

QImage MSPortByLabel::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    QString name = "";
    if (button == 4) {
        name = getImageNameForSounder(down);
    } else if (button == 5) {
        if (down)
            name = "byChapter_clk";
        else
            name = "byChapter";
    }
    return getLocalImg(name).convertToImage();
}

void MSPortByLabel::languageChange()
{
    setCaption(tr("我的收藏"));
    m_pForgottenBtn->m_pReasonBtn->setText(tr("知识遗忘"));
    m_pDifficultBtn->m_pReasonBtn->setText(tr("疑难待解"));
    m_pInadvertenceBtn->m_pReasonBtn->setText(tr("粗心大意"));
    m_pClassicaBtn->m_pReasonBtn->setText(tr("经典好题"));
    m_pIllConsideredBtn->m_pReasonBtn->setText(tr("考虑不周"));
    m_pOtherBtn->m_pReasonBtn->setText(tr("其它原因"));
}

void MSPortByLabel::m_pOtherBtnClicked()
{
    MSCollectSubjectList::s_iErrorType = 6;
    errorReasonClick();
}

MSPortByLabel::~MSPortByLabel()
{
    if (m_pFavorites) {
        delete m_pFavorites;
        m_pFavorites = 0;
    }
}

QString MSPortByLabel::GetButtonTip(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        return tr("按年级排序");
    case 4:
        return tr("声音模式");
    default:
        return NMTitleButtonsInterface::GetButtonTip(button);
    }
}

MyButton::MyButton(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f)
{
    setBackgroundColor(white);
    m_background = getLocalImg("myBtnBackGround");
    QPixmap normal = getLocalImg("prompt");
    QPixmap click = getLocalImg("prompt_clk");
    m_pHelpBtn = new NK2PushButton(normal, click, click, this, "m_pHelpBtn");
    m_pHelpBtn->setFixedSize(normal.size());
    m_pHelpBtn->setBackgroundColor(white);
    m_pReasonBtn = new MSLabel(this, "m_pReasonBtn");
    m_pReasonBtn->setBackgroundColor(white);
    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addSpacing(10);
    btnLayout->addWidget(m_pReasonBtn);
    btnLayout->addStretch();
    btnLayout->addWidget(m_pHelpBtn);
    btnLayout->addSpacing(10);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addSpacing(5);
    layout->addLayout(btnLayout);
    layout->addSpacing(5);
    setFixedSize(m_background.width(), m_background.height());
}

void MSPortByLabel::m_pDifficultHelpBtnClicked()
{
    MSHelpMsgBox *dlg = new MSHelpMsgBox(this);
    dlg->setPromptContent(2);
    dlg->m_pView->setText(dlg->m_strText);
    dlg->exec(true);
    delete dlg;
}

int MSPortByLabel::GetButtonWidth(WindowDecorationInterface::Button button)
{
    if (button == 5)
        return 75;
    return NMTitleButtonsInterface::GetButtonWidth(button);
}

void MSPortByLabel::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        QApplication::postEvent(this, new QCloseEvent);
        break;
    case 4:
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
        break;
    }
}

void MSPortByLabel::setBtnIsUsable()
{
    init();
}

void MSPortByLabel::m_pInadvertenceHelpBtnClicked()
{
    MSHelpMsgBox *dlg = new MSHelpMsgBox(this);
    dlg->setPromptContent(3);
    dlg->m_pView->setText(dlg->m_strText);
    dlg->exec(true);
    delete dlg;
}

void MSPortByLabel::m_pClassicaHelpBtnClicked()
{
    MSHelpMsgBox *dlg = new MSHelpMsgBox(this);
    dlg->setPromptContent(4);
    dlg->m_pView->setText(dlg->m_strText);
    dlg->exec(true);
    delete dlg;
}

void MSPortByLabel::m_pIllConsideredHelpBtnClicked()
{
    MSHelpMsgBox *dlg = new MSHelpMsgBox(this);
    dlg->setPromptContent(5);
    dlg->m_pView->setText(dlg->m_strText);
    dlg->exec(true);
    delete dlg;
}

void MSPortByLabel::connectSlots()
{
    connect(m_pForgottenBtn->m_pReasonBtn, SIGNAL(clicked()), this, SLOT(m_pForgottenBtnClicked()));
    connect(m_pDifficultBtn->m_pReasonBtn, SIGNAL(clicked()), this, SLOT(m_pDifficultBtnClicked()));
    connect(m_pInadvertenceBtn->m_pReasonBtn, SIGNAL(clicked()), this, SLOT(m_pInadvertenceBtnClicked()));
    connect(m_pClassicaBtn->m_pReasonBtn, SIGNAL(clicked()), this, SLOT(m_pClassicaBtnClicked()));
    connect(m_pIllConsideredBtn->m_pReasonBtn, SIGNAL(clicked()), this, SLOT(m_pIllConsideredBtnClicked()));
    connect(m_pOtherBtn->m_pReasonBtn, SIGNAL(clicked()), this, SLOT(m_pOtherBtnClicked()));
    connect(m_pForgottenBtn->m_pHelpBtn, SIGNAL(clicked()), this, SLOT(m_pForgottenHelpBtnClicked()));
    connect(m_pDifficultBtn->m_pHelpBtn, SIGNAL(clicked()), this, SLOT(m_pDifficultHelpBtnClicked()));
    connect(m_pInadvertenceBtn->m_pHelpBtn, SIGNAL(clicked()), this, SLOT(m_pInadvertenceHelpBtnClicked()));
    connect(m_pClassicaBtn->m_pHelpBtn, SIGNAL(clicked()), this, SLOT(m_pClassicaHelpBtnClicked()));
    connect(m_pIllConsideredBtn->m_pHelpBtn, SIGNAL(clicked()), this, SLOT(m_pIllConsideredHelpBtnClicked()));
    connect(m_pOtherBtn->m_pHelpBtn, SIGNAL(clicked()), this, SLOT(m_pOtherHelpBtnClicked()));
}

void MSPortByLabel::m_pOtherHelpBtnClicked()
{
    MSHelpMsgBox *dlg = new MSHelpMsgBox(this);
    dlg->setPromptContent(6);
    dlg->m_pView->setText(dlg->m_strText);
    dlg->exec(true);
    delete dlg;
}
