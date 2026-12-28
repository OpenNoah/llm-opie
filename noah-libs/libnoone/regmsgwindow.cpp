#include "regmsgwindow.h"
#include "noone.h"

#include <qpe/qpeapplication.h>
#include <qfile.h>
#include <qlabel.h>
#include <qlayout.h>

CRegMsgWindow::CRegMsgWindow(QString text, QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    resize(192, 56);
    setGeometry((QApplication::desktop()->width() - width()) / 2,
        (QApplication::desktop()->height() - height()) / 2, width(), height());
#ifdef NOAH_HOST_RESIZE
    qvCentre(this);
#endif
    QHBoxLayout *layout = new QHBoxLayout(this);
    QLabel *label = new QLabel(text, this);
    if (QFile::exists(REG_ICONPATH + "POPUP_BG.png")) {
        setBackgroundPixmap(QPixmap(REG_ICONPATH + "POPUP_BG.png"));
        label->setBackgroundOrigin(ParentOrigin);
        label->setBackgroundPixmap(*backgroundPixmap());
    }
    label->installEventFilter(this);
    layout->addWidget(label);
    label->setAlignment(AlignCenter);
}

bool CRegMsgWindow::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress || e->type() == QEvent::MouseButtonPress) {
        killTimers();
        accept();
        return FALSE;
    }
    return QDialog::eventFilter(o, e);
}

void CRegMsgWindow::showEvent(QShowEvent *e)
{
#ifndef NOAH_HOST_RESIZE
    int x = (QApplication::desktop()->width() - width()) / 2;
    setGeometry(x, y(), width(), height());
#endif
    startTimer(2000);
    QDialog::showEvent(e);
}

void CRegMsgWindow::timerEvent(QTimerEvent *)
{
    killTimers();
    accept();
}
