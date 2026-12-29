// A picture that flickers when there are messages
#ifndef RTXFLICKERLABEL_H
#define RTXFLICKERLABEL_H

#include <qimage.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qwidget.h>

class RTXFlickerLabel : public QWidget
{
    Q_OBJECT
public:
    RTXFlickerLabel(QImage &img, QWidget *parent = 0, const char *name = 0);
    ~RTXFlickerLabel();

    bool isFlicking();

public slots:
    void startFlicker();
    void stopFlicker();
    void flicker();

protected:
    void paintEvent(QPaintEvent *e);
    void resizeEvent(QResizeEvent *e);

private:
    QTimer *m_timer;
    int m_step;                 // -1: off, 0: no picture, 1: picture
    QImage m_image;
    QPixmap m_background;
};

#endif
