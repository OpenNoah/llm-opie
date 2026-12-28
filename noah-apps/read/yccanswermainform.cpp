// YccAnswerMainForm (see yccanswermainform.h).

#include "yccanswermainform.h"
#include <qlayout.h>
#include <qlabel.h>
#include <qcheckbox.h>
#include <qtimer.h>
#include <qapplication.h>
#include <captureword.h>
#include <dictquery.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccbutton.h"
#include "yccovermassagebox.h"
#include "yccanswerending.h"
#include "ycclookfiledataform.h"

#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

#ifndef __mips__
extern bool timeAsked;
#endif
extern int costTime;                // minutes since the start of the mock exam
extern QTimer constTime;

YccAnswerMainForm::YccAnswerMainForm(QWidget *parent, bool keep, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
#ifdef NOAH_HOST_RESIZE
    resize(320, 214);
#else
    setFixedSize(320, 214);
#endif
    m_asked = FALSE;
    m_return = FALSE;
    m_lookFile = FALSE;
    QFont font("times", 12);
    if (!keep) {
        tId.fdr[tId.theFileNum].theNum = 0;
        if (defaultType != YCC_MNKS) {
            for (unsigned int i = 0; i < tId.fdr[tId.theFileNum].num; i++)
                tId.fdr[tId.theFileNum].AD[i] = 0;
        }
    }
    SetCustomButtons(4);
    changeTitle();
    m_view = new NMQTextView(this);
#ifdef NOAH_HOST_RESIZE
    m_view->resize(320, 194);
#else
    m_view->setFixedSize(320, 194);
#endif
    if (defaultType != YCC_MNKS)
        connect(m_view, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
                this, SLOT(selectTextToTranslate(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)));
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(RichText);
    YCC_LOAD(m_back, "task_bg.png");
    m_bar = new QLabel(this);
#ifdef NOAH_HOST_RESIZE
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
    m_boxA->setGeometry(60, 0, 28, 20);
    m_labB = new QLabel(m_bar);
    m_labB->setBackgroundPixmap(m_back);
    m_labB->setGeometry(88, 0, 20, 20);
    m_labB->setText(YCC_GBK("B"));
    m_boxB = new QCheckBox("", m_bar);
    m_boxB->setBackgroundPixmap(m_back);
    m_boxB->setGeometry(108, 0, 28, 20);
    m_labC = new QLabel(m_bar);
    m_labC->setBackgroundPixmap(m_back);
    m_labC->setGeometry(136, 0, 20, 20);
    m_labC->setText(YCC_GBK("C"));
    m_boxC = new QCheckBox("", m_bar);
    m_boxC->setBackgroundPixmap(m_back);
    m_boxC->setGeometry(156, 0, 28, 20);
    m_labD = new QLabel(m_bar);
    m_labD->setBackgroundPixmap(m_back);
    m_labD->setGeometry(184, 0, 20, 20);
    m_labD->setText(YCC_GBK("D"));
    m_boxD = new QCheckBox("", m_bar);
    m_boxD->setBackgroundPixmap(m_back);
    m_boxD->setGeometry(204, 0, 28, 20);
    m_group.insert(m_boxA);
    m_group.insert(m_boxB);
    m_group.insert(m_boxC);
    m_group.insert(m_boxD);
    connect(&m_group, SIGNAL(released (int)), this, SLOT(accpeAnswerAndGotoNext(int)));
    YCC_LOAD(m_lookPix, "SEE_ARTICLE_BTN_NOR.png");
    YCC_LOAD(m_lookClkPix, "SEE_ARTICLE_BTN_CLK.png");
    m_look = new yccButton(m_lookPix, m_lookClkPix, "", m_bar);
    m_look->setGeometry(m_back.width() - m_lookPix.width() - 5, 0, m_lookPix.width(), m_lookPix.height());
    connect(m_look, SIGNAL(pressed ()), this, SLOT(click_look()));
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_view);
    m_layout->addWidget(m_bar);
    readAndShowOneQuestion();
    changeFontSize();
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
    case WindowDecorationInterface::ExtraB:
        if (tId.fdr[tId.theFileNum].theNum != tId.fdr[tId.theFileNum].num - 1)
            name += down ? "NEXT_CLK.png" : "NEXT_NOR.png";
        else
            name += "NEXT_GRY.png";
        break;
    case WindowDecorationInterface::ExtraC:
        if (tId.fdr[tId.theFileNum].theNum != 0)
            name += down ? "PRIOR_CLK.png" : "PRIOR_NOR.png";
        else
            name += "PRIOR_GRY.png";
        break;
    case WindowDecorationInterface::ExtraD:
        name += down ? "SUBMIT_CLK.png" : "SUBMIT_NOR.png";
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
    case WindowDecorationInterface::ExtraB:
        if (tId.fdr[tId.theFileNum].theNum < tId.fdr[tId.theFileNum].num - 1) {
            tId.fdr[tId.theFileNum].theNum++;
            changeTitle();
            readAndShowOneQuestion();
        }
        break;
    case WindowDecorationInterface::ExtraC:
        if (tId.fdr[tId.theFileNum].theNum != 0) {
            tId.fdr[tId.theFileNum].theNum--;
            changeTitle();
            readAndShowOneQuestion();
        }
        break;
    case WindowDecorationInterface::ExtraD:
        click_tijiao();
        break;
    default:
        break;
    }
}

int YccAnswerMainForm::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraD)
        return 38;
    return 20;
}

int YccAnswerMainForm::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

// Takes the answer and goes to the next question without one; after the last one asks whether to
// hand in (exercises) or goes to the next text (mock exam).
void YccAnswerMainForm::accpeAnswerAndGotoNext(int answer)
{
    unsigned int i = tId.fdr[tId.theFileNum].theNum;
    tId.fdr[tId.theFileNum].AD[i] = answer + 1;
    while (i < tId.fdr[tId.theFileNum].num && tId.fdr[tId.theFileNum].AD[i] != 0)
        i++;
    if (i == tId.fdr[tId.theFileNum].num) {
        for (i = 0; i < tId.fdr[tId.theFileNum].theNum && tId.fdr[tId.theFileNum].AD[i] != 0; i++)
            ;
        if (i == tId.fdr[tId.theFileNum].theNum) {
            if (defaultType == YCC_ZHXL && !m_asked) {
                m_asked = TRUE;
                YccOverMassageBox box("答题结束，是否提交？", 1, this, "提示", FALSE, WType_TopLevel, FALSE);
#ifdef NOAH_HOST_RESIZE
                box.setGeometry(noahPopupRect(this, QRect(60, 60, 200, 120)));
#else
                box.setGeometry(60, 60, 200, 120);
#endif
                box.exec(FALSE);
                if (box.getReturn() == 1)
                    click_tijiao();
            }
            if (defaultType == YCC_MNKS) {
                if (tId.theFileNum < tId.num - 1)
                    tId.theFileNum++;
                else
                    tId.theFileNum = 0;
                emit oneTestOver(tId.theFileNum);
                close();
            }
        }
    }
    tId.fdr[tId.theFileNum].theNum = i;
    readAndShowOneQuestion();
    changeTitle();
}

void YccAnswerMainForm::readAndShowOneQuestion()
{
    if (!yccFR.readOneQuestionData(tId.fdr[tId.theFileNum].theNum))
        return;
    m_view->setText(YCC_GBK((char *)tId.question));
    switch (tId.fdr[tId.theFileNum].AD[tId.fdr[tId.theFileNum].theNum]) {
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
    update();
}

void YccAnswerMainForm::changeTitle()
{
    changeCaption();
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void YccAnswerMainForm::changeCaption()
{
    QString text;
    text = QString::number(tId.fdr[tId.theFileNum].theNum + 1) + "/" + QString::number(tId.fdr[tId.theFileNum].num);
    if (defaultType == YCC_MNKS) {
        if (costTime >= 40)
            text += "  超时" + QString::number(costTime - 40) + "分钟";
        else
            text += "  还剩" + QString::number(40 - costTime) + "分钟";
    }
    setCaption(YCC_GBK(text));
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
#ifdef NOAH_HOST_PORT
    if (defaultType == YCC_MNKS && costTime == 40 && windowCode == 2 && !timeAsked) {
        timeAsked = TRUE;
#else
    if (defaultType == YCC_MNKS && costTime == 40 && windowCode == 2) {
#endif
        YccOverMassageBox box("答题时间到!", 2, 0, "提示", FALSE, WType_TopLevel, FALSE);
#ifdef NOAH_HOST_RESIZE
        box.setGeometry(noahPopupRect(this, QRect(60, 60, 200, 120)));
#else
        box.setGeometry(60, 60, 200, 120);
#endif
        box.exec(FALSE);
        if (box.getReturn() == 1) {
            constTime.stop();
            click_tijiao();
        }
    }
}

void YccAnswerMainForm::click_look()
{
    if (defaultType == YCC_MNKS) {
        m_lookFile = TRUE;
        close();
        return;
    }
    YccLookFileDataForm form(0, this, QString::null, FALSE, WType_TopLevel, FALSE);
    form.setName("lookFile");
    form.exec(FALSE);
    if (form.getReturn() == 1)
        click_tijiao();
    else
        changeFontSize();
}

void YccAnswerMainForm::click_tijiao()
{
    if (defaultType == YCC_MNKS) {
        m_return = TRUE;
    } else {
        YccAnswerEnding form(this, QString::null, FALSE, WType_TopLevel, FALSE);
        form.setName("answerEnding");
        form.exec(FALSE);
    }
    close();
}

void YccAnswerMainForm::changeFontSize()
{
    QFont font(m_view->font());
    font.setPointSize(fontSize);
    m_view->setFont(font);
    m_view->setText(YCC_GBK((char *)tId.question));
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void YccAnswerMainForm::selectTextToTranslate(const QString &text, const QRect &rect, const QPoint &pos,
                                              NMQTextView::TextSelectionMethod method)
{
    if (method == NMQTextView::SelectByTap) {
        CaptureWord dlg(text, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
    } else {
        DictQueryClient::Query(text, (E_NM_DICTNAME)59);
    }
}

bool YccAnswerMainForm::getReturn()
{
    return m_return;
}

bool YccAnswerMainForm::isLookFile()
{
    return m_lookFile;
}
