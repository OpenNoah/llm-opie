#include <qpixmap.h>
#include <qtextcodec.h>
#include "wdjkfillgrade.h"
#include "wdjkglobal.h"

WDJKFillGrade::WDJKFillGrade(QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WType_TopLevel, TRUE)
{
    setCaption(QTextCodec::codecForName("gbk")->toUnicode("句子填空"));
    setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "bg_2.png"));
    clearWFlags(WStyle_Minimize);
    setFixedSize(320, 194);
    SetCustomButtons(1);
    m_pText = 0;
    m_pTitle = 0;
    m_all = 0;
    m_right = 0;
    m_wrong = 0;
    createWidget();
    showMaximized();
}

WDJKFillGrade::~WDJKFillGrade()
{
    if (m_pText)
        delete m_pText;
    if (m_pTitle)
        delete m_pTitle;
}

void WDJKFillGrade::createWidget()
{
    m_pText = new QLabel(this);
    m_pText->setGeometry(50, 60, 220, 104);
    m_pText->setTextFormat(RichText);
    QPalette textPal(m_pText->palette());
    textPal.setColor(QColorGroup::Text, Qt::black);
    m_pText->setPalette(textPal);
    m_pText->setAlignment(AlignLeft | AlignTop);
    m_pText->setBackgroundOrigin(ParentOrigin);
    m_pText->setBackgroundPixmap(*backgroundPixmap());

    m_pTitle = new QLabel(this);
    m_pTitle->setGeometry(0, 20, 320, 24);
    m_pTitle->setTextFormat(RichText);
    QPalette titlePal(m_pTitle->palette());
    titlePal.setColor(QColorGroup::Text, Qt::black);
    m_pTitle->setPalette(titlePal);
    m_pTitle->setAlignment(AlignCenter);
    m_pTitle->setBackgroundOrigin(ParentOrigin);
    m_pTitle->setBackgroundPixmap(*backgroundPixmap());
    QString title = tr("练习成绩");
    m_pTitle->setText(title);
}

void WDJKFillGrade::paintEvent(QPaintEvent *e)
{
#ifndef NOAH_HOST_RESIZE
    setFixedSize(320, 194);
#endif
    QWidget::paintEvent(e);
}

void WDJKFillGrade::initParams(int all, int right)
{
    m_all = all;
    m_right = right;
    m_wrong = all - right;
    if (all == 0)
        m_percent = 0;
    else
        m_percent = right * 100 / all;
    displayContext();
}

void WDJKFillGrade::displayContext()
{
    QString text = tr("总数： %1 句<br>");
    text += tr("正确： %2 句<br>");
    text += tr("答错： %3 句<br>");
    text += tr("<br>");
    text += tr("评语： %4");
    QString num = "";
    if (m_all < 10)
        num = " 0%d";
    else
        num = "%d";
    num.sprintf(num.latin1(), m_all);
    text = text.arg(num);
    if (m_right < 10)
        num = " 0%d";
    else
        num = "%d";
    num.sprintf(num.latin1(), m_right);
    text = text.arg(num);
    if (m_wrong < 10)
        num = " 0%d";
    else
        num = "%d";
    num.sprintf(num.latin1(), m_wrong);
    text = text.arg(num);
    text = text.arg(getComment(m_percent));
    m_pText->setText(text);
}

QString WDJKFillGrade::getComment(int percent)
{
    QString comment = "";
    if (percent == 100)
        comment = tr("真是棒极了!");
    else if (percent >= 80)
        comment = tr("成绩不错,值得表扬啊");
    else if (percent >= 60)
        comment = tr("还不错,继续努力啊!");
    else if (percent >= 40)
        comment = tr("如果认真点,就能及格");
    else if (percent > 0)
        comment = tr("你可以取得更好的成绩");
    else
        comment = tr("不会吧!你是故意的吧");
    return comment;
}

void WDJKFillGrade::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter || e->key() == Key_Return || e->key() == Key_Escape)
        close();
    else
        QDialog::keyPressEvent(e);
}

void WDJKFillGrade::closeEvent(QCloseEvent *e)
{
    emit closeGrade();
    QDialog::closeEvent(e);
}
