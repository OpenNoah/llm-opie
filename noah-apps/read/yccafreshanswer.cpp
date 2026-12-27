// YccAfreshAnswer (see yccafreshanswer.h).

#include "yccafreshanswer.h"
#include <qlayout.h>
#include <qlabel.h>
#include <qcheckbox.h>
#include <qbuttongroup.h>
#include <qapplication.h>
#include <captureword.h>
#include <dictquery.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccbutton.h"
#include "ycclookfiledataform.h"

YccAfreshAnswer::YccAfreshAnswer(QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    m_return = 0;
    m_group = new QButtonGroup();
    SetCustomButtons(1);
    clearWFlags(WStyle_ContextHelp);
    changeCaption(tId.fdr[tId.theFileNum].theNum + 1, tId.fdr[tId.theFileNum].num);
    m_view = new NMQTextView(this);
    if (defaultType != YCC_MNKS)
        connect(m_view, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
                this, SLOT(selectTextToTranslate(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)));
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(RichText);
    changeFontSize();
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
    m_boxA->setMaximumWidth(28);
    m_boxB->setMaximumWidth(28);
    m_boxC->setMaximumWidth(28);
    m_boxD->setMaximumWidth(28);
    m_boxA->setBackgroundPixmap(m_back);
    m_boxB->setBackgroundPixmap(m_back);
    m_boxC->setBackgroundPixmap(m_back);
    m_boxD->setBackgroundPixmap(m_back);
    m_group->insert(m_boxA);
    m_group->insert(m_boxB);
    m_group->insert(m_boxC);
    m_group->insert(m_boxD);
    connect(m_group, SIGNAL(pressed (int)), this, SLOT(accpeAnswerAndGotoNext(int)));
    YCC_LOAD(m_lookPix, "SEE_ARTICLE_BTN_NOR.png");
    YCC_LOAD(m_lookClkPix, "SEE_ARTICLE_BTN_CLK.png");
    m_look = new yccButton(m_lookPix, m_lookClkPix, "", m_bar);
    connect(m_look, SIGNAL(pressed ()), this, SLOT(click_look()));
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
    m_barLayout->addWidget(m_look);
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_view);
    m_layout->addWidget(m_bar);
    ShowOneQuestionAnswer();
    showMaximized();
}

YccAfreshAnswer::~YccAfreshAnswer()
{
    if (m_group)
        delete m_group;
    m_group = NULL;
}

QImage YccAfreshAnswer::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

void YccAfreshAnswer::ButtonClicked(WindowDecorationInterface::Button b)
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

void YccAfreshAnswer::changeCaption(int question, int num)
{
    QString text;
    text = "第" + QString::number(question) + "题(共" + QString::number(num) + "题)";
    setCaption(YCC_GBK(text));
}

void YccAfreshAnswer::accpeAnswerAndGotoNext(int answer)
{
    tId.fdr[tId.theFileNum].AD[tId.fdr[tId.theFileNum].theNum] = answer + 1;
    m_return = 1;
    close();
}

void YccAfreshAnswer::ShowOneQuestionAnswer()
{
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
}

void YccAfreshAnswer::changeFontSize()
{
    QFont font(m_view->font());
    font.setPointSize(fontSize);
    m_view->setFont(font);
    m_view->setText(YCC_GBK((char *)tId.question));
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void YccAfreshAnswer::click_look()
{
    YccLookFileDataForm form(1, this, QString::null, FALSE, WType_TopLevel, FALSE);
    form.exec(FALSE);
}

void YccAfreshAnswer::selectTextToTranslate(const QString &text, const QRect &rect, const QPoint &pos,
                                            NMQTextView::TextSelectionMethod method)
{
    if (method == NMQTextView::SelectByTap) {
        CaptureWord dlg(text, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
    } else {
        DictQueryClient::Query(text, (E_NM_DICTNAME)59);
    }
}

int YccAfreshAnswer::getReturn()
{
    return m_return;
}
