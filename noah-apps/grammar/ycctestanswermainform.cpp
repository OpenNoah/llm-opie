// YccTestAnswerMainForm (see ycctestanswermainform.h).

#include <iostream>
#include "ycctestanswermainform.h"
#include <string.h>
#include <qlayout.h>
#include <qlabel.h>
#include <qcheckbox.h>
#include <qmessagebox.h>
#include <qtextview.h>
#include <qtimer.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccanswererror.h"

QTimer constTime;                   // one minute
int costTime;                       // minutes since the start of the mock exam

YccTestAnswerMainForm::YccTestAnswerMainForm(int test, QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    setFixedSize(320, 214);
#ifndef __mips__
    m_return = FALSE;               // vendor: not set if the test cannot be read
    m_mayClose = TRUE;
#endif
    QFont font("times", 12);
    if (!yccFR.createOneSuitTest(test))
        return;
    SetCustomButtons(4);
    costTime = 0;
    m_return = FALSE;
    m_asked = FALSE;
    m_mayClose = FALSE;
    m_view = new QTextView(this);
#ifdef NOAH_HOST_PORT
#else
    m_view->setFixedSize(320, 194);
#endif
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(RichText);
    YCC_LOAD(m_back, "task_bg.png");
    m_bar = new QLabel(this);
#ifdef NOAH_HOST_PORT
    m_bar->setFixedHeight(20);
#else
    m_bar->setFixedSize(320, 20);
#endif
    m_bar->setBackgroundPixmap(m_back);
    m_label = new QLabel(m_bar);
    m_label->setFont(font);
    m_label->setGeometry(0, 0, 40, 20);
    m_label->setBackgroundPixmap(m_back);
    m_label->setText(YCC_GBK("请选择:"));
    m_labA = new QLabel(m_bar);
    m_labA->setBackgroundPixmap(m_back);
    m_labA->setGeometry(40, 0, 20, 20);
    m_labA->setText(YCC_GBK("A"));
    m_boxA = new QCheckBox("", m_bar);
    m_boxA->setBackgroundPixmap(m_back);
    m_boxA->setGeometry(60, 0, 30, 20);
    m_labB = new QLabel(m_bar);
    m_labB->setBackgroundPixmap(m_back);
    m_labB->setGeometry(90, 0, 20, 20);
    m_labB->setText(YCC_GBK("B"));
    m_boxB = new QCheckBox("", m_bar);
    m_boxB->setBackgroundPixmap(m_back);
    m_boxB->setGeometry(110, 0, 30, 20);
    m_labC = new QLabel(m_bar);
    m_labC->setBackgroundPixmap(m_back);
    m_labC->setGeometry(140, 0, 20, 20);
    m_labC->setText(YCC_GBK("C"));
    m_boxC = new QCheckBox("", m_bar);
    m_boxC->setBackgroundPixmap(m_back);
    m_boxC->setGeometry(160, 0, 30, 20);
    m_labD = new QLabel(m_bar);
    m_labD->setBackgroundPixmap(m_back);
    m_labD->setGeometry(190, 0, 20, 20);
    m_labD->setText(YCC_GBK("D"));
    m_boxD = new QCheckBox("", m_bar);
    m_boxD->setBackgroundPixmap(m_back);
    m_boxD->setGeometry(210, 0, 30, 20);
    m_group.insert(m_boxA);
    m_group.insert(m_boxB);
    m_group.insert(m_boxC);
    m_group.insert(m_boxD);
    connect(&m_group, SIGNAL(released (int)), this, SLOT(accpeAnswerAndGotoNext(int)));
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_view);
    m_layout->addWidget(m_bar);
    readAndShowOneQuestion();
    changeCaption();
    connect(&constTime, SIGNAL(timeout()), this, SLOT(timeOutSlots()));
    constTime.start(60000);
}

YccTestAnswerMainForm::~YccTestAnswerMainForm()
{
    if (constTime.isActive())
        constTime.stop();
}

QImage YccTestAnswerMainForm::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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
    case WindowDecorationInterface::ExtraB:
        name += down ? "NEXT_CLK.png" : "NEXT_NOR.png";
        break;
    case WindowDecorationInterface::ExtraC:
        name += down ? "PRIOR_CLK.png" : "PRIOR_NOR.png";
        break;
    case WindowDecorationInterface::ExtraD:
        name += down ? "SUBMIT_CLK.png" : "SUBMIT_NOR.png";
        break;
    default:
        break;
    }
    return QImage(YCC_PIC(name));
}

void YccTestAnswerMainForm::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        fontSize = setFontSize(fontSize);
        changeFontSize();
        break;
    case WindowDecorationInterface::ExtraB:
        if (yfi.ks.theNum < yfi.ks.num - 1)
            yfi.ks.theNum++;
        else
            yfi.ks.theNum = 0;
        changeCaption();
        readAndShowOneQuestion();
        break;
    case WindowDecorationInterface::ExtraC:
        if (yfi.ks.theNum != 0)
            yfi.ks.theNum--;
        else
            yfi.ks.theNum = yfi.ks.num - 1;
        changeCaption();
        readAndShowOneQuestion();
        break;
    case WindowDecorationInterface::ExtraD:
        click_tijiao();
        break;
    default:
        break;
    }
}

int YccTestAnswerMainForm::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraD)
        return 38;
    return NMTitleButtonsInterface::GetButtonWidth(b);
}

int YccTestAnswerMainForm::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

void YccTestAnswerMainForm::closeEvent(QCloseEvent *e)
{
    if (m_mayClose) {
        QDialog::closeEvent(e);
    } else if (yfi.ks.theNum < yfi.ks.num) {
        if (QMessageBox::warning(this, YCC_GBK("提示"), YCC_GBK("没有提交,确定退出？"), YCC_GBK("确定"), YCC_GBK("取消")) == 0)
            QDialog::closeEvent(e);
    }
}

void YccTestAnswerMainForm::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        if (yfi.ks.theNum < yfi.ks.num) {
        if (QMessageBox::warning(this, YCC_GBK("提示"), YCC_GBK("没有提交,确定退出？"), YCC_GBK("确定"), YCC_GBK("取消")) == 0) {
            m_mayClose = TRUE;
            close();
        }
        }
        break;
    default:
        break;
    }
}

/* Every minute */
void YccTestAnswerMainForm::timeOutSlots()
{
    costTime++;
    changeCaption();
    if (costTime >= 40 && !m_asked) {
        m_asked = TRUE;
        YccAnswerError box(this, "提示", TRUE, 1, FALSE);
        box.ifPutin();
        box.exec(FALSE);
        if (box.getReturn() == 1)
            click_tijiao();
    }
}

void YccTestAnswerMainForm::click_tijiao()
{
    m_mayClose = TRUE;
    m_return = TRUE;
    constTime.stop();
    close();
}

bool YccTestAnswerMainForm::getReturn()
{
    return m_return;
}

/* Takes the answer and goes to the next question without one */
void YccTestAnswerMainForm::accpeAnswerAndGotoNext(int answer)
{
    unsigned int i = yfi.ks.theNum;
    yfi.ks.answer[i] = answer + 1;
    while (i < yfi.ks.num && yfi.ks.answer[i] != 0)
        i++;
    if (i == yfi.ks.num) {
        i = 0;
        while (i < yfi.ks.theNum && yfi.ks.answer[i] != 0)
            i++;
        if (i == yfi.ks.theNum)
            i = 0;
    }
    yfi.ks.theNum = i;
    readAndShowOneQuestion();
    changeCaption();
}

void YccTestAnswerMainForm::readAndShowOneQuestion()
{
    if (!yccFR.readOneQuestionData(yfi.ks.offset[yfi.ks.theNum]))
        return;
    memset(yfi.ks.title[yfi.ks.theNum], 0, sizeof(yfi.ks.title[yfi.ks.theNum]));
    memcpy(yfi.ks.title[yfi.ks.theNum], (const char *)yfi.question, 18);
    switch (yfi.ks.answer[yfi.ks.theNum]) {
    case 1:
        m_boxA->setChecked(TRUE);
        m_boxB->setChecked(FALSE);
        m_boxC->setChecked(FALSE);
        m_boxD->setChecked(FALSE);
        break;
    case 2:
        m_boxA->setChecked(FALSE);
        m_boxB->setChecked(TRUE);
        m_boxC->setChecked(FALSE);
        m_boxD->setChecked(FALSE);
        break;
    case 3:
        m_boxA->setChecked(FALSE);
        m_boxB->setChecked(FALSE);
        m_boxC->setChecked(TRUE);
        m_boxD->setChecked(FALSE);
        break;
    case 4:
        m_boxA->setChecked(FALSE);
        m_boxB->setChecked(FALSE);
        m_boxC->setChecked(FALSE);
        m_boxD->setChecked(TRUE);
        break;
    default:
        m_boxA->setChecked(FALSE);
        m_boxB->setChecked(FALSE);
        m_boxC->setChecked(FALSE);
        m_boxD->setChecked(FALSE);
        break;
    }
    changeFontSize();
}

void YccTestAnswerMainForm::changeCaption()
{
    QString text;
    text = QString::number(yfi.ks.theNum + 1) + "/" + QString::number(yfi.ks.num);
    if (costTime > 40)
        text += "  超时" + QString::number(costTime - 40) + "分钟";
    else
        text += "  还剩" + QString::number(40 - costTime) + "分钟";
    setCaption(YCC_GBK(text));
    YCC_REPAINT_TITLE();
}

void YccTestAnswerMainForm::changeFontSize()
{
    QFont font(m_view->font());
    font.setPointSize(fontSize);
    m_view->setFont(font);
    m_view->setText(YCC_GBK(QString::number(yfi.ks.theNum + 1) + (char *)yfi.question));
    YCC_REPAINT_TITLE();
}
