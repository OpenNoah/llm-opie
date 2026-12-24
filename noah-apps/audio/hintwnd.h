#ifndef HINTWND_H
#define HINTWND_H

#include "nmqdialog.h"

/* A text in a window that closes by itself */
class hintWnd : public NMQDialog
{
    Q_OBJECT
public:
    hintWnd(int time, QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = false);
    ~hintWnd();

    void setText(int x, int y, const QString &text);

protected:
    void timerEvent(QTimerEvent *);
    void paintEvent(QPaintEvent *);

private:
    int textX;
    int textY;
    QString text;
};

#endif
