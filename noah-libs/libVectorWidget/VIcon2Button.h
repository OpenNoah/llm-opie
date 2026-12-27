#ifndef VICON2BUTTON_H
#define VICON2BUTTON_H

#include <qwidget.h>
#include <qstring.h>

class QPixmap;

// A button of two pictures
class VIcon2Button : public QWidget
{
    Q_OBJECT
public:
    VIcon2Button(QString normal, QString pressed, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~VIcon2Button();

signals:
    void clicked();

protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);

private:
    bool m_pressed;
    QPixmap *m_normalPix;
    QPixmap *m_pressedPix;
};

#endif
