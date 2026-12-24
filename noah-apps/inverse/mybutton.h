#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <qpixmap.h>
#include <qpushbutton.h>

// A button made of pictures with a text; without a picture an ordinary button.
class MyButton : public QPushButton
{
public:
    MyButton(const QString &normal, const QString &pressed, const QString &disabled, const QString &text,
             QWidget *parent = 0, const char *name = 0);

protected:
    void drawButton(QPainter *p);

private:
    QPixmap m_normal;
    QPixmap m_disabled;
    QPixmap m_pressed;
    QString m_text;
};

#endif
