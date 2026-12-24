#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <qpixmap.h>
#include <qpushbutton.h>

// The arrow button of MyComboBox.
class MyButton : public QPushButton
{
public:
    MyButton(QWidget *parent = 0, const char *name = 0);

protected:
    void drawButton(QPainter *p);

private:
    QPixmap m_pressed;
    QPixmap m_normal;
};

#endif
