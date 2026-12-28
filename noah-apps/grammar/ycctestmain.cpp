// YccTestMain (see ycctestmain.h).

#include <iostream>
#include "ycctestmain.h"
#include <qlineedit.h>
#include <qpainter.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccbutton.h"
#include "ycctestanswermainform.h"
#include "ycctestanswerending.h"
#include "mycombox.h"

YccTestMain::YccTestMain(QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    QPixmap back, normal, pressed;
    m_test = -1;
    m_index = 0;
    setCaption(YCC_GBK(title));
    YCC_LOAD(back, "bg_test.png");
    setBackgroundPixmap(back);
    m_combo = new MYComBox(this);
    m_combo->setGeometry(140, 70, 120, 20);
    connect(m_combo, SIGNAL(activated (int)), this, SLOT(selecte(int)));
    connect(m_combo, SIGNAL(presseEnter ()), this, SLOT(startButPressed()));
    m_time = new QLineEdit(this);
    m_time->setGeometry(140, 110, 120, 20);
    m_time->setReadOnly(TRUE);
    m_time->setText(YCC_GBK(QString::number(40) + "分钟"));
    YCC_LOAD(normal, "button1_nor.png");
    YCC_LOAD(pressed, "button1_clk.png");
    m_start = new yccButton(normal, pressed, "开始", this);
    m_start->setGeometry(100, 140, normal.width(), normal.height());
    connect(m_start, SIGNAL(pressed ()), this, SLOT(startButPressed()));
    m_exit = new yccButton(normal, pressed, "退出", this);
    m_exit->setGeometry(200, 140, normal.width(), normal.height());
    connect(m_exit, SIGNAL(pressed ()), this, SLOT(close()));
    initListView(yccFR.getTaoTiZongShu());
    showMaximized();
}

YccTestMain::~YccTestMain()
{
}

void YccTestMain::initListView(int num)
{
    for (int i = 0; i < num; i++)
        m_combo->insertItem(YCC_GBK("第" + QString::number(i + 1) + "套"));
}

void YccTestMain::selecte(int index)
{
    m_index = index;
}

void YccTestMain::paintEvent(QPaintEvent *e)
{
    QPainter p(this);
    p.setPen(colorGroup().foreground());
    int h = p.fontMetrics().height();
#ifdef NOAH_HOST_PORT
    const int right = m_combo->x() - 12, down = (m_combo->height() + h) / 2 - 3;
    const QString paper = YCC_GBK("试卷选择:"), time = YCC_GBK("考试时间:");
    p.drawText(right - p.fontMetrics().width(paper), m_combo->y() + down, paper);
    p.drawText(right - p.fontMetrics().width(time), m_time->y() + down, time);
#else
    p.drawText(60, h + 70, YCC_GBK("试卷选择:"));
    p.drawText(60, h + 110, YCC_GBK("考试时间:"));
#endif
    QWidget::paintEvent(e);
}

void YccTestMain::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter || e->key() == Key_Return)
        startButPressed();
    else
        QDialog::keyPressEvent(e);
}

void YccTestMain::startButPressed()
{
    m_test = m_index;
    YccTestAnswerMainForm form(m_test, this, QString::null, FALSE, 1, FALSE);
    form.setName("examAnswerMain");
    form.exec(FALSE);
    if (form.getReturn()) {
        YccTestAnswerEnding ending(this, QString::null, FALSE, 1, FALSE);
        ending.setName("examAnswerEnd");
        ending.exec(FALSE);
        for (unsigned int i = 0; i < yfi.ks.num; i++) {
            if (yfi.ks.answer[i] != 0)
                addOneErrorAnswer(yfi.ks.offset[i], yfi.ks.right[i], yfi.ks.answer[i] + 'A' - 1,
                                  YCC_GBK("模拟考试" + QString::number(m_test + 1)), YCC_GBK(yfi.ks.title[i]));
        }
    }
}
