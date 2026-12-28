// libdesktopsearch.so (np1501): "the file library is being updated", with a button to stop. np1501/notes/60-system-programs.md
#include <stdio.h>
#include <qlayout.h>
#include <qpainter.h>
#include <SearchEngine.h>
#include "dsdisplayprogress.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#include <qpe/noahrootfs.h>
#endif
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#include <qpe/noahresize.h>
#endif

NSLD_IndexStatus indexStatus;

DSDisplayProgress::~DSDisplayProgress()
{
}

void DSDisplayProgress::init()
{
    m_label = 0;
    m_progress = 0;
    m_cancel = 0;
    m_percent = 0;
}

void DSDisplayProgress::closeProgress()
{
    if (NSLD_Search_PauseIndex())
        puts("pauseIndex fail~");
    else
        close();
}

DSDisplayProgress::DSDisplayProgress(QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WStyle_Customize, TRUE)
{
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parent, QRect(0, 94, 320, 120)));
#else
    setGeometry(0, 120, 320, 120);
#endif
    init();
    if (NSLD_Search_IndexStatus(&indexStatus))
        puts("get IndexStatus error!~");
    else
        m_percent = indexStatus.percent;
    QHBoxLayout *row = new QHBoxLayout(this, 0);
    QVBoxLayout *col = new QVBoxLayout(this, 0);
    m_label = new QLabel(tr("正在更新文件库"), this);
    m_progress = new QLabel(tr("进行到 %1").arg(m_percent) + "%", this);
    QFont font("取消", 12, QFont::Normal);
    font.setUnderline(TRUE);
    m_cancel = new NK2SkinButton(this, QIconSet(), tr(font.family()));   // vendor: the text is the font's name
    connect(m_cancel, SIGNAL(clicked()), this, SLOT(closeProgress()));
    row->addWidget(m_label);
    row->addSpacing(20);
    row->addWidget(m_progress);
    row->addSpacing(30);
    row->addWidget(m_cancel);
    row->addSpacing(5);
    col->addLayout(row);
    startTimer(1500);
}

void DSDisplayProgress::timerEvent(QTimerEvent *e)
{
    if (NSLD_Search_IndexStatus(&indexStatus))
        puts("get IndexStatus error!~");
    else
        m_percent = indexStatus.percent;
    m_progress->setText(tr("进行到 %1").arg(m_percent) + "%");
    if (getIndexThreadState() == NSLD_THREAD_NONE)
        close();
    QObject::timerEvent(e);
}

void DSDisplayProgress::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setPen(blue);
    p.drawLine(282, 71, 312, 71);
}
