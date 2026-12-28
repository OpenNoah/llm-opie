#include "msuserlogin.h"
#include "msbutton.h"
#include "msglobal.h"
#include <qapplication.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpainter.h>
#include <qtextcodec.h>
#include <iostream>

MSUserLogin::MSUserLogin(QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, "MSUserLogin", true, f)
{
    if (parent)
        setFont(parent->font());
    setName("MSUserLogin");
    setCaption(QTextCodec::codecForName("GBK")->toUnicode("数学同步"));
    m_strName = "";
    SetCustomButtons(1);
    m_iSex = -1;
    initUI();
}

MSUserLogin::~MSUserLogin()
{
}

void MSUserLogin::initUI()
{
    setCaption(QTextCodec::codecForName("GBK")->toUnicode("用户注册"));
    setBackgroundMode(FixedPixmap);
    setBackgroundPixmap(getLocalImg("loginBackGround1"));
    QFont font("times", 16, QFont::Bold);
    m_pNameLabel = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("姓名"), this);
    m_pNameLabel->setBackgroundMode(FixedColor);
    m_pNameLabel->setBackgroundColor(white);
    m_pNameLabel->setFont(font);
    m_pNameLabel->show();
    m_pNameEdit = new QLineEdit(this);
    m_pNameEdit->setBackgroundMode(FixedColor);
    m_pNameEdit->setBackgroundColor(white);
    m_pNameEdit->setFont(font);
    m_pNameEdit->show();
    m_pNameEdit->setDefInputMethods(27, 1);
    m_pSexLabel = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("性别"), this);
    m_pSexLabel->setBackgroundMode(FixedColor);
    m_pSexLabel->setBackgroundColor(white);
    m_pSexLabel->setFont(font);
    m_pSexLabel->show();
    m_pWomanPic = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode(""), this);
    m_pWomanPic->setOwnerPixmap("F-L1-NL", 1);
    m_pWomanPic->setOwnerPixmap("selectedCircle", 2);
    m_pWomanPic->setPixmapState(1);
    m_pWomanPic->setBackgroundMode(FixedColor);
    m_pWomanPic->setBackgroundColor(white);
    m_pWomanPic->show();
    m_pManPic = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode(""), this);
    m_pManPic->setOwnerPixmap("M-L1-NL", 1);
    m_pManPic->setOwnerPixmap("selectedCircle", 2);
    m_pManPic->setPixmapState(1);
    m_pManPic->setBackgroundMode(FixedColor);
    m_pManPic->setBackgroundColor(white);
    m_pManPic->show();
    m_pOKBtn = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("下一步"), this);
    m_pOKBtn->show();
    connect(m_pNameEdit, SIGNAL(textChanged( const QString & )), this, SLOT(onNameTextChanged( const QString & )));
    connect(m_pWomanPic, SIGNAL(clicked()), this, SLOT(womanPicClicked()));
    connect(m_pManPic, SIGNAL(clicked()), this, SLOT(manPicClicked()));
    connect(m_pOKBtn, SIGNAL(clicked()), this, SLOT(loginInfoOKClicked()));
    m_pNameLabel->setGeometry(30, 25, 50, 30);
    m_pNameEdit->setGeometry(80, 25, 180, 30);
    m_pSexLabel->setGeometry(30, 100, 30, 30);
    m_pWomanPic->setGeometry(70, 60, 90, 105);
    m_pManPic->setGeometry(180, 60, 90, 105);
    m_pOKBtn->setGeometry(100, 170, 100, 25);
}

void MSUserLogin::loginInfoOKClicked()
{
    m_strName = m_pNameEdit->text();
    if (m_strName.length() == 0) {
        showMSG(this, tr("请输入姓名"), 0);
        return;
    }
    if (m_iSex != 0 && m_iSex != 1) {
        showMSG(this, tr("选择头像"), 0);
        return;
    }
    setUserInfo();
    accept();
}

void MSUserLogin::setUserInfo()
{
    setGlobalConfig("UserName", m_strName, "USERINFOMATION");
    setGlobalConfig("UserSex", m_iSex, "USERINFOMATION");
    setGlobalConfig("UserPhoto", "", "USERINFOMATION");
}

void MSUserLogin::closeEvent(QCloseEvent *)
{
    if (showMSG(this, tr("注册尚未完成,是否确定退出?"), 1, tr("确定"), tr("取消")) == 0)
        reject();
}

QImage MSUserLogin::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    QImage image("");
    if (button == 4)
        image = getLocalImgage(getImageNameForSounder(down));
    return image;
}

void PressLabel::paintEvent(QPaintEvent *e)
{
    QPainter *p = new QPainter(this);
    if (m_iState == 1) {
        p->drawPixmap(0, 0, getLocalImg(m_strPixmap[0]));
    } else if (m_iState == 2) {
        p->drawPixmap(0, 0, getLocalImg(m_strPixmap[0]));
        p->drawPixmap(0, 0, getLocalImg(m_strPixmap[1]));
    }
    if (p)
        delete p;
    QFrame::paintEvent(e);
}

void MSUserLogin::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        close();
        return;
    }
    QDialog::keyPressEvent(e);
}

PressLabel::PressLabel(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f)
{
    m_iState = 0;
    m_strPixmap[0] = "";
    m_strPixmap[1] = "";
}

PressLabel::PressLabel(const QString &text, QWidget *parent, const char *name, WFlags f)
    : QLabel(text, parent, name, f)
{
    m_iState = 0;
    m_strPixmap[0] = "";
    m_strPixmap[1] = "";
}

PressLabel::PressLabel(QWidget *buddy, const QString &text, QWidget *parent, const char *name, WFlags f)
    : QLabel(buddy, text, parent, name, f)
{
    m_iState = 0;
    m_strPixmap[0] = "";
    m_strPixmap[1] = "";
}

void MSUserLogin::onNameTextChanged(const QString &text)
{
    if (QTextCodec::codecForName("GBK")->fromUnicode(text).length() > 10)
        m_pNameEdit->setText(m_strName);
    else
        m_strName = text;
}

void MSUserLogin::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == 4) {
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
    }
}

QString MSUserLogin::GetButtonTip(WindowDecorationInterface::Button button)
{
    if (button == 4)
        return tr("声音模式");
    return NMTitleButtonsInterface::GetButtonTip(button);
}

bool PressLabel::setOwnerPixmap(QString name, int state)
{
    if (state == 1 || state == 2) {
        m_strPixmap[state - 1] = name;
        return true;
    }
    return false;
}

void MSUserLogin::womanPicClicked()
{
    m_iSex = 0;
    m_pManPic->setPixmapState(1);
    m_pWomanPic->setPixmapState(2);
}

void MSUserLogin::manPicClicked()
{
    m_iSex = 1;
    m_pManPic->setPixmapState(2);
    m_pWomanPic->setPixmapState(1);
}

void PressLabel::setPixmapState(int state)
{
    m_iState = state;
    repaint(true);
}

void PressLabel::mouseReleaseEvent(QMouseEvent *e)
{
    QWidget::mouseReleaseEvent(e);
    if (rect().contains(e->pos()))
        clicked();
}
