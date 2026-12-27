// YccAnswerMainForm (see yccanswermainform.h).

#include <iostream>
#include "yccanswermainform.h"
#include <string.h>
#include <qlayout.h>
#include <qlabel.h>
#include <qcheckbox.h>
#include <qtextview.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccbutton.h"
#include "yccovermassagebox.h"
#include "yccanswererror.h"
#include "ycclookparse.h"

YccAnswerMainForm::YccAnswerMainForm(QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    QFont font("times", 12);
    SetCustomButtons(1);
    m_view = new QTextView(this);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(RichText);
    YCC_LOAD(m_back, "task_bg.png");
    m_bar = new QLabel(this);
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
    YCC_LOAD(m_okPix, "OK_BTN_NOR.png");
    YCC_LOAD(m_okClkPix, "OK_BTN_CLK.png");
    m_ok = new yccButton(m_okPix, m_okClkPix, m_okPix, "", m_bar);
    m_ok->setGeometry(m_back.width() - m_okPix.width() - 5, 0, m_okPix.width(), m_okPix.height());
    connect(m_ok, SIGNAL(released ()), this, SLOT(click_look()));
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_view);
    m_layout->addWidget(m_bar);
    readAndShowOneQuestion();
    showMaximized();
}

YccAnswerMainForm::~YccAnswerMainForm()
{
}

QImage YccAnswerMainForm::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

void YccAnswerMainForm::ButtonClicked(WindowDecorationInterface::Button b)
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

int YccAnswerMainForm::GetButtonWidth(WindowDecorationInterface::Button b)
{
    return NMTitleButtonsInterface::GetButtonWidth(b);
}

int YccAnswerMainForm::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

void YccAnswerMainForm::resizeEvent(QResizeEvent *e)
{
    m_ok->update();
    QDialog::resizeEvent(e);
}

void YccAnswerMainForm::accpeAnswerAndGotoNext(int answer)
{
    m_boxA->setChecked(FALSE);
    m_boxB->setChecked(FALSE);
    m_boxC->setChecked(FALSE);
    m_boxD->setChecked(FALSE);
    switch (answer) {
    case 0:
        m_boxA->setChecked(TRUE);
        break;
    case 1:
        m_boxB->setChecked(TRUE);
        break;
    case 2:
        m_boxC->setChecked(TRUE);
        break;
    case 3:
        m_boxD->setChecked(TRUE);
        break;
    }
    yfi.xt.answer[yfi.xt.theNum] = answer + 'A';
}

void YccAnswerMainForm::readAndShowOneQuestion()
{
    if (!yccFR.readOneQuestionData(yfi.xt.offset[yfi.xt.choice[yfi.xt.theNum]] + mIndex.question[1]))
        return;
    memset(yfi.xt.title[yfi.xt.choice[yfi.xt.theNum]], 0, sizeof(yfi.xt.title[yfi.xt.choice[yfi.xt.theNum]]));
    memcpy(yfi.xt.title[yfi.xt.choice[yfi.xt.theNum]], (const char *)yfi.question, 18);
    changeFontSize();
    changeCaption();
    m_boxA->setChecked(FALSE);
    m_boxB->setChecked(FALSE);
    m_boxC->setChecked(FALSE);
    m_boxD->setChecked(FALSE);
}

void YccAnswerMainForm::changeCaption()
{
    QString text;
    text = "第" + QString::number(yfi.xt.theNum + 1) + "题(共" + QString::number(yfi.xt.total) + "题)";
    setCaption(YCC_GBK(text));
    YCC_REPAINT_TITLE();
}

void YccAnswerMainForm::changeFontSize()
{
    QFont font(m_view->font());
    font.setPointSize(fontSize);
    m_view->setFont(font);
    m_view->setText(YCC_GBK(QString::number(yfi.xt.theNum + 1) + (char *)yfi.question));
}

/* The answer is taken: right: on to the next question; wrong: once more or the explanation */
void YccAnswerMainForm::click_look()
{
    if (!m_boxA->isChecked() && !m_boxB->isChecked() && !m_boxC->isChecked() && !m_boxD->isChecked()) {
        YccOverMassageBox box(this);
        box.autoTiShiError("没有选择答案噢！", 1500);
        box.exec();
        return;
    }
    addOneErrorAnswer(yfi.xt.offset[yfi.xt.choice[yfi.xt.theNum]] + mIndex.question[1],
                      yfi.xt.right[yfi.xt.choice[yfi.xt.theNum]], yfi.xt.answer[yfi.xt.theNum],
                      zsdName, YCC_GBK(yfi.xt.title[yfi.xt.choice[yfi.xt.theNum]]));
    if (yfi.xt.answer[yfi.xt.theNum] == yfi.xt.right[yfi.xt.choice[yfi.xt.theNum]]) {
        if (yfi.xt.theNum < yfi.xt.total - 1) {
            yfi.xt.theNum++;
            YccOverMassageBox box(this);
            box.autoTiShi("恭喜您，答对了!", 3000);
            box.exec();
            readAndShowOneQuestion();
        } else {
            YccOverMassageBox box(this);
            box.autoTiShi("答题结束，继续努力!", 3000);
            box.exec();
            close();
        }
        return;
    }
    YccAnswerError error(this, "答题结果", TRUE, 1, FALSE);
    error.ifRedoOrLookParse();
    error.setName("testError");
    error.exec(FALSE);
    if (error.getReturn() == 1) {
        YccLookParse parse(this, "第" + QString::number(yfi.xt.theNum + 1) + "题(共" + QString::number(yfi.xt.total) + "题)",
                           FALSE, 1, FALSE);
        parse.setName("testLookParse");
        parse.exec(FALSE);
        if (!parse.gerReturn())
            close();
        else
            readAndShowOneQuestion();
        return;
    }
    m_boxA->setChecked(FALSE);
    m_boxB->setChecked(FALSE);
    m_boxC->setChecked(FALSE);
    m_boxD->setChecked(FALSE);
}
