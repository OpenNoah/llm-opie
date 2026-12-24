#include <qpainter.h>
#include "global.h"
#include "mybutton.h"

MyButton::MyButton(QWidget *parent, const char *name)
    : QPushButton(parent, name)
{
    m_pressed = QPixmap(g_Path + PicPath + "down1.png");
    m_normal = QPixmap(g_Path + PicPath + "down2.png");
}

void MyButton::drawButton(QPainter *p)
{
    if (isDown())
        p->drawPixmap(0, 0, m_pressed);
    else
        p->drawPixmap(0, 0, m_normal);
}
