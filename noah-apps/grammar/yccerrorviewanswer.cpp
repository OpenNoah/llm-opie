// YccErrorViewAnswer (see yccerrorviewanswer.h).

#include <iostream>
#include "yccerrorviewanswer.h"
#include <qlayout.h>
#include <qlabel.h>
#include <qcheckbox.h>
#include <qbuttongroup.h>
#include <qtextview.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccovermassagebox.h"

using namespace std;

YccErrorViewAnswer::YccErrorViewAnswer(int ans, int index, int num, QString question, QWidget *parent, QString title,
                                       bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    m_return = 0;
    m_group = new QButtonGroup();
    SetCustomButtons(1);
    m_question = question;
    m_ans = ans;
    m_index = index;
    setCaption(YCC_GBK("第" + QString::number(m_index) + "题(共" + QString::number(num) + "题)"));
    m_view = new QTextView(this);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(RichText);
    YCC_LOAD(m_back, "task_bg.png");
    m_bar = new QLabel(this);
    m_bar->setBackgroundPixmap(m_back);
    m_label = new QLabel(m_bar);
    m_label->setBackgroundPixmap(m_back);
    m_label->setText(YCC_GBK("请选择:"));
    m_labA = new QLabel(m_bar);
    m_labA->setBackgroundPixmap(m_back);
    m_labA->setText(YCC_GBK("A"));
    m_labA->setMaximumWidth(20);
    m_labB = new QLabel(m_bar);
    m_labB->setBackgroundPixmap(m_back);
    m_labB->setText(YCC_GBK("B"));
    m_labB->setMaximumWidth(20);
    m_labC = new QLabel(m_bar);
    m_labC->setBackgroundPixmap(m_back);
    m_labC->setText(YCC_GBK("C"));
    m_labC->setMaximumWidth(20);
    m_labD = new QLabel(m_bar);
    m_labD->setBackgroundPixmap(m_back);
    m_labD->setText(YCC_GBK("D"));
    m_labD->setMaximumWidth(20);
    m_boxA = new QCheckBox("", m_bar);
    m_boxB = new QCheckBox("", m_bar);
    m_boxC = new QCheckBox("", m_bar);
    m_boxD = new QCheckBox("", m_bar);
    m_boxA->setMaximumWidth(30);
    m_boxB->setMaximumWidth(30);
    m_boxC->setMaximumWidth(30);
    m_boxD->setMaximumWidth(30);
    m_boxA->setBackgroundPixmap(m_back);
    m_boxB->setBackgroundPixmap(m_back);
    m_boxC->setBackgroundPixmap(m_back);
    m_boxD->setBackgroundPixmap(m_back);
    m_group->insert(m_boxA);
    m_group->insert(m_boxB);
    m_group->insert(m_boxC);
    m_group->insert(m_boxD);
    connect(m_group, SIGNAL(pressed (int)), this, SLOT(accp(int)));
    connect(m_group, SIGNAL(clicked (int)), this, SLOT(accpeAnswerAndGotoNext(int)));
    m_barLayout = new QHBoxLayout(m_bar);
    m_barLayout->addWidget(m_label);
    m_barLayout->addWidget(m_labA);
    m_barLayout->addWidget(m_boxA);
    m_barLayout->addWidget(m_labB);
    m_barLayout->addWidget(m_boxB);
    m_barLayout->addWidget(m_labC);
    m_barLayout->addWidget(m_boxC);
    m_barLayout->addWidget(m_labD);
    m_barLayout->addWidget(m_boxD);
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_view);
    m_layout->addWidget(m_bar);
    changeFontSize();
    showMaximized();
}

YccErrorViewAnswer::~YccErrorViewAnswer()
{
    if (m_group)
        delete m_group;
    m_group = NULL;
}

QImage YccErrorViewAnswer::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString name;
    bool down = state & QWSButton::MouseOver && state & QWSButton::Clicked;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (fontSize != 24)
            name += down ? "ZOOMIN_CLK.png" : "ZOOMIN_NOR.png";
        else
            name += down ? "ZOOMOUT_CLK.png" : "ZOOMOUT_NOR.png";
        break;
    default:
        break;
    }
    return QImage(YCC_PIC(name));
}

void YccErrorViewAnswer::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        fontSize = setFontSize(fontSize);
        changeFontSize();
        break;
    default:
        break;
    }
}

void YccErrorViewAnswer::changeFontSize()
{
    QFont font(m_view->font());
    font.setPointSize(fontSize);
    m_view->setFont(font);
    m_view->setText(YCC_GBK(QString::number(m_index) + m_question));
    YCC_REPAINT_TITLE();
}

void YccErrorViewAnswer::accp(int)
{
    m_boxA->setChecked(FALSE);
    m_boxB->setChecked(FALSE);
    m_boxC->setChecked(FALSE);
    m_boxD->setChecked(FALSE);
}

void YccErrorViewAnswer::accpeAnswerAndGotoNext(int answer)
{
    m_return = answer + 'A';
    cout << "returnValue == " << QString::number(m_return) << endl;
    cout << "taT == " << m_ans << endl;
    if (m_ans == m_return) {
        YccOverMassageBox box(this);
        box.autoTiShi("恭喜您，答对了!", 3000);
        box.exec();
        close();
    } else {
        YccOverMassageBox box(this);
        box.autoTiShiError("真遗憾，答错了!", 3000);
        box.exec();
    }
}

int YccErrorViewAnswer::getReturn()
{
    return m_return;
}
