#include "msupgradedlg.h"
#include "msbutton.h"
#include "msglobal.h"
#include "msmovieplayer.h"
#include "msuserinfodoc.h"
#include <qapplication.h>
#include <qgroupbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpeapplication.h>
#include <iostream>

void MSUpGradeDlg::iniData(int score, int total)
{
    m_iLastStep = getLastStep(MSGlobal::CurGradeName, MSGlobal::CurPublisherName);
    m_iCurrStep = getCurrStep();
    QString name = QString::null;
    if (total != 0) {
        lblScore->setText(tr("参考得分: " + QString::number(score)));
        QPalette pal(lblScore->palette());
        pal.setColor(QColorGroup::Text, QColor(0x9e, 0x20, 0x0b));
        pal.setColor(QColorGroup::Foreground, QColor(0x9e, 0x20, 0x0b));
        lblScore->setPalette(pal);
    } else {
        lblScore->hide();
    }
    lblUser->setText(tr("用户名:") + getGlobalConfig("UserName", "USERINFOMATION"));
    lblHonor->setText(tr("荣誉勋章:" + QString::number(getHonorMedalOwned())));
    lblSpecial->setText(tr("特别勋章:" + QString::number(getSpecialMedalOwned())));
    lblErrSub->setText(tr("错题待攻克:" + QString::number(getErrSubCount())));
    lblStep->setText(tr("等级:" + getCurrStepString(m_iLastStep)));
    bool up = m_iCurrStep > m_iLastStep;
    QString file = getPlayInfo(score, total, up);
    if (up && getErrSubCount() == 0 && isUpgrade()) {
        lblPicture->hide();
        lblStep->setText(tr("等级:" + getCurrStepString(m_iCurrStep)));
        setLastStep(m_iCurrStep, MSGlobal::CurGradeName, MSGlobal::CurPublisherName);
        lblMovie->loadMovie((QPEApplication::qpeDir() += MSGlobal::PICSPATH) + file, -1);
        saveUsrInfoDoc();
        emit upgrade();
    } else {
        if (up && getErrSubCount() != 0 && isPrompt())
            setCaption(tr("提示"));
        else
            setCaption(tr("总结"));
        lblPicture->show();
        lblPicture->setBackgroundPixmap(getLocalImg("background"));
        lblPicture->setGeometry(-20, -60, 180, 240);
        lblPicture->setPixmap(getLocalImg(file));
    }
}

QString MSUpGradeDlg::getPlayInfo(int score, int total, bool up)
{
    QString name = QString::null;
    int sex = getIntConfig("UserSex", "USERINFOMATION");
    if (sex == 0)
        name += QString("F");
    else
        name += QString("M");
    if (up && getErrSubCount() == 0 && isUpgrade())
        m_iLastStep = m_iCurrStep;
    switch (m_iLastStep) {
    case 2:
        name += QString("-L2");
        break;
    case 3:
        name += QString("-L3");
        break;
    case 4:
        name += QString("-L4");
        break;
    case 5:
        name += QString("-L5");
        break;
    case 6:
        name += QString("-L6");
        break;
    default:
        name += QString("-L1");
        break;
    }
    if (up) {
        if (getErrSubCount() == 0 && isUpgrade() && m_iCurrStep > 1) {
            playSound("upgrade.mp3", 1);
            name += QString("-U.gif");
            return name;
        } else if (getErrSubCount() != 0 && isPrompt()) {
            playSound("pass_one_round.mp3", 1);
            name = "U-prompt";
            return name;
        }
    }
    if (!(score < total * 0.6)) {
        playSound("pass_one_round.mp3", 1);
        name += QString("-P");
    } else {
        playSound("fail_one_round.mp3", 1);
        name += QString("-F");
    }
    return name;
}

bool MSUpGradeDlg::isUpgrade()
{
    int all = getAllGradeHonorMedal(MSGlobal::CurGradeName, MSGlobal::CurPublisherName)
              + getAllGradeSpecialMedal(MSGlobal::CurGradeName, MSGlobal::CurPublisherName) * 2;
    double per = all / 6.0;
    int honorOwned = getHonorMedalOwned();
    int specialOwned = getSpecialMedalOwned();
    int owned = honorOwned + specialOwned * 2;
    for (int i = 1; i < 6; i++) {
        if (owned >= (int)(per * i + 0.5) && owned <= (int)(per * (i + 1) + 0.5))
            return true;
    }
    return false;
}

bool MSUpGradeDlg::isPrompt()
{
    double per = (getAllGradeHonorMedal(MSGlobal::CurGradeName, MSGlobal::CurPublisherName)
                  + getAllGradeSpecialMedal(MSGlobal::CurGradeName, MSGlobal::CurPublisherName) * 2) / 6.0;
#ifndef __mips__
    if (per == 0) // The vendor divides by it; the result is the greatest number there
        return true;
#endif
    int honorOwned = getHonorMedalOwned();
    int specialOwned = getSpecialMedalOwned();
    int step = (int)((honorOwned + specialOwned * 2) / per);
    return m_iLastStep <= step;
}

QImage MSUpGradeDlg::GetButtonImage(WindowDecorationInterface::Button button, int state) const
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

MSUpGradeDlg::MSUpGradeDlg(QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f)
{
    if (!name)
        setName("MSUpGradeDlg");
    if (parent)
        setFont(parent->font());
    SetCustomButtons(1);
    lblScore = new QLabel(this);
    lblUser = new QLabel(this);
    lblHonor = new QLabel(this);
    lblSpecial = new QLabel(this);
    lblErrSub = new QLabel(this);
    lblStep = new QLabel(this);
    stateLabel = new QGroupBox(this, "stateLabel");
    stateLabel->setFixedHeight(32);
    stateLabel->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    btnContinue = new MSButton(stateLabel, "btnContinue");
    btnContinue->setFixedSize(50, 25);
    btnContinue->setText(tr("继续"));
    lblMovie = new MSMoviePlayer(this, "lblMovie");
    lblMovie->setFixedSize(QSize(160, 185));
    lblMovie->setScaledContents(true);
    lblMovie->setBackgroundPixmap(getLocalImg("background"));
    lblPicture = new QLabel(lblMovie);
    QVBoxLayout *left = new QVBoxLayout;
    left->addSpacing(15);
    left->addWidget(lblScore);
    left->addWidget(lblUser);
    left->addWidget(lblHonor);
    left->addWidget(lblSpecial);
    left->addWidget(lblErrSub);
    left->addWidget(lblStep);
    left->addSpacing(10);
    QHBoxLayout *top = new QHBoxLayout;
    top->addSpacing(20);
    top->addLayout(left);
    top->addWidget(lblMovie);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(top);
    layout->addWidget(stateLabel);
    btnContinue->move(260, 3);
    setBackgroundPixmap(getLocalImg("background"));
    lblScore->setBackgroundPixmap(getLocalImg("background"));
    lblUser->setBackgroundPixmap(getLocalImg("background"));
    lblHonor->setBackgroundPixmap(getLocalImg("background"));
    lblSpecial->setBackgroundPixmap(getLocalImg("background"));
    lblErrSub->setBackgroundPixmap(getLocalImg("background"));
    lblStep->setBackgroundPixmap(getLocalImg("background"));
    connect(btnContinue, SIGNAL(clicked()), this, SLOT(accept()));
    m_iCurrStep = 1;
    languageChange();
}

void MSUpGradeDlg::languageChange()
{
    setCaption(tr("升级"));
}

MSUpGradeDlg::~MSUpGradeDlg()
{
}

void MSUpGradeDlg::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == 4) {
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
    }
}

QString MSUpGradeDlg::GetButtonTip(WindowDecorationInterface::Button button)
{
    if (button == 4)
        return tr("声音模式");
    return NMTitleButtonsInterface::GetButtonTip(button);
}
