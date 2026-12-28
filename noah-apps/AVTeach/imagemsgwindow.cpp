#include <qapplication.h>
#include <qpe/qpeapplication.h>
#include "avtglobal.h"
#include "imagemsgwindow.h"
#include "nk2pub.h"

ImageMsgWindow::ImageMsgWindow(QString picture, int time, QWidget *parent)
    : QDialog(parent, 0, true, WStyle_Customize | WStyle_NoBorder)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    QPixmap pixmap = avtLoadPixmap(picture);
    setFixedSize(pixmap.width(), pixmap.height());
    move((QApplication::desktop()->width() - width()) / 2, (QApplication::desktop()->height() - height()) / 2);
    setBackgroundPixmap(pixmap);
    m_time = time;
    m_timer = 0;
}

// Not called
void ImageMsgWindow::setTime(int time)
{
    m_time = time;
}

void ImageMsgWindow::showEvent(QShowEvent *e)
{
    int x = (QApplication::desktop()->width() - width()) / 2;
    setGeometry(x, y(), width(), height());
    m_timer = startTimer(m_time);
    QDialog::showEvent(e);
}

void ImageMsgWindow::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_timer) {
        killTimers();
        accept();
        return;
    }
    QDialog::timerEvent(e);
}

bool ImageMsgWindow::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress || e->type() == QEvent::MouseButtonPress) {
        killTimers();
        accept();
        return true;
    }
    return QDialog::eventFilter(o, e);
}
