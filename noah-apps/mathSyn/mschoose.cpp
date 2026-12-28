#include "mschoose.h"
#include "msfontbutton.h"
#include "msglobal.h"
#include <qapplication.h>
#include <qlayout.h>
#include <iostream>

MSChoose::MSChoose(QWidget *parent, const char *name)
    : NMQDialog(parent, name)
{
    SetCustomButtons(1);
    setBackgroundPixmap(getLocalImg("background"));
    if (parent)
        setFont(parent->font());
    m_pFirstBtn = new MSFontButton("", "ErrTypebd", this);
    m_pLastBtn = new MSFontButton("", "ErrTypebd", this);
    m_pFirstBtn->setFixedSize(256, 46);
    m_pLastBtn->setFixedSize(m_pFirstBtn->size());
    connect(m_pFirstBtn, SIGNAL(clicked()), this, SLOT(m_pFirstBtnClicked()));
    connect(m_pLastBtn, SIGNAL(clicked()), this, SLOT(m_pLastBtnClicked()));
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_pFirstBtn);
    layout->addWidget(m_pLastBtn);
}

MSChoose::~MSChoose()
{
}

void MSChoose::m_pFirstBtnClicked()
{
    BtnIndex(0);
}

void MSChoose::m_pLastBtnClicked()
{
    BtnIndex(1);
}

QImage MSChoose::GetButtonImage(WindowDecorationInterface::Button button, int state) const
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

void MSChoose::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == 4) {
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
    }
}

QString MSChoose::GetButtonTip(WindowDecorationInterface::Button button)
{
    if (button == 4)
        return tr("声音模式");
    return NMTitleButtonsInterface::GetButtonTip(button);
}
