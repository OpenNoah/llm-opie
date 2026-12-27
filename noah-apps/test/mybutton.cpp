// A key of the key test: blue, orange once it has been pressed.
#include "mybutton.h"
#include <stdlib.h>
#include <qpainter.h>
#include <qpixmap.h>

QString g_pPath(getenv("OPIEDIR"));

MyButton::MyButton(QString text, QWidget *parent, const char *name)
    : QPushButton(text, parent, name)
{
    setToggleButton(TRUE);
    setOn(FALSE);
    setBackgroundColor(QColor(61, 180, 243));
    connect(this, SIGNAL(toggled(bool)), this, SLOT(toggleSlots(bool)));
}

void MyButton::toggleSlots(bool on)
{
    if (on)
        setBackgroundColor(QColor(255, 189, 58));
    else
        setBackgroundColor(QColor(61, 180, 243));
}

void MyButton::drawButton(QPainter *p)
{
    int w = width();
    int h = height();
    if (isOn())
        p->fillRect(0, 0, w, h, QBrush(QColor(255, 189, 58)));
    else
        p->fillRect(0, 0, w, h, QBrush(QColor(61, 180, 243)));

#ifdef NOAH_HOST_PORT
    if (!pixmap())
        return;
    QPixmap picture(*pixmap());
#else
    QPixmap picture(*pixmap());         // vendor: used before the test
    if (!pixmap())
        return;
#endif
    int pw = picture.width();
    int ph = picture.height();
    int x = 0;
    int y = 0;
    if (pw < w)
        x = (w - pw) / 2;
    if (ph < h)
        y = (h - ph) / 2;
    p->drawPixmap(x, y, picture);
}
