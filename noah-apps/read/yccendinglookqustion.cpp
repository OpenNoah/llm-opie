// YccEndingLookQustion (see yccendinglookqustion.h).

#include "yccendinglookqustion.h"
#include <qlayout.h>
#include <qlabel.h>
#include <qapplication.h>
#include <captureword.h>
#include <dictquery.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccbutton.h"
#include "yccafreshanswer.h"
#include "ycclookparse.h"

YccEndingLookQustion::YccEndingLookQustion(QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    SetCustomButtons(1);
    m_return = 0;
    m_view = new NMQTextView(this);
    if (defaultType != YCC_MNKS)
        connect(m_view, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
                this, SLOT(selectTextToTranslate(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)));
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(RichText);
    YCC_LOAD(m_back, "task_bg.png");
    m_bar = new QLabel(this);
    m_bar->setPixmap(m_back);
    YCC_LOAD(m_normal, "REDO_BTN_NOR.png");
    YCC_LOAD(m_pressed, "REDO_BTN_CLK.png");
    m_redo = new yccButton(m_normal, m_pressed, "", m_bar);
    m_redo->setGeometry(m_back.width() / 5, 0, m_normal.width(), m_normal.height());
    connect(m_redo, SIGNAL(pressed ()), this, SLOT(click_redo()));
    YCC_LOAD(m_normal, "SEE_PARSE_BTN_NOR.png");
    YCC_LOAD(m_pressed, "SEE_PARSE_BTN_CLK.png");
    m_look = new yccButton(m_normal, m_pressed, "", m_bar);
    m_look->setGeometry(m_back.width() / 5 * 3, 0, m_normal.width(), m_normal.height());
    connect(m_look, SIGNAL(pressed ()), this, SLOT(click_look()));
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_view);
    m_layout->addWidget(m_bar);
    setCaption(YCC_GBK("第" + QString::number(tId.fdr[tId.theFileNum].theNum + 1) + "题(共" + QString::number(tId.fdr[tId.theFileNum].num) + "题)"));
    readAndShowOneQuestion();
    changeFontSize();
    showMaximized();
}

YccEndingLookQustion::~YccEndingLookQustion()
{
}

QImage YccEndingLookQustion::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

void YccEndingLookQustion::ButtonClicked(WindowDecorationInterface::Button b)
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

void YccEndingLookQustion::click_redo()
{
    YccAfreshAnswer form(this, QString::null, FALSE, WType_TopLevel, FALSE);
    form.exec(FALSE);
    if (form.getReturn() == 1) {
        m_return = 1;
        close();
    }
    changeFontSize();
}

void YccEndingLookQustion::click_look()
{
    YccLookParse form(this, "试题解析", FALSE, WType_TopLevel, FALSE);
    form.exec(FALSE);
    changeFontSize();
}

void YccEndingLookQustion::changeFontSize()
{
    QFont font(m_view->font());
    font.setPointSize(fontSize);
    m_view->setFont(font);
    m_view->setText(YCC_GBK((char *)tId.question));
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void YccEndingLookQustion::selectTextToTranslate(const QString &text, const QRect &rect, const QPoint &pos,
                                                 NMQTextView::TextSelectionMethod method)
{
    if (method == NMQTextView::SelectByTap) {
        CaptureWord dlg(text, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
    } else {
        DictQueryClient::Query(text, (E_NM_DICTNAME)59);
    }
}

void YccEndingLookQustion::readAndShowOneQuestion()
{
    if (!yccFR.readOneFileData(tId.theFileNum))
        return;
    if (!yccFR.readOneQuestionData(tId.fdr[tId.theFileNum].theNum))
        return;
    m_view->setText(YCC_GBK((char *)tId.question));
}

int YccEndingLookQustion::getReturn()
{
    return m_return;
}
