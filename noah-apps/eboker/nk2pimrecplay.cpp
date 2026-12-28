#include <qlabel.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include "nk2pimrecplay.h"
#include "nk2playthread.h"

NK2PimRecPlay::NK2PimRecPlay(QString &fileName, QWidget *parent, const char *name, bool modal, WFlags f,
                             bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);
    setCaption(tr("播放"));
    initUI();
    thread = 0;
    char *file = qstrdup(QTextCodec::codecForName("gb2312")->fromUnicode(fileName));
    thread = new NK2PlayThread(file);
    if (thread->isReady() && thread) {
        if (thread->playFile() >= 0) {
            timer->start(500);
            state = 0;
        } else
            state = 2;
    } else
        state = 1;
    delete[] file;
}

void NK2PimRecPlay::initUI()
{
    label = new QLabel(tr("录音文件播放中..."), this);
    label->setScaledContents(TRUE);
    label->setAlignment(AlignCenter);
    labelLayout = new QHBoxLayout();
    labelLayout->addStretch();
    labelLayout->addWidget(label);
    labelLayout->addStretch();

    cancelBtn = new QPushButton(tr("取消"), this);
    btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    btnLayout->addWidget(cancelBtn);
    btnLayout->addStretch();

    layout = new QVBoxLayout(this);
    layout->addStretch();
    layout->addLayout(labelLayout);
    layout->addSpacing(10);
    layout->addLayout(btnLayout);
    layout->addStretch();

    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(timeoutDo()));
    connect(cancelBtn, SIGNAL(clicked()), this, SLOT(toClose()));
}

void NK2PimRecPlay::timeoutDo()
{
    if (thread->isStop()) {
        timer->stop();
        label->setText(tr("播放结束"));
        timer->start(500, TRUE);
        connect(timer, SIGNAL(timeout()), this, SLOT(close()));
    }
}

NK2PimRecPlay::~NK2PimRecPlay()
{
    if (thread) {
        delete thread;
        thread = 0;
    }
    if (labelLayout) {
        delete labelLayout;
        labelLayout = 0;
    }
    if (btnLayout) {
        delete btnLayout;
        btnLayout = 0;
    }
}

void NK2PimRecPlay::toClose()
{
    timer->stop();
    thread->stopFile();
    close();
}
