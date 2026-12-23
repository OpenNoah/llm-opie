/*
 * hintwnd.h: hintWnd, a picture and a text that go away after a time.
 */
#ifndef HINTWND_H
#define HINTWND_H

#include <qimage.h>
#include <qlabel.h>

class hintWnd : public QLabel
{
public:
    /* Pictures from pics/np1000/vainteract/skin1; time in ms */
    hintWnd(QWidget *parent, const QString &text, int time, const QString &background, const QString &icon);
    ~hintWnd();

    void exec();                /* shows it and waits */
    void setText(bool stay, const QString &text);

protected:
    void timerEvent(QTimerEvent *);
    void paintEvent(QPaintEvent *);

private:
    bool m_stay;                /* the timer only repaints */
    int m_unused;
    char m_name[64];
    QString m_text;
    int m_time;
    QImage m_icon;
    QRect m_rect;               /* of the text */
    QString m_path;
};

#endif
