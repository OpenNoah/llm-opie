#ifndef VMOVEBUTTON_H
#define VMOVEBUTTON_H

#include <qwidget.h>
#include <qstring.h>

class QPixmap;

// A button of two pictures that moves down when pressed
class VMoveButton : public QWidget
{
    Q_OBJECT
public:
    VMoveButton(QString normal, QString pressed, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~VMoveButton();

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
