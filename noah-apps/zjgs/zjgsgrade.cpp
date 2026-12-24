/*
 * zjgsgrade.cpp: ZJGSGrade (see zjgsgrade.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qlabel.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include "zjgsglobal.h"
#include "zjgsgrade.h"

const char *selectBackgroundPicGrade[] = {
    "gr_view_bk1.png", "gr_view_bk2.png", "gr_view_bk3.png", "gr_view_bk4.png", "gr_view_bk5.png"
};

ZJGSGrade::ZJGSGrade(int background, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE)
{
    NOAH_VIEW_SCALED(this)
    setCaption(QTextCodec::codecForName("gb2312")->toUnicode("造句高手"));
    clearWFlags(WStyle_Minimize);
    qt_vendor_reserved = FALSE;
    m_pText = 0;
    m_pTitle = 0;
    m_pOk = 0;
    m_pExit = 0;
    m_pUnused = 0;
    m_score = 0;
    m_right = 0;
    m_wrong = 0;
    m_queries = 0;
    m_percent = 0;
    QPixmap pixmap(so_qembed_findData(selectBackgroundPicGrade[background]));
    setBackgroundPixmap(pixmap);
    createWidget();
    SetCustomButtons(1);
    showMaximized();
}

ZJGSGrade::~ZJGSGrade()
{
    DELETE_PTR(m_pText)
    DELETE_PTR(m_pTitle)
    DELETE_PTR(m_pOk)
    DELETE_PTR(m_pExit)
    DELETE_PTR(m_pUnused)
}

void ZJGSGrade::createWidget()
{
    m_pText = new QLabel(this);
    m_pText->setGeometry(50, 60, 220, 104);
    m_pText->setTextFormat(RichText);
    QPalette pal = m_pText->palette();
    pal.setColor(QColorGroup::Text, Qt::black);
    m_pText->setPalette(pal);
    m_pText->setAlignment(AlignLeft | AlignTop);
    m_pText->setBackgroundOrigin(ParentOrigin);
    m_pText->setBackgroundPixmap(*backgroundPixmap());

    m_pTitle = new QLabel(this);
    m_pTitle->setGeometry(0, 20, 320, 24);
    m_pTitle->setTextFormat(RichText);
    QPalette pal2 = m_pTitle->palette();
    pal2.setColor(QColorGroup::Text, Qt::black);
    m_pTitle->setPalette(pal2);
    m_pTitle->setAlignment(AlignCenter);
    m_pTitle->setBackgroundOrigin(ParentOrigin);
    m_pTitle->setBackgroundPixmap(*backgroundPixmap());
    QString title = tr("本组成绩");
    qDebug(title.latin1());
    m_pTitle->setText(title);

    m_pOk = new QPushButton(tr("确定"), this);
    connect(m_pOk, SIGNAL(clicked()), this, SLOT(continueClick()));
    m_pOk->setGeometry(104, 170, 48, 24);

    m_pExit = new QPushButton(tr("返回"), this);
    connect(m_pExit, SIGNAL(clicked()), this, SLOT(exitClick()));
    m_pExit->setGeometry(180, 170, 48, 24);
}

/* count: sentences of the group, ten points each. */
void ZJGSGrade::initParams(int score, int count, int right, int queries)
{
    m_score = score;
    m_right = right;
    m_wrong = count - right;
    m_queries = queries;
    m_full = count * 10;
    if (score == 0)
        m_percent = 0;
    else
        m_percent = right * 100 / count;
    displayContext();
}

void ZJGSGrade::displayContext()
{
    bool full = FALSE;
    QString text = tr("满分：%1 分      得分：<font color=#FF0000>%2</font> 分<br>");
    text += tr("正确：<font color=#FF0000>%3</font> 题      错误：<font color=#FF0000>%4</font> 题<br>");
    text += tr("查询：<font color=#FF0000>%5</font> 次<br>");
    text += tr("评语：<font color=#FF0000>%6</font>");
    QString s = "";

    s = " %d";
    s.sprintf(s.latin1(), m_full);
    text = text.arg(s);

    if (m_score == 100)
        full = TRUE;
    if (m_score < 10)
        s = " 0%d";
    else
        s = " %d";
    s.sprintf(s.latin1(), m_score);
    text = text.arg(s);

    if (m_right < 10)
        s = " 0%d";
    else if (full)
        s = "%d";
    else
        s = " %d";
    s.sprintf(s.latin1(), m_right);
    text = text.arg(s);

    if (m_wrong < 10)
        s = " 0%d";
    else
        s = " %d";
    if (full)
        s = " " + s;
    s.sprintf(s.latin1(), m_wrong);
    text = text.arg(s);

    if (m_queries < 10)
        s = " 0%d";
    else
        s = " %d";
    s.sprintf(s.latin1(), m_queries);
    text = text.arg(s);

    text = text.arg(getComment(m_percent));
    qDebug(text.latin1());
    m_pText->setText(text);
}

QString ZJGSGrade::getComment(int percent)
{
    QString s = "";
    if (percent == 100)
        s = tr("真是棒极了!");
    else if (percent > 80)
        s = tr("成绩不错,值得表扬啊");
    else if (percent > 60)
        s = tr("还不错,继续努力啊!");
    else if (percent > 40)
        s = tr("如果认真点,就能及格");
    else if (percent > 0)
        s = tr("你可以取得更好的成绩");
    else
        s = tr("不会吧!你是故意的吧");
    return s;
}

void ZJGSGrade::continueClick()
{
    qDebug("singal_continueClick");
    emit singal_continueClick();
}

void ZJGSGrade::exitClick()
{
    qDebug("singal_exitClick");
    emit singal_exitClick();
}

void ZJGSGrade::closeEvent(QCloseEvent *)
{
    exitClick();
}

void ZJGSGrade::paintEvent(QPaintEvent *e)
{
    setFixedSize(320, 222);
    QWidget::paintEvent(e);
}

void ZJGSGrade::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Return || e->key() == Key_Enter)
        continueClick();
    else if (e->key() == Key_Escape)
        exitClick();
    else
        QDialog::keyPressEvent(e);
}

QString ZJGSGrade::GetButtonImageSrc(WindowDecorationInterface::Button, int) const
{
    return g_ZJGS_Opie_Pic_Path;
}

QString ZJGSGrade::buttonText(WindowDecorationInterface::Button b, const QString &text)
{
    QString s;
    if (b == WindowDecorationInterface::ExtraA)
        s = text;
    return s;
}

void ZJGSGrade::ButtonClicked(WindowDecorationInterface::Button)
{
}

int ZJGSGrade::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 0;
}
