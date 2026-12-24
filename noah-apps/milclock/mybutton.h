#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <qbutton.h>
#include <qimage.h>

// A button made of pictures. Linked into the program but not used.
class MyButton : public QButton
{
public:
    MyButton(const QString &normal, const QString &pressed, const QString &disabled,
             QWidget *parent = 0, const char *name = 0, WFlags f = 0);

protected:
    void drawButton(QPainter *p);

private:
    QImage m_normal;
    QImage m_disabled;
    QImage m_pressed;
};

#endif
