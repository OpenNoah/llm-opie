#ifndef PLAYERPROGRESS_H
#define PLAYERPROGRESS_H

#include <qpixmap.h>
#include <qslider.h>

/* A slider with pictures; shows where a repeated part begins and ends */
class playerProgress : public QSlider
{
    Q_OBJECT
public:
    playerProgress(QWidget *parent = 0, const char *name = 0);
    ~playerProgress();

    void setPixmap(const QString &normal, const QString &done, const QString &slider, const QString &mark,
                   int x, int y);
    void setABValue(int value);
    void resetABValue();
    void setEnable(bool on);
    bool isEnable();

signals:
    void valueChanged(int);
    void sliderPressed();
    void sliderMoved(int);
    void sliderReleased();

protected:
    void paintEvent(QPaintEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void mouseMoveEvent(QMouseEvent *);
    void keyPressEvent(QKeyEvent *);

private:
    bool enable;
    QPixmap normalPixmap;
    QPixmap sliderPixmap;
    QPixmap donePixmap;
    QPixmap markPixmap;
    int markX;                  // not used
    int markY;
    int sliderWidth;
    int aValue;
    int bValue;
};

#endif
