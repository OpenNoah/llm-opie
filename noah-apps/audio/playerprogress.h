#ifndef PLAYERPROGRESS_H
#define PLAYERPROGRESS_H

#include <qimage.h>
#include <qslider.h>

/* A slider with pictures; shows where the repeated part begins and ends */
class playerProgress : public QSlider
{
    Q_OBJECT
public:
    playerProgress(QWidget *parent = 0, const char *name = 0);
    ~playerProgress();

    void setImage(const QString &normal, const QString &done, const QString &slider);
    void setABValue(int value);
    void resetABValue();

protected:
#ifdef NOAH_HOST_PORT
    void mousePressEvent(QMouseEvent *);
#endif
    void paintEvent(QPaintEvent *);

private:
    QImage normalImage;
    QImage sliderImage;
    QImage doneImage;
    QImage unusedImage;
    int sliderWidth;
    int aValue;
    int bValue;
};

#endif
