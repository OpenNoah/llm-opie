#ifndef VWIGGLEBUTTON_H
#define VWIGGLEBUTTON_H

#include <qwidget.h>
#include <qstring.h>

class QPixmap;
class VWiggleButtonPrivate;

// A button of four pictures: three for the movement, one for pressed
class VWiggleButton : public QWidget
{
    Q_OBJECT
public:
    VWiggleButton(QString middle, QString left, QString right, QString pressed,
                  QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~VWiggleButton();

signals:
    void clicked();

protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);

private slots:
    void wiggle();

private:
    bool m_pressed;
    QPixmap *m_middlePix;
    QPixmap *m_leftPix;
    QPixmap *m_rightPix;
    QPixmap *m_pressedPix;
    VWiggleButtonPrivate *d;
};

#endif
