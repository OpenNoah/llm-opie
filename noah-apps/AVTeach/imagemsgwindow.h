#ifndef IMAGEMSGWINDOW_H
#define IMAGEMSGWINDOW_H

#include <qdialog.h>
#include <qstring.h>

// A picture shown for some time
class ImageMsgWindow : public QDialog
{
    Q_OBJECT
public:
    ImageMsgWindow(QString picture, int time, QWidget *parent = 0);
    void setTime(int time);

protected:
    void timerEvent(QTimerEvent *);
    void showEvent(QShowEvent *);
    bool eventFilter(QObject *, QEvent *);

private:
    int m_time;
    int m_timer;
};

#endif
