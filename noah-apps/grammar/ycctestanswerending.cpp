// YccTestAnswerEnding (see ycctestanswerending.h).

#include "ycctestanswerending.h"
#include <iostream>
#include <qlabel.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccbutton.h"
#include "ycctestendinglookqustion.h"

extern int costTime;                // minutes since the start of the mock exam

YccTestAnswerEnding::YccTestAnswerEnding(QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    setCaption(YCC_GBK("答题结果   共用时" + QString::number(costTime) + "分钟"));
    addButOneFile();
    connect(&m_group, SIGNAL(clicked (int )), this, SLOT(selectOne(int)));
    showMaximized();
}

YccTestAnswerEnding::~YccTestAnswerEnding()
{
}

void YccTestAnswerEnding::addButOneFile()
{
    QString text;
    for (unsigned int i = 0; i < yfi.ks.num; i++) {
        if (yfi.ks.right[i] == yfi.ks.answer[i] + 'A' - 1) {
            YCC_LOAD(m_normal, "RIGHT.png");
            YCC_LOAD(m_pressed, "RIGHT.png");
        } else {
            YCC_LOAD(m_normal, "WRONG.png");
            YCC_LOAD(m_pressed, "WRONG.png");
        }
        text = QString::number(i + 1);
        m_label[i] = new QLabel(this);
        m_label[i]->setGeometry(i % 5 * 64, i / 5 * (m_normal.height() + 10), 30, m_normal.height());
        m_label[i]->setText(text);
        m_button[i] = new yccButton(m_normal, m_pressed, "", this);
        m_button[i]->setGeometry(i % 5 * 64 + m_label[i]->width() + 4, i / 5 * (m_normal.height() + 10),
                                 m_normal.width(), m_normal.height());
        m_group.insert(m_button[i]);
    }
}

void YccTestAnswerEnding::selectOne(int index)
{
    yfi.ks.theNum = index;
    YccTestEndingLookQustion dlg(this, QString::null, FALSE, 1, FALSE);
    dlg.setName("examLookQuestion");
    dlg.exec(FALSE);
    if (dlg.getReturn() == 1)
        afreshAnswerEndFun();
}

void YccTestAnswerEnding::afreshAnswerEndFun()
{
    int i = yfi.ks.theNum;
    if (yfi.ks.right[i] == yfi.ks.answer[i] + 'A' - 1) {
        YCC_LOAD(m_normal, "RIGHT.png");
        YCC_LOAD(m_pressed, "RIGHT.png");
    } else {
        YCC_LOAD(m_normal, "WRONG.png");
        YCC_LOAD(m_pressed, "WRONG.png");
    }
    m_group.remove(m_button[i]);
    if (m_button[i])
        delete m_button[i];
    m_button[i] = NULL;
    m_button[i] = new yccButton(m_normal, m_pressed, "", this);
    m_button[i]->setGeometry(i % 5 * 64 + m_label[i]->width() + 4, i / 5 * (m_normal.height() + 10),
                             m_normal.width(), m_normal.height());
    m_group.insert(m_button[i], i);
    m_button[i]->show();
}
