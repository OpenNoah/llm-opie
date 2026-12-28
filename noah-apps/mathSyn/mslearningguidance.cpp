#include "mslearningguidance.h"
#include "msglobal.h"
#include <qlayout.h>
#include <qscrollview.h>
#include <qvbox.h>
#include <iostream>

void MSLearningGuidance::initUI()
{
    QScrollView *view = new QScrollView(this);
    view->setFixedSize(320, 220);
    view->enableClipper(true);
    view->viewport()->setBackgroundMode(FixedPixmap);
    view->viewport()->setBackgroundPixmap(getLocalImg("background"));
    QVBox *box = new QVBox(view->viewport());
    box->setBackgroundMode(FixedPixmap);
    box->setBackgroundPixmap(getLocalImg("background"));
    QString text;
    m_buttons.clear();
    QPixmap normal = getLocalImg("filebd");
    QPixmap click = getLocalImg("filebd_clk");
    QPixmap gray = getLocalImg("filebd_clk");
    QString names[5] = {
        "什么是数学同步学习训练平台?",
        "它如何帮助我理解数学知识?",
        "我怎样用它进行同步训练?",
        "它能帮助我应对考试吗?",
        "它怎样帮助我不再做错题?"
    };
    for (int i = 0; i < 5; i++) {
        NK2PushButton *button = new NK2PushButton(normal, click, gray, box, "btnLeft");
        button->setButtonText(tr(names[i]));
        m_buttons.append(button);
        connect(button, SIGNAL(clicked()), this, SLOT(guidanceBtnClicked()));
    }
    view->addChild(box, 32);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(view);
    layout->addStretch();
}

void MSLearningGuidance::guidanceBtnClicked()
{
    const QObject *o = sender();
    QString files[5] = {
        "Q1-什么是数学同步学习训练平台？.nwf",
        "Q2-它如何帮助我理解数学知识？.nwf",
        "Q3-我怎样用它进行同步训练？.nwf",
        "Q4-它能帮助我应对考试吗？.nwf",
        "Q5-它怎样帮助我不再做错题？.nwf"
    };
    int i;
    for (i = 0; i < m_buttons.count(); i++) {
        if (o == m_buttons.at(i))
            break;
    }
    if (i >= m_buttons.count())
        return;
    QString file = files[i];
    MS_StudyGuidancePlayer(file);
}

MSLearningGuidance::~MSLearningGuidance()
{
}

MSLearningGuidance::MSLearningGuidance(QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, name, f)
{
    clearWFlags(WStyle_ContextHelp);
    if (parent)
        setFont(parent->font());
    setFixedSize(320, 240);
    m_buttons.setAutoDelete(true);
    setCaption(tr("数学同步-学习指引"));
    initUI();
}
