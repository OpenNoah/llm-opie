#ifndef NK2SLIDER_H
#define NK2SLIDER_H

#include <qpixmap.h>
#include <qwidget.h>

/* A slider made of pictures */
class NK2Slider : public QWidget
{
    Q_OBJECT
public:
    NK2Slider(QPixmap &back, QPixmap &bar, QPixmap &normal, QPixmap &down, QPixmap &disable,
              QWidget *parent = 0, const char *name = 0);
    ~NK2Slider();

    void setMinValue(int v) { minValue = v; }
    void setMaxValue(int v) { maxValue = v; }
    void setDisable(bool d) { disabled = d; }

public slots:
    void setValue(int);

signals:
    void valueChanged(int);

protected:
    void paintEvent(QPaintEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseMoveEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void resizeEvent(QResizeEvent *);

private:
    void initFrameY(int height);
    void resetState();
    void Value2Pos(int value);
    void Pos2Value(int pos);

    int state;                  // LeftButton while dragged
    QPixmap *normalPixmap;
    QPixmap *downPixmap;
    QPixmap *disablePixmap;
    QPixmap *barPixmap;         // left of the knob
    QPixmap *backPixmap;
    int minValue;
    int maxValue;
    int value;
    int knobX;
    QWidget *hidden;            // not used
    int knobY;
    int reserved;
    bool disabled;
};

#endif
