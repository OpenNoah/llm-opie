#include "msfinaldlg.h"
#include "msbutton.h"
#include "msglobal.h"
#include <qapplication.h>
#include <qlabel.h>
#include <qtextview.h>
#include <iostream>

MSFinalDlg::MSFinalDlg(QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f)
{
    m_iResult = -1;
    if (!name)
        setName("MSFinalDlg");
    if (parent)
        setFont(parent->font());
    SetCustomButtons(1);
    iniUI();
    connect(btnWrong, SIGNAL(clicked()), this, SLOT(onBtn()));
    connect(btnPoints, SIGNAL(clicked()), this, SLOT(onBtn()));
    connect(btnMorePractice, SIGNAL(clicked()), this, SLOT(onBtn()));
}

void MSFinalDlg::iniUI()
{
    setBackgroundMode(FixedPixmap);
    setBackgroundPixmap(getLocalImg("loginBackGround1"));
    m_pTeacher = new QLabel(this);
    m_pTeacher->setBackgroundColor(white);
    m_pTeacher->setPixmap(getLocalImg("teacher"));
    m_pTeacher->setGeometry(18, 28, 107, 132);
    m_pText = new QTextView(this);
    m_pText->setLineWidth(1);
    m_pText->setMargin(2);
    m_pText->setTextFormat(RichText);
    m_pText->setFont(QFont("times", 16));
    m_pText->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pText->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pText->setGeometry(129, 22, 172, 140);
    QSize size(70, 25);
    btnWrong = new MSButton(this, "btnWrong");
    btnWrong->setFixedSize(size);
    btnWrong->move(40, 170);
    btnPoints = new MSButton(this, "btnPoints");
    btnPoints->setFixedSize(size);
    btnPoints->move(130, 170);
    btnMorePractice = new MSButton(this, "btnMorePractice");
    btnMorePractice->setFixedSize(size);
    btnMorePractice->move(220, 170);
    btnPoints->setText(tr("知识理解"));
    btnWrong->setText(tr("错题特训"));
    btnMorePractice->setText(tr("重新练习"));
}

QImage MSFinalDlg::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    QString name = "";
    if (button == 4) {
        name = getImageNameForSounder(down);
    }
    return getLocalImgage(name);
}

MSFinalDlg::~MSFinalDlg()
{
}

void MSFinalDlg::showText(QString text)
{
    if (m_pText)
        m_pText->setText(text);
}

void MSFinalDlg::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == 4) {
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
    }
}

QString MSFinalDlg::GetButtonTip(WindowDecorationInterface::Button button)
{
    if (button == 4)
        return tr("声音模式");
    return NMTitleButtonsInterface::GetButtonTip(button);
}

void MSFinalDlg::languageChange()
{
}

void MSFinalDlg::onBtn()
{
    const QObject *o = sender();
    m_iResult = -1;
    if (o == btnWrong)
        m_iResult = 0;
    else if (o == btnPoints)
        m_iResult = 1;
    else if (o == btnMorePractice)
        m_iResult = 2;
    close();
}
