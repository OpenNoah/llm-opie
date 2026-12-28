// YccTestFileBrowse (see ycctestfilebrowse.h).

#include "ycctestfilebrowse.h"
#include <qlayout.h>
#include <qlabel.h>
#include <qtextview.h>
#include <qtimer.h>
#include <qapplication.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccbutton.h"
#include "yccanswermainform.h"
#include "yccovermassagebox.h"

#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

#ifndef __mips__
extern bool timeAsked;
#endif
extern int costTime;
extern QTimer constTime;

YccTestFileBrowse::YccTestFileBrowse(QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
#ifdef NOAH_HOST_RESIZE
    resize(320, 214);
#else
    setFixedSize(320, 214);
#endif
    QPixmap back, normal, pressed, disabled;
    windowCode = 1;
    m_return = FALSE;
    m_keep = FALSE;
    SetCustomButtons(2);
    m_view = new QTextView(this);
#ifdef NOAH_HOST_RESIZE
    m_view->resize(320, 194);
#else
    m_view->setFixedSize(320, 194);
#endif
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(RichText);
    m_bar = new QLabel(this);
#ifdef NOAH_HOST_RESIZE
    m_bar->setFixedHeight(20);
#else
    m_bar->setFixedSize(320, 20);
#endif
    YCC_LOAD(back, "task_bg.png");
    m_bar->setBackgroundPixmap(back);
    YCC_LOAD(normal, "PRE_PIECE_BTN_NOR.png");
    YCC_LOAD(pressed, "PRE_PIECE_BTN_CLK.png");
    YCC_LOAD(disabled, "PRE_PIECE_BTN_GRY.png");
    m_last = new yccButton(normal, pressed, disabled, "", m_bar);
    m_last->setGeometry(10, 0, normal.width(), normal.height());
    connect(m_last, SIGNAL(pressed ()), this, SLOT(lastButClk()));
    YCC_LOAD(normal, "NEXT_PIECE_BTN_NOR.png");
    YCC_LOAD(pressed, "NEXT_PIECE_BTN_CLK.png");
    YCC_LOAD(disabled, "NEXT_PIECE_BTN_GRY.png");
    m_next = new yccButton(normal, pressed, disabled, "", m_bar);
    m_next->setGeometry(normal.width() + 10 + (back.width() - normal.width() * 3 - 20) / 2, 0, normal.width(), normal.height());
    connect(m_next, SIGNAL(pressed ()), this, SLOT(nextButClk()));
    YCC_LOAD(normal, "ANSWER_BTN_NOR.png");
    YCC_LOAD(pressed, "ANSWER_BTN_CLK.png");
    m_answer = new yccButton(normal, pressed, "", m_bar);
    m_answer->setGeometry(back.width() - normal.width() - 10, 0, normal.width(), normal.height());
    connect(m_answer, SIGNAL(pressed ()), this, SLOT(answerButClk()));
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_view);
    m_layout->addWidget(m_bar);
    readAndShow(tId.theFileNum);
}

YccTestFileBrowse::~YccTestFileBrowse()
{
    if (constTime.isActive())
        constTime.stop();
}

QImage YccTestFileBrowse::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

void YccTestFileBrowse::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        fontSize = setFontSize(fontSize);
        changeFontSize();
        break;
    case WindowDecorationInterface::ExtraB:
        putinButClk();
        break;
    default:
        break;
    }
}

int YccTestFileBrowse::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraB)
        return 38;
    return 20;
}

int YccTestFileBrowse::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

int YccTestFileBrowse::readAndShow(int file)
{
    if (tId.theFileNum == 0)
        m_last->setEnabled(FALSE);
    else
        m_last->setEnabled(TRUE);
    if (tId.theFileNum != tId.num - 1)
        m_next->setEnabled(TRUE);
    else
        m_next->setEnabled(FALSE);
    if (!yccFR.readOneFileData(file))
        return 0;
    changeFontSize();
    refurbishTitle();
    return 1;
}

void YccTestFileBrowse::lastButClk()
{
    if (tId.theFileNum == 0) {
        m_last->setEnabled(FALSE);
    } else {
        tId.theFileNum--;
        tId.fdr[tId.theFileNum].theNum = 0;
        readAndShow(tId.theFileNum);
    }
}

void YccTestFileBrowse::nextButClk()
{
    if (tId.theFileNum == tId.num - 1) {
        m_next->setEnabled(FALSE);
    } else if (tId.theFileNum < tId.num - 1) {
        tId.theFileNum++;
        tId.fdr[tId.theFileNum].theNum = 0;
        readAndShow(tId.theFileNum);
    }
}

void YccTestFileBrowse::answerButClk()
{
    YccAnswerMainForm form(this, m_keep, QString::null, FALSE, WType_TopLevel, FALSE);
    form.setName("testAnswerMain");
    connect(&form, SIGNAL(oneTestOver (int)), this, SLOT(readAndShow(int)));
    connect(this, SIGNAL(timeOutSignals ()), &form, SLOT(changeCaption()));
#ifndef __mips__
    windowCode = 2;                     // vendor: always 1, so the end of the time was not said there
    form.exec(FALSE);
    windowCode = 1;
#else
    form.exec(FALSE);
#endif
    m_keep = form.isLookFile();
    if (form.getReturn())
        putinButClk();
    changeFontSize();
}

void YccTestFileBrowse::putinButClk()
{
    m_return = TRUE;
    close();
}

void YccTestFileBrowse::refurbishTitle()
{
    QString text = "第" + QString::number(tId.theFileNum + 1) + "篇(共" + QString::number(tId.num) + "篇)";
    if (costTime >= 40)
        text += "超时" + QString::number(costTime - 40) + "分钟";
    else
        text += "还剩" + QString::number(40 - costTime) + "分钟";
    setCaption(YCC_GBK(text));
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    emit timeOutSignals();
#ifdef NOAH_HOST_PORT
    if (costTime == 40 && windowCode == 1 && !timeAsked) {
        timeAsked = TRUE;
#else
    if (costTime == 40 && windowCode == 1) {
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
            putinButClk();
        }
    }
}

void YccTestFileBrowse::changeFontSize()
{
    QFont font(m_view->font());
    font.setPointSize(fontSize);
    m_view->setFont(font);
    m_view->setText(YCC_GBK((char *)tId.text));
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

bool YccTestFileBrowse::getReturn()
{
    return m_return;
}
