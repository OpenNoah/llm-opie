#include <qpe/qpeapplication.h>
#include <qlayout.h>
#include <qpixmap.h>
#include "cmsgforwindow.h"
#include "wdjkglobal.h"

CMsgForWindow::CMsgForWindow(int kind, QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize)
{
    QPalette pal(palette());
    pal.setColor(QColorGroup::Foreground, white);
    setPalette(pal);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    resize(192, 56);
    setFixedSize(192, 56);
#ifdef NOAH_HOST_PORT
    PLACE_POPUP(parent);
#endif
    QHBoxLayout *layout = new QHBoxLayout(this, 0);
    if (kind != 0)
        m_pLabel = new QLabel(tr("没有找到句子"), this);
    else
        m_pLabel = new QLabel(tr("请输入关键词"), this);
    setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "Errorbackimage.png"));
    m_pLabel->setBackgroundOrigin(ParentOrigin);
    m_pLabel->setBackgroundPixmap(*backgroundPixmap());
    m_pLabel->installEventFilter(this);
    layout->addWidget(m_pLabel);
    m_pLabel->setAlignment(AlignCenter);
    m_timer = startTimer(1000);
}

void CMsgForWindow::showEvent(QShowEvent *e)
{
#ifndef NOAH_HOST_PORT
    int x = (QApplication::desktop()->width() - width()) / 2;
    setGeometry(x, y(), width(), height());
#endif
    QDialog::showEvent(e);
}

void CMsgForWindow::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_timer) {
        killTimers();
        accept();
    } else {
        QDialog::timerEvent(e);
    }
}
