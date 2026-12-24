#ifndef MYBUTTON_H
#define MYBUTTON_H

// np1501: a button made of pictures, with a text; no picture: a normal button

#include <qpixmap.h>
#include <qpushbutton.h>

class MyButton : public QPushButton
{
public:
    MyButton(const QString& normal, const QString& pressed, const QString& disabled, const QString& text,
             QWidget* parent = 0, const char* name = 0);
protected:
    void drawButton(QPainter* p);

private:
    QPixmap m_normal;
    QPixmap m_disabled;
    QPixmap m_pressed;
    QString m_text;
};

#endif // MYBUTTON_H
