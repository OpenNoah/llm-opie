// NK2PushButton: a button made of three pictures (normal, pressed, on). A click never
// changes the state; setDown() does. While "on" the pressed picture is not shown.
//
// Reconstructed from bin/dms.
#ifndef NK2PUSHBUTTON_H
#define NK2PUSHBUTTON_H

#include <qlabel.h>
#include <qpixmap.h>

class NK2PushButton : public QLabel
{
    Q_OBJECT
public:
    NK2PushButton(QPixmap &normal, QPixmap &pressed, QPixmap &on,
                  QWidget *parent = 0, const char *name = 0);
    ~NK2PushButton();
    void setDown(bool down);

signals:
    void clicked();

protected:
    void drawContents(QPainter *p);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

private:
    QPixmap m_normal;
    QPixmap m_pressed;
    QPixmap m_on;
    bool m_down;
};

#endif
