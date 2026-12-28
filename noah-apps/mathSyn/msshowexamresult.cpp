#include "msshowexamresult.h"
#include "msbutton.h"
#include "msglobal.h"
#include "msmovieplayer.h"
#include "msuserinfodoc.h"
#include <qapplication.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpeapplication.h>
#include <qtextcodec.h>
#include <iostream>

MSShowExamResult::MSShowExamResult(int score, bool upgrade, QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, name, f)
{
    if (parent)
        setFont(parent->font());
    m_bUpgrade = upgrade;
    m_iScore = score;
    initUI();
    if (score > 60)
        playSound("pass_one_round.mp3", 1);
    else
        playSound("fail_one_round.mp3", 1);
}

void MSShowExamResult::initUI()
{
    QString name = MSGlobal::getCurrGrade();
    if (getGlobalConfig("UserSex", "USERINFOMATION") == QString("0"))
        name = name + "-F";
    else
        name = name + "-M";
    int curr = getCurrStep();
    name = name + "-L" + QString::number(curr + 1);
    if (m_bUpgrade)
        name = name + "-U.gif";
    else if (m_iScore >= 60)
        name = name + "-P";
    else
        name = name + "-F";
    setFixedSize(320, 240);
    setBackgroundPixmap(getLocalImg("background"));
    QLabel *picture = new QLabel(this);
    picture->setBackgroundPixmap(getLocalImg("background"));
    m_pScore = new QLabel(this);
    m_pUser = new QLabel(this);
    m_pHonor = new QLabel(this);
    m_pSpecial = new QLabel(this);
    m_pErrSub = new QLabel(this);
    m_pStep = new QLabel(this);
    m_pMovie = new MSMoviePlayer(picture);
    MSButton *button = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("继续"), this);
    QString user = getGlobalConfig("UserName", "USERINFOMATION");
    int step = getLastStep(MSGlobal::CurGradeName, MSGlobal::CurPublisherName);
    int honor = getHonorMedalOwned();
    int special = getSpecialMedalOwned();
    int errSub = getErrSubCount();
    m_pScore->setText(QTextCodec::codecForName("GBK")->toUnicode("参考得分:  " + QString::number(m_iScore)));
    m_pScore->setBackgroundMode(FixedPixmap);
    m_pScore->setBackgroundPixmap(getLocalImg("background"));
    m_pUser->setText(QTextCodec::codecForName("GBK")->toUnicode("用户名:    ") + user);
    m_pUser->setBackgroundMode(FixedPixmap);
    m_pUser->setBackgroundPixmap(getLocalImg("background"));
    m_pHonor->setText(QTextCodec::codecForName("GBK")->toUnicode("荣誉勋章:  " + QString::number(honor)));
    m_pHonor->setBackgroundMode(FixedPixmap);
    m_pHonor->setBackgroundPixmap(getLocalImg("background"));
    m_pSpecial->setText(QTextCodec::codecForName("GBK")->toUnicode("特别勋章:  " + QString::number(special)));
    m_pSpecial->setBackgroundMode(FixedPixmap);
    m_pSpecial->setBackgroundPixmap(getLocalImg("background"));
    m_pErrSub->setText(QTextCodec::codecForName("GBK")->toUnicode("错题待攻克:" + QString::number(errSub)));
    m_pErrSub->setBackgroundMode(FixedPixmap);
    m_pErrSub->setBackgroundPixmap(getLocalImg("background"));
    m_pStep->setText(QTextCodec::codecForName("GBK")->toUnicode("等级:" + getCurrStepString(step)));
    m_pStep->setBackgroundMode(FixedPixmap);
    m_pStep->setBackgroundPixmap(getLocalImg("background"));
    connect(button, SIGNAL(clicked()), this, SLOT(accept()));
    QVBoxLayout *right = new QVBoxLayout;
    right->addSpacing(10);
    right->addWidget(m_pScore);
    right->addSpacing(5);
    right->addWidget(m_pUser);
    right->addWidget(m_pHonor);
    right->addWidget(m_pSpecial);
    right->addWidget(m_pErrSub);
    right->addWidget(m_pStep);
    right->addSpacing(70);
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->addSpacing(160);
    layout->addLayout(right);
    layout->addSpacing(30);
    m_pMovie->setGeometry(0, 100, 135, 143);
    button->setGeometry(160, 180, 70, 25);
    picture->setGeometry(10, -70, 200, 240);
    if (m_bUpgrade) {
        m_pMovie->loadImage((QPEApplication::qpeDir() += MSGlobal::PICSPATH) + name);
        m_pMovie->loadMovie((QPEApplication::qpeDir() += MSGlobal::PICSPATH) + name, 5);
    } else {
        picture->setPixmap(getLocalImg(name));
        m_pMovie->hide();
    }
}

QImage MSShowExamResult::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    if (button == 4)
        return getLocalImgage(getImageNameForSounder(down));
    return QImage("");
}

MSShowExamResult::~MSShowExamResult()
{
}

void MSShowExamResult::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == 4) {
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
    }
}

QString MSShowExamResult::GetButtonTip(WindowDecorationInterface::Button button)
{
    if (button == 4)
        return tr("声音模式");
    return NMTitleButtonsInterface::GetButtonTip(button);
}
