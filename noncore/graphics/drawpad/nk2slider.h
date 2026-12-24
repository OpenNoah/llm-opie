#ifndef NK2SLIDER_H
#define NK2SLIDER_H

// np1501: a slider made of two pictures; not used

#include <qpixmap.h>
#include <qwidget.h>

class NK2Slider : public QWidget
{
    Q_OBJECT

public:
    enum State { None, Dragging };

    NK2Slider(const QPixmap& back, const QPixmap& knob, QWidget* parent = 0, const char* name = 0);
    ~NK2Slider();

public slots:
    void setValue(int value);

    void setValuePos(int pos);

signals:
    void valueChanged(int value);

protected:
    void paintEvent(QPaintEvent* e);
    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e);
    void mouseMoveEvent(QMouseEvent* e);
    void resetState();

private:
    int m_state;
    QPixmap m_back;
    QPixmap m_knob;
    int m_min;
    int m_max;
    int m_value;
    QRect m_knobRect;
    bool m_enabled;
};

#endif // NK2SLIDER_H
