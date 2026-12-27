// YccLookFileDataForm (see ycclookfiledataform.h).

#include "ycclookfiledataform.h"
#include <qlayout.h>
#include <qlabel.h>
#include <qapplication.h>
#include <captureword.h>
#include <dictquery.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccbutton.h"

YccLookFileDataForm::YccLookFileDataForm(int kind, QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    m_return = 0;
    if (kind == 0) {
        SetCustomButtons(2);
    } else {
        SetCustomButtons(1);
        clearWFlags(WStyle_ContextHelp);
    }
    m_view = new NMQTextView(this);
    if (defaultType != YCC_MNKS)
        connect(m_view, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
                this, SLOT(selectTextToTranslate(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)));
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(RichText);
    YCC_LOAD(m_back, "task_bg.png");
    m_bar = new QLabel(this);
    m_bar->setPixmap(m_back);
    YCC_LOAD(m_normal, "ANSWER_BTN_NOR.png");
    YCC_LOAD(m_pressed, "ANSWER_BTN_CLK.png");
    m_close = new yccButton(m_normal, m_pressed, "", m_bar);
    m_close->setGeometry((m_back.width() - m_normal.width()) / 2, 0, m_normal.width(), m_normal.height());
    connect(m_close, SIGNAL(pressed ()), this, SLOT(close()));
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_view);
    m_layout->addWidget(m_bar);
    changeFontSize();
    setCaption(YCC_GBK("第" + QString::number(tId.theFileNum + 1) + "篇(共" + QString::number(tId.num) + "篇)"));
    showMaximized();
}

YccLookFileDataForm::~YccLookFileDataForm()
{
}

void YccLookFileDataForm::changeFontSize()
{
    QFont font(m_view->font());
    font.setPointSize(fontSize);
    m_view->setFont(font);
    m_view->setText(YCC_GBK((char *)tId.text));
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

QImage YccLookFileDataForm::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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
        name += down ? "SUBMIT_CLK.png" : "SUBMIT_NOR.png";
        break;
    default:
        break;
    }
    return QImage(YCC_PIC(name));
}

void YccLookFileDataForm::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        fontSize = setFontSize(fontSize);
        changeFontSize();
        break;
    case WindowDecorationInterface::ExtraB:
        m_return = 1;
        close();
        break;
    default:
        break;
    }
}

int YccLookFileDataForm::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraB)
        return 38;
    return 20;
}

int YccLookFileDataForm::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

int YccLookFileDataForm::getReturn()
{
    return m_return;
}

void YccLookFileDataForm::selectTextToTranslate(const QString &text, const QRect &rect, const QPoint &pos,
                                                NMQTextView::TextSelectionMethod method)
{
    if (method == NMQTextView::SelectByTap) {
        CaptureWord dlg(text, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
    } else {
        DictQueryClient::Query(text, (E_NM_DICTNAME)59);
    }
}
