#include "msmenuforfun.h"
#include "msbutton.h"
#include "msglobal.h"
#include "nk2pushbutton.h"
#include <qapplication.h>
#include <qscrollview.h>
#include <iostream>

void MSMenuForFun::onButtonClicked()
{
    m_iSelected = m_buttons.find((MSFontButton *)sender());
    emit ButtonClicked(m_iSelected);
}

MSMenuForFun::MSMenuForFun(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    m_iGuide = -1;
    SetCustomButtons(1);
    m_iTop = 50;
    m_iSpacing = 5;
    m_iBtnWidth = 280;
    m_iBtnHeight = 38;
    m_iSelected = -1;
    m_pView = new QScrollView(this);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->viewport()->setBackgroundPixmap(getLocalImg("background"));
    m_pBox = new QWidget(m_pView->viewport());
    m_pView->addChild(m_pBox);
    getLocalImg("background");
    m_pBox->setBackgroundPixmap(getLocalImg("background"));
    QPixmap pm = getLocalImg("guideBackGround");
    m_pGuideBtn = new NK2PushButton(pm, pm, pm, m_pBox);
    m_pGuideBtn->setFixedSize(pm.width(), pm.height());
    m_pGuideBtn->move((MSGlobal::ScreenWidth - pm.width()) / 2, 5);
    m_pGuideBtn->setButtonText(tr("使用指南"));
    m_pManageBtn = new MSButton(m_pBox);
    m_pManageBtn->setFixedSize(100, 21);
    m_pManageBtn->setText(tr("查看与管理"));
    m_pManageBtn->hide();
}

MSMenuForFun::~MSMenuForFun()
{
}

int MSMenuForFun::AddItem(QString text)
{
    MSFontButton *button = new MSFontButton(text, "ErrTypebd", m_pBox);
    m_buttons.append(button);
    int height = m_buttons.count() * (m_iSpacing + m_iBtnHeight);
    QPixmap pm = getLocalImg("ErrTypebd");
    button->setFixedSize(pm.width(), pm.height());
    button->move((width() - button->width()) / 2, height + m_iTop - m_iBtnHeight);
    m_pView->setFixedSize(width(), this->height());
    m_pView->resizeContents(m_pView->contentsWidth(), height + m_iTop + m_iSpacing);
    button->show();
    m_pBox->setFixedSize(m_pView->viewport()->width(), height + m_iTop + m_iSpacing);
    connect(button, SIGNAL(clicked()), this, SLOT(onButtonClicked()));
    return m_buttons.count() - 1;
}

void MSMenuForFun::ExecGuideCMD()
{
    if (m_iGuide != -1)
        MS_StudyGuidancePlayer(m_iGuide, m_strGuide);
}

QImage MSMenuForFun::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    QString name = "";
    if (button == 4) {
        name = getImageNameForSounder(down);
    }
    return getLocalImg(name).convertToImage();
}

void MSMenuForFun::insertViewAndManageBtn()
{
    int height = m_pBox->height();
    m_pBox->setFixedHeight(height + m_pManageBtn->height() + m_iSpacing);
    m_pManageBtn->move(m_pBox->width() - m_pManageBtn->width() - 35, height + m_iSpacing - 2);
    m_pManageBtn->show();
}

void MSMenuForFun::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == 4) {
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
    }
}

void MSMenuForFun::setGuideMedia(int type, QString name)
{
    m_iGuide = type;
    m_strGuide = name;
    connect(m_pGuideBtn, SIGNAL(clicked()), this, SLOT(ExecGuideCMD()));
}

QString MSMenuForFun::GetButtonTip(WindowDecorationInterface::Button button)
{
    if (button == 4)
        return tr("声音模式");
    return NMTitleButtonsInterface::GetButtonTip(button);
}
