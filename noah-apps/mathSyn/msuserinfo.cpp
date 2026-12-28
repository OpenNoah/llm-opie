#include <qpe/noahfileops.h>
#include "msuserinfo.h"
#include "msbutton.h"
#include "msglobal.h"
#include "msuserinfodoc.h"
#include <qpe/config.h>
#include <qtextview.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qfile.h>
#include <qapplication.h>
#include <stdlib.h>
#include <iostream>

void MSUserInfo::deleteUser()
{
    if (showMSG(this, tr("删除账户将清空所有记录和个人信息,确定操作？"), 11, tr("确定"), tr("返回")) == 0) {
        deleteUserInfo();
        accept();
    }
}

void MSUserInfo::deleteUserInfo()
{
    Config cfg("mathsynconfig");
    cfg.removeEntry("UserName");
    cfg.removeEntry("UserSex");
    cfg.removeEntry("UserPhoto");
    cfg.removeEntry("CurrentResource");
    cfg.removeGroup("USERINFOMATION");
    if (QFile::exists(tr(QString(SETTINGS_PATH) + "~usr.xml")))
        QFile::remove(tr(QString(SETTINGS_PATH) + "~usr.xml"));
    if (QFile::exists(tr(QString(SETTINGS_PATH) + "favfile.xml")))
        QFile::remove(tr(QString(SETTINGS_PATH) + "favfile.xml"));
#ifdef NOAH_HOST_PORT
    const QStringList notes = noahFind(tr(getNotePath(false)), "*.png");
    for (uint i = 0; i < notes.count(); i++)
        noahRemove(notes[i]);
#else
    system("rm -f " + getNotePath(true) + "*" + ".png");
#endif
    iniNodes();
    QApplication::postEvent(this, new QCloseEvent);
}

MSUserInfo::MSUserInfo(QWidget *parent, const char *name)
    : NMQDialog(parent, name)
{
    qApp->installEventFilter(this);
    SetCustomButtons(1);
    setBackgroundPixmap(getLocalImg("background"));
    setFont(QFont("times", 16));
    if (!name)
        setName("MSUserInfo");
    m_pUserView = new QTextView(this, "m_pUserView");
    m_pUserView->setTextFormat(RichText);
    m_pUserView->setMinimumWidth(150);
    m_pHeadPics = new QLabel(this, "m_pHeadPics");
    m_pHeadImage = new QLabel(m_pHeadPics);
    m_pDeleteBtn = new MSButton(this, "deleteBtn");
    m_pDeleteBtn->setFixedSize(75, 30);
    connect(m_pDeleteBtn, SIGNAL(clicked()), this, SLOT(deleteUser()));
    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addStretch();
    btnLayout->addWidget(m_pDeleteBtn);
    btnLayout->addSpacing(10);
    QVBoxLayout *viewLayout = new QVBoxLayout;
    viewLayout->addWidget(m_pUserView);
    viewLayout->addLayout(btnLayout);
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setMargin(12);
    layout->addStretch();
    layout->addWidget(m_pHeadPics);
    layout->addSpacing(10);
    layout->addLayout(viewLayout);
    layout->addStretch();
    languageChange();
    init();
}

void MSUserInfo::init()
{
    QBrush brush(white, getLocalImg("background"));
    m_pUserView->setPaper(brush);
    m_pUserView->setFrameStyle(0);
    int step = getLastStep(MSGlobal::CurGradeName, MSGlobal::CurPublisherName);
    m_pUserView->setText(tr("<br/><br/>用户名：") + getGlobalConfig("UserName", "USERINFOMATION")
                         + tr("<br/>荣誉勋章：") + QString::number(getHonorMedalOwned())
                         + tr("<br/>特殊勋章：") + QString::number(getSpecialMedalOwned())
                         + tr("<br/>错题待攻克：") + QString::number(getErrSubCount())
                         + tr("<br/>等级：" + getCurrStepString(step)));
    m_pHeadPics->setFixedSize(125, 156);
    QString image = MSGlobal::getImageInfo(step);
    if (image.isNull()) {
        m_pHeadImage->hide();
        if (getIntConfig("UserSex", "USERINFOMATION") == 0)
            m_pHeadPics->setPixmap(getLocalImg("girl"));
        else
            m_pHeadPics->setPixmap(getLocalImg("boy"));
    } else {
        m_pHeadImage->show();
        m_pHeadImage->setGeometry(-22, -76, 180, 240);
        m_pHeadImage->setPixmap(getLocalImg(image));
    }
}

QImage MSUserInfo::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    int clk = 0;
    if (state & 1)
        clk = (state & 2) ? 1 : 0;
    QString name = "";
    switch (b) {
    case 4:
        name = getImageNameForSounder(clk);
        break;
    }
    return getLocalImg(name).convertToImage();
}

QPixmap MSUserInfo::getPixmap(QString name)
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += "/";
    path += MSGlobal::PICSPATH;
    path += name;
    return QPixmap(path);
}

void MSUserInfo::getUserInfo(QString &name, int &sex, QString &step, int &glory, int &special)
{
    name = getGlobalConfig("UserName", "USERINFOMATION");
    sex = getGlobalConfig("UserSex", "USERINFOMATION").toInt();
    step = getGlobalConfig("UserStep", "USERINFOMATION");
    glory = getGlobalConfig("GloryHonor", "USERINFOMATION").toInt();
    special = getGlobalConfig("SpecialHonor", "USERINFOMATION").toInt();
}

void MSUserInfo::languageChange()
{
    setCaption(tr("用户信息"));
    m_pDeleteBtn->setText(tr("删除账户"));
}

MSUserInfo::~MSUserInfo()
{
}

void MSUserInfo::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case 4:
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
        break;
    }
}

QString MSUserInfo::GetButtonTip(WindowDecorationInterface::Button b)
{
    if (b == 4)
        return tr("声音模式");
    return NMTitleButtonsInterface::GetButtonTip(b);
}

void MSUserInfo::resizeEvent(QResizeEvent *)
{
}
