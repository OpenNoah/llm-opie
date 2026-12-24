#ifndef NK2PUSHBUTTON_H
#define NK2PUSHBUTTON_H

// np1501: a label as button, made of three pictures; not used

#include <qlabel.h>
#include <qpixmap.h>

class NK2PushButton : public QLabel
{
    Q_OBJECT

public:
    NK2PushButton(QPixmap& normal, QPixmap& pressed, QPixmap& on, QWidget* parent = 0, const char* name = 0);
    ~NK2PushButton();

    void setDown(bool down);

signals:
    void clicked();

protected:
    virtual void drawButton(QPainter* p);
    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e);

private:
    QPixmap m_normal;
    QPixmap m_pressed;
    QPixmap m_on;
    bool m_down;
};

#endif // NK2PUSHBUTTON_H
