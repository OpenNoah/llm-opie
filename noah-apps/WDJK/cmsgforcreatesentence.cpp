#include <qpe/qpeapplication.h>
#include <qlayout.h>
#include <qpixmap.h>
#include "cmsgforcreatesentence.h"
#include "wdjkglobal.h"

CMsgForCreateSentence::CMsgForCreateSentence(QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize)
{
    QPalette pal(palette());
    pal.setColor(QColorGroup::Foreground, white);
    setPalette(pal);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    resize(192, 56);
#ifdef NOAH_HOST_PORT
    PLACE_POPUP(parent);
#else
    setGeometry((QApplication::desktop()->width() - width()) / 2,
                (QApplication::desktop()->height() - height()) / 2, width(), height());
#endif
    QHBoxLayout *layout = new QHBoxLayout(this, 0);
    m_pLabel = new QLabel(tr("正在加载句库..."), this);
    setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "Infobackimage.png"));
    m_pLabel->setBackgroundOrigin(ParentOrigin);
    m_pLabel->setBackgroundPixmap(*backgroundPixmap());
    m_pLabel->installEventFilter(this);
    layout->addWidget(m_pLabel);
    m_pLabel->setAlignment(AlignCenter);
    m_timer = startTimer(1000);
}

void CMsgForCreateSentence::showEvent(QShowEvent *e)
{
#ifndef NOAH_HOST_PORT
    int x = (QApplication::desktop()->width() - width()) / 2;
    setGeometry(x, y(), width(), height());
#endif
    QDialog::showEvent(e);
}

void CMsgForCreateSentence::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_timer) {
        killTimers();
        accept();
    } else {
        QDialog::timerEvent(e);
    }
}
